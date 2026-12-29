# Ace Combat 3 International

The US and European discs share a boot format and a resident program with
five overlays. Each disc supplies its own inputs. The build verifies the
unpacked images, so the packed game and the stream archive remain separate
from C reconstruction.

## Regional differences

| Location | US | Europe |
|---|---|---|
| Boot decoder | `801641D0` | `801641E4` |
| Video mode call in device initialization | `800257B0`, mode 0 | `80025650`, mode 1 |
| HUD timer | `8005BAD8`, 30 ticks per second | `8005B908`, 25 ticks per second |
| Scene table used by dispatch | `800AE918` | `800AE544` |
| Overlay slot | `800CA908` | `800C9DC0` |

The [shared boot code](../src/boot_menu.c) builds with `-G0` on both
International discs. Each display buffer holds 4,800 packet words compared
with 24,000 in Japan. Two buffers move the task array by 153,600 bytes
relative to the start of the boot state. The European boot sets PAL mode
and places the main display 24 lines lower.

The first read finds the packed destination in header word 2. The next
read starts at the same sector, rounds the file length up and transfers
the whole file, including its header. Updates run every frame while display
submission skips frames 4, 9, 14 and so on. A final 256-line display
precedes device shutdown and the [PS-Y launch](../src/international/psy.inc).
If control returns, the fallback calls BIOS A0 selectors 71 and 51 (hex)
with the executable path passed to the second call.

The Japanese `drawHudTimer` also reproduces the US instructions in isolation.
The European timer switches display formats at 1,500 ticks instead of 1,800.
It displays hundredths as the remainder modulo 25 times four, tests bit zero
of `frames * 4 / 25` for the normal blink, and places digits at y = 231
instead of 211. These changes reproduce the European body in isolation.
Overlay 5 uses a different clock in its final routine, dividing by 60 in
the US and 50 in Europe before converting seconds to minutes. Choose timing
and coordinates per use. A single global adjustment would miss these differences.

The flight update at `800715FC` (US) and `80071358` (Europe) has two
different sample arguments in the site approach path. The calls to the
sample player pass 90 and 91 in the US, 95 and 98 in Europe. Check argument
values before inferring a change in flight behavior.

## Shared resident code

All four releases share these resident sources. The addresses below are the
starts of the linked sections in the International versions.

| Section | US | Europe |
|---|---|---|
| Display and device startup, frame and scene dispatch | `80025458` | `800252D8` |
| Controller input, text formatting and TIM uploads | `80026348` | `800261F4` |
| Pad profiles, vibration and CD streaming | `800284FC` | `800283A8` |
| CD requests, game audio, angle math and scene changes | `80029FF4` | `80029E8C` |
| Stage loading, camera bounds and scene transitions | `8003249C` | `800322D4` |
| Movie commands | `80039160` | `80038F38` |
| Radar, targeting and mission HUD | `800397A0` | `80039598` |
| Impact and object motion | `80044300` | `800440E0` |
| Object tasks | `80045FC8` | `80045DA8` |
| Steering | `800480F4` | `80047ED4` |
| Mission scripts, secondary objects and radio | `8004C82C` | `8004C644` |
| Movie playback | `80055384` | `800551D0` |
| HUD packets and guidance | `80056A4C` | `8005687C` |
| Terrain, model and HUD rendering | `8005DBFC` | `8005D958` |
| Projectile simulation and effect dispatch | `80066F28` | `80066C84` |
| Flight and camera | `80072548` | `800722A4` |
| Rendering helpers | `8008EC40` | `8008E9A0` |
| Controller mode and motor records | `800AE9B8` | `800AE5E4` |
| Cleared memory | `800BB808` | `800BACB0` |

The first controller jump table starts at the image base on both discs.
Startup also takes this address, so the link maps its assembly label to
`ace3_RODATA_START`. The controller state occupies the 208 bytes immediately
before the text queue. The queue and its digit buffer occupy 3,688 bytes.
Startup clears this memory up to the overlay slot, starting inside the last
disc sector. The build places cleared storage in a separate `NOLOAD` section
and pads the stored image to the sector boundary.

