# Matching decompilation of Ace Combat 3: Electrosphere (PlayStation)
#
# Bring your own disc dump:  make setup DISC=/path/to/disc1.bin
# Then:                      make split      # asm/ and the linker scripts
#                            make            # build and verify
#
# Release to build: jpn1 (Japan, Rev 1: the reference, the default) or
# another with a config/<release>/. Its boot file name, entry points and
# header region string are in config/<release>/region.mk.
REGION      ?= jpn1
include config/$(REGION)/region.mk
LOAD_ADDR   ?= 0x80120000
SP_ADDR     := 0x801FFFF0
# The release as a macro for #if in C: REGION_JPN1, ...
REGION_DEF  := -DREGION_$(shell echo $(REGION) | tr a-z A-Z)

PYTHON      := ./.venv/bin/python
CROSS       := mipsel-linux-gnu-
# The compiler a unit is built with: a build under tools/toolchain, the same
# as [build] compiler in stagecoach.toml. The SDK's units name another one
# and another assembler (below, "The SDK's compiler and assembler");
# tools/batch.py reads those lines, so the tools compile a candidate for a
# unit as the build does.
COMPILER    ?= gcc-2.8.1-psx
ASSEMBLER   ?= maspsx
TOOLCHAIN    = tools/toolchain/$(COMPILER)
CPP          = $(TOOLCHAIN)/cpp
CC1          = $(TOOLCHAIN)/cc1
# Use the project load-delay fix around the pinned maspsx checkout.
# Direct Stagecoach invocations read MASPSX_DIR from the environment.
MASPSX_DIR  ?= scripts/assembler
MASPSX      := $(PYTHON) $(MASPSX_DIR)/maspsx.py

# The same options as [build] in stagecoach.toml: the tools compile a
# candidate with those. Ace Combat 3 was compiled by GCC 2.8.1 (its
# epilogues pop the frame in the branch delay slot) and assembled by an ASPSX
# of 2.80 or later (addresses formed with `addiu r,$gp`, ace3's
# startHudCueMessage); 2.86 stands in. --expand-div: ASPSX expanded every
# division with the divide-by-zero and overflow checks (ace3's func_8002CA2C;
# every compiled division of the image has them). --use-comm-section keeps a
# common a common, so the link resolves it to the split data's label.
ASPSX_VER   := 2.86
SDATA_G     ?= 0
COMMON_FLAG = --use-comm-section
MASPSXFLAGS = --aspsx-version=$(ASPSX_VER) --expand-div $(COMMON_FLAG) \
              --max-comm-alignment=4 -G$(SDATA_G)
CC1FLAGS    = -quiet -O2 -G$(SDATA_G)
CPPFLAGS     = -lang-c -undef -D__GNUC__=2 -D__GNUC_MINOR__=$(word 2,$(subst ., ,$(COMPILER))) \
               -Iinclude -Ibuild/$(REGION) $(REGION_DEF)
# A syntax-only pass with the host compiler before the period one: cc1
# crashes on an undeclared name where clang says what it is. SYNTAX_CHECK=
# skips it. (Not LINT: make predefines that.)
SYNTAX_CHECK = clang --target=mipsel-unknown-none-elf -std=gnu89 -fsyntax-only \
               -Iinclude -Ibuild/$(REGION) -D__GNUC__=2 $(REGION_DEF) -Wno-everything \
               -Werror=implicit-function-declaration -Werror=implicit-int \
               -Werror=incompatible-pointer-types -Werror=int-conversion
AS          := $(CROSS)as
LD          := $(CROSS)ld
OBJCOPY     := $(CROSS)objcopy

# -no-pad-sections keeps gas from rounding section sizes, which would shift
# everything after the first object. gas is always -G0: maspsx alone decides
# which accesses are $gp-relative and writes them out as %gp_rel.
ASFLAGS      = -EL -march=r3000 -mabi=32 -I. -Iinclude -no-pad-sections -O0 -G0
# A unit whose ASSEMBLER is gas: the compiler's output goes to gas itself,
# which moves the instruction before a jump into its delay slot where
# nothing forbids it (-O2), places the load-delay nops and expands the
# macros; tools/gasprep.py writes each `move` as the period's `addu` first.
# No -no-pad-sections here: each SDK object's code is padded with nops to a
# multiple of 16 bytes from its start (0x144 bytes of LIBCD EVENT.OBJ take
# 0x150), which is gas rounding the section's size.
GAS_CFLAGS   = -EL -march=r3000 -mabi=32 -I. -Iinclude -O2 -G0
GASPREPFLAGS := --binutils-2.8-div

# Share the boot layout only when the two releases have the same boot file.
BOOT_LAYOUT ?= $(REGION)
BOOT_BASE   := $(if $(filter-out $(REGION),$(BOOT_LAYOUT)),config/$(BOOT_LAYOUT)/main.yaml)
CONFIG      := $(BOOT_BASE) config/$(REGION)/main.yaml
LD_SCRIPT   := config/$(REGION)/main.ld
BUILD       := build/$(REGION)
TARGET      := disc/$(REGION)/main.text
ELF         := $(BUILD)/main.elf
IMAGE       := $(BUILD)/main.text
EXE         := $(BUILD)/$(VERSION)
UNDEF_LD    := $(BUILD)/undefined.ld
GP_LD       := config/$(BOOT_LAYOUT)/gp.ld

