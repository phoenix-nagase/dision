# Special stages in jpn1

Stage 42 uses the normal scene 2 loader with a different flight controller
and an empty terrain grid. Applying the same layouts to stage 49 would
read beyond two records. The limits below come from the archive offsets.
Whether the game ever performs those reads remains unknown.

## Stage 42 from launch to player control

Stage IDs below are decimal. Addresses refer to jpn1 resident ACE3
unless marked as overlay 2.

The [status panel](runtime.md#overlay-2-status-panel) handoff at overlay 2
800E63F4 sends stage 56 to scene 2 for a stage 42 selection. It
preserves aircraft slot 24 at context +0x38E even though row 56 at
overlay 2 address 80111784 has no aircraft choices. The stages share
a title and use different records at 800B0B08.

| Stage | First file | Initial script in table 7 | First scene step after setup |
| --- | --- | --- | --- |
| 56 | 61 | Movie argument 0, route 1 | 8 at 80034000 |
| 42 | 47 | Route 0, phase 0 | 7 at 80033EF0 |

Stage 56 selects movie 88 at context +0x1038 through 80038054. The movie
reader at 80039430 uses stream 0x1896 and slot 0 of stage table 10.
On entry to mode 0x40, 80031FD8 runs the exit for movie argument 0.
It writes 42 to context +0x3BD, then sets route 5. The mission byte at
+0x3BC still holds 56. On movie cleanup, 800395D4 calls 80038D1C.
With no pending flags, 80037E50 copies +0x3BD back to +0x38C and
80032080 returns 0x50000000. Scene 2 restarts at step 0, now loading
files 47 and 90. Movie index 42 belongs to stage 34.

During movie 88, primary slots 3 through 6 retain model IDs 4, 4, 3
and 3. Setup reads the radius from the first directory entry for each
model. Pose commands 2 and 3 enable drawing. In the plain model path
at 80067494 the record index changes above 24 and 48 times the projection
scale. All three choices for these models point to the same record at
near directory offset 19196 (decimal). Its three mesh pointers also
coincide. The fourth entry is unused here. Translation and depth shifts
still change above 6 and 12 times the projection scale.

Stage 42 has a five-entry mission directory. Slot 0 starts at
(80000, −15000, 80000) in whole units, with yaw 0x2800. Player control
starts at 2. On an unpaused opening frame, 80032F3C calls 800729DC
before 80033DC0 runs the mission update. This gives one neutral winged
step with mask 0x47. At this height 80070CF4 returns before testing
terrain cells. The empty grid makes 800711FC return ground height zero.

Scene mode 2 at frame zero selects control 0x02000000 through 800762B0.
With control flags 0x7000 clear, an idle radio and scene frame greater
than 60, 800371C4 calls 80076290 and requests scene mode 4. Step 7
continues with **player control 0x01000000**. This is the input-driven
Zero Gravity flight path. The usual winged control 1 is absent from
this transition.

Both special controls read axes at 8006D678, apply speed scaling at
8006E874 and step motion at 800702D8. The latter accumulates turn
rates and measures speed before changing velocity. It suppresses
negative thrust below zero forward speed and positive thrust above
the aircraft limit. Equality still permits thrust. Each velocity
component receives drag `(-v) >> 8` and clamps to ±0xB4000.
At 80072178 the transition mask −0x5B and active mask −0x53 both
retain object contact and position updates and skip the terrain
checks. Only the active mask enables firing.

The mode 4 test at 800371C4 accepts Y from −60000 through 15000
in whole units, inclusive, alongside the mission X and Z limits.
At 800540E0 the low five bits of the scene frame select damage
ticks. At Y ≥ 0, tick 0 costs one HP. Y ≥ 5000 adds tick 16 and
Y ≥ 8000 adds ticks 8 and 24. Control flags 0x7000 suppress the
decrement at 80076FA4.

## Stage 42 replay and exits

With `replayCycleMode` (+0x3A5) set, entry 34 at
800B0BD0 selects stage 42 and slot 24 directly. Setup at 80032754
overrides the initial script request. Steps 15 through 17 load and
bind replay file 556. Step 9 uses 8007F8E4 for playback and 80033DC0
skips mission updates. This route shares the stage assets with live
flight.

During live flight the phase clock and goal checks can request
different exits on the same tick. At 800540E0 the timed scripts
run first.

- Phase frame 5400 selects route 1 and movie argument 0. If the
  request stands, the zero-argument interlude sets winged control 4
  at 800762D0. Movie 64 uses table 10 slot 0. Its exit sets pending
  flag 4 and route 9.
- When the phase's first goal counter reaches four, its script
  selects interlude argument 2, pending flag 1 and route 3. The
  interlude restores control 0x02000000. After the ordinary replay
  returns through 8007F808, route 3 enters step 10 at 80034160.
  Setup at 8005B654 selects actor group 19, flags 0x1000 and a
  new pose at (0, −10000, 0). The frame and radio gate at 8005BC64
  starts descent control 0x04000000 through 80076F04 and 80076360.

During descent, 800729DC adds two to control +0x50 when the flags
equal 0x10 and the pose passes 80076AC0. A missed frame preserves
the count. Above 60, the update sets flags 0x280 and switches to
control 0x08000000. Automatic control at 80073A30 can also select
0x08000000.

At 8005C270, flag 0x80 selects exit argument 2 ahead of the flag
0x200 path with argument 0. Both enter mode 0x2000 from variant 0,
so 80032010 runs the same exit script. It selects movie argument 1.
Movie 65 uses slot 1 and writes stage 44 to +0x3BD on exit. Failure
and retry take separate branches.

## Stage 42 terrain and ring sky

File 47 contains a 312-byte environment, a zero-filled 256 × 256
halfword grid and a mesh table with count zero. At 80032518, stages
42 and 58 set camera flag 0x1000 and scene flags 0x300. In the draw
pass at 8003346C, flag 0x100 skips the first terrain pass and 0x200
skips range copies. The shifted terrain pass requires a separate
flag 8, clear here. The palette count at environment +0x74 is zero.

In `drawStageEnvironment` (8003346C), the signed halfword at
environment +2 selects the sky through its low three bits.
Stage 58 has 0x44 and calls 80098044. Stage 42 has
0x43 and calls `drawRingSky` (80097EB4) at ordering table slot 0xFFF. It queues a
black 320 × 240 tile, passes 256 candidate points to 80095CB8 and
calls `emitSkyRingPackets` (800976F8). The ring projector at 8009757C repeats sample 0 at
index 24 to close each row. The packet writer builds a central fan,
seven textured strips and additional outer passes. It skips failed
projections and faces whose vertices share a clip bit.

The textured packets use CLUT 0x3FF0 and pages 0xA8, 0xAA, 0xAC
and 0xAE. The first eight images of table 11 use eight-bit indices
and a 256-color palette at (768, 255). Their pixel rectangles start
at X 512 through 960 in steps of 64 VRAM words. The final four of
these eight rectangles end at row 254, leaving the palette row free.

## Stage 49 record limits

Overlay 2 has a stage 49 row for aircraft slot 22. With that pair
the resident file tables select 54 and 88. The first file has the
usual 17 outer entries and 394 meshes. Two independent checks rule
out treating it as an ordinary flight record.

- The environment ends at byte 140. Its halfword at +2 selects no
  sky handler. Earlier, during unpacking at 80035A38, the word at
  +0x74 would send 256 records to 8005EBB8. Only 20 bytes remain
  at +0x78 for records of 12 bytes each. Even the first signed
  index, 0x7F7F, exceeds the bounds of the 1024-entry source array.
- The 1016-byte mission block has four offsets. At 80038B2C only
  a count of three selects a nested block. The script base at byte
  672 puts the count read by 80053E08 at byte 1040, beyond the
  entire block. The fifth offset used by 80056198 would overlap
  the first object word.

Overlay 2 remaps 49 to 48 at 800F60F0 when context +0x957 equals
one. That check is conditional. The replay cycle has no stage 49
entry. The menu row and file lookup alone establish neither an
alternate loader nor a normal flight route for stage 49.