The boot program also clears its own storage. Its startup loop writes
from `801D7528` to `801EBCA8` in the US and from `801D7540` to `801EBCC0`
in Europe, excluding the end addresses. Both programs link the same objects
for the GPU driver, CD controller and pad communication. Their code and data
have independent addresses in each program. The boot source lists select
these files directly from `src/ace3`. For example, the two GPU command
queues each hold 64 entries of 96 bytes. The CD command tables and register
pointers live in the loaded image, while the result buffers are cleared at
startup. The two programs keep separate copies of this state.

## Boot sound voices

The 24 voice records start at `801EB250` in the US and `801EB268` in
Europe. Allocation and key-on advance 56 bytes per voice. The dirty flags
follow exactly 1,344 bytes later. The Japanese records use 54 bytes.
International code stores a sign-extended byte at offset `0x36` before allocation and
clears it during initialization. Its meaning is still unknown. The separate
register buffers keep their 16-byte stride on all four discs.

The International noise and reverb getters read pairs of SPU halfwords
at indices `0xCA–0xCB` and `0xCC–0xCD`. Each reads the upper halfword
first and keeps its low eight bits for voices 16–23.

The International boot sound driver preserves the noise and reverb
settings of voices at or above the configured limit. It clamps the
unsigned pitch shift to 127. The Japanese driver writes all 24 bits.

The bank loader rounds each allocation up to 64 bytes. The stored body
size and sample offsets still use the unrounded lengths. Closing a bank
frees either a ready or a pending bank and clears the transfer flag
when it is set. The Japanese driver only frees ready banks.

## Controller and CD timing

Both discs use the first Japanese release's third hold counter. A seven-sample
hold on mapped bit 22 produces bit 13. On release, the code tests the first
counter against seven even though it clears the third. The default button masks
also change. Modes 1, 2 and 4 use `4008` and `1000` for slots 4 and 5 in
place of Japan's `2008` and `4000`.

In `readStreamSector`, both releases start the deadline two ticks after the
last sector tick. For the remaining sectors the US adds `(remaining * 6) / 15`
and Europe adds `remaining / 3`. Both correspond to 150 sectors per second,
with clocks of 60 and 50 ticks per second respectively.

The same conversion applies when a paused stream resumes. The request
sets its deadline from the current tick plus two and adds the duration
of the remaining sectors. Japan leaves the deadline untouched on resume.
When issuing a CD reset command, International also clears the elapsed
stream ticks.

| Index version checked by the game | US | Europe |
|---|---|---|
| Game archive | `0x1130` | `0x1019` |
| Stream archive | `0x19991130` | `0x19991019` |

## Tracked voices

Both International versions map 64 object types to five voice presets.
The Japanese table has 48 entries. Europe changes the sample IDs in
four presets while retaining the International type mapping.

When scene flag `0x20` is set, the three tracked channels use 60 percent
of their volume in International and 30 percent in Japan. International
then multiplies each channel by `movieFramesLeft` and divides by 80
at stage index 4 when fewer than 30 frames remain. Stage index 10 sets
the targets to zero. Both adjustments occur before the per-frame volume
step limit.

Movie playback initializes the counter at `800393BC` in the US and
`80039194` in Europe. The chunk handler writes the difference between
the chunk key and the frame index at `80039664` and `8003945C`, respectively.

## Display state and rendering

Both International releases clear `GameDisplayState.languageId` at offset
`38C` during startup. The stage counters move by a different amount.
The display allocation occupies `3288` bytes and ends where the controller
state starts. The initial heap pointer is eight bytes into the pad patch
record. Startup sets a temporary 256-pixel-wide display before unmasking it.
Europe uses a height of 256 and Y offset of 16, the US 240 and 0.
Offsets below are hexadecimal.