# Only top-level asm counts as a source; nonmatchings/ is pulled in by
# INCLUDE_ASM from the C files. The other programs have their own trees
# beside main/ and in src/<program>/, and their own links, below. A piece of
# data named after a C unit is that unit's own: its C supplies the bytes.
# Japanese programs use the existing source directories. International
# builds opt into individual shared or replacement units in stagecoach.toml.
ifneq ($(filter usa eur,$(REGION)),)
REGION_INPUTS := $(shell $(PYTHON) tools/project.py sources --region $(REGION))
ifneq ($(words $(filter %:,$(REGION_INPUTS))),$(words main $(PROGRAMS)))
$(error Could not load source lists for $(REGION))
endif
program_sources = $(patsubst $(1):%,%,$(filter $(1):%,$(REGION_INPUTS)))
else
program_sources = $(sort $(wildcard src/$(if $(filter-out main,$(1)),$(1)/)*.c))
endif
C_FILES     := $(call program_sources,main)
OWNED_RODATA = $(foreach c,$(2),$(foreach s,rodata data sdata sbss bss,asm/$(REGION)/$(1)/data/$(basename $(notdir $(c))).$(s).s))
S_FILES     := $(filter-out $(call OWNED_RODATA,main,$(C_FILES)),\
               $(shell find asm/$(REGION)/main -name '*.s' -not -path '*/nonmatchings/*' 2>/dev/null | sort))
O_FILES     := $(addprefix $(BUILD)/,$(addsuffix .o,$(S_FILES) $(C_FILES)))

# A C object also depends on every header and on the assembly its stubs
# include, so editing a header or splitting again rebuilds it.
HEADERS     := $(shell find include -name '*.h' 2>/dev/null)
STUB_ASM    := $(shell find asm/$(REGION)/main -path '*/nonmatchings/*' -name '*.s' 2>/dev/null)
$(addprefix $(BUILD)/,$(addsuffix .o,$(C_FILES))): $(HEADERS) $(STUB_ASM)

.PHONY: all setup toolchain split build verify clean distclean diff progress
.DEFAULT_GOAL := all

# make 3.81 compares timestamps to the second: before a verified build,
# tools/stale.py removes the linked files and any object that could be stale
# (not in a dry run, which must change nothing).
ifneq ($(filter all verify,$(or $(MAKECMDGOALS),all)),)
ifeq ($(findstring n,$(firstword -$(MAKEFLAGS))),)
STALE := $(shell $(PYTHON) tools/stale.py $(REGION))
endif
endif

all: verify

## setup: extract the files the build needs from your own disc dump
setup:
	@test -n "$(DISC)" || { echo "usage: make setup DISC=/path/to/disc.bin"; exit 1; }
	$(PYTHON) tools/extract.py "$(DISC)"

## toolchain: build the period compiler from source
toolchain:
	bash tools/get_toolchain.sh 2.8.1-psx
	bash tools/get_toolchain.sh 2.7.2-psx
	bash tools/get_toolchain.sh 2.7.2-cdk
	bash tools/get_toolchain.sh 2.6.3-psx

## split: regenerate asm and the linker scripts from the target images
split: $(CONFIG)
	rm -rf asm/$(REGION)/main $(LD_SCRIPT)
	$(PYTHON) -m splat split $(CONFIG)
	@$(foreach p,$(PROGRAMS),echo "splitting $(p)" && \
	    rm -rf asm/$(REGION)/$(p) config/$(REGION)/$(p).ld && \
	    $(PYTHON) -m splat split config/$(REGION)/$(p).yaml >/dev/null &&) true

