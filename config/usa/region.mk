# SLUS-00972. ACE.BIN is compared after unpacking. ACE.EXE has
# a Japanese area string even on this disc.
VERSION     := SLUS_009.72
REGION_TAG  := SLUS
LOAD_ADDR   := 0x80160000
ENTRY       := 0x801761F8
ace3_ENTRY  := 0x8002539C
aux_ADDR    := 0x80010000
aux_ENTRY   := 0x80016BDC
aux_GP      := 0
aux_AREA    := SLPS
OVL_ADDR    := 0x800CA908
OVL_GP      := 0x800BB454
PROGRAMS    := ace3 aux ovl1 ovl2 ovl3 ovl4 ovl5
BOOT_SOURCES := src/usa/psy.c
ASM_PROGRAMS := $(PROGRAMS)