| Field | Japan | International |
|---|---|---|
| Mission slot | `38C` | `390` |
| Primary and alternate weapon IDs | `3AA`, `3AB` | `3AE`, `3AF` |
| Stage index | `1038` | `F7C` |
| Startup words | `1048` | `F8C` |

For the ballistic impact marker, Japan checks the mission slot directly.
International checks the byte that scene setup reads from a table indexed
by the slot. The US lookup maps `800B0C30[slot]` to `800BBA0C`, and the
European lookup maps `800B0210[slot]` to `800BAEB4`. A value of 13 allows
the marker to use target height even when flag `0x400` is set.

The [terrain casts](../src/ace3/terrain_cast.c) follow the first Japanese
pressing. Both test each edge before issuing the next NCLIP. Rev 1 issues
NCLIP ahead of the test. The terrain record path also differs in which
vertex supplies the negation operand.

The [textured sky arc](../src/ace3/sky_gradient.c) uses texture page
0x39 throughout. The Japanese releases can switch to page 0x59 and
append a draw mode packet. The angle calculation uses 200 on the US
disc and 205 in Europe. The vertical clipping limit is the viewport
height plus 40 on each disc.

The [layered quads](../src/ace3/stage_streaks.c) also use page 0x39
for both layers. Every packet occupies 40 bytes including the link word.
The [stage flare](../src/ace3/stage_flare.c) stores its projected center
before testing the geometry flags. It rejects centers beyond 176 pixels
horizontally or 16 pixels past the vertical edge. The sum of those
limits sets the falloff distance, 312 in the US and 320 in Europe.

The European terrain clip limits and HUD center use 128 in place of 120.
The object IDs selecting plain draw setups 3, 4 and 5 are 61, 50 and 51
on both International discs, compared with 43, 35 and 36 in Japan. Part
setup 2 uses ID 19 in International and 25 in Japan.

## Mission scenes and captions

The camera bounds switch covers IDs 10 through 37. IDs 33 and 34 share
a handler. The Japanese switch covers IDs 6 through 58 and groups 32,
47 and 53 instead. The actor code reads the active mission byte even
when the stage loader still needs the selected slot.

Movie commands use a 30-entry stream table. Entries 1 through 28 are
consecutive on both discs, with European IDs seven lower. Stage 22
triggers the red pulse. Europe keeps the input sprite setup and teardown
calls on entry and exit. The US omits both calls.

The [letterbox and range copies](../src/ace3/movie_effects.c) share
the same depth thresholds. The copy pass uses the ordering table at
offset one. Unless flag 0x200 is set, the letterbox reapplies its clip
one slot lower at each of the 15 interior thresholds. At full height
the US bars are 32 and 48 pixels high. Both European bars are 32 pixels.

Europe saves and restores the drawing area for each of the 17 ranges.
The first 16 alternate between a VRAM move and a textured sprite. The
last fills with the far color. The US uses VRAM moves for the first 16
ranges and changes the drawing area only for the fill.

Localized prompts use the stored language ID to select the text for a
row. The [renderer](../src/ace3/pause_menu.c) advances six pixels for a
space without emitting a sprite. Other characters use the width byte
of an eight-byte glyph record. Alignment 1 subtracts half the measured
width, rounded down, and alignment 2 subtracts the entire width.