# The units built with a non-zero small-data threshold. In jpn1 the boot
# program's game unit reaches its small data (0x80194F40-0x80194F88) through
# $gp, so it is not -G0 as USA's was measured: advanceBootStripeState matches at -G4
# or -G8, and -G8 is taken, as in the game program (the 8-byte object at
# 0x80194F88, first in the cleared data, fits a -G8 .sbss). Its SDK units
# are -G0. In the game program and the overlays the game's own code
# is -G8 (it reaches the game's small data through $gp); the SDK's objects,
# named here, are -G0. The overlays are -G0 throughout: no instruction of
# the four uses $gp, though each has small data of its own (ovl1's
# setMenuDiscCheckStage stores through such a pointer with lui; getSaveIdFromVSync reads
# the game's 0x800BCE60 with lui). Named this way round so that splitting a game unit
# needs no change here; tools/batch.py reads these lines. The SDK's -G is a
# guess until one of its units matches.
$(BUILD)/src/boot_menu.c.o: SDATA_G := 8
# ACE.EXE addresses the clear rectangle and scroll offset through $gp.
$(BUILD)/src/international/aux/display.c.o: SDATA_G := 8
# Include the two bytes of SUBALIGN(4) after the stripe seed in the input section.
$(BUILD)/src/boot_menu.c.o: SDATA_ALIGN := 4
# The International entry point shares the Japanese boot implementation.
$(BUILD)/src/international/boot.c.o: src/boot_menu.c src/international/psy.inc src/international/boot_end.inc
# Finish the small-data fallback string at the next word boundary.
$(BUILD)/src/ace3/format_fallback.c.o: SDATA_ALIGN := 4
# The two menu stream handlers at 800B2BF0 belong in .data, outside small data.
# Shared GP variables need global .bss labels from maspsx. Build only
# their storage with -G0 and keep the calling units at -G8.
ACE3_G0 := cd_fallback psyq_stamp_02 psyq_stamp_03 psyq_stamp_04 psyq_stamp_06 \
           psyq_stamp_07 psyq_stamp_0c psyq_stamp_0e psyq_stamp_11 \
           startup_return startup_stack gte_init_return gte_patch_return card_patch_return \
           display_control display_scene frame_pointer deferred_sector \
           object_tail stage_pointer object_table display_state \
           input_pointer input_codes sound_queue_indices engine_voices \
           object_slots lock_reticle mission_events object_groups \
           object_link_table object_damage_table mission_block actor_snapshot \
           movie_chunk effect_pool target_delay object_voice radar_buffers \
           panel_buffers panel_indicator source_effects formation_effects \
           scene_cues movie_rect movie_pointers particle_pools chase_view message_channels \
           replay_ring overlay_pending fade_state \
           mission_state object_records object_parameters object_step_tables \
           movie_playback movie_decoder grid_origin flight_controls collision_result \
           game_scenes gpu_clear gpu_restore cd_state mission_groups actor_motion actor_shuffle actor_presets gpu_cursors cd_results card_return card_format_state card_frame game_rand cd_ports cd_dma iso_state pad_dispatch pad_serial pad_reply pad_steps gpu_ports gpu_environment mdec_ports mdec_tables vlc_state cd_read_callbacks cd_read_state gpu_display_ranges cd_command_tables cd_setloc mission_tables hud_tables mission_cues spu_reverb_state pad_timer spu_allocator pad_cursor pad_status pad_aux pad_interrupt libpad_padmain libpad_padif libpad_padentry libpad_padcmd libpad_padportd \
           libgte_reg10 libgte_reg12 libgte_smp_02 libgte_smp_04 \
           libpad_padseqd libpad_waitrc2 libsn_divdi3 libsn_udivdi3 libsn_udivmod \
           intr_counter intr_vblank intr_vblank_mode intr_dicr intr_madr counter_ports pad_direct_serial spu_driver_state spu_init_state spu_ports libspu_s_ini libspu_spu libspu_s_dcb libsnd_ut_roff libspu_s_q libspu_s_sr \
           libspu_s_m_util libspu_s_srmp libspu_s_sra libspu_s_srd libspu_s_srv \
           libspu_s_sav libspu_s_crwa libspu_s_rdd libspu_s_sk libspu_s_r libspu_s_w0 \
           libspu_s_stsa libspu_s_stm libspu_s_itc libspu_s_sca libspu_sr_gaks \
           libspu_s_sva libspu_s_n2p libetc_vsync libetc_intr libetc_intr_vb \
           libetc_intr_dma libetc_vmode libcd_event libcd_sys libcd_bios libcd_iso9660 \
           libcd_cdread libcd_s_002 libgte_geo_00 libgte_geo_01 libgte_mtx_07 \
           libgte_mtx_08 libgte_fgo_00 libgte_fgo_01 libgte_fgo_02 libgte_ratan \
           libgpu_sys libgpu_tmd libgpu_e03 libgpu_e04 libgpu_p00 libgpu_p01 libgpu_p08 \
           libgpu_p33 libgpu_p35 libgpu_p41 libpress_libpress libpress_build \
           libpress_dct_size libcard_card libcard_init libcard_end libcard_format libc2_bzero \
           libc2_ctype libc2_memchr libc2_memcpy libc2_memset libc2_rand libc2_strcat \
           libc2_strcmp libc2_strcpy libc2_strlen libc2_strncmp libc2_printf libc2_prnt \
           libc2_putchar libc2_sprintf libc_memmove libc2_puts libc2_setjmp \
           libapi_counter libapi_first libapi_pad first_handler pad_patch pad_hooks
$(patsubst %.c,$(BUILD)/%.c.o,$(filter-out $(ACE3_G0:%=src/ace3/%.c),$(call program_sources,ace3))): SDATA_G := 8

# The SDK's compiler and assembler. Sony built the libraries with another
# compiler than the game's and assembled them with an assembler that fills
# delay slots as gas does: a library function that restores only $ra pops
# its frame before `jr $ra` (the load of $ra cannot sit before the jump), any
# other pops it in the delay slot, and a store before a `jal` is in its slot.
# Choose by object. For example, VSync matches GCC 2.7.2-psx, while
# the LIBC2 comparison routines need the CDK build below.
# These units own their tentative definitions in BSS.
SDK_STORAGE := startup_return ace3/startup_return ace3/gte_patch_return ace3/card_patch_return \
               ace3/first_handler ace3/pad_patch ace3/pad_hooks \
               gpu_clear ace3/gpu_clear gpu_restore ace3/gpu_restore ace3/card_return ace3/gpu_cursors cd_results ace3/cd_results ace3/card_format_state ace3/card_frame ace3/game_rand voice_selection vab_tables vab_tones vab_selection voice_masks voice_key_off voice_cleanup boot_reverb midi_callbacks sequence_state sequence_limits sound_rows pad_timer ace3/pad_timer vab_state vab_sizes vab_addresses \
               spu_blocks spu_requests ace3/spu_requests ace3/pad_status ace3/pad_aux pad_cursor ace3/pad_cursor pad_interrupt ace3/pad_interrupt voice_state voice_registers voice_history ace3/spu_common boot_exec boot_file boot_sector console_buffer ace3/console_buffer vab_count libsnd_ssinit gpu_control gpu_queue iso_cache ace3/gpu_control ace3/gpu_queue ace3/iso_cache