The radio queue uses a separate caption directory. The loader reads the
language offset from the mission block and skips one word before resolving
three relative offsets. Each range contains a first step and count. A step
contains a text offset and a duration. Selecting a caption clears the step
index and elapsed counter. An active ID of -1 suppresses drawing. See the [cue timing rules](#radio-captions-and-mission-prompts).

The rank-set branch tests slots 1 through 34 at display offset `0xD50`
and the calculated rank. Each must be 1 or 2 to take the first branch.
A second script branch tests bit `0x10` of the menu flags at `0x970`.

Europe reads in-flight messages from the mission block. The word at
offset `0x18` points to a directory relative to the start of the block.
The first directory entry selects timing and palette records. The next
entries select the language tables. Each has 55 twelve-byte records
followed by text. The two possible lines use offsets into that text.
The US and Japanese builds use the resident message table instead.

The European HUD clock counts 25 ticks per second and draws at Y 231.
The other builds use 30 ticks and Y 211. During depth palette setup
Europe still computes all 16 fades, but only uploads and synchronizes
the eight even steps.

## Overlays and archive

Both scene tables use the same ten 16-byte rows by role. Rows 3, 4, 7, 8
and 9 select archive entries 2, 1, 3, 4 and 5 respectively. The end of the
fourth overlay slot lies four bytes past the stored image on both discs.

Overlays 1 and 4 contain tables of five language labels on **both** discs.
The order differs between overlays. In overlay 1, the second entry in the
dispatch table at `800D5EE0` (US) or `800D5940` (Europe) selects the
language screen. The five-label draw functions are `800D13A0` and
`800D0E78` respectively.

Overlay 1 translates between the highlighted row and the stored language ID.
On both discs the rows are English, French, German, Italian and Spanish.
Their stored IDs are 0, 2, 1, 4 and 3 respectively. The confirmation and
selection restore paths use inverse tables.

| Overlay 1 jump table | US | Europe |
|---|---|---|
| Menu row to stored ID | `800CB504` | `800CAF6C` |
| Stored ID to menu row | `800CB51C` | `800CAF84` |

When state 0 returns `0x100`, the US dispatcher goes straight to state 2
at `800CB674`. The European dispatcher checks bit 0 of `GameDisplayState.menuModeFlags`
at offset `0x970` from the pointer stored at `800BACD0`. If clear, it selects state 1
at `800CB104` and shows the language screen. If set, it proceeds to state 2.
The state 1 handler sets that bit at `800D1540` on its completion path.
This establishes a difference on that transition. Other entry paths
would need separate verification.

A character spacing routine with a 23-way switch and its string renderer
recur in US overlays 1–4 and European overlays 1, 2 and 4. In overlay 4,
the pair starts at `800CE0C4` and `800CEF8C` in the US, `800CDB24` and
`800CEB68` in Europe. The two bodies together grow from 5,380 to 5,796
bytes. European overlay 3 lacks that full pair. Compare these helpers
separately from overlay-specific logic.

Both `ACE.BPH` tables have 127 entries. Only 24 entries have identical
payloads at the same index and 79 differ in length. The stream tables have
88 US entries and 72 European entries. Keep archive indices and sizes
specific to each disc.

European `ACE.DAT` has 20,672 logical sectors of 2,048 bytes. All but 40
are zero. The remaining sectors contain two repeating patterns. None of
the eight load images contains the filename. The current executable
rebuild needs no bytes from this file. Its runtime purpose is unresolved.

The [title dispatcher](../src/international/ovl1/title_frame.c) shares
the difficulty page between new games and slot choice 6. Slot choice 7
sets bit 4 in the mode flags and goes to the exit page. The title screen
sets its wait counter to 600 in the US and 1000 in Europe. The US build
also checks the held mask `0x340` when record flag 4 is set.

The [card phases](../src/international/ovl1/title_card.c) finish in a
different order. The US unpacks the selected slot before restoring the
account. Europe restores the account before slot selection. The last
phase in either order returns 16 to advance the page. For a US save,
the title screen divides frames by 30 for the seconds field. The main
menu slot screen divides by 25. Europe uses 25 on both screens.

## Mission HUD and targeting

The [mission HUD](../src/ace3/target_selection.c) reads the active mission ID
separately from the display state's mission slot. For mission 30 the
International initializer calls a separate name conversion routine. It
reads 16 bytes from offset `0x94C`, uppercases ASCII lowercase letters and
copies the result to the HUD buffer. The final four bytes extend past
the name field. Japan does the same copy from `0x948` during score drawing.

The full radar map is centered at Y 120 in the US and 128 in Europe.
The small radar goes the other way, from Y 46 to 44. Both releases read
the map suppression flag at offset `0x95E` and call the quad mapper
without passing the view pointer.

The International marker drawers and reticle routines leave the return
register unset on early exits where the Japanese versions supply a status.
Their callers ignore the result. Lock cancellation still returns `0xFF`,
and the International callers pass no argument. Guidance modes 5 and 6
skip the empty routine present in Japan.

## Flight controls

In bank-assisted flight, International applies stick and yaw corrections
twice. The first pass limits bank at `0x800`. The leveling step uses a
threshold of `0xA00`, then damps the accumulated roll correction as pitch
input increases. The second pass limits bank at `0x820`. Japan levels at
`0x800` and applies the stick and yaw correction once.

In [winged flight](../src/ace3/player_flight.c), both versions weight roll
by its share of the total absolute pitch and roll input. A centered stick
gives zero weight. Japan also weights pitch by its share. International
uses four times the absolute pitch input, capped at `0x1000`, so pitch can
reach full weight while the player is also rolling.

## Stage effects and replay

The International update keeps one effects buffer across callbacks.
The Japanese update reloads the buffer pointer. The zero-gravity
particle check uses mission slot 17 in International and 42 in Japan.
Both require positive player HP.

During drawing, International reads the camera pose before writing the
grouped coordinates to the scratchpad. It uses camera mode bit 0x200
to enable the screen effects. Japan also enables them during replay.
The International panel code draws the radio caption first and stores
the returned packet cursor before linking the frame.

Replay mode 0 queues the default track. Modes 1 and 2 choose the mission
track or a fallback based on the mission slot. International mode 3
skips the queue call even though it still looks up the track.
In `updateReplayScene`, modes 1 and 2 test button mask `0x10` or a frame
advance result of 1. Mode 0 tests `0x40`. Mode 3 skips both exit paths.

### Mission slots and replay continuity

The selected slot indexes the same mission ID table in both releases
(US 0x800B0C30, Europe 0x800B0210). The replay stores the slot. Mission
logic uses the resulting ID. Route 5 checks the **next** slot after
switching, so it can select stage entry 19 for mission ID 54 before
the resident code updates the active ID.

Finishing IDs 39, 58 or 34 saves the elapsed ticks, path length and
event count. Starting 58, 59 or 54 restores those counters and writes
the saved ticks to the mission clock. This skips the initial position
sample and preserves earlier path and event entries. ID 58 appears in
both sets. Events still use a 30-tick divisor in Europe.

Both releases select stream 1 for ID 46 and stream 2 for IDs 54 and
59. The US also maps IDs 1, 9, 13, 14, 43, 45 and 47 to streams 4
through 10 respectively. All other IDs select 0. Neither release
uses the second argument to index Japan's stream table.

### Overlay 2 common menu resources

[The loader](../src/international/ovl2/menu_load.c) reads stream slot
`0x48` after loading the mission resources. It converts offsets in the
outer list to pointers. The entries below use zero-based indices in that
list. [MenuFrame](../include/ovl2/international_menu.h) keeps the pointers
used by later pages.

| Entry | Purpose | Access |
|---|---|---|
| 0 | Mission TIMs | Mission number minus one |
| 1, 2 | Large and small aircraft TIMs | Aircraft index in equipment and rewards |
| 4, 5 | Controller and option TIM batches | Up to six or ten images per update, respectively |
| 6 | Controller profile TIMs | Profile index |
| 7, 8 | Localized label text and row definitions | Row lookup selects text for the current language |
| 9, 10 | Sample bank and shared TIM batch | Upload the images before loading the bank |
| 11, 12 | Memory card icons | The copy routine receives entry 12 first |

The loader relocates the inner lists for entries 0, 1, 2 and 6 immediately.
[The batch uploader](../src/international/ovl2/menu_tim.c) relocates entries
4, 5 and 10 when each batch starts. It takes the count from the first word
and reuses the arena mark between updates. The US build waits for the GPU
on completion. The European build restores the mark without that final wait.
Both wait after individual uncompressed TIMs in a batch.

Confirming a difficulty sets bit 0 of `difficultySlideFlags`. On reentry
the page slides in over 25 updates, starting at an X offset of -625. The
selection phase clears the bit. The field at offset `0x200A8` has no
confirmed link to common entry 3.

### Overlay 2 mission list

The [mission list](../src/international/ovl2/menu_mission_list.c) scans
mission numbers 1 through 36. It translates each number to a slot before
checking the three difficulty rows in `bestRank`. Any nonzero rank adds
the mission once. The list stores the mission number, while the selection
compares the translated slot with `missionSlot`. If none of the listed
missions matches, the index stays at zero after reset.

The single-pass C blocks reproduce GCC 2.8.1's register allocation on
both discs. Their grouping is inferred. Flattening them changes the
registers used for the counter, list and global addresses.

### Overlay 2 menu effects

The shared menu effects code begins at 0x800E8380 in the US and
0x800E7AB4 in Europe. The pointer to the current effect lives in
the overlay itself. The display state and sound, graphics and
allocation functions come from each release's resident program.

International allocates 0x124 bytes per effect. The five voice indices
at +0x110 now belong to the effect. The initializer starts samples
0x5D through 0x61 and sets their levels to zero. The state changes
target level 100 over 60 frames on entry, 100 over 10 frames in
state 2 and zero over 60 frames on retraction. Japan instead starts
these voices when the opening animation finishes and requests key-off
on retraction.

The palette read uses the second of two adjacent VRAM rectangles.
It copies 16 colors to +0xBC, then waits for the GPU. The [ring initializer](../src/ovl2/menu_effects.c)
takes its texture page from the first rectangle and the palette from the
second. It allocates two 1 KiB tables.

The [opening grid](../src/international/ovl2/menu_opening_grid.c) spreads
the reveal mask across staggered rows. The renderer pulses the selected
stage independently and draws other cells where the reveal mask and stage
map overlap. Result markers pass full coordinates to the line primitive,
which narrows them when writing the packet.

The [map inset](../src/international/ovl2/menu_map_inset.c) walks 32 item
slots. The 11-entry switch maps marker icons to colors. Icon 9 is skipped.
The packet order restores the full drawing area after the map and markers
because each new packet becomes the head of the ordering table.

### Menu text and controller calibration

The [text renderer](../src/international/ovl2/menu_spacing.c) is shared by
overlays 1, 2 and 4 and by the US credits. It skips carriage returns and
moves down by the font line height plus one on a line feed. Each visible
glyph uses a 20-byte sprite. A final texture page packet is linked last,
so the GPU sees it first.

The [stick calibration screen](../src/international/ovl2/menu_control_range.c)
enables labels 128 through 132 with only the label ID in `a0`. The last
triangle link and `clearMenuLabels` leave the ordering table pointer in
`a1`. The setter stores its low byte as the flag. The label walker tests
for a nonzero byte. This depends on the PSX instruction sequence and is
undefined in portable C. Twist calibration passes an explicit 1 for
labels 133 through 135.

### Overlay 2 memory cards

Both ports share the layout below. The start of polling state moves
by 0x100 bytes between the US and European save menus.

| Field | US offset | European offset |
| --- | ---: | ---: |
| Polling enabled | 0x131C | 0x121C |
| Free blocks per port | 0x1330 | 0x1230 |
| First 26-byte path | 0x1590 | 0x1490 |
| Polling port | 0x15D4 | 0x14D4 |

The directory scan starts with 15 free blocks and subtracts each
entry's size rounded up to 8 KiB blocks. Both operations stop polling
and wait for both ports to become idle. File creation requests one
block on International (0x10200) and two on Japan (0x20200). The
original failure path closes descriptor -1 before it restarts polling.

## Data and disc resources

The local tracker separates resources from program data by overlay, input
section and address range. The title and mission overlays share the
[menu catalog](../src/international/ovl2/menu_catalog.c) and
[font metrics](../src/international/ovl2/menu_metrics.inc). Names, prompts
and packed drawing commands stay on disc. Each drawing directory has 256
entries. Following the command lists accounts for 0xA34 bytes in the title
overlay and 0x1B68 bytes in the mission overlay, including the directories.
The gaps before the loader callbacks remain unassigned.

| Release | Reconstructed data | Disc resources | Unresolved data |
| --- | ---: | ---: | ---: |
| US | 410,414 | 632,730 | 1,737 |
| Europe | 410,702 | 632,177 | 1,734 |

Unresolved data includes storage with no proven owner, bytes after
terminated strings and gaps after packed drawing commands. These count
against data progress. Linker fill between input sections falls outside
the object totals.

Each release has 1,262 unresolved bytes in 161 storage and alignment gaps.
A read or write inside a gap, a bounded array access or an original
object boundary can establish its owner. A run of zeros alone cannot.
Two more spans of 76 bytes each follow the 64 verified table entries in
the title and mission overlays. Identical bytes in both copies establish
a shared layout. Extending the tables would require evidence that a
consumer indexes beyond the verified entries.

## Credits playback

Overlay 3 shares the stream reader, marker trail and display lifecycle
with Japan. International allocates two 16 KiB packet buffers and reads
stream slot 2. The US build waits for the GPU before releasing a chunk.
Both builds space image pages 256 lines apart. The US rectangles upload
240 lines and the European rectangles upload 256.

The [row initializer](../src/international/ovl3/credits_rows.inc) reads
194 records in the US version and 197 in Europe. Each record contains a
32-bit selector, a 64-byte text field and two signed 16-bit coordinates.
The [table](../src/international/ovl3/credits_table.c) includes two
additional stored records in each release. The build reads every 64-byte
field from the disc, preserving bytes past the first NUL. The tracker counts
only the selector and coordinates as reconstructed data. The runtime buffers
store the fields separately and add 680 to the starting Y coordinate.

The [scroll loop](../src/international/ovl3/credits_scroll.inc) advances
two lines every other tick. The US start frame determines which ticks
advance. Europe advances on even elapsed ticks. Selectors 0 and 1 draw
text and selectors 2 through 5 draw sprites. The penultimate row is
centered using its measured width. The [frame compositor](../src/international/ovl3/credits_frame.inc)
centers captions and draws the logo. Europe uses a separate
[glyph renderer](../src/international/ovl3/credits_text.c) that advances
by glyph width plus one even for fixed-size icons.

### Sample playback and console messages

Overlay 4 uses 34 stream requests and reads the eight-byte track labels in
reverse slot order. European stream IDs are seven below the US IDs, including
the out-of-order request at index 9. Playback time uses 50 ticks per second
in Europe and 60 in the US.

Console setup opens four font files and reads a 32 KiB message file into
scratch memory beyond the loaded overlay. The message browser has a separate
bank. It selects one of five languages and one of 33 files, with the last
three slots reserved for extra, network and title messages. Both paths
continue to read and close after logging a failed open. These simulator
paths alone do not establish that players can enter the console.

The console cycles between a font sample, the message browser and a
scrollable preview. Background zero uses a solid tile. Switching to a
numbered background reads nine TIM files and places each palette at
(704, 511). The draw loop uses only positions 1 through 8 for two rows of
four 80 by 240 sprites. The exit path reads the return scene at offset
0x3A4 in International and 0x3A0 in Japan.

### Music player

Overlay 5 dispatches through the resident stage scene until it reaches
step 9, then drives the music player. The 39 requests use zero-based
indices. The separate display table reserves slot zero for idle and uses
slots 1 through 39 for the track labels. The European IDs are seven lower
throughout, just as in overlay 4.

The renderer measures the localized track label and draws it twice,
one pixel apart. The European player sits 24 lines lower and converts
ticks at 50 per second instead of 60. The clock wraps after 59:59.

Previous restarts an active stream at 30 ticks or later. Earlier input
selects the preceding entry. Stop clears playback first. A subsequent
exit counts down for 20 updates including the triggering frame.

## Radio captions and mission prompts

The radio directory selects a block by language. The three offsets for
cue ranges, timed steps and text start at the word after the block header.
A delayed cue waits for panel state 2 when the panel is enabled. The
caption advances when the elapsed count equals the step duration, so
a zero-duration step still takes one update. The last step clears the
active caption. The scene flag controls whether to clear the display bit.

Mission messages emit an accent before its base glyph. Only the base
advances the pen. A space advances ten pixels. The pause and confirmation
menus use five and two row offsets, respectively. The stage title uses
the low two difficulty bits to select labels 14, 15, 16 and 16.

## Object behavior

The [post-motion update](../src/ace3/object_steps_runtime.c) refreshes links
and ranges before sampling the debrief path. The International versions
check the active mission byte where Japan checks the display slot. The
International declaration uses an ignored `int` result with no explicit
return. This reproduces the branch delay slot in GCC 2.8.1. All three
callers discard the result. The original return type is uncertain.

The primary launcher retains the nine-way weapon dispatch and warning
flag update. It omits the Japanese panel cue requests. Threat response
reads the active mission ID and returns zero even on fallthrough.
For mission ID 22 the secondary destruction message checks object types
0x56 and 0x57. The Japanese version checks type 0x46.

## Replay camera and stage movies

Replay mode 3 clears the camera's local held and pressed masks and
skips the camera input call. The automatic interval is 750 updates.
The subject swap uses presentation counter bit 9. Other replay modes
still accept the manual camera selection.

Stage movie stream 2 requests a scene change immediately. Stream 0
moves the decoder origin right by 8 words, or 12 in 24-bit mode.
Only the US release also changes Y to 8. The decoder receives a
0x23004-byte buffer and a 0x1C00 or 0x2A00 slice parameter.

## Stage setup and exit timing

The aircraft lookup copies 24 bytes. Its first 22 entries map each
index to itself. Stage bounds still take the mission slot, while flight
guidance and the exit sequence compare the active mission ID. Autopilot
prompts use two language-indexed lines and separate X coordinates.
Their baselines are 42 and 28 pixels above the bottom of the viewport.

Mission ID 6 uses message, blend and exit ticks 0, 60 and 90. The US
default is 60, 180 and 210. Europe retains those values for ID 55 and
otherwise uses 50, 280 and 310, apart from ID 6. Europe also requests
a single-play track at half the message tick if the scene argument
has either bit in mask 0x22 set.

## Mission interpreter and HUD

The International script dispatcher has 80 table entries. Opcode 0x4D
tests the mission rank set, 0x4E sets menu bit 3 when bit 4 is clear,
and 0x4F branches on bit 4. The script writes the next mission slot
at display offset 0x3C1 and the result text group at 0x95A. It uses
the active mission ID for the event checks. The Japanese mission 30
noise sequence is absent from this update.

The HUD keeps the blink test and skips the Japanese extra sprite for
the high style nibble. Radio captions have their own four-byte glyph
records. A tab advances to the next multiple of four spaces. The last
byte of the space record supplies line height, while a visible glyph
uses its last byte as a signed vertical offset.

## Menu trails

Overlay 2 advances the path in steps of 390 units. Both International builds
use an increment of 512 while the ring trail grows or retracts. The US build
also uses 512 while the path sprites retract. At other times the increment
follows the frame counter as it does in Japan. An update can move two steps
when the previous frame leaves a large remainder.

The ring and sprite renderers read separate pairs of VRAM rectangles. Each
pair describes a 4-bit image and its palette. Horizontal offsets are in
16-bit words, so each word spans four texels. The sprite and consecutive
ring draws clip at 512 lines. Resetting a trail at the left or right edge
uses a random vertical offset from −256 through 255 before depth scaling.
The top and bottom edges still use the original 240-line half-height.