$(SDK_STORAGE:%=$(BUILD)/src/%.c.o): COMMON_FLAG :=
ACE3_STORAGE := display_control display_scene frame_pointer deferred_sector \
                object_tail stage_pointer object_table display_state \
                input_pointer input_codes sound_queue_indices engine_voices \
                object_slots lock_reticle mission_events object_groups \
                object_link_table object_damage_table mission_block actor_snapshot \
                movie_chunk effect_pool target_delay object_voice radar_buffers \
                panel_buffers panel_indicator source_effects formation_effects \
                scene_cues movie_rect movie_pointers particle_pools chase_view message_channels \
                replay_ring overlay_pending fade_state \
                mission_state object_records object_parameters object_step_tables \
                movie_playback movie_decoder grid_origin flight_controls collision_result \
                game_pad pad_effects pad_cd_state object_view object_steps panel_state panel_selection flight_audio sound_timers slot_origin object_links object_state spatial_audio stream_request stream_image_rects stream_image_sources profile_jitter profile_choices saved_poses position_history rotated_pose game_voices stream_cursor stream_channels stream_queue input_state slot_channels tracked_slots object_tables pose_history direct_ports
$(ACE3_STORAGE:%=$(BUILD)/src/ace3/%.c.o): COMMON_FLAG :=
# Account for the resident linker's SUBALIGN(4) in the owning BSS
# sections. Otherwise inter-object fill disappears from the data report.
ACE3_BSS := $(filter $(ACE3_G0),$(ACE3_STORAGE))
$(ACE3_BSS:%=$(BUILD)/src/ace3/%.c.o): BSS_ALIGN := 4

MAIN_SDK    := international/libspu_s_gnv international/libspu_s_gav international/libspu_s_grv \
               libsnd_vm_f libsnd_vm_aloc2 libsnd_tempo libspu_s_sav libc2_printf libc2_prnt libc2_strlen libsnd_ssinit libsnd_vm_n2p libsnd_sscall libsnd_vm_vsu libsnd_sstick libsnd_cres libsnd_replay libsnd_miditime libsnd_midiread libspu_s_sca libspu_s_m_m libspu_s_m_int libspu_s_m_f libspu_s_w0 libspu_s_crwa libspu_s_m_init libspu_s_m_util libsnd_ut_keyv libsnd_release_offset libsnd_sequence_tick libsnd_vm_nowof libsnd_vm_seq libsnd_vm_init libsnd_vm_no1 libsnd_vm_nowon libspu_s_it libpad_padif libpad_padmain libpad_waitrc2 libsnd_ssinit_c libsnd_sssattr libsnd_sssmv libsnd_ssstart libsnd_ssstop libsnd_sssv libsnd_vs_vab libsnd_vs_vh libsnd_vs_vh2 libsnd_vs_vtb libsnd_vs_vtc libspu_s_snv libspu_s_srv libspu_s_stm libspu_s_stsa \
               libc2_ctype libc2_strcmp libc2_strncmp libc2_putchar libc2_puts libgpu_p00 libpad_padcmd libspu_s_gvex libsnd_next libsnd_pause libetc_vsync libetc_intr libc2_memchr libcd_bios libcd_event libetc_intr_dma libetc_intr_vb libgpu_ext libgpu_p01 libspu_s_dcb libspu_s_itc libspu_s_q libspu_s_r libetc_vmode libspu_init libcd_cdread libcd_sys libcd_iso9660 libc2_memcpy libgpu_sys libspu_s_ini libspu_spu libpad_padentry libapi_counter
ACE3_SDK    := libcard_format libspu_s_srmp libspu_s_sav libgte_ratan libc2_sprintf libspu_s_rdd libc2_printf libc2_prnt libc2_strlen libc2_strcat libspu_s_sra libspu_s_sca libspu_s_srd libspu_s_w0 libspu_s_crwa libspu_s_m_util libpad_padportd libpad_padif libpress_build libpad_padmain libpad_padseqd libpad_waitrc2 libspu_s_sr libspu_s_srv libspu_s_stm libspu_s_stsa \
               libgte_reg10 libgte_reg12 libgte_smp_02 libgte_smp_04 \
               libc2_bzero libc2_strcpy libc_memmove libsn_divdi3 libsn_udivdi3 libc2_ctype libc2_strcmp libc2_strncmp libc2_putchar libc2_puts libgpu_p00 libpad_padcmd libetc_vsync libgpu_e03 libc2_memchr libc2_memset libc2_rand libcard_card libcd_bios libcd_cdread libcd_event libcd_s_002 libetc_intr libetc_intr_dma libetc_intr_vb libgpu_e04 libgpu_p01 libgpu_p08 libgpu_p33 libgpu_p41 libapi_first libgpu_p35 libgte_geo_00 libgte_geo_01 libpress_libpress libsnd_ut_roff libspu_s_dcb libspu_s_itc libspu_s_q libspu_s_r libetc_vmode libpress_dct_size libcd_sys libcd_iso9660 libc2_memcpy libgpu_tmd libgpu_sys libspu_s_ini libspu_spu libapi_pad libpad_padentry libapi_counter libspu_sr_gaks
SDK_OBJS    := $(MAIN_SDK:%=$(BUILD)/src/%.c.o) $(ACE3_SDK:%=$(BUILD)/src/ace3/%.c.o)
$(SDK_OBJS): COMPILER := gcc-2.7.2-psx
$(SDK_OBJS): ASSEMBLER := gas
# SN's own build, cygnus-2.7.2-970404 (tools/toolchain/gcc-2.7.2-cdk), run
# with -mmips-as: told it writes for another assembler than gas, it stops
# splitting a symbol's address into a lui and an addiu of their own, and it
# keeps &intrEnv in a register for the fields read after a call, as retail
# does in LIBETC INTR.OBJ's stopIntr and restartIntr (GCC 2.7.2 addresses
# them by symbol). Every C function of the units named here matches with it.
# The signed-byte comparisons in LIBC2 also match this compiler.
CDK_SDK     := libcd_iso9660 libspu_s_sav libc2_printf libc2_prnt libspu_s_sca libspu_spu libspu_s_sk libspu_s_ini libpad_padmain libpad_waitrc2 libspu_s_srv libspu_s_stm libspu_s_stsa \
               libetc_intr libetc_intr_dma libcd_bios libc2_ctype libc2_strcmp libc2_strncmp libc2_putchar libc2_puts
CDK_ACE3    := libcard_format libspu_s_srmp libgte_ratan libc2_sprintf libspu_s_rdd libcd_cdread libspu_s_sra libspu_sr_gaks libpad_padportd libpad_padif libpress_build libpad_padseqd libspu_s_sr libc2_bzero libc2_strcpy libc_memmove libsn_divdi3 libsn_udivdi3
CDK_MAIN    := libsnd_vm_f libsnd_vm_aloc2 libsnd_tempo libsnd_ssinit libsnd_vm_n2p libsnd_vm_vsu libsnd_sstick libsnd_cres libsnd_replay libsnd_miditime libsnd_midiread libspu_s_m_int libspu_s_m_f libsnd_ut_keyv libsnd_release_offset libsnd_sequence_tick libsnd_vm_nowof libsnd_vm_seq libsnd_vm_init libsnd_vm_no1 libsnd_vm_nowon libpad_padif libsnd_ssinit_c libsnd_sssattr libsnd_sssmv libsnd_ssstart libsnd_sssv libsnd_vs_vab libsnd_vs_vh libsnd_vs_vh2 libsnd_vs_vtb libsnd_vs_vtc libspu_s_snv
# The pitch converters use CDK with ASPSX division checks.
PITCH_OBJS  := $(BUILD)/src/ace3/libspu_s_n2p.c.o $(BUILD)/src/libspu_s_n2p.c.o
CDK_OBJS    := $(PITCH_OBJS) $(CDK_MAIN:%=$(BUILD)/src/%.c.o) \
               $(CDK_ACE3:%=$(BUILD)/src/ace3/%.c.o) $(CDK_SDK:%=$(BUILD)/src/%.c.o) $(CDK_SDK:%=$(BUILD)/src/ace3/%.c.o)
$(CDK_OBJS): COMPILER := gcc-2.7.2-cdk
$(CDK_OBJS): CC1FLAGS += -mmips-as
# Keep the status comparison in each of the inlined card requests.
$(BUILD)/src/ace3/libcard_format.c.o: CC1FLAGS += -mhard-float -fno-cse-follow-jumps
# CD SYS uses the PSX hard-float allocation for the control loops.
$(BUILD)/src/libcd_sys.c.o $(BUILD)/src/ace3/libcd_sys.c.o: CC1FLAGS += -mhard-float
# ISO path scanning uses the same register allocation as CD SYS.
$(BUILD)/src/libcd_iso9660.c.o $(BUILD)/src/ace3/libcd_iso9660.c.o: CC1FLAGS += -mhard-float
# Align RATAN text independently. The 1,025 halfwords occupy exactly 2,050 bytes.
$(BUILD)/src/ace3/libgte_ratan.c.o: GAS_CFLAGS += -no-pad-sections
$(BUILD)/src/ace3/libgte_ratan.c.o: GAS_TEXT_ALIGN := 16

# LIBGTE MTX_07 uses the PSX instruction order but the same 16-byte
# object rounding as the other SDK units (0x24 bytes occupy 0x30).
$(BUILD)/src/ace3/libgte_mtx_07.c.o $(BUILD)/src/ace3/libgte_mtx_08.c.o: ASFLAGS := $(filter-out -no-pad-sections,$(ASFLAGS))

# These integer loops need the SDK hard-float register allocation.
$(BUILD)/src/libsnd_vm_init.c.o $(BUILD)/src/libsnd_vm_seq.c.o $(BUILD)/src/libsnd_vm_f.c.o: CC1FLAGS += -mhard-float
$(BUILD)/src/libsnd_sscall.c.o: CC1FLAGS += -mmips-as
# PAD command setters load the return and phase constants separately.
# Use 2.7.2-psx for both objects, retaining the SDK address formation.
$(BUILD)/src/libpad_padcmd.c.o $(BUILD)/src/ace3/libpad_padcmd.c.o: CC1FLAGS += -mmips-as
$(BUILD)/src/ace3/libspu_s_sk.c.o $(BUILD)/src/libspu_s_sk.c.o: ASSEMBLER := gas
$(BUILD)/src/libspu_s_m_m.c.o: CC1FLAGS += -mmips-as
$(BUILD)/src/ace3/libspu_s_w0.c.o $(BUILD)/src/libspu_s_w0.c.o: CC1FLAGS += -mmips-as
$(BUILD)/src/ace3/libspu_s_crwa.c.o $(BUILD)/src/libspu_s_crwa.c.o: CC1FLAGS += -mmips-as

# Both voice setters use the game compiler with SDK address formation
# and gas delay slots. The object includes two volume sweep tables.
VOICE_OBJS := $(BUILD)/src/ace3/libspu_s_sva.c.o $(BUILD)/src/libspu_s_sva.c.o
$(VOICE_OBJS): CC1FLAGS += -mmips-as
$(VOICE_OBJS): ASSEMBLER := gas

# The noise clock clamp uses the same address form and store delay slot.
$(BUILD)/src/libspu_s_snc.c.o: CC1FLAGS += -mmips-as
$(BUILD)/src/libspu_s_snc.c.o: ASSEMBLER := gas

# Preserve the compiler's return delay slot and natural wrapper sizes.
$(BUILD)/src/ace3/libsn_divdi3.c.o $(BUILD)/src/ace3/libsn_udivdi3.c.o: GAS_CFLAGS := $(filter-out -O2,$(GAS_CFLAGS)) -O1 -no-pad-sections
# The wide division helper matches with the older scheduler and ASPSX
# constant expansion. Keep both callers on their own CDK settings.
$(BUILD)/src/ace3/libsn_udivmod.c.o: COMPILER := gcc-2.6.3-psx
$(BUILD)/src/ace3/libsn_udivmod.c.o: CC1FLAGS += -mmips-as
$(BUILD)/src/ace3/libsn_udivmod.c.o: ASSEMBLER := maspsx
$(BUILD)/src/ace3/libsn_udivmod.c.o: ASPSX_VER := 2.21


# Both GPU objects call LIBC2 for three fixed-size copies. GCC would inline
# them with the shared memcpy prototype. Game units still need built-in abs.
$(BUILD)/src/libgpu_sys.c.o $(BUILD)/src/ace3/libgpu_sys.c.o: CC1FLAGS += -fno-builtin
# The queue and callback setters retain a single address for the GPU state.
$(BUILD)/src/libgpu_sys.c.o $(BUILD)/src/ace3/libgpu_sys.c.o: CC1FLAGS += -fno-rerun-cse-after-loop
# Boot CDREAD retains one state pointer across DMA completion callbacks.
$(BUILD)/src/libcd_cdread.c.o: CC1FLAGS += -fno-rerun-cse-after-loop

# BIOS aligns the interrupt switch within its own literal pool. The
# shared timeout strings precede that pool, and the next object follows
# the final four-byte word without gas rounding up the whole section.
$(BUILD)/src/libcd_bios.c.o $(BUILD)/src/ace3/libcd_bios.c.o: GAS_CFLAGS += -no-pad-sections
# Preserve the SDK's normal text alignment even with section padding off.
$(BUILD)/src/libcd_bios.c.o $(BUILD)/src/ace3/libcd_bios.c.o: GAS_TEXT_ALIGN := 16

# Only the two counter words belong to PUTCHAR. Its text already ends
# on a 16-byte boundary. Keep the following eight data bytes separate.
$(BUILD)/src/libc2_putchar.c.o $(BUILD)/src/ace3/libc2_putchar.c.o: GAS_CFLAGS += -no-pad-sections

# maspsx expands division with its checks in every unit (MASPSXFLAGS
# above), so no unit is listed here; tools/permute.py reads this line.
EXPAND_DIV :=

$(BUILD)/%.s.o: %.s
	@mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) -o $@ $<

# The fixed-point lookup tables live in this unit's read-only data.
$(BUILD)/src/ace3/game_sound.c.o: $(BUILD)/angle_tables.inc
$(BUILD)/angle_tables.inc: scripts/angle_tables.py
	@mkdir -p $(dir $@)
	$(PYTHON) $< > $@.tmp && mv $@.tmp $@

$(BUILD)/src/ace3/gte_quarter.c.o: $(BUILD)/gte_quarter.inc
$(BUILD)/src/ace3/gte_sqrt.c.o: $(BUILD)/gte_sqrt.inc
$(BUILD)/src/ace3/gte_rsqrt.c.o: $(BUILD)/gte_rsqrt.inc
$(BUILD)/gte_%.inc: scripts/angle_tables.py
	@mkdir -p $(dir $@)
	$(PYTHON) $< --$* > $@.tmp && mv $@.tmp $@

$(BUILD)/src/ace3/angle_pairs.c.o: $(BUILD)/angle_pairs.inc
$(BUILD)/angle_pairs.inc: scripts/angle_tables.py
	@mkdir -p $(dir $@)
	$(PYTHON) $< --pairs > $@.tmp && mv $@.tmp $@

$(BUILD)/src/ace3/libgte_ratan.c.o: $(BUILD)/sdk_atan.inc
$(BUILD)/sdk_atan.inc: scripts/angle_tables.py
	@mkdir -p $(dir $@)
	$(PYTHON) $< --ratan > $@.tmp && mv $@.tmp $@

ifeq ($(REGION),usa)
$(BUILD)/src/international/ovl1/title_card_pattern.c.o: disc/usa/ovl1.text
$(BUILD)/src/ovl4/console_audio.c.o: disc/usa/ovl4.text
endif

# C goes through the period toolchain: cpp -> cc1 -> maspsx -> gas. maspsx
# stands in for Sony's ASPSX (its delay-slot nops, load-delay nops and macro
# expansions).
$(BUILD)/src/international/ovl3/credits_table.c.o: $(BUILD)/credits_text.inc
$(BUILD)/credits_text.inc: scripts/credits_text.py disc/$(REGION)/ovl3.text
	@mkdir -p $(dir $@)
	$(PYTHON) $< $(REGION) > $@.tmp && mv $@.tmp $@

$(BUILD)/src/international/ovl2/menu_fonts.c.o $(BUILD)/src/international/ovl3/credits_fonts.c.o: src/international/ovl2/menu_metrics.inc include/ovl2/international_fonts.h
$(BUILD)/src/international/ovl1/menu_draw.c.o $(BUILD)/src/international/ovl2/menu_draw.c.o: src/international/menu_draw.inc
$(BUILD)/src/ovl2/menu_icons.c.o $(BUILD)/src/ovl2/picture_catalog.c.o $(BUILD)/src/ovl2/picture_copy.c.o: src/ovl2/picture_catalog.inc

$(BUILD)/%.c.o: %.c include/common.h include/psx_branch.inc $(MASPSX_DIR)/maspsx.py
	@mkdir -p $(dir $@)
	@$(if $(SYNTAX_CHECK),$(SYNTAX_CHECK) $<)
	$(CPP) $(CPPFLAGS) $< $(BUILD)/$*.i
	@# The stubs name one release's assembly; another release includes its
	@# own split of the same function.
	@$(if $(filter-out jpn1,$(REGION)),sed -i.bak 's#"asm/[a-z0-9]*/#"asm/$(REGION)/#g' $(BUILD)/$*.i && rm -f $(BUILD)/$*.i.bak)
	$(CC1) $(CC1FLAGS) $(BUILD)/$*.i -o $(BUILD)/$*.s
	@# No tools/ungpopt.py: GCC 2.7.2 under a non-zero -G appends every
	@# function body to the end of its output, but this GCC 2.8.1 writes each
	@# in place, between the assembly stubs, with its literals before it and
	@# its jump table inside it (ace3's mapPadIdToDevice and setResidentArenaCursor).
	@# Retail's -G8 objects were not written so: an object's jump tables come
	@# after all its literals (12 of ace3's constants precede the table of
	@# an earlier function of their unit; none does in the -G0 overlays), as
	@# when the bodies are deferred. Such a literal cannot be written in C
	@# in place: see the note above the read-only data in ace3.yaml.
	$(if $(filter gas,$(ASSEMBLER)),\
	    $(PYTHON) tools/gasprep.py $(GASPREPFLAGS) < $(BUILD)/$*.s > $(BUILD)/$*.gas.s && \
	    $(if $(GAS_TEXT_ALIGN),printf '%s\n' '.text' '.balign $(GAS_TEXT_ALIGN)' >> $(BUILD)/$*.gas.s &&) \
	    $(AS) $(GAS_CFLAGS) -o $@ $(BUILD)/$*.gas.s,\
	    $(MASPSX) $(MASPSXFLAGS) < $(BUILD)/$*.s > $(BUILD)/$*.masm && \
	    $(if $(BSS_ALIGN),printf '%s\n' '.section .bss' '.balign $(BSS_ALIGN)' >> $(BUILD)/$*.masm &&) \
	    $(if $(SDATA_ALIGN),printf '%s\n' '.sdata' '.balign $(SDATA_ALIGN)' >> $(BUILD)/$*.masm &&) \
	    $(AS) $(ASFLAGS) -o $@ $(BUILD)/$*.masm)

$(UNDEF_LD): config/$(REGION)/undefined_funcs_auto.txt config/$(REGION)/undefined_syms_auto.txt \
             $(wildcard config/$(BOOT_LAYOUT)/code_labels.txt)
	@mkdir -p $(dir $@)
	cat $^ > $@

$(ELF): $(O_FILES) $(UNDEF_LD) $(GP_LD) $(LD_SCRIPT)
	$(LD) -EL --no-check-sections -T $(GP_LD) -T $(UNDEF_LD) -T $(LD_SCRIPT) \
	      -Map $(BUILD)/main.map -o $@ $(O_FILES)

# The cleared sections are not loaded, so the flat binary ends at the last
# initialised byte; the zeros that fill the image's last sector are written
# here, not taken from the target.
$(IMAGE): $(ELF)
	$(OBJCOPY) -O binary $< $@
	$(PYTHON) tools/padimage.py $@

$(EXE): $(IMAGE)
	$(PYTHON) tools/mkexe.py $< $@ --entry $(ENTRY) --addr $(LOAD_ADDR) \
	          --sp $(SP_ADDR) --region $(REGION_TAG)

# The other programs: the game program (ace3, a PS-X EXE of its own) and the
# four code overlays of ACE.BPB (bare images, which scripts/ac3disc.py and
# this build give the same made-up header). Each has its own split config,
# link and header; their C is in src/<program>/. They are built once
# `make setup` has extracted them.
PROGRAMS    ?= ace3 ovl1 ovl2 ovl3 ovl4
ace3_ADDR   := 0x80010000
ace3_GP     := 0
# The game program's image is stored in whole sectors, as the boot file's;
# an overlay's is its exact size.
ace3_PAD    := 1
aux_PAD     := 1
$(foreach p,$(filter ovl%,$(PROGRAMS)),$(eval $(p)_ADDR := $(OVL_ADDR))$(eval $(p)_ENTRY := 0)\
    $(eval $(p)_GP := $(OVL_GP))$(eval $(p)_PAD :=))

define PROGRAM
$(1)_C := $(call program_sources,$(1))
$(1)_O := $$(addprefix $(BUILD)/,$$(addsuffix .o,$$(filter-out $$(call OWNED_RODATA,$(1),$$($(1)_C)),\
              $$(shell find asm/$(REGION)/$(1) -name '*.s' -not -path '*/nonmatchings/*' 2>/dev/null | sort)) \
              $$($(1)_C)))
$$(addprefix $(BUILD)/,$$(addsuffix .o,$$($(1)_C))): $(HEADERS) \
    $$(shell find asm/$(REGION)/$(1) -path '*/nonmatchings/*' -name '*.s' 2>/dev/null)

$(BUILD)/undefined.$(1).ld: config/$(REGION)/undefined_funcs_auto.$(1).txt config/$(REGION)/undefined_syms_auto.$(1).txt \
                           $(wildcard config/$(REGION)/code_labels.$(1).txt)
	@mkdir -p $$(dir $$@)
	cat $$^ > $$@

$(BUILD)/$(1).elf: $$($(1)_O) $(BUILD)/undefined.$(1).ld config/$(REGION)/$(1).ld
	$(LD) -EL --no-check-sections -T $(BUILD)/undefined.$(1).ld -T config/$(REGION)/$(1).ld \
	      -Map $(BUILD)/$(1).map -o $$@ $$($(1)_O)

$(BUILD)/$(1).text: $(BUILD)/$(1).elf
	$(OBJCOPY) -O binary $$< $$@
	$(if $($(1)_PAD),$(PYTHON) tools/padimage.py $$@)

$(BUILD)/$(1).exe: $(BUILD)/$(1).text
	$(PYTHON) tools/mkexe.py $$< $$@ --entry $$($(1)_ENTRY) --addr $$($(1)_ADDR) \
	          --gp $$($(1)_GP) --sp $(SP_ADDR) --region $(or $($(1)_AREA),$(REGION_TAG))
endef
$(foreach p,$(PROGRAMS),$(eval $(call PROGRAM,$(p))))
PROGRAM_EXES := $(foreach p,$(PROGRAMS),$(BUILD)/$(p).exe)

# Split output for a program is missing until `make split` has run since the
# program was extracted.
$(foreach p,$(PROGRAMS),config/$(REGION)/$(p).ld \
    config/$(REGION)/undefined_funcs_auto.$(p).txt config/$(REGION)/undefined_syms_auto.$(p).txt):
	@echo "$@ is missing: run make split" >&2; exit 1

build: $(EXE) $(PROGRAM_EXES)

## verify: confirm the rebuilt images are byte-identical to the retail ones
verify: $(EXE) $(PROGRAM_EXES)
	@$(PYTHON) scripts/check_images.py $(REGION)
	@$(PYTHON) tools/verify.py $(REGION)
ifeq ($(REGION),jpn1)
	@$(PYTHON) scripts/check_ascii_flags.py
endif

## progress: report how much is real C rather than included assembly
progress:
ifneq ($(filter jpn1 jpn,$(REGION)),)
	@$(PYTHON) tools/progress.py $(REGION)
	@$(PYTHON) scripts/tracker.py --region $(REGION) --live
else
	@echo "No verified report layout for $(REGION)." >&2; exit 1
endif

## diff: show where the rebuilt images diverge
diff: $(IMAGE) $(PROGRAM_EXES)
	@$(PYTHON) tools/verify.py $(REGION) --verbose

clean:
	rm -rf $(BUILD)

distclean: clean
	rm -rf build asm disc config/*/main.ld config/*/ace3.ld config/*/ovl?.ld \
	       config/*/undefined_*_auto*.txt
