# Runtime notes for Japanese Rev 1

Addresses are scoped to a program. Overlays reuse the same RAM, so include the overlay number when looking up a symbol.

| Topic | Selected sections |
| --- | --- |
| Boot and loading | [Startup and tasks](#boot-startup-and-task-scheduling) · [CD loader](#boot-cd-loader) · [Executable transfer](#boot-executable-transfer) · [Overlay loading](#loading-overlays-and-selecting-guidance-presets) |
| Resident game | [Scene changes](#resident-startup-and-scene-changes) · [Shared state](#shared-resident-game-state) · [Overlay calls](#resident-calls-from-the-overlays) · [ULZ decompression](#resident-ulz-decompression) |
| Flight and targeting | [Frame inputs](#targeting-inputs-on-flight-guidance-and-radio-frames) · [Angles](#ace3-fixed-point-angles) · [Controls, terrain and rotations](flight.md) · [Tracking](#target-tracking-and-orientation) · [Combat and locks](combat.md) · [Effects and particles](effects.md) · [Lead guidance](#lead-guidance-and-terrain-correction) · [Radar](#radar-packets-and-target-distances) |
| Missions and replay | [Stage setup](#stage-setup-and-packet-cursors) · [Stages 42 and 49](special-stages.md) · [Formations](#mission-actors-and-formation-positions) · [Results](#difficulty-and-mission-results) · [Replay timing](#replay-timing-and-marker-trail) · [Postflight playback](mission-events.md#replay-entry-restart-and-restoration) |
| Mission behavior | [Scripts and phases](#mission-scripts-and-phase-transitions) · [Goal checks and interludes](mission-events.md) · [Object movement](mission-objects.md) · [Radio timing](#mission-radio-timing) · [Stage 3 cue release](mission-events.md#radio-sprite-timing-in-stage-3) · [Movies and streams](#stage-movies-streams-and-fade-modes) |
| Overlay interfaces | [1. Intro menu](#overlay-1-intro-menu) · [Account menu](account-menu.md) · [2. Menu and capture](#overlay-2-menu-and-capture) · [Results and saves](campaign-results.md) · [3. Sequence state](#overlay-3-sequence-state) · [4. Console text](#overlay-4-console-text) |
| Controllers and cards | [Polling](#controller-polling-and-dma-callbacks) · [Calibration](#controller-calibration-and-feedback) · [Card setup](#overlay-1-memory-card-setup) · [Header writers](#card-header-writers) |
| Graphics and effects | [Stream border timing](#stream-border-timing) · [GPU transfers](#gpu-image-transfers) · [Models](#five-part-model-drawing) · [Particles](#particle-bursts-and-animated-quads) · [HUD buffers](#hud-packet-buffers-and-target-turns) |
| CD and movies | [Interrupt routing](#libcd-interrupt-routing) · [Sector delivery](#libcd-sector-delivery) · [Stream ring](#cd-stream-ring) · [Movie frames](#movie-frame-dispatch-and-screen-strips) |
| Sound | [Sound banks](#boot-sound-banks) · [Sequence volume](#sequence-volume-and-voice-status) · [SPU voices](#spu-voice-attributes) · [Reverb](#reverb-depth-and-cached-state) |
| SDK and host behavior | [Interrupts](#interrupt-dispatch-and-forward-ordering-tables) · [Context transfers](#sdk-context-transfers) · [Memory and strings](#libc2-memory-and-string-calls) · [Host checks](#inputs-to-check-during-a-host-port) |

## Controller timeout

LIBPAD stores a counter sample and a timeout in two words. The serial I/O routines also write these words directly. Keep each program's pair independent. Each pair occupies exactly eight bytes of cleared memory. The boot pair ends at the BSS boundary, while the resident pair ends at 800C7EA0.

| Program | setRC2wait | chkRC2wait | padRC2Start | padRC2Timeout |
| --- | --- | --- | --- | --- |
| Boot | 80136558 | 80136578 | 801CEDF8 | 801CEDFC |
| ACE3 | 8009E8F0 | 8009E910 | 800C7E98 | 800C7E9C |

The start value comes from the low 16 bits of root counter 2 at 1F801120. If a later sample is smaller, the check adds the target at 1F801128, substituting 65536 for zero. The function accounts for one wrap. With bit 9 clear in the mode register at 1F801124, it divides elapsed ticks by eight, rounding down. With the bit set, the counter already runs at the divided rate.

A port can test the boundary with a timeout of two. In full-rate mode, 15 elapsed ticks must return false and 16 true. With the divider enabled, a start of 65535 and a sample of 1 reach the same timeout when the target is zero. For a nonzero target of 100, a start of 99 and a sample of 1 also reach it. Preserve the comparison at equality.

## Overlay 3 image transfers

The 19 upload rectangles occupy 152 bytes. The next eight bytes
have no confirmed owner. The two following rectangles belong to
successive 320 by 240 clears. Streamed pages have their own ten
rectangles and ten source pointers. Page zero is the 256-color palette.
Image pages occupy 40 by 240 words. The page byte comes directly from
the frame header, so check it against both array lengths on a host.

At 8011B690, `ovl3UploadImages` builds rectangles in the array at 8011E99C. The stored width, height, x and y values are individual 32-bit words. The GPU rectangle uses only the low 16 bits of each. `LoadImage` and `DrawSync` resolve to the resident ACE3 functions at 800A8440 and 800A8194.

| Uploads, numbered from 1 | Source bytes | Completion |
| --- | ---: | --- |
| 1–12 | 307200 | DrawSync(0) |
| 13–18 | 12192 | Followed by the palette |
| 19 | 32 | DrawSync(0) |

The 19 source ranges span 319424 distinct bytes. Compute the transfer size as width × height × 2. Width counts 16-bit VRAM words. Pixel depth must come from the drawing commands. The final transfer reads 16 colors from 800F900C into VRAM at (320, 480). The drawing code at 8011B5C4 packs the same coordinates into a CLUT identifier.

For a renderer test, record the source, x, y, width and height of each transfer and the two synchronization points. The palette source lies between earlier image sources in memory. Walking the sources in address order would change the sequence. Keep the original upload order and obtain the bytes from the player's disc.

## ACE3 fixed-point angles

The game uses two angle scales. Keep the table index and amplitude scale together when porting a caller.

| Symbol | Address | Domain | Output |
| --- | --- | --- | --- |
| angleSinTable | 800104AC | 16384 steps per turn, plus a quarter turn | Signed sine scaled by 16384 |
| angleAtanTable | 8001A4B0 | Ratio from 0 through 2048, divided by 2048 | First octant in 16384 steps per turn |
| angleAsinTable | 8001B4B4 | Magnitude from 0 through 16384, divided by 16384 | First quadrant in 16384 steps per turn |
| sdkQuarterSine | 800B65C4 | 0 through 1024 inclusive | First quadrant, signed sine scaled by 4096 |
| sqrtMantissas | 800B6DD4 | Normalized integer 64 through 255 | Square root of n/64 scaled by 4096 |
| inverseSqrtMantissas | 800B6F78 | Normalized integer 64 through 255 | Reciprocal square root of n/64 scaled by 4096 |
| anglePairs | 800B7104 | 4096 steps per turn | Signed sine and cosine scaled by 4096 |

The [generator](../scripts/angle_tables.py) computes the tables without reading a disc. For the first three, the last halfword repeats the endpoint. The positive peak of the large sine table reaches 16384 only within three samples of a quarter turn. Ordinary rounding would produce 51 additional full-scale entries across the table. The negative peak uses ordinary rounding. This reproduces the observed values. The original table generation method is unknown.

At 80030D54, `angleAtan2(y, x)` folds the input into an octant, uses integer division for the ratio, then restores the quadrant. It returns zero at the origin and wraps the negative x axis to -8192. At 80030EB8, `angleAsin` clamps the magnitude to 16384 and restores the sign.

`rsin` and `rcos` fold each quadrant onto the 1,025 rounded sine samples.
The 1,026th halfword at 800B6DC6 is zero padding. The root tables truncate
to integers. World distance and the resident effects code index the
square roots by subtracting 64 from the normalized magnitude.

In jpn1, `InvSquareRoot` reads `inverseSqrtMantissas` at 800A63F4.
The shared helper at 800A6488 reads it at 800A6504 for `VectorNormal`,
`VectorNormalS`, `VectorNormalSS` and `MatrixNormal`. For a positive signed
32-bit magnitude `d`, let `e = floor(log2(d) / 2)` and
`m = floor(64 * d / 4^e)` in mathematical integers. The factor is
`f = inverseSqrtMantissas[m - 64]`. All 192 entries are reachable even
with vector components from 0 through 21. At e = 15 only m = 64 through
127 fit in the signed input domain. On success `InvSquareRoot` stores
e through its third argument, then f through its second, and returns 1.
Zero returns -1 without stores.

The vector helper returns the sum of squares of the three signed low
halfwords. The signed additions can trap above 0x7FFFFFFF. The largest
representable sum is 0x7FFFFFFE, attained by (32765, 31090, 10361).
Three squares cannot sum to 7 modulo 8. For a positive sum d, each
component x becomes `(x * f) >> e` with an arithmetic shift.
The [component bounds](../scripts/test_rsqrt.py) are -4128 through 4127.
For example, an axis input of 8255 gives 4127 and -8255 gives -4128.
For the zero vector the helper still loads 7419 at 800B6EF8 inside
`sqrtMantissas` and produces zero. This access lies outside the reciprocal
array. The array occupies 800B6F78 through 800B70F7. The word at 800B6F54
holds the return address while `InitGeom` calls `_patch_gte`.

For the packed table, the low halfword is sine and the high halfword is cosine. The symbol `anglePairCos` at 800B7106 points into the first pair. A host implementation should preserve the signed interpretation of each halfword and the low/high order of packed reads. At index 0 the packed value is 0x10000000 and at index 1024 it is 0x00001000.

## Image and SDK records

The first word of each Japanese overlay at `800CBFE8` is its image tag.
Archive entries 1 through 4 carry 4 through 7 respectively on both discs
of both Japanese revisions. The four bytes following the tag vary by
image. The tag alone does not establish a runtime dispatch mechanism.

Both executables contain eight-byte Psy-Q records in initialized data.
The `Ps` signature and library number agree across six pairs of records.
The boot records have two different three-byte marks and release 0x43.
The resident records have a zero mark and release 0x45. Only the resident
record for library 0x0E ends in 1. The meaning of that variant and the
marks remains open. These records exclude neighboring storage.

Each SDK notice starts eight bytes after the preceding VSYNC storage.
The CD BIOS debug record points at the revision string between the
`CD_cw` and initialization messages. The command and interrupt name
lookups both return the same `none` string for out-of-range indices.
The eight bytes between its aligned end and the SYS name pool remain
unassigned in each executable.

## Resident startup and scene changes

The controller state at 800C0418 spans D0 hex bytes. The first 68 decimal bytes are two direct input buffers. The eight slots at offset 44 use port IDs 0 through 3 and 16 through 19. Their input pointers advance by 26 decimal bytes through the shared state from offset 50 up to, but excluding, offset 120. The map has two three-byte records. Initialization starts communication before enabling both ports. The display reset at 80025DDC writes 11 to the control flags before applying them and starting the counter.

The loop at 800261A8 records counter samples on either side of DrawSync, waits for VSync and presents the frame. A scene can request an extra DrawSync after presentation by setting bit 3 of the shared flags. Keep the two waits distinct when tracing frame timing.

Scenes 0 and 1 share a single entry step that selects scene 4. Scene 2
has 18 slots at 800B0A10. Slots 1, 4 and 16 share a handler. Slots 6
and 17 forward the command returned by 80032080. Slots 7, 8 and 10
through 14 forward the result of `updateSceneTransition`. In all nine
cases the caller consumes the return register.

Scenes 3, 4, 7 and 8 use overlays 2, 1, 3 and 4 respectively. Their
step arrays begin at each overlay's writable data start. The heap cursor
is four bytes past the linked BSS end in overlays 1 and 4, and at the
end in 2 and 3. Keep the explicit cursors when mapping these scenes.
A host must resolve overlay references only after loading the image.

The dispatcher at 80026350 uses the nine 16-byte descriptors at 800B0134. Each holds a step table, an overlay number, a load address and the initial allocation cursor. A negative overlay number means resident code. The two callbacks at 800B4674 handle a pending overlay change. Completion bit 02000000 resets the step and records the loaded overlay. The step result uses the following masks in priority order.

| Mask (hex) | Action |
| --- | --- |
| 20000000 | Select the scene in the low byte and restart at step zero |
| 08000000 | Advance one scene and restart at step zero |
| 10000000 | Select the step in the low byte |
| 04000000 | Advance one step |

Scene selection reloads the descriptor. Independently, bit 40000000 resets the allocation cursor and requests the extra DrawSync. A host implementation must resolve the active overlay before using the step table address. In overlay 2 the five callbacks at 8010982C return 0 to wait, 1 to increment the local index or 2 to clear the halfword at offset 1C6 and return 04000000 to the enclosing dispatcher.

## Resident display and text state

The display setup at 800257E8 uses the storage at 800BD0D0. Its three draw environments start at offsets 0, 5C and B8. The display environments start at 114, 128 and 13C. The final environment ends at 150. The region between control state and the frame pair includes fields whose meanings are still open.

At startup the two 320×240 environments alternate drawing and displaying at Y 0 and 256. The third uses a 320×480 interlaced display. The initial screen offset is (-2, 0). Both overlay IDs start at -1. The resident load address comes from the linker at 80010000 and the initial heap argument is 800CBFB8. Scene loading can replace both addresses. A host should keep these guest addresses separate from native pointers.

The pointer at 800BCE58 selects the frame pair at offset 1D8. Each frame spans 1014 hex bytes. It has two environment pointers, three ordering table words and 1024 packet words. The second frame ends at offset 2200 where the shared game state begins. The scene pointer is set to offset 32CC.

- At 80026050, `beginGameFrame` toggles the frame index, resets three links with ClearOTagR and points the packet cursor just past them.
- At 800260C0, `presentGameFrame` installs both environments. Flag 4 suppresses DrawOTag. Counter updates still run.
- A host port needs to separate native pointer sizes from these PS1 offsets. Check alternating frame indices, the ordering table head at word 4 and the initial packet cursor at word 5.

The text queue at 800C04E8 holds up to 450 glyphs. Each queued character advances x by six. The next glyph after capacity is reached leaves x unchanged. Three palette choices supply the upper half of the packed UV and CLUT word. Emitting the sprites writes five words per glyph, appends a two-word draw mode command and clears the count. Check empty, full and one-over-capacity strings.

## Paired CD reads

At 8002AE0C, the loader divides the arena at 800C1408 into halves at 800C1408 and 800C3408. It calls the blocking read helper at 8002AD90 for four 2048-byte sectors per half. Check that the second read preserves the first half and ends immediately before 800C5408.

The helper retries command 2 until the drive accepts it, then retries CdRead in mode 0x80 without resending the command. It calls CdReadSync once in blocking mode and returns 1 regardless of the sync result. The caller checks the index contents separately.

## Resident commands, input and positional sound

The priority command at offset 14C of the record selected by 800BCBBC is serviced before the 16 queued commands. The producer at 8002C6F4 selects opcode 6, writes its argument at 150 and clears the stage and final word. The consumer at 8002C41C passes the argument to 8002ABE0 and records it at 178. The regular queue indices do not advance during priority processing.

At 8002D544 the low 24 bits of the little-endian word at input offset 4 test the three held bytes together. The high byte belongs to the previous sample. A host can check the three held bytes directly.

The positional sound wrappers at 8002F3C0 and 8002F460 use different
voice selectors. A result of FF skips the direction update and pitch
draw. On success both use the low byte of the third argument for
attenuation and draw one pitch offset from −512 through 511, even at
zero gain.

The 12-byte direction starts 32 bytes below the wrapper’s entry SP.
`updateSoundDirection` reads the old distance to compute a closing
speed that these two paths ignore. No examined caller uses the return
register of 8002E6DC. At 8002E7C0 the routine replaces the angle
at entry SP−24. The adjacent halfword at SP−22 still holds earlier
stack data. The update adds 256 for nonnegative listener-local Z or
subtracts 256 for negative Z, stores the low 16 bits, then clamps the
signed result to −1024 through 1024. After panning, a negative result
negates only the left level.

An earlier call at the same depth can leave its blend there. Other
paths leave unrelated values. For example, before the call at
80047CFC, the store at 80083200 saves a position pointer across both
halfwords. A port that initializes each temporary blend to zero can
therefore produce a different sign. Tracked voice slots keep their own
direction records.

In a jpn1 flight trace, 40 transient starts inherited zero from HUD
or angle calculations. One start at `8004B854` inherited 192 from a
projected coordinate written by `RotTransPers` at `800A7368`. With
negative Z the result was −64. Fresh zero would have produced −256.
Both values take the left-negation branch. With distance 0x4178
and shift zero, attenuation had already set both levels to zero.

## Overlay 2 menu and capture

The menu grid keeps a pointer at +0x5C to a shared 64-byte selection
block. The active screen determines how to read it. The detail and
picture lists use +0x32 for the list kind and +0x33 for the direction
of a transition. The results screen stores rank, difficulty and save
slot at +0x32, +0x33 and +0x35. The movement byte is at +0x34.

The record list uses +0x2F for visibility and +0x31 for the available
directions. After a page turn, it waits for the arrow countdown before
recomputing those directions. The row number occupies +0x34 until the
difficulty menu takes over that byte.

In the control panel, +0x0C selects a page and +0x0E selects a row.
The binding editor uses the page to choose both a binding table and
a row order. The one-based byte at +0x1F indexes that order. The
panel can also select pages 4 and 5 outside the usual reload path.

Draw commands interpret their last coordinate pair by opcode. A tile
uses width and height, a scaled quad adds those extents to the origin,
and a line uses the pair as its second endpoint. The interpolators
copy timing values into a separate local record.

At 800CDCD4 the signed halfword at graphics state +0x8A selects one of
five callbacks at 8010982C. The menu transition at 800FBF70 resets this
index to zero. In order, the callbacks can return 1, 1 or 2, 0 or 1,
1, and 0 or 2. Result 0 waits. Result 1 advances one step. Both return
zero to the caller. Result 2 clears +0x1C6 and returns 0x04000000.
The final callback cannot advance. For a host, validate the index and
reject unexpected callback results. The original switch has no default
and its delay slots leave different values for negative and high inputs.

stepThreeWayChoice is the sixth callback in the table at 8010AC80. Bit 3 of the repeated input advances the selection through 1, 2 and 3. Bit 2 moves it back. The tests run in that order and see each other's writes. The draw request sees the selection before either exit. Confirm and cancel are independent tests with different input masks. Cancel clears the selection and the pressed bits. Confirming choice 3 also writes 3 to the menu state at offset 1C6.

Confirming the three-way choice reverses record 1 in draw bank 0.
The three bank pointers start at offset 0x16C in overlay 2 graphics
state. Each record spans 12 bytes. At 0x800DECD4 the first two values
at offsets 4 and 6 survive, the halfword at offset 8 is negated and
the state at offset 0xA becomes 2. Use the typed bank pointers on
hosts where a pointer is wider than a PS1 word.

The menu dispatcher selects a phase table with byte 7C and a callback with byte 7D. The first table at 801097CC pairs the choice screen setup and update. Tables 1, 2 and 5 also contain pairs of void callbacks. Tables 3 and 4 mix return types. The dispatcher ignores the result, but a host must call each function through a compatible type.

seedMenuGrid at 800E11F4 selects a word and bit pair from menuGridSeeds using the halfword at shared offset 38C. Each word represents a screen column. The function sets a bit relative to offset F0 and records the original indices at 174 and 176. All offsets here are hexadecimal.

Entry 59 contains decimal (48, 48). Setup can assign stage 59, though a path from that assignment to this callback is unconfirmed. The R3000 uses the low five shift bits. Bit 16 of the word at offset 1B0 sets the low bit of y1 in the second packet of cell bank zero. A host must mask the shift count, preserve both indices and address the full block rather than indexing beyond the 32 active words.

expandMenuGrid at 800E1334 runs when the halfword at offset 172 is 1. Each active cell spreads one bit in each direction within its column. Even columns mark three cells in the next column and one in the previous column. Odd columns reverse that pattern. The edges clip without wrapping. A second pass merges the 32 scratch words at 70 into the active words and clears scratch so a call advances the grid by one step.

The original loop reads and restores the word before scratch and the first active word as edge neighbours. Both callers ignore the result. The early exit clears v0 and the final loop leaves its false continuation test there.

The capture routines at 800DA0E0 in overlay 1 and 800E5ED0 in overlay 2 each write a TIM header at 80200000 and read 320 by 480 pixels with the resident StoreImage2 at 800AA9CC. Each overlay owns a separate rectangle at the origin. The file write requests 4B014 hex bytes, exactly 20 header bytes plus two bytes for each pixel. The encoded block length of 2580C hex instead counts 12 bytes plus one byte per pixel. Preserve both values for matching. Treat this as a debug path and avoid mapping its absolute output address or forwarding its file operations on a host.

At 800ECD4C the memory-card builder and menu setup share a signed count followed by byte offsets. The helper reads the table through a pointer, divides each offset by four with truncation toward zero and resolves it relative to the count word. It returns the original count even for an empty list. The builder uses that return value at 800E3A08.

The debug export at 800EC11C writes a 608-byte TIM. The file starts with the magic and flags (0x10, 9), then a 524-byte palette block and a 76-byte image block. Each block includes its 12-byte header. The palette holds 256 colors. The image spans four VRAM words by eight rows, or eight 8-bit pixels per row. The native pointers beginning at offset 204 of the source record stay out of the file. The output name uses four decimal digits and the extension at 800CCEB8. Only the bytes through the first NUL are part of the extension.

## Overlay 2 draw scripts

The resident function `relocateOffsetList` at 80027338 reads a halfword count, skips the first word and visits that many 32-bit entries. It adds the list base to entries whose high bit is clear. Already relocated PS1 RAM addresses have the high bit set. It returns the address of the first entry.

At 8003623C, the resident code relocates two nested lists. It uses the first resolved entry of the outer list as the base for a second relocation, then passes the inner entries to 8007DBC4.

In overlay 2, drawBundleA at 8010BBF0 and drawBundleB at 8010ED18 contain identical lists before relocation. Each holds eight scripts. The original loader modifies the offsets in place. A port can share immutable source bytes if it builds a separate resolved list for each base. Do not store native pointers in the disc format or use their high bits as relocation flags.

At 800E23FC, `runActiveDrawScripts` visits three banks, scanning slots 0 through 31 in ascending order. The state has script lists at offset 160, per-bank record arrays at 16C and active masks at 178. The slot records have a 12-byte stride. At 800E22E4, `runDrawScript` performs an extra setup call for bank zero, runs commands until a signed -1 word and invokes the bank's completion callback for the slot.

| Command index | Bytes including opcode |
| --- | ---: |
| 0 | 24 |
| 1 | 32 |
| 2 | 16 |
| 3 | 36 |
| 4, 5 | 20 |
| 6 | 24 |

The seven handlers at 8010AEC4 take the payload just after the opcode,
the ordering table and the current slot record. They return the address
of the next opcode. The slot offsets are halfwords at +4 and +6.
Command 5 keeps a pointer to its 16-byte payload as the current segment.
Its halfwords at +0xA and +0xE select a transform and an ordering table
bucket. Keep that payload alive while drawing. Command 4 skips 16 bytes
without interpreting the fields. Command 3 assumes texture mode 0 or 1.

For each embedded list the script lengths in commands are 215, 27, 6, 18, 12, 61, 43 and 43. The eighth terminator ends 10596 bytes from the list base. The next 12 bytes are zero. Their ownership is uncertain. Check the final terminator and each offset before decoding a list from an external disc.

## Overlay 2 numeric fields

The results list derives hundredths from a 30 Hz counter. The audio
display uses 60 Hz. Both truncate the fractional part. The save clock
instead clamps the frame count to 0 through 107999999 and displays
whole seconds up to 999 hours. It uses a separate format at 800CCDDC
even though the results list uses the same hour pattern at 800CC828.

Overlays 1 and 2 call the resident `sprintf` at 800AE8F8 for the card
device pattern and save clock. The device format in overlay 2 is
followed by a nonzero byte at 800CCE1B whose purpose is unknown.

## Boot sound banks

The boot program tracks 16 VAB slots. The byte states at `0x801CEBF8` are
free (0), ready (1) and pending (2). The body sizes at `0x801CEC10` and SPU
addresses at `0x801CEC58` are parallel arrays of 32-bit words. The count at
`0x801CEC50` is a halfword. The three arrays occupy 16, 64 and 64 bytes of cleared memory respectively. Keep the gaps between these objects independent.

The normal opener supplies an allocation callback. The sticky opener uses
a caller-supplied SPU address. For a pending slot, `SsVabTransBody` selects
the transfer address, calls `SpuWrite` and marks the bank ready. A ready
slot alone does not prove the hardware transfer has completed. Test the
transfer status separately. A host implementation should reject indices
outside 0–15 before indexing. Retail rejects 16 in `SsVabClose` but allows
it through the initial check in `SsVabTransBody`.

The opener writes a word at program offset 8. It counts earlier
nonempty programs. The voice selector reads its low byte as the
tone group. The bank stores the running sample ends in eight-byte
SPU units in the halfwords at offsets 12 and 14. When allocating a
voice, sample 1 uses offset 12 of the first program, sample 2 uses
offset 14, and sample 3 continues at offset 12 of the next program.
The loader includes entry zero when accumulating sample lengths.
If its allocation callback returns -1 the loader returns immediately,
leaving the slot claimed and transfer state set. An address range
beyond 512 KiB instead releases the slot and clears transfer state.

The SPU register code uses a biased base at `0x801CEC20`. Halfword indices
`0xCA` through `0xCD` address `0x801CEDB4` through `0x801CEDBA`. Host code
should use the effective register addresses without indexing past the
bank size array.

## Sequence volume and voice status

The boot sequence getters use the low byte of the selector to choose a
pointer at `801CDB48`. The next byte indexes tracks with a stride of
176 bytes. The signed volume pair is at offsets `0x58` and `0x5A`.
All three getters store the low halfword of the selector at `801CEBEC`.
The stereo getter returns that signed halfword and writes both volumes
through its output pointers. The single-channel getters return the volume.

The boot sound driver rotates a 16-word zero-envelope history at
801CEA98. Allocation clears a voice's bit in all sixteen words.
The flush loop intersects only the first fifteen when deciding
whether to release it. Preserve those different bounds. The two
callback slots at 801CE908 and 801CEA90 receive a voice index.
The calls do not establish its signedness or a return type.

ACE3's `SpuReadDecodedData` sets up one transfer. Mode 5 reads 32 blocks
from address 0 into the start of the buffer. Mode 6 reads 32 blocks from
address 0x100 into `voice1` at byte offset 0x800. Other modes read 64
blocks from address 0 into the start of the buffer. The return value is
bit 11 of the SPU status register sampled **after** transfer setup.

Both programs use `_spu_Fr_` to start a DMA read. It writes the SPU
transfer address, waits, sets control bits 4 and 5, and waits again.
After setting the read delay it writes the destination and a block
control word with the count in the high half and 16 words per block.
It marks the transfer as a read before writing 0x01000200 to start DMA.
The two programs have separate channel register pointers and flags.

ACE3's `SpuRGetAllKeysStatus` writes at **absolute voice indices** in the
output array. It intersects the inclusive range with voices 0 through 23
and returns -3 without writes for an empty intersection. Status is 0 for
silence, 3 for the key bit alone, 2 for a nonzero envelope alone and 1
when both are set. On a host, sample the current envelope for each voice
even when its key bit is clear.

## CD startup

Both programs call `tryCdInit` up to five times in `CdInit`. Each attempt
calls `CD_initvol` only if `CD_init` returned zero. Both calls must return
zero for the helper to report success (1). Only then does `CdInit`
install the three default handlers and clear the read mode flags.
The sync handler signals event 0xF0000003 with mask 0x20. Data ready
and read completion both use mask 0x40. A port needs callable references
for these slots even where the PS1 stores them in 32-bit integers.

## CD sector transfers

Both programs distinguish a blocking transfer from a DMA launch.
After the CD controller signals data ready, `CD_getsector` writes
0x11000000 to DMA channel 3, polls bit 24 until clear, then restores
the communication delay register. `CD_getsector2` instead sets the delay
before launch, writes 0x11400100, reads the control register once
and returns zero. Its caller can report success with DMA still active.
A port must preserve this distinction when exposing completion to callers.

## CD command handling

Both copies of LIBCD try a command up to four times. When a position is
supplied for command 3, 6, 21, 22 or 27, the wrapper sends Setloc first
with the sync callback disabled. A failed Setloc skips the requested
command on that attempt. The wrapper restores the callback before the
requested command and again on exhaustion.

The BIOS indexes the ready-reset table and reads the parameter count
0x100 bytes beyond that entry. The three arrays in cdCommandInfo hold
ready resets, acknowledgement flags and parameter counts in that order.
The count for Test (0x19) is writable through
`CD_set_test_parmnum`. Command IDs from 0x1C and interrupt IDs from 7
use a fallback distinct from the shared placeholder in the name tables.

CD_cw rejects missing required parameters before waiting for a previous
command. Setloc copies four bytes into the saved position, then sends
only the three bytes specified by the count table. The asynchronous
path returns immediately after issuing the command. The synchronous
path waits for the sync slot, copies eight reply bytes when requested
and returns -1 for disk error or timeout.

## Controller polling and DMA callbacks

The boot routine at `80134A2C` and ACE3 routine at `8009BA54` check bit 0
of the interrupt mask at `1F801074` before checking the status at
`1F801070`. With either bit clear they return zero. With both bits set
they invoke the optional hook and return one even if no hook was installed.
The separate `_padChkVsync` function reads a pending value and clears it.
Test two consecutive reads with no intervening update. The second returns
zero. The receive wait polls bit 1 of the halfword at `1F801044`.

Each executable has its own array of eight DMA handler pointers. The
boot copy begins at `8019467C`, the ACE3 copy at `800B6188`. Startup
clears eight entries. Dispatch scans channels 0 through 6 only. Installing
a handler returns the previous one. Reinstalling the same handler skips
the register write. A host test can register A, replace it with B, then
remove B and expect null, A and B as the three return values.

ACE3 uses channels 0 and 1 for motion decoder input and output. CD data
uses channel 3 and SPU data uses channel 4. The decoder input wait tests
bit 29 of `1F801824`, while the output wait tests bit 24 of `1F801098`.
Both initialize a countdown to `0x100000` and report timeout when the
decremented value reaches minus one. A host test should allow the busy
flag to clear after exactly `0x100000` busy reads.

## SDK queues and ISO lookup

| Storage | Boot | ACE3 | Bytes per program |
| --- | --- | --- | ---: |
| Console output | 801CB650 | 800CBF68 | 32 |
| GPU control bytes | 801C9D48 | 800CA350 | 256 |
| GPU draw queue | 801C9E50 | 800CA458 | 6,144 |
| Cached file records | 801CB6A8 | 800C7EF8 | 1,536 |
| Cached directories | 801CBCA8 | 800C84F8 | 5,632 |
| Shared ISO scratch sector | 801CD2A8 | 800C9AF8 | 2,048 |

The console column and pending byte count are separate zero-initialized
32-bit words at 80193108 and 8019310C in boot, 800BCAE4 and 800BCAE8 in
ACE3. Flushing clears only the pending count.

Each program stores a zero byte before the character classes. The readers
index from the next byte. The SDK assembler aligns the 129-byte table to
144 bytes. Its 15 trailing zeroes are outside the lookup table.

The 128 ASCII flags start at 80193079 and 800BCA55. Uppercase letters
use 0x01 and lowercase letters use 0x02. A through F and a through f
also set 0x40. Decimal digits use 0x04. Bytes 9 through 13 use 0x08,
space uses 0x18 and punctuation uses 0x10. Other controls and DEL use
0x20. The console mask 0x97 advances the column for ASCII 32 through 126.

Both SDK `prnt` copies check for ASCII before testing digit flags. The
game formatter at 80028074 indexes directly while reading width and
precision. Like the case converters and console output, it can read
past the table. For example, index 0x8F reads the low byte of the live
column. On a host, bound ASCII lookups or emulate these reads through
guest memory. A fixed 256-byte classification table loses that behavior.

The console flushes to file descriptor 1 before appending byte 33.
A tab emits at least one space and advances to the next multiple of eight.
A newline emits CR then LF and resets the column. Both `putchar` and
`puts` flush pending output. This implementation of `puts` adds no newline
and prints `<NULL>` for a null pointer. Neither routine supplies a reliable
return value. Keep the buffer and column state separate for each program.

The resident sprintf at 800AE8F8 consumes promoted arguments from
32-bit slots. The overlay save clock and card filename formatters
both call it. Each conversion copies 12 bytes of defaults from
800BCAF4. The extra word in that data section is object alignment.
The numeric scratch buffer holds 512 bytes. Restrict width and
precision and check destination capacity before using it on a host.

The SDK uses eight uppercase hex digits for a pointer. An alternate
string conversion reads a length byte before the characters. An
unsupported conversion ends formatting with a terminator. A host
implementation needs native variadic access and explicit guest
pointer values. Never treat a host stack address as an argument list.

The two `printf` entries (801289A8 and 800ADFB8) capture the format and
three following register words in the caller's o32 argument area. They
pass descriptor 1, the format and the address of the first argument to
`prnt`. The fourth argument after the format is already on the stack,
contiguous with those three words. Unused registers need no arguments
from the caller. Only the format determines which slots are consumed.
The old-style definition relies on the PSX ABI and CDK's placement of the
first slot. Keep the variadic declaration at every call site and use native
variadic access on a host.

Both copies of `prnt` (801289E8 and 800ADFF8) ignore the descriptor and
use this console. The output helper takes an integer and retains its low
byte. Ordinary characters bypass the count returned by the formatter.
Conversions include their padding, and `%%` contributes one. For example,
`%%x%n` emits `%x` and stores 1. A null format returns zero without flushing.
Arguments advance in four-byte slots on the target. A native port should
read native variadic arguments by type and keep format strings trusted
because `%n` writes through a supplied pointer.

GPU submission at `80127B38` and `800A9F2C` wraps the next index with
`& 63` and multiplies by 96 to address a queue entry. The first three
words are the function, parameter and callback data. The remaining 21
words are inline storage. If the parameter points into that storage,
a host queue must keep the packet alive through dispatch. Preserve the
distinction between inline data and an external parameter pointer.

`isoLoadPathTable` and `isoLoadDirectory` reuse the same sector within
each program. The cache groups adjacent ranges by use. Their original
source declarations are unknown. The lookup walks up to 128 directories
and stops at a zero parent. Returned directory numbers start at one.
The extent load uses a base 44 bytes before the first extent field,
then adds the directory number times 44. In a host implementation,
validate the number and index `dirs[number - 1].extent`. The biased
base does not represent an extra field in the file cache.

The path loader reads sector 16, checks the five bytes at offset 1 for
CD001 and takes the little-endian path table LBA at offset 140. It reads
one sector of path records. Each entry advances by eight bytes plus the
name length rounded up to an even number. Only the low byte of the parent
number is used. A successful load invalidates the cached directory even
for an empty table. A failed read or signature check leaves it unchanged.
The original trusts record and name lengths. Validate both on a host.

A directory cache hit returns 1 without I/O. A miss reads a single sector
and returns -1 on failure without changing the cached number. The first two
records get the names `.` and `..`. Later names copy the exact byte count
at offset 32, then append a zero. A zero record length, the sector end or
64 records ends the walk. When room remains, the next empty filename marks
the end of the cache. On a host, check record and name bounds before copying,
decode unaligned little-endian words explicitly and keep sector words 32 bits.
The search caller tests for zero, so a negative read result can leave it
searching the previous contents.

`isoNameMatches` compares at most 12 bytes even though each cached file
has a 16-byte name field. `isoReadSectors` passes a count and a separate
mode of `0x80` to `CdRead`. It checks for a zero sync result.

Boot sound initialization also clears 32 rows of 16 words at `801CDBC8`.
The clear loop establishes the extent and iteration order. The purpose
of the individual words remains unknown.

The boot voice manager uses 24 records of 54 bytes at `801CE3E0`.
`_SsVmInit` indexes them by 54 and `_SsVmFlush` walks the same stride.
The sequence selector at offset 16 is signed. `_SsVmSeqKeyOff` skips
masked channels and stops only matching sequences. Key-off accumulates
bits in two halfwords, with channel 16 at bit zero of the second half.
Pending key-on bits are cleared for the entire accumulated key-off mask.

A byte per voice at `801CE8F0` selects which pending changes to flush.
The register cache starts separately at `801CE910`. The initializer
clears 192 halfwords. Flush advances by eight halfwords and uses the
first six for volumes, pitch, start address in eight-byte units and ADSR.
The intervening eight bytes are outside both arrays.

ACE3 uses a separate 40-byte `gameSpuCommon` at `800C5800`. Preserve
its update mask when applying a partial change. For example, mask 3
sets both master volumes and mask 0x200 changes only the CD mix switch.

## SDK context transfers

The boot pair at 8012D068 and 8012D0A4 and the resident pair at
800AF248 and 800AF284 access the same 12 words. In address order the
slots hold ra, sp, fp, s0 through s7 and gp. The interrupt installer
replaces word 1 before handing the buffer to HookEntryInt. Restoring
it changes both the stack and return address. The second argument
becomes the result unchanged, even for zero. A host longjmp would
change zero to one. Keep the guest context separate from host control
flow.

The resident card shutdown routine at 800AD788 saves ra to a single
global word at 800CBC88. In a critical section it invokes BIOS B0
service 56 (hex), reads the pointer at result +0x18 and copies three
zero words from 800AD7F8 to offset +0x70 of that target. The label
800AD804 is the exclusive end. It flushes the cache and leaves the
critical section before restoring ra. Keep those three words distinct
from the final alignment word. This describes console behavior only.

## Interrupt and SPU storage in the loaded image

The boot interrupt environment starts at `801935A0` and ACE3 uses
`800B50AC`. Each occupies 4,200 bytes. Startup clears the environment,
sets up a saved context at offset `0x38` and installs a stack pointer
at word 1004 of the 1024-word stack starting at offset `0x68`. A host
must supply its own interrupt and context handling. The saved addresses
are meaningful only in the PS1 address space.

The resident sound bank loader calls `SpuWrite` at 800A10B8. Its
mode 1 selects programmed I/O, sending samples from the bank payload
to the SPU. `SpuIsTransferCompleted(1)` returns immediately in this
mode. DMA transfers use a separate completion path.

Both versions of `_spu_init` clear the ten request halfwords and enable
the SPU even when the reset poll logs a timeout. Only cold startup
uploads 16 bytes at transfer address 0x200 (in eight-byte units) and
resets the first six registers of each of the 24 voices. Hot startup
preserves the voice registers.

`_spu_FiDMA` clears the transfer bits and polls for at most 0xF01 busy
reads. It calls the transfer callback if present, otherwise it delivers
event 0xF0000009 with specifier 0x20. Both paths still signal completion
after a timeout. Preserve that ordering in a host implementation.
The volatile loop in `_spu_Fw1ts` is a hardware delay and its duration
depends on the target CPU.

`SpuWrite0` and `SpuClearReverbWorkArea` share a 1,024-byte zero source
per executable at `80194948` and `800B4834` respectively for boot and
ACE3. Both transfer in chunks of up to 1,024 bytes. These buffers and
the interrupt environments are zero-filled in the disc images.

`SpuWrite0` starts at the current transfer address and returns the
number of bytes submitted. It rounds the last transfer up to 64 bytes.
Boot requests 0x7D000 bytes. ACE3 requests 0x7EFF0 and transfers 0x7F000.
Even a zero-byte request issues one command sequence with a zero count
and waits for its event. This describes the SDK calls only. The effect
of a zero count on DMA hardware needs separate verification.

Both copies of `SpuClearReverbWorkArea` reject modes outside 0–9 and
check the indexed start against allocated space before changing transfer
state. Mode 0 checks 0xFFFE but clears from 0xFFF0, the last 128 bytes
in eight-byte addressing mode. Other modes clear from the table entry
to the end of sound RAM. Each chunk issues commands 2, 1 and 3, then
waits for the DMA event. Preserve the final short transfer and restore
the prior transfer mode and callback only after that wait.

## SPU allocation and address checks

Boot passes 32 to `SpuInitMalloc` with storage at `801CECA0`. The
allocator searches indices 0 through 31. Splitting the final block
writes its successor at index 32, so the buffer holds 33 eight-byte
records. The initial tail starts at 0x1010 and extends to 0x80000
with the normal shift of three. The table pointer is local to each
program. ACE3 clears it during initialization.

Boot `SpuMalloc` aligns the request to the configured unit only when
bits outside the alignment mask are set. With the default eight-byte
unit, positive sizes below eight become zero. The allocator tries the
first sufficiently large free block before splitting the tail. The
tail check accounts for a reserved reverb area. A full table prevents
splitting a free block, but the selected block still takes the requested
size.

`SpuFree` invokes `_spu_gcSPU` even if no address matches. It merges
adjacent free blocks, marks discarded and zero-size records with
0x2FFFFFFF, sorts by the low 28 bits of the address and folds trailing
free space into the tail. The scan assumes a valid terminal record.
Preserve the order of these operations for callers that observe SPU
addresses.

Both address queries skip free records and stop at the tail. They
return true if any allocated block starts at or beyond the query
or extends past it. An address in a gap before an allocated block
therefore returns true. The variant with a trailing underscore shifts
the query into byte units first. Preserve the exclusive upper bound
when testing a reverb work area.

At `801CEDA8`, boot clears ten halfwords. `SpuSetKey` uses the first
four for pending key changes. The following 12 bytes before the PAD
state have no established role.

## Overlay 4 indexed image

The call at `800CEE4C` passes `800CF4D0` to the resident `uploadTim`
routine at `800271A0`. The TIM has a 16-color palette at VRAM (384, 97)
and a 4-bit image at (384, 0). The image width is 32 VRAM words, or
128 pixels, and its height is 96. The header and two blocks occupy
6,208 bytes. The original disc supplies the image. The uploader submits
pixels before the palette even though the palette appears first in the file.

The screen transition uses five 64-pixel strips. `800CED74` stores the draw pages for VRAM x = 704, 768, 832, 896 and 960 in the upper halves of five words at `800D1530`. These pages are separate from the indexed image above. The renderer at `800CE9F4` can emit a 14-word border, five ten-word quads and a seven-word tail. Together they use the entire 0x11C-byte buffer allocated for each frame. Keep PS1 packet words 32 bits wide on a host.

## ACE3 tracked objects and pose history

The initializer at `8002F500` stores a count and three rows of four byte
IDs at `800C6610`. Active slot i gets IDs 6 + 3i through 8 + 3i. Inactive
entries get 255. The two observed C callers request two slots. The loop
does not clamp its argument, so a host caller must enforce the capacity
of four.

The four records at `800C6630` have a stride of 92 bytes. An object index
of minus one at offset 8 prevents the pose refresh at offset 12. The
address `800C6680` is the first record's six trailing halfwords. A separate
64-entry pointer array begins at `800C67A0`. The 64 bytes immediately
following the pointers remain unclassified. The loops at `8003DCF0` and
`8003DE5C` visit 32 records at `800C68E0`, each 12 bytes long. A second
array at `800C6A60` contains 64 records with the same stride.

`updateDelayedPose` seeds 64 poses at `800C71A0` from the lead object's
position, velocity and angles, extrapolating backwards by one to 64
steps. The flags at `800C77A0` start at one. The update uses the low six
bits of the frame counter. It copies the old pose to the follower before
overwriting that slot with the current lead pose and flag. Test frames
0 and 64 against the same slot. A zero stored flag clears the follower's
field at offset `0x4E`.

## Resident message display

The Rev 1 table at `800B1A10` contains 52 records of 28 bytes. Each
holds up to two lines with unsigned coordinates and a 32-bit pointer to
zero-terminated text. In this image 23 records use one line and 29 use
both. Follow the count even when the unused line has a non-null pointer.
A host reader should resolve the original pointers against the loaded
resident image and check the bounds of each string. The 104 pointers
share 63 distinct strings. The 31 long strings occupy 8002403C through
800241BB. The 32 short strings, including the shared empty string at
800BCD60, occupy 800BCC90 through 800BCD8B. Both pools run in reverse
order of first use within their size class.

`selectDisplayMessage` ignores ID 255 and the current ID. Validate other
IDs before indexing on a host. `appendMessageLine` advances ten pixels
for a space without allocating a glyph. Unsupported characters end that
line. The longest observed message needs 21 of the 32 glyph slots across
both lines. The records use pointers to text extracted from the disc.

## Pitch and SDK angle lookups

The curve at `800B0500` holds 512 signed halfwords. The user at
`8002EC48` clamps the index to 0–511. The curve rises from -1113 through
zero at index 256 to 2326. The adjustment goes through the packed note
arithmetic at `8002E64C` before the SPU voice update.

The SDK `ratan2` table at `800BB104` uses 4096 units per turn. The
reconstruction rounds the arctangent of (i + 3/8) / 1024 in those units.
That offset reproduces all 1,025 halfwords, including the endpoint at
index 1024. The original generation method is unknown. The resident
game's separate arctangent table uses 16,384 units per turn.

The SDK routine returns zero for the zero vector. It divides the smaller
absolute coordinate by the larger, scaling the numerator by 1024 or
shifting the denominator down for large inputs. It reflects the result
across the quadrant boundaries using the two original signs.

## LIBPRESS video lookup table

`DecDCTvlcBuild` expands a fixed stream at `800BBC34`. The terminal
control ends just before `800BCA41`. The source spans 3,597 bytes.
The destination holds 34,816 little-endian halfwords.

A control below `0xF0` copies one more byte than its value. Distance
zero selects literal bytes. Otherwise copy forward from the selected
distance behind the current output, allowing a run to use bytes it just
wrote. Control `0xF0` returns to literal mode. Higher controls combine
with the next byte, high byte first. Subtract `0xF0FF` to obtain the
distance. The pair `0xFFFF` ends expansion. Finally, starting at index
four, XOR each halfword with the already processed word four places back.

The SDK trusts the built-in stream. When handling disc input on a host,
bound reads to the stream, reject distances beyond the bytes already
produced and require exactly 69,632 output bytes before the XOR pass.

## Boot CD loader

The boot program looks up `ACE3.BIN` in the root directory. The CD file
record at `80194FD0` is 24 bytes. The pointer at `80194F44` initially
selects a separate 2,048-byte header sector at `80194FF0`. The loader copies
60 bytes starting at sector offset 16 into the execution record at
`80194F90`. The gaps following the two records have no established owner.

The body read uses the file size minus one sector, shifted right 11 bits.
For jpn1 that gives 346 sectors at `80010000`. Display and sound startup
run while that read is outstanding. Before `Exec`, the loader sets the
stack address to `801FFFF0` and the stack size to zero.

## Boot startup and task scheduling

Startup clears all 1024 × 512 VRAM pixels to white. Both buffer records
use the same 640 × 480 interlaced display area at the origin. The second
clear covers only that visible area in black. Display output is enabled
after the GPU sync and before sound initialization.

The sound setup requests a free VAB slot and compares the signed low
halfword of the body transfer result with the saved slot. A mismatch
returns immediately with the display active. Equality continues through
the transfer wait, sequencer start and volume setup. There is no separate
negative slot check in this caller.

The task list has 1,000 slots. Registration takes the first empty pair
of callbacks. Removal clears the first matching pair and argument triple.
When the frame equals 3, the scheduler removes the bar task and adds
five update/draw pairs, one per boot item. It adds a banner at frame 120
and a fade at frame 304. These are equality checks, so a host that skips
rendering frames should still advance each logical frame.

The scheduler, progress bar and fade callbacks take a boot state pointer.
Each item and the banner take the item pointer first and the boot state
second. A host must preserve both pointers at their native width. The
dispatcher has branches for zero and three arguments too, but none of
the registered tasks use those branches.

## Boot graphics

The boot program uploads five 4-bit images from the contiguous range
`[80120038, 80122258)`. Each is 48 rows high. The transfer widths in VRAM
words are 16, 17, 22, 15 and 21, giving sprite widths of 64, 68, 88, 60 and
84 pixels. Preserve the distinction when computing texture coordinates.
The 31 bytes copied to the stack by `drawBootItem` at `801249A4` come from
`80120018`. They control row order and the draw routine marks consumed
entries in its local copy.

Each of the five items uses `updateBootItem` before drawing. Growth and
contraction are independent checks. On reaching 70 rows the first
contraction step runs immediately. The curve phases also advance within
a single call. For the 48-row textures the horizontal displacement at
row *i* is `curve * i * i / 576 - curve`, with division toward zero.
Frames 45 through 64 add alternating offsets in pairs of rows. The nine
palette thresholds select the next CLUT on the threshold frame. The
sprite moves to y = 350 on frames 9 and 10, then y = 66 on frames 13
and 14. Other frames use y = 200.

The draw at 0x801249A4 emits one ten-word packet per output row and
prepends it to ordering slot 1. Short items use the centred slice of
the displacement array but sample the texture from row zero. For a
taller item the first (height minus 48) entries of the 31-byte order
select source rows to repeat. Each draw consumes its own copy. Use
16-bit U and shifted V values and preserve the palette and page in
the high halves of the first two texture words.

The stripe generator starts from 0x7FFF in the halfword at 80194F48.
Both the regular items and the banner start with draw height 0 at
80194F50 and curve 132 at 80194F58. The separate words at 80194F4C,
80194F54 and 80194F84 have no verified consumers.

`initBootPalette` transfers 256 colors to (0, 485) and records ten CLUT IDs
at 16-color intervals. The separate 192 × 12 banner uses a 16-color palette
at (0, 486). Each upload completes before the next transfer. The sprite
stores the texture page at offset 0x14 and the CLUT ID at 0x16. The GPU
packet puts the CLUT ID in the first UV word and the page in the second.

## Overlay 2 status panel

The menu dispatcher selects a callback bank with the halfword at offset
`0x84` and a slot with the halfword at `0x86`. Bank 2 points to the
initialization and frame handlers at `8010ED10`. The panel's own state
indexes a separate six-entry table at `8010ECF8`. Its three text lines
come from a 37-row table. The renderer clamps the index to 1 through 36.

Banks 3 and 4 follow the same two halfword indices. The four steps at
`8010B1D0` include a fade with RGB (143, 135, 83) scaled by the timer
over 30 ticks. When the timer finishes, step 2 handles stage 0x10 specially
and remaps 0x25 to 0x39 and 0x2A to 0x38. The two steps at `8010B1E0`
first select slot 1 and then wait for input bit 0x10 with mask 0x2F
clear in the other input word. They select bank 5, slot 0 on acceptance.
The dispatcher ignores callback return registers. In particular, the 1
in v0 at 800E65F8 is the slot index being stored.

The chart has five spokes and a closed perimeter. Relative to its origin
at (236, 308), the first five stat bytes map to spokes 1, 2, 4, 5 and 3.
A value of 15 reaches the endpoint. Interpolation uses 25 ticks and
divides the scaled coordinates by 375 with truncation toward zero.
Keep the horizontal slide separate from the interpolation.

## Overlay 2 font selection and spacing

The text state at the pointer stored in `80112E00` is 0xA914 bytes on PS1.
The sprite and textured quad paths share font state at offset 0xA8CC.
`drawOverlayString` saves a byte count from the resident `strlen` before
reading the print position. The sprite path consumes that many bytes.

| Font selection | First glyph | Horizontal advance |
| --- | --- | --- |
| 1, 2 | 0x20 | Cell width plus one |
| 3, 4 | 0x21 | Separate byte tables at 8010BB38 and 8010BAD8 |
| 5, 6 | 0x21 | Shared table at 8010BBB0 |
| 7 | 0x30 | Cell width plus one |
| 8, 9 | 0x30 | Separate byte tables at 8010BB98 and 8010BBA4 |

The 96-byte tables for fonts 3 and 4 are separate. Each numeric
table holds ten advances of eight followed by two advances of four.
The two numeric fonts select distinct addresses even though the
values match. Keep the 5/6 table separate until its tail is understood.

Control pages 1 through 3 select font 6 and set the text color. The
control step at 800D8CA8 draws button and axis labels through
`appendTexturedPanelQuad`. Its direct overlay calls reach neither
`drawSpriteGlyph` nor `drawQuadGlyph`. The style change alone therefore
does not establish which entries of the shared advance table are read.
The selected font can remain in the text state after the step returns.

The statistics panel clamps the page to 1 through 36 and reads
three pointers from the selected row. Its 37 rows reference 63
distinct strings. The first row exists but this path skips it.

Spaces use a separate advance in proportional mode. Tab restores the initial
x position. Line feed also moves down by cell height times vertical scale.
A fixed-width selection can leave a stale table pointer. Only read the
table when proportional spacing is enabled.

Highlighting selects CLUT row 21 and blend mode 2. Turning the highlight
off selects row 19 and disables transparency while retaining the blend mode.
Passing -1 to `setOverlayTextBlend` clears both the enable and mode fields.
A port must preserve this distinction when rebuilding the texture page.

## Controller queries and GPU transfers

Both controller libraries use 0xF0-byte port records. The three query
functions accept negative indices to request counts. Mode table entries
are 16-bit values. Actuator records have five bytes selected by IDs 1–5.
Combination records have an eight-byte stride on PS1 and point to byte
indices. A host representation needs native pointers for these lists.

The two versions differ in how they read the serial command byte and gate
the direct state return in `PadGetState`. Offsets below are hexadecimal.

| Program | Command byte | Required zero bytes | Extra zero byte when the pointer at 10 differs from the record |
| --- | --- | --- | --- |
| Boot | 36 | 36, 37 | 38 |
| ACE3 | 37 | 37, 38 | 39 |

The serial poll substitutes 0x42 for a zero command. The direct state return
also requires the byte addressed by the pointer at 30 to be zero. Otherwise
states 2 and 3 map to 1, and state 6 maps to 4.

`StoreImage2` and `DrawOTag2` wait for channel 2 DMA to become idle and the
GPU to signal readiness. They set the alarm to the current VSync count plus
240 and return -1 on timeout before installing the callback or invoking
the driver. The temporary callback restores the normal handler.

## Direct controller records and commands

ACE3 reserves two 0xF0-byte records at `800C7CB8`. They end at the RC2
timer storage at `800C7E98`. The two port helpers use different conventions.
`lookupDirectPadPort` picks the first record if bits 4–7 of the selector
are zero and the second otherwise. `directPadPortCode` returns 0x10 for
the first address, 0x20 for the second and 0xFF for an unknown address.
A port should avoid treating the helpers as inverses.

The VSync handler increments each disabled port's wait count up to 150.
ACE3 first checks control bit 1 and clears the control register and
returns early if set. The driver starts with the selected range 0 through
1. Serial setup drains pending slots in descending index order, sets
their counter to -1 and runs the two port callbacks. The normal gate
rejects a nonzero byte at +0x50 paired with a nonzero command at +0x36
in boot or +0x37 in ACE3.

If status bit 0x200 persists after acknowledgement, the driver attempts
the recovery sequence 01, 42, 01 and reports failure even after all
three reads. The first byte gets an RC2 wait of 100 in boot and 2000
in ACE3. The next two get 60 each, with a 430 wait for each intervening
interrupt. Model data accesses as byte transfers and status and control
as halfword accesses. The IRQ register uses word transfers.

The five serial steps share one cursor. The dispatcher advances it
before calling a step and passes negative results to the error callback.
On a nonnegative result it checks the interrupt unless the callback
reset the cursor to zero. ACE3 also skips this check when the new index
is 3 and the status byte is 0x80. The first two steps propagate the
signed transfer result.

A negative argument to _padSioRW starts a transfer. The driver writes
its complement to the transmit buffer at +0x40 and the data register.
The receive index at +0x44 starts at 255. The next _padSioRW2 skips
the store and wraps the index to zero. The transmit count at +0x45
starts at one. Both counters wrap as bytes.

For later bytes _padSioRW waits 430 RC2 units for the interrupt and
returns -20 on timeout. _padSioRW2 checks a 400-unit timeout inline
and returns -2. Counter wrap uses the target register or 65536 when
the target is zero. Preserve the intermediate byte reads and the
clock divider. ACE3 acknowledges a transfer at baud value 0x22 in
the first routine, and the 0x80 reply in step three in the second.

The send callback selects a command, length and pointer into the record.
Mode setup sends two bytes at offset 0x51 during phase 2, then six mapping
bytes at 0x5D during phase 3. The separate alignment command uses the
caller's six-byte buffer. Keep that buffer live through the transfer.

`_padGetActSize` rounds the mode list and actuator list up to separate
four-byte boundaries, adds four bytes and includes the combination storage
size. Boot reads that size as a word at offset 0xEC. ACE3 reads a halfword
at the same offset. Preserve these target sizes when decoding records on
a host with wider pointers.

The third controller step interprets the low nibble of the reply ID as a
word count (zero means 32 bytes). Boot rejects a zero high nibble with
-9. ACE3 accepts it. Both accept 0x5A or zero in the next step and
propagate negative transfer errors. Other positive replies give -9 in
boot and -4 in ACE3.

For a type-8 reply with the multitap request enabled and no custom command,
ACE3 defers port preparation until the last step. Boot always prepares
the port there. Both drivers interleave pending callbacks for the opposite
port with serial transfers, then drain the reply. Only ACE3 skips the
interrupt check at baud divisor 0x22 during that drain. The final byte
comes directly from SIO0 after receive-ready, before deselecting the port.

Boot reads actuator metadata in phases 2 through 4. Each combination
needs an eight-byte record and a list of indices rounded up to four
bytes. The driver's size check accepts exactly 128 bytes. A larger
request sets phase 0xFE and state byte 0x49 to 2 without starting the
load. On success the driver passes the embedded buffer at offset 0x63
and resumes at phase 2. The console record layout assumes 32-bit pointers.

## Mission radio timing

The jpn1 scripts request cue 0 in slot 39 and cues 0 through 2 in
slot 53. In both slots an extra descriptor refers to stream index 1
beyond a one-record list. The next record belongs to another slot.
The second queue producer uses a transition cue at tick 30. The
commands that set that cue occur only in slots 6 and 9. Slots 0 and
59 have empty radio directories and a shared sample bank.

The mission update at 800540E0 calls 8005628C when the scene mode has
any bit in 0x102C0E. The entry gate at 800371C4 reads `radioCueState`
through 8005650C alongside its own clock and mission checks.

80056234 takes the first free slot in the four-entry queue and drops
the request if all slots are occupied. An empty slot or idle active
cue uses 0xFF. On an unfrozen update the queue compares each occupied
slot's signed elapsed count with its delay **before** incrementing.
A cue at its deadline waits for the active cue to clear.

| State | Effect on release |
| --- | --- |
| 0, idle | No radio hold. A delayed cue may still be queued. |
| 1, stream | 80056634 stays busy at stream phase 2. Callback 80056A44 sets phase 1, allowing cleanup on the next update. |
| 2, script | 80056778 stays busy through the tick that consumes the last event. With no current event it returns zero, even if the last voice is still playing. |
| 3, waiting for panel | If display +0x39C equals 1, the slot stays queued until 80041670 returns 2. From zero, 80041698 needs 13 unfrozen steps of 16 to reach 200. |

The two playback checks run even while display bit 0x20000000 freezes
the queue. The script clock can still advance. To release the cue both
checks must return zero, state 3 must be inactive and 8002D544 must see
three clear display slots. These bytes hold timed sprites supplied by
stream metadata or script events. Stream cleanup calls 8002CC44 and
clears all three. A script's sprites may outlast its last event. A
waiting cue can start on the following update. Panel closing proceeds
independently.

During normal mode 2 entry, 800371C4 tests for idle radio and scene
clock greater than 60 after radio processing, before incrementing the
scene clock. A fixed number of entry ticks cannot capture all cues.

### Radio stream completion

In stage 3, cues 0, 10 and 11 select single tracks with no fade-in.
At 80056A54 the queue requests a priority fade before enqueuing the
track. The first fade step at 8002C2E4 saves the VSync tick. For the
first 64 ticks, the mix is the integer part of
`volume × (64 − elapsed) / 64`. The saved volume remains unchanged until
the mix falls below 5. This sets the volume to zero and selects the
drive reset step. A later pump tries the reset. The queue can only run
the track on a subsequent pump after reset succeeds.

For example, at two VSync ticks per pump and with a successful first
reset, starting volumes 255 and 0 take 34 and two priority calls
respectively. This accounts for a 32-update difference in the opening
of mission 3 before either track starts. On a track with no fade-in,
8002BEE4 restores volume 255 before attempting the read. Acceptance
starts the sequence of location, filter, mode and ReadS commands. The
ReadS acknowledgement enables the mix. Only data headers advance the
recorded position. The deadline at 8002A79C bounds the wait. It cannot
predict when the first sector will arrive.

At normal stream end either the sector handler at 80029BD8 or the poll
at 8002A498 requests Pause. The command acknowledgement leaves the read
pending. On completion with no sectors left, state 0x40 at 80029FE4
calls 8002BDB0 to record the result.

After scene dispatch, 8002C4DC advances the drive and services one queue
entry. When the track reaches the head and playback is enabled, phase 2
of 8002BEE4 samples completion at 8002C164. A result of −2 retries.
For a finished list, 8002C4BC calls 80056A44 before advancing the queue.
The next eligible radio scan sees phase 1. Fade-out and priority resets
can turn a pending track into a no-op while retaining its callback, so
the callback alone does not establish a successful read.

### Stream volume at launch

The campaign loadout screen plays track 0x83E with no fade-in, which sets
the queue volume to 255 at 8002BF64. After committing the selection, overlay
2 requests a priority fade at 800FAAD4. The menu trail runs while the fade
is active. A fresh confirm can end the trail early at 800E636C and start
the final display ramp.

Menu exit requests a priority reset at 800CE3A8 before the stream pump.
This replaces any pending fade. The mix level can fall while the saved
volume at 800C57BC still holds 255. Only when the level drops below 5 does
the fade store zero at 8002C3C0. The reset and stage file reads preserve
that word. Carry it into the opening radio request, including when the
player skips late enough for the zero store to have run.

## ACE3 stream and voice state

The four pointers at `800BCBB0` select the channel table, stream cursor,
CD buffers and request queue, in that order. The lookup at `8002B5B0`
checks a byte against 32 before testing its bit in the busy mask. Channel
records occupy 16 bytes each, immediately after the mask. The header
clear at `8002B6D0` steps in words and clears only the first byte of
each header. The queue reader uses the low four bits of its counter
to select one of 16 entries of 20 bytes starting at offset 8.

The stream cursor, channel table and queue end at `800C544C`,
`800C5654` and `800C57DC`. Each leaves four bytes before the next
object. The three-slot initializer at `8002CBCC` selects `800C57E0`,
clears current and previous input bytes and their timers, then writes
two halfwords at offsets 28 and 30. It does not clear the whole record.

The game has 24 voice records at `800C5830`, distinct from the boot
voice manager. Reset walks every 20-byte record, preserving the volume
pair at offsets 4 and 6. The allocator at `8002DD38` searches only
indices 12 through 23, marks a free slot with state 2 and returns 255
on exhaustion. Offset 1 holds flags and offset 3 holds allocation state.
Note adjustment reads a signed halfword at offset 12. The SPU attribute
path uses the same bits as an unsigned note.

The flight update at `80072114` passes a 16-byte record at `800C7BE8`
to `800301F0`. It writes two words, throttle and two signed halfwords.
Only the first 14 bytes carry inputs. The mixer skips each voice whose
ID is 255. It uses throttle for one voice, applies opposite volume
adjustments to another and adds the same adjustment to both channels
of the third. The source records at `800C5A10` hold unsigned channel
levels at offsets 4 and 6 and a signed note at offset 8. The setter at
`8002DE24` rejects indices outside 0 through 23 and sets flag 0x10
when it stores a note.

### Reusing a sound slot

`updateGameVoices` services timers and one delayed-sound queue entry
before key-on and the status scan. An entry with a saved voice waits
for state zero at that index. It can advance during pause. If allocation
fails, the delay still drops from zero to −1. On the next visit the
combination of −1 and voice 0xFF resets the write index to the read
index at 8002F38C–8002F3AC.

`restartGameSample` at 8002DBE0 takes a fixed voice directly. For pooled
samples it tests the sample byte alone in slots 12 through 23 before
searching for a vacancy. If both lookups fail it returns 0xFF without
initializing a voice. A restart replaces a pending key-off with
key-on. Scene code sees the release at 8002E5F8 later in the same frame.
A new occupant can hide it from the next queue, approach or radio check.

`updateApproachSound` tests for a new trigger before checking the old
slot. Leaving range keeps the trigger set. Seeing state zero clears
the trigger and slot for a later call. Failure leaves the trigger set
with index 0xFF, which skips the state check. Every untriggered call
in range draws a pitch offset, even if no sound starts. Selecting a
sample from 10 through 12 consumes one additional draw first.

### Gameplay voice scans and display timing

Stage setup at `8003278C` selects alternating 320 × 240 buffers
and `VSync(2)`. Loading uses the same buffers with `VSync(0)`.
The main loop calls `updateGameVoices` at `80026200` before scene
dispatch and reads the wait mode afterward. For a saved vertical
count of 100, `VSync(2)` waits for 101, then waits one tick beyond
the live count. If that count is already 102 the next target is
103. A missed deadline produces no extra voice scan.

Pause holds the eight scheduled sound timers. Per-voice key-off
timers still run and each pass reads all 24 envelopes. Key-on at
`8002E3D4` precedes the per-voice load at `800A1844`. In one stage 3
trace, cue 9 requested sample 128 in slot 13. The first scan saw the
software key mask set with a zero envelope. The next 95 saw a nonzero
envelope. Eight more with the mask set and a zero envelope expired
the key-off timer. The following scan found both clear
and released the slot before the radio script checked it. These
counts depend on timing. Voice scans can run while the flight
counter stands still.

## Position history and profile sampling

The ring at `800C79C8` is independent of the 64 delayed poses.
The writer at `800662B4` advances a byte index unless bit 29 of the
game flags is set. It wraps at 32 and writes the current slot even
when advancement is paused. Each 16-byte vector combines the object
position, a rotated offset and 32 times the velocity. The reader masks
its index with 31. The poses on either side occupy 24 bytes each.

Profile generation at `800C78F0` stores 38 jitter bytes per side for
four sides. The four profile choices start at `800C7990`, after an
eight-byte gap. Each sample consumes two random draws. Only the last
profile choice per side survives, but skipping the earlier draws would
change the subsequent random sequence.

If the last roll returns 32767 the profile index is four. At 8005A2C4
the resulting address is 208 bytes below the incoming stack pointer.
It aliases the first output row. Side zero reads each byte just before
writing its new width. Later sides can read those new widths.

The call through `drawStreamEntry` places this row 32 bytes lower than
the direct call does. At the observed switch, the entry row overlapped
32 bytes of the old shape and six of the old widths. An immediate
`LoadImage` also reached the row through `VSync`. The four stores at
direct offsets 0, 8, 12 and 16 included an HBlank sample at offset 0,
which also lands at entry offset 32. In a 554-call trace with two
seeded rolls, reusing just the previous widths failed on eleven calls.
The unseeded control had no side-zero roll of 32767.

## Controller interrupt startup

Boot and ACE3 each keep a 16-byte interrupt record followed by two
frame counters. The handler and poll callbacks occupy offsets 4 and 8.
Startup disables communication, replaces the priority-2 interrupt
record in a critical section, acknowledges the interrupt and enables
bit zero in the mask. It then resets both ports outside the critical
section, clears both counters and enables communication.

`PadEnableCom` returns the previous two-bit mask. Bit zero represents
the inverse of the first port's disable flag. Bit one represents the
second port's enable flag. Requesting the current mask leaves both
counters alone. On a change, each requested port gets a reset callback
if it has waited at least 150 frames, then its counter is cleared.

The ACE3 direct controller initializer assigns each port two internal
buffer pointers at offsets 0x3C and 0x40. Each points into its own
two-row array with a 35-byte stride. Two bytes of linker fill follow
each array. The boot command parser keeps its combination cursor
at `801CEDE8` and ACE3 keeps its own at `800C7C18`. Each pointer advances
as the parser appends actuator indices. The remaining 12 bytes before
the next known object in each program are still unassigned.

Both parsers accept three indices from the first combination reply. Boot
takes six more per continuation, starting at byte 2. ACE3 checks byte 2
for errors and takes five from byte 3. ACE3 also checks the cursor against
the end of the 128-byte information buffer before each write. When an
index changes, it stores the new value and requests another pass over
that combination. Boot advances without the comparison.

`resetDirectPadPort` returns immediately when the state byte at 0x49
is zero. Otherwise it clears the phase, callbacks, mode and capability
lists and sets all six mapping bytes to 255. The caller's data buffer
pointer at 0x30 survives the reset.

## Resident timers and object state

ACE3 has eight four-byte sound timers at `800C6550`. Allocation takes
the first entry whose signed count is -1. An update fires only on a
transition to zero. Starting at zero instead decrements to -1 without
playing the sound. A separate 32-entry queue starts at `800C6570`.
Reset sets both index bytes to zero and fills each entry with two
0xFF bytes and a signed -1. The reader and writer wrap with mask 31.
Enqueue writes the low eight bits of the sound ID and the signed
16-bit delay. It preserves the voice byte even when wrapping over
an occupied entry.

The reverb object at `800C65F0` models only the first 12 bytes used by
the game's mode and depth calls. Keep the later bytes separate.

The link records at `800C6D80`, object pointers at `800C6ED0`, flags at
`800C6FD0` and countdowns at `800C70D0` each have 64 entries. Link reset
marks the first entry specially. The update at `800458D0` starts at
index 2. When bit 2 is set it decrements a nonzero countdown, then
clears bit 2 and the object's 0x4000 flag once the count is zero.
Other operations visit only the first 32 slots.

## Resident paths and panel state

The loader at `8004D1AC` reads word offsets at 0x40 and 0x44.
The first points to 16 indices. Each selects a 32-byte step after
the 64-byte index list. The second points to four byte offsets
relative to the start of that second list. Both loops turn -1 into
a null pointer. A port must resolve the two lists separately.

At `800C6EA0`, the object update at `80045278` passes the base to
the rotation builder and reads three words at 0x20, 0x24 and 0x28.
The word at 0x2C is also accessed through `800C6ECC`. The separate
16-byte uppercase copy at `800C7150` does not append a terminator.

The panel at `800C7170` keeps its position on reset. Selection at
`800C7180` accepts a lower index or the first index after reset.
Equal indices leave both animation counters running. The cue record
at `800C7190` resets its voice and sound IDs to 255 and its countdown
to -1. The four-byte gaps following the spatial audio, panel and cue
records remain separate.

### Resident stream and drawing state

- At 8005860C the stream state takes 0xD8 bytes, followed by the payload rounded up to a multiple of four. The caller writes a 32-byte parameter block. The reader consumes the low byte of the mode word and three other words. Keep the eight trailing halfwords separate from the payload. In blocking mode 8005889C allows 121 unsuccessful polls, each with a frame wait. Timeout sets the byte at +0xA0 and returns the same value as success. Nonblocking mode polls once without a wait.
- 8005E2C0 allocates two HUD packet buffers of 0x424 bytes each. The final two sprites and two lines occupy the last 0x48 bytes. 8005E40C also advances an external cursor by this full size. In 80067088 each draw record saves the starting cursor and two intermediate cursors. The third helper returns the start for the next record.
- 800685C0 takes the first free bit in a 32-slot effect mask. Each slot spans 0xA4 bytes. The byte tables at +8, +0x48 and +0x88 track slot by owner, count by kind and count by owner. Owner -1 selects the slot's own position for both vector pointers. For other owners, bit 5 selects the second owner mask. The audio path reads the position of owner zero's slot. 80067144 appends active effects with nonzero display IDs and terminates the combined list with 0xFF. When both display bits are set the second overrides the first.
- 80067144 reads the effect pool pointer by absolute address. The allocators starting at 80068454 use GP-relative loads. Splitting there with the normal table at 800245C8 reproduces both forms. This is a working boundary for jpn1. The physical addresses and 32-bit pointer sizes are target details.

### Overlay 2 ground view and trail packets

The view at 80112DAC points to 0xA7C bytes on jpn1. The allocator at 801020C0 disables the projected timer with a signed value of -1. Each command is 16 bytes. Startup executes commands for frame -1. At 80105E20 the dispatcher consumes every command for the current frame, calls 80105D54, advances markers and then increments the frame. A callback can change the command cursor, so read it again before advancing.

The view holds 32 marker pointers at +0x9DC. Each marker takes 32 bytes. 80102FF0 moves state-2 markers with positive time remaining. Both components divide signed products by 4096 with truncation toward zero. For the ground shading at 8010417C each row has 258 four-bit cells and the low nibble holds the even cell. The packed index narrows to a signed halfword. Check the coordinate range before mapping it to host memory.

The eight selection pointers at +0xA5C come from successive four-byte allocations. 80102BFC uses offsets -4 and -8 from the current pointer for the previous two entries. The resident allocator at 80027410 advances by the request rounded up to four bytes. Preserve the order in one contiguous array on a host or explicitly index the previous entries.

The trail renderer at 80101AD4 wraps the geometry with two SetDrawMode packets. Each call to 80101514 links a 12-byte packet and returns the next free address. 80101E4C forwards the ending cursor even on the frame that clears the trail state. Preserve the packet length byte when linking the 24-bit GPU addresses.

## Resident archive and voice state

8002AE0C searches for BPH, SPH, BPB and SPB in that order through the four pointers at 800B0380. The strings themselves occur in reverse order. The four positions at 800C1368 and four byte sizes at 800C1378 use lookup order. The loader reads four sectors from each of the first two positions regardless of the recorded sizes. It converts the last two positions to base sectors for the game and stream entries. Preserve the pairing of each index with its data location two slots later. The stop command uses the zero mode byte at 800BCE70. Retry sets the location at 800BCE74 to minute zero, second two, sector zero, then supplies mode 0x80 from 800BCE71.

The drive reset at 8002B034 retains a pointer to the VSync sample at game state offset 0x20 and waits one VSync for each zero result. A negative result also ends the wait.

8002CBA4 forwards the signed halfword supplied by overlay 2 to 8002995C in the same argument register. The lookup uses bits 0 through 10 for the entry and bit 11 for the index. Preserve the entry address as a pointer on wider hosts. The stream queue at offset 8 uses 16 commands of 20 bytes each. Opcode 3 resets the stage but leaves the word at +0xC intact when reusing a slot.

8002E0D0 preserves signed levels in stereo. Mono takes both magnitudes before scaling their sum by the volume and shifting right nine bits. 8002E84C returns immediately for voice 255. For other voices it squares a clamped attenuation factor and copies the scaled first channel to both channels. Reproduce the R3000 variable shift with the low five count bits, 32-bit wrapping subtraction and arithmetic right shifts on a host.

## Overlay 2 media and ground loading

800F770C starts a mode-5 SPU capture and waits for transfer completion on every call. A zero capture result selects sample 100 of the requested CD channel. A nonzero result selects sample 0. Other channel numbers return the pointer sentinel 1. The meter at 800F77A4 takes separate captures for left and right, divides each sum of 100 absolute samples by 100 before averaging, and narrows to a signed halfword. Two channels filled with -32768 therefore give -32768.

The loader at 800FB6E8 indexes 60 signed halfword file IDs at 80111688. 800FB7F4 relocates the loaded bundle and installs entry 0 as the packed shade map and entry 2 as the view command stream. Retain 32-bit on-disc offsets until resolving them against the bundle base. 800F7994 passes two extra register arguments to 800ED0D4. The latter reads only the first argument, as also supplied by 80108334. Use one argument on a host.

800FC970 submits the selected input to the MDEC and starts output into one of ten buffers. Submission resets the timeout to 300. On an unsuccessful poll, a positive timeout decrements. At zero, the next miss sets the stop flag and still returns zero. A call that sees the stop flag on entry returns one without polling.

## Controller packets and resident text

After PadChkVsync succeeds, pollGamePads visits four slots per port. A header of 0x8000 selects four packets after the two-byte header. A direct connection supplies the first packet and the game writes 0xFFFF to the other three packet headers before decoding them. Each 26-byte sample stores the active-low button word inverted at +0xE and newly pressed buttons at +0x10. Device 0x12 sign-extends both motion bytes before accumulating them. A changed mode sets status 4 and requests a retry.

uploadTimAt copies each rectangle before overriding its origin. It sends the palette before the pixels. The unpositioned uploadTim sends pixels first. The positioned routine prints the first TIM word on an error, while uploadTim prints the address.

Overlay 2 installs archive entry 114 at 800FBA30. Item 7 expands to
0x3A814 bytes, larger than the 0x30000 temporary arena advance at
800ECDA8. `uploadTimList` at 8002722C opens each of the 366 TIMs from
its own offset-list pointer. The list bounds, SDK cursor and transfer
size serve different purposes.

TIM 114 occupies [0xC174, 0xC2E8) in the expanded list. After the
eight-byte header and 44-byte palette, its pixel block declares 314
bytes. `parseTimImage` truncates each block length to whole 32-bit
words, advancing the cursor to byte 364. The declared block ends at
byte 366. The rectangle at (849, 154) spans 14 halfwords across 11
rows. Starting at byte 64, `gpuUploadVramRect` sends 13 GP0 words
and four DMA blocks of 16 words, ending at byte 372. This uses the
entire item. Seventeen other images have a two-byte alignment gap.
All 366 rounded transfers fit within their directory entries.

queueTextAtf and queueTextf split a 512-byte formatted string at tabs and newlines. Tabs advance to the next four-character stop relative to the current segment. Newlines advance six pixels and reset x to the initial coordinate or 16 respectively. Only queueTextf updates the packed cursor at 800BCE68. The low halfword holds x. Port the o32 argument walk with a host variadic interface and enforce the buffer limit.

formatInteger emits digits backwards below 800C1350 and returns a pointer and length. The following object starts at 800C1350. The reserved span is 68 bytes and a full binary value uses 64. Precision zero suppresses all digits. The separate queueHex helper starts eight bytes into its local buffer. The known callers request eight digits. Its retail guard permits nine, which would write before the buffer. Bound that path to eight on a host.

## Controller calibration and feedback

Overlay 2 starts calibration with four highs at 136 and four lows at 128. The four-axis screen tracks extrema across frames. It checks axes 0 and 2 for lows below 64, then highs above 192, and repeats that sequence for axes 1 and 3. Confirmation saves each low, current sample and high while leaving the fourth byte of each record alone.

The drawing scratch area starts at mode offset 0x10A. Triangle and quad sources share the colour bytes at offset 0x10 within that area. Triangle coordinates need only halfword alignment. Avoid reading the unused fourth point as a word.

Each of the four axes has a low limit, center, high limit and dead zone. scalePadAxes clamps before centering. The endpoints of a two-sided axis map to -4096 and 4095. Both dead-zone boundaries map to zero. Some presets have a zero center, so a host must take the same conditional paths before dividing.

claimPadEffect scans six slots in order. It accepts the first expired slot or the first type no higher than the requested type. A later empty slot can go unused. mixPadEffects takes two independent maxima before applying decay, then decrements each active slot and clears its type on expiry. Type 161 contributes to both outputs.

mapPadInput runs after polling. It selects one of five profiles for
digital, analog and specialty devices. Each mapped axis uses a source
index from 0 through 3 or 0xFF for no input. Validate profile data before
indexing the four calibrated axes on a host. Button combinations can
defer an action until release or replace it with a hold action after
seven or ten samples. A direction repeats every four samples starting
at repeat count 24. Run these counters at the input tick rate.

Motor output uses a 32-tick bit pattern for the small motor. A missing
motor changes the other channel's intensity through averaging. The
disable path clears all six bytes. PadChkMtap checks the physical port
selected by the high nibble for ID 8 when the driver is active.

## Resident CD callbacks

The drive stores two result words at offset 0x28. The active request uses separate poll, completion and step callbacks at offsets 4, 8 and 12. Preserve the SDK byte-buffer interface and copy the two little-endian words on a host that cannot assume alignment.

The normal read path consumes a three-word sector header, then at most 512 payload words. Offset 0x14 counts remaining words and 0x18 advances in bytes. Even on an unexpected sector number the payload is consumed before the retry decision. The next start position becomes one past the observed sector. Error 3 denotes a first-sector mismatch and 4 a discontinuity.

In the streaming path state 0x20 installs the ready callback and issues command 0x1B. With data outstanding in state 0x40, flag 0x40000000 first latches 0x02000000. The next such step issues 0x1B and moves directly to 0x30. This preserves the callback and current position. State 0x30 arms the 300-tick timeout and returns to 0x40.

## Overlay 1 menu dispatch

The first index pair at offsets 0xC and 0xE selects a group and a step. Of eight group slots, 0, 5 and 7 are empty. Group 1 displays ranks. Group 3 uses a second pair at 0x4C and 0x4E to dispatch 20 pages. Group 4 uses the same pair with a separate 12-page table. Step counts vary by page. Resolve function addresses within overlay 1 before building host callback tables.

The rank screen scans IDs 1 through 55 except 19, 49 and 54. For each it takes the smallest nonzero rank from three records and uses 5 if all are empty. It emits 52 ordered bytes at menu offset 0x94. The caller displays them in slots 1 through 52. The exit path clears slots 1 through 55. Validate imported rank nibbles before indexing the six counters on a host. The game expects 0 through 5.

The highlight tile cycles every 120 ticks between RGB (200, 96, 24) and (229, 228, 222). Preserve signed division toward zero when interpolating. The group 3 difficulty page clamps the displayed choice locally and writes it back only on directional input. The new-file page in group 4 has its own tentative selection.

The menu arena rounds allocation and release sizes up to four bytes. Its cursor and last allocation are 32-bit addresses. There is no capacity or underflow check. A host should validate the extent and translate addresses relative to the arena base.

## Resident transitions, pause display and camera commands

The display's scene block holds the pending state and argument at offsets 0x70 and 0x74. `updateSceneTransition` honors bit 30 before bit 31, so two requests can span successive calls. Bit 29 on the scene controller commits a pending transition, resets the local tick and dispatches with the **previous** state and argument. Bit 29 on the global state instead freezes the tick and frame counter. Global bit 25 suppresses one counter increment and clears only on an unfrozen frame. Effects use the counter plus eight ticks per slot as an integer phase.

The pause and confirmation highlights move by 11 pixels per row. Each sprite occupies five 32-bit words including its length-four link. Keep the 24-bit packet address separate from host pointers. The exit prompt begins after tick 90 and reaches full intensity at 106. The two sprites use the global frame counter for their pulse.

`advanceStageEntry` increments a byte before taking the remainder modulo 37. Its record holds one file ID and two indices into separate file lists. Validate the indices independently before fetching files. Preserve the order of entries, including repeated index pairs.

Player initialization at 80032754 uses the second file selector at
context offset 0x38E. It copies 38 bytes from `playerAircraftIds` at
800234F8 before indexing the copy. Indices 0–30 map directly to aircraft
IDs. Indices 31–37 map to 4, 6, 16, 20, 22, 23 and 0 respectively.
The full copy includes index 37. Its use in gameplay is unconfirmed.
The result goes into the halfword at player offset 0x48.

The eight-byte camera command puts the mode in bits 8–9 and the slot in bits 10–15 of its first little-endian word. Mode zero forces slot zero. Mode three selects a slot but retains flags 0x2000. Zero signed parameters leave the corresponding settings unchanged. A range change takes priority over a scale-only update. The 24-byte pose command instead reads bits 8–13 as the slot. Decode these fields explicitly on hosts with different bitfield layouts. Shift the position words as unsigned values to retain the low 32 bits.

### Targeting inputs on flight, guidance and radio frames

[Flight](../src/ace3/scene_dispatch.c) supplies ammunition, the half-angle
and two range limits. It records a changed lock during replay recording.
Guidance and radio write only ammunition. Both pass the same six-word
layout to [updatePlayerTargeting](../src/ace3/target_selection.c), which
writes the camera and lock slots and reads the three unwritten inputs.
It takes the primary range if there is no target, the type is excluded or
the target has flag 0x400. Otherwise it takes the alternate range.

In Rev 1 both callers pass SP+0x10. The call delay slot writes ammunition.
The primary range at SP+0x18 is 104 bytes below the resident loop's stack
pointer. A previous presentation can leave a saved return address there.
The path through `presentGameFrame`, `PutDrawEnv`, `gpuSubmitCommand` and
`gpuArmTimeout` uses 24 + 32 + 40 + 24 bytes and saves RA at SP+16.
That gives 0x800A9F58, a negative signed range.

In 2,686 guidance and 185 radio samples, all selected ranges were negative.
The return address explains the value in 2,835 samples. The other 36 had
a positive alternate input, but none selected it. No positive selection
was observed. A negative limit excludes nonnegative distances from the
0x118 tracking bits on the next [range pass](../src/ace3/object_steps_runtime.c).
Stack contents depend on prior calls. Do not read uninitialized host memory
to reproduce this behavior.

## Overlay 1 memory-card setup

The menu allocates three 0x480-byte account slots and a working copy, plus six 0x180-byte preview records and one scratch record. The 0x80-byte index carries 0x990426 at offset 4 and the occupied-account mask at offset 8. Initialization leaves the checksum and bytes 10 and 11 untouched.
The word at offset 12 counts write attempts, including retries. The
write path updates it before opening the file, so a failed open can
change memory without writing a card block. The two card ports have separate status bytes. Account selection wraps over three positions and checks the mask on confirmation.

Each slot takes 20 halfwords starting at entry 11 from each of six pilot records, followed by a 24-byte field and a word. The initialization loop also clears 60 bytes at each of 0x202, 0x220, 0x23E and 0x25C. These ranges overlap and together clear through 0x297 inclusive. A host implementation that clears only four 30-byte arrays leaves 30 bytes untouched.

The 0x280-byte card header contains the two-block count, title, one shared palette at 0x60, space for three 128-byte icon frames at 0x80 and a final 128-byte record at 0x200. Validate the icon count and source offsets before unpacking the icon list. Retail expects at least one and at most three icons.

The save preview uses a mission byte to index 61 label pointers and a parallel unit lookup. Multiple entries share a label. Preserve those IDs and the original spellings. Validate mission, difficulty and control indices against their respective table lengths. The displayed time uses 30 steps per second and saturates at 999 hours, 59 minutes and 59 seconds.

## Resident stream, input and frame behavior

The stream ring selects a slot using the low four bits of the previous write index. Opcodes 2, 3 and 4 store a completion callback in the last word. For example, 80056A54 queues a music list with 80056A44 as its callback. The seven-way dispatcher calls the selected handler with the command, then checks the callback only if the handler returned nonzero. The callback receives the saved read result. Keep native pointers separate from the 20-byte console layout on a wider host.

Opcode 2 records the destination and returns the end address after advancing by the number of whole words in the decoded length. A multi-file request passes this address to the next enqueue and attaches the callback only to the final command. The read state machine advances only on a start result of 1. Its completion callback records a result and sets a separate flag. Result -2 retries from stage zero. Other completions clear the active ID to -1.

For input mode 9 the VRAM copy consumes six words only when the first input slot is nonzero. Its source is (576, 10 × (slot value − 1)), its size is 384 × 10, and its destination is (54, 214) or (54, 470). Keep the 24-bit ordering-table link separate from host addresses.

The resident frame update advances the blend counter even for an unrecognized blend mode when active and unblocked. Mode 1 scales remaining time by 1365 and mode 2 scales elapsed time by 4096 before integer division by duration. Callers must supply a nonzero duration for these modes.

The pitch and yaw conversion uses the sum of the absolute horizontal components to select a length calculation. Above 0xB000 it shifts both components right by four and restores the scale after the length call. At 0xB0000 and above it substitutes 0x100000. Preserve signed shifts and the half-turn yaw adjustment when folding pitch.

## Stage display and object links

The stage display uses 60 title pointers for 55 distinct title strings, including five in small data. Four additional pointers select the difficulty labels. Repeated title pointers are intentional. The title rule clamps its fade to 0–4096 and uses separate green intensities for the rule and the text.

Each non-space prompt glyph emits four 32-bit packet words. Spaces advance without writing a packet. The default advance is eight pixels, with nine for M and W, four for square brackets and three for colon and semicolon. A host renderer must preserve this spacing and use fixed-width packet words even on platforms where unsigned long is wider.

An object link has a parent and two child slots. The sentinel 255 denotes an empty link. Child zero can displace the second child of a full parent and the displaced child's parent link is cleared. The step update visits slots 2 through 31 and resets four selection bytes only when the step advance succeeds.

Local point transforms take a position immediately followed by the rotation angles. Build the matrix from those angles, rotate the local vector and add the position. The resident callers pass the position at byte 8 of the object record, with the angles at byte 24.

## Camera, messages and effect dispatch

`setPlayerCameraMode` ignores requests while mode bit 0x800 is set. Otherwise zero selects mode 1 and a nonzero request selects mode 2. Both views follow a subject. Holding 0x2000 starts the look angles from the selected target if its slot index is positive and its flags include 0x4000. Otherwise they start at zero. Analog pitch subtracts and yaw adds before the digital offsets. Pressing or releasing 0x100000 snaps the look and requests zero pose differences for this update.

For absolute angle error `d`, mode 1 steps by `(d >> 2) + 2` and mode 2 by `(d + 2) >> 2`. A one-unit error can persist in mode 2. Both handlers store rotation differences relative to the subject. Mode 2 also rotates the local camera offset using the subject and look rotations and shifts each result left six bits.

`updateCameraPose` tests the previous look for flag 0x200 before running the handler. A 0x4000 press then switches modes, keeping the updated look but clearing both offsets. The switch frame therefore uses the subject pose and records zero differences. The new handler runs on the next update.

The camera stores the final pose minus the entry pose in `delta` at
+0x9C. Position uses signed words. Rotation uses the low 16 bits of each
difference. A reset clears all six components and preserves the padding
in both vectors. On a host with wider pointers, access the field by name.

Stage effect 1 uses the position change to decide whether to draw.
Effects 2 and 4 subtract the rotation changes from the current angles
to reconstruct the previous orientation. They also shift the position
changes right by 8 and 9 bits respectively. Effect 2 subtracts a further
0x80 from Y.

Both callers of `aimCameraAtTarget` reuse the position as the output pose. Compute the target minus position before writing the three rotation halfwords at byte 16. Preserve the fourth position word. The terrain correction subtracts 0x84000 and the current Y coordinate from the sampled height and caps the result at zero.

Channel numbers must be below 32. A negative or inactive channel rejects the update. The previous message wraps from index 0 to 31 and retains its words at bytes 12 and 28. Object message dispatch selects a handler with bits 4 through 6 and reads the low nibble after the handler returns.

Velocity and position dispatch each accept indices 0 through 3. Coordinate dispatch accepts 0 through 20, including repeated callbacks. The eleven eight-byte presets between the first two tables are separate from both. The parameter copy reads 20 bytes at offset 0x7C of the source block and stops immediately before the effect allocation mask. The allocator rejects a set sign bit, then takes the first slot whose two corresponding mask bits are not both set and sets both. Keep the two halfword flags in their original little-endian order when translating packed word writes to the callback pool.

## Name entry, menu audio and stage selection

The two name-entry keyboard pages each contain 51 eight-byte records. Each record holds signed X and Y coordinates and a four-byte label. The renderer draws the first 50 records. Cursor positions 50 and 51 have separate input handling. Preserve the spaces at zero coordinates and use the selected page for both drawing and input.

Menu audio reads decoded CD samples with flag 5 and waits for the transfer. The reader returns a window starting at sample 100 when the read result is zero, otherwise at sample 0. The level calculation averages the absolute values of 100 samples per channel. Only channels 0 and 1 return usable pointers.

`uploadMenuTimList` passes the count twice, once in the list and once as a separate argument ignored by the resident relocation routine. It reuses a 64 KiB scratch buffer for compressed entries and waits for drawing to finish after each upload. The palette path preserves eight words from the TIM at byte 20 and fills the replacement buffer with 0xCE73CE73 before uploading a 16 by 8 rectangle. Preserve the buffer lifetime through DrawSync.

Overlay 2 uses four entries per page. The row uploader clears all four flags
at offset 0x35 in the menu flag record, then sets each loaded row to 2.
Rows start at VRAM (960, 340) with a vertical step of 18. For a partial
last page only the remainder is uploaded. An exact multiple of four leaves
no rows to upload at the next page index.
The selection index is four times the page plus the row. Selection resets the disc check step and stores the selected entry before advancing the page state byte. The 60 stage masks accept disc 1, disc 2 or either disc (3). Four callbacks share the check state. The following 0xFFFF word is outside that table.

## Weapon dispatch and replay state

The initializer at `8006CE70` selects an aircraft record from the input object's ID at +0x48. It writes motion and weapon state for the first active object. The two twelve-byte timer banks start clear. The primary capacity is the smaller of the signed halfword at record +0x7C and the entry selected by context +0x3AA. The game assumes a valid index into the 14 entries. The word at record +0x84 also feeds a halfword on the player. Difficulty 2 and above overrides both copies with 30.

Gun and weapon indices start at one. Both dispatch tables have a null entry at zero, and weapon slots 1 and 12 share a handler. The weapon handler receives the timer pointer. Gun 5 starts a 32-tick cooldown and repeats its projectile call on even cooldown values from 32 through 18. Those repeats skip the initial sound and event calls.

In `updatePlayerDamageContactAndWeapons`, both banks tick before the firing
check. Only flag 0x08 enables the gun countdown and input dispatch. A weapon
timer of one can therefore expire and be reused in the same call.
`countFreeAndArmFirstWeaponSlot` returns the number of free slots **before**
reservation. With two free slots and a nonzero delay it returns two and
arms one. A zero delay leaves the bytes unchanged, so the final scan gives
the free count that the caller subtracts from capacity to get occupancy.

Slots 1 and 12 call `fireStandardPlayerMissile`. It reserves a timer with
0x96 and spends one round before `buildPlayerWeaponLaunchPose` selects
one of two offsets using the remaining count's low bit. A failed allocation
leaves both the timer and the reduced count in place.

Replay mode selection combines global bit 0x10 with the active target flag. With the bit clear it picks from six ordinary or two targeted entries. With the bit set it picks from three alternate entries or uses a single fixed targeted entry. Automatic selection wraps after 32 picks. Kind 1 applies a second pose transform. The orbit step uses half the duration as an integer divisor. Nonpositive durations loop after 450 frames. A positive duration of one would give a zero divisor and needs a caller check before porting.

After object setup, `initReplayRing` allocates 0x2054 bytes of state.
It reserves 0x8000 bytes from the remaining arena and allocates the rest
for the ring. Both cursors start at the base. The end marker sits 16
words before the whole-word limit. Only the first word of each of 64
records is cleared. The original assumes enough space for both the
reserve and that margin. Check capacity before pointer arithmetic on a host.

The replay message ring counts words and consumes whole packets, so a read can exceed its requested budget. A header equal to 1 decrements the marker count. A reservation returns the previous write position even when the next one wraps to the start. The wrap check can consume packets without testing the marker count. Keep the signed address ordering and the space beyond the logical end when moving this to host memory. Restoration copies eight words per slot from 64 saved records at offset 0x1850.

## Flight instruments and tracked sound

The compass ring projects one initial point, then visits 32 angles in steps of 0x200. Each step advances the previous point, including when the projection flag is negative. A rejected point skips both the line and the label request. The initial height divides by four with truncation toward zero. The label routine uses a signed right shift instead. Keep the distinction for negative pitch. The three separate horizontal segments at Y 120 use half intensity.

The flight HUD draws into the current one of two packet buffers. The first group links two translucent quads to the first of five sprites. Its altitude input sums the position Y, stage offset and 0x42000. The count, mark total and dim count occupy consecutive words at offsets 0x10 through 0x18 of the HUD input.

The sound slot origin occupies 16 bytes at 800C6620. Initialization clears the three coordinates. The update at 80030528 copies all four words, including the vector padding. The tracked slots start at 800C6630.

## Particle launches and camera offsets

The particle queue at 800BD080 (pointer) holds eight requests. Both launch routines scan four 32-bit occupancy words in order and reserve the lowest clear bit before returning 1. A full queue or pool returns 0 without reserving anything. Kind zero is the default. The queue stores pointers to the pose and velocity, so keep them live until 8006B110 drains the requests. Draining clears the request count. Expiration releases slots separately. On a wider host, distinguish the two native pointers from the 16-byte console request layout.

The camera adjustment at 8006CB44 runs when either low camera flag is set.
The low three bits of frameCounter select a row in each table. Mode 0
uses cameraZeroOffsets. Mode 1 adds cameraBonusOffsets first, then uses
cameraNonzeroOffsets like every other nonzero mode. Each addition updates
both signed XY pairs, the draw origin at 0x28C and the center at 0x290.
Keep the low 16 bits of each sum. Only after all additions, clamp each
signed component to a maximum of six. Negative values remain negative.

Effect callbacks at 80089C40 and 80089CD8 run every eighth tick and alternate phase on bit 3. The distance check applies only on the path through 80083CA4. The direct position dispatcher skips it.

## Replay messages and menu records

The wide channels store 32 messages of 64 bytes each. Updating the last message wraps at index 31 and preserves the last word of each 16-byte group. A tick ages every pending entry, advances the tail by at most one when its countdown becomes negative and clears the channel bit once the tail catches the head.

The narrow channels store 32 pairs of endpoints. The producer at
0x8007CC6C refuses to append when the ring is full. At 0x8007CFA4,
drawNarrowChannelTrails filters the midpoints and uses 24 scratchpad
bytes per retained pair, up to 768 bytes. It expands the visibility and
near masks by one neighbour before connecting adjacent pairs. A distant
segment takes two shaded lines (10 packet words). A near segment takes
four shaded quads (36 words). The first row supplies the ordering depth.
A port can skip the scratchpad reads for an empty strip. With fewer than
two retained pairs the loop emits no packets.

A position effect reserves three words. Each signed coordinate occupies the high 20 bits of a word. The first word has length 3 and class 3, and the second holds the selector in its low byte. Preserve the remaining low bits for the caller. A port should pack these words explicitly in little-endian order.

For selector 6, `emitPositionEffect` records the type in word 1 bits 8–11 and the phase in word 2 bits 4–11. Live dispatch receives the full phase. Replay uses only its low byte. Type 0 emits every 16 ticks and consumes one random draw only every 128 ticks. Type 1 emits every four ticks.

The five-word record extends the four-word position and velocity layout. The mode is byte 3. Mode 0 joins the two 12-bit fields of word 4 at bit positions 0 and 16. Mode 1 uses the low field as a shift before adding the position to the decoded velocity. The writer at `800830DC` uses 0 or 4. Preserve 32-bit wraparound and mask variable shifts to five bits when handling arbitrary records on a host. The high field and header byte 2 accompany the endpoints.

The overhead replay reaches its maximum height adjustment after one quarter of its duration. The offset replay clamps its counter at the duration. With a nonpositive duration, these modes use 150 and 60 ticks respectively and do not report completion.

Overlay 1 selects a 16-entry ordering table and its packet buffer using the same frame index. The drawing-area command consumes 20 bytes and emits a 12-byte packet. The save block at context offset 0x95C contains 80 two-bit values at block offset 0x3EC. Card I/O packs four values per byte. The menu record reset clears all 80, while the separate initialization loop at startup clears only 60.

## Terrain casts and screen buffers

`castTerrainAcrossCells` shifts the endpoints into whole units separately.
`buildTerrainCastRecords` (0x80098DBC) projects the clipped line onto
a grid of 2,048-unit cells. It stores corner signs in scratch memory
at `32 * x + z`. Each bit in a row mask selects a cell whose four signs
differ or are all zero. This includes contact along an edge or at a corner.
The producer visits Z rows in order, then X within a row. It folds
out-of-range indices into the outer eight cells for the map lookup only.
Translations use the original cell position. A zero model index emits
no record.

The caller’s 0x240-byte array holds 48 twelve-byte records including
the terminator.
A populated record contains three signed halfword translations at +0,
+2 and +4 and a model word at +8. The fourth halfword is unused here.
`castTerrainRecords` stops on bit 21 before selecting a model from the
low nine bits. The array size describes the caller’s storage. It does
not establish a bound on every path through the producer.

`castTerrainAtStart` queries only the starting cell. Each horizontal axis indexes a 256-cell grid using the signed coordinate shifted right 23 bits plus 128. Out-of-range indices repeat the first or last eight cells using the low three bits. Only the low nine bits of the grid entry select the model. A zero index copies the three starting coordinates to the result and returns 0x7FFFFFFF.

`castTerrainCell` and `castTerrainAtStart` pass a 12-byte translation and model record followed by a record with bit 21 set in its ID. The ray direction is the endpoint difference shifted right 12 bits. Negate the initial height before shifting as well. Rounding each input first changes results near cell boundaries. See the [crossing cast](flight.md#player-terrain-contact-and-ground-height) for the path that rounds inputs separately. The intersection routine uses caller-provided scratch space and returns relative coordinates, which the wrappers translate back to world space.

`drawLetterbox` emits 13 words for a positive amount. Ordering-table slot 0xFFF narrows the draw area. Slot 1 restores the full page and draws the two black bars. At full strength these occupy 32 lines at the top and 48 at the bottom. Preserve the length byte when updating a 24-bit link.

Overlay 2 splits one 256-byte allocation into two arrays of 32 guest addresses. A separate table at context offset 0x250 requests only four bytes at 0x800FC31C. The loop at 0x800FC338 stores 64 addresses of consecutive 28-byte allocations there. With the word-aligned bump allocator, slots 1 through 63 overlap exactly the first nine blocks. Slot 8 is later overwritten with menu data. Model this alias within a bounded guest arena until its lifetime is understood. A host array of one pointer cannot safely reproduce these writes.

## Radar markers and overlay drawing

At 8003D08C the radar writes five words at scratchpad address 0x1F800100.
The first two are world X and Z in whole units. The next two are sine and
cosine scaled by 4096. The final word holds the sign-extended yaw. The
wing lines at 8003E274 read its low halfword and wrap their angle to 14
bits. A host implementation needs storage for all five words.

Both radar lists use 12-byte records. The 64 object slots include a distance at offset 8. The 32 secondary slots share the sprite fields in the first eight bytes. Bit 0 enables emission, bit 3 selects the small marker and bit 4 supplies brightness from the lock byte. Bit 2 dims the marker to one eighth when bit 1 of the frame word at context offset 0xC is set.

The radar packet buffer has 64 initialized sprites starting at offset 0x18. Each visible contact consumes one sprite, centered by subtracting half its width and height. The emitter has no capacity check. The input array sizes alone do not establish how many markers can be visible together. Check the live count before sizing host buffers.

The heading arrow rotates three points by the difference between object and view yaw in 14-bit angle units. It emits two green line segments with a shared tip. The two callers of the radar style setup at 0x8004ECC4 ignore its return register. Treat it as a side effect on the record in a port.

Overlay 2 uses a 16-byte gray tile in drawMenuTile. Its ordering-table slot is the signed layer plus nine words from the base. The final argument controls semitransparency.

### Axis calibration and line transparency

Overlay 2 calls `updateAxisCalibration` (800D91FC) from 800DA46C in mode 1.
The signed halfword at input +0x64 is the second axis. With input bit
0x40 set, step 0 accepts a sample above 144 and step 1 accepts one below
112. Step 2 accepts any sample. It saves the low endpoint, the low byte
of the current sample and the high endpoint at +0x310 through +0x312.
The display scales the distance from 128 by 70/128, truncating toward
zero. It draws opposite deflections on the right.

The handler emits twenty gray `LINE_F2` packets, four shaded quads and
two triangular pointers. The packet cursor advances by 520 bytes.
Each `emitMenuLinePair` (800F6E68) draws the same RGB (128, 128, 128)
twice, adding one to both Y coordinates for the second line.

In the original 80-byte frame, the caller writes RGB at +0x18 through
+0x1A and leaves +0x1B unwritten. `emitMenuLinePacket` reads this byte
at 800F6DC0. Zero selects command 0x40 and any nonzero value selects
0x42. The zero at menu +0x11D controls only the polygons. Controlled
calls with both initial stack states confirm the change on all twenty
lines.

In two menu traces using emulated neGcon packets, the byte at
`801FFF33` was the high byte of the HBlank counter sampled by
`VSync` and stored at `800A20C4`. The word was 6 or 7 at all 159
handler entries.
The second trace captured all 1,480 line commands as 0x40. Other
stack histories can differ. A host must initialize the flag.

The third sample need not fall between the endpoints. With high
194 and low 58, centers 242 and 20 both survived into the next
update, leaving the dead zone at 32. `scalePadAxes` clamps the raw
sample to the endpoints before subtracting the center. It divides
only after the sample exceeds the dead zone on the chosen side.
These two profiles give one-sided responses in opposite directions.

### Overlay scene drawing and the renderer argument

`drawOverlayScene` (800E67AC) selects the active draw environment
from the resident frame array at 800BCE58. It stores the drawing
offsets at camera +0x294 and the center at +0x298. It links a 12-byte
offset packet at slot 1, calls the renderer, then reloads the camera
and links a center packet at slot 4095 using the returned cursor.

At 800E68CC the full horizontal center remains in a3, even though
the stored center is a signed halfword. The resident renderer copies
a3 into s2 at 80068354 and stores zero through it at 80068374.
The cast records the observed register value. It does not establish
that the coordinate is a valid address or that the original caller
explicitly provided a fourth argument. The resident caller at
`drawStageObjectModels` supplies a work array there.

Controlled calls confirmed the register contents. No direct call
or literal pointer to 800E67AC was found in the resident and overlay 2
images. A review of 33 indirect calls, 25 switches and both preview
setups found no route either. Both previews use `drawPreviewObjects`.
Normal gameplay reachability remains unresolved. Never use
the coordinate as a host pointer.

### Stream display and menu timing

The queue holds a completion callback. markStreamComplete sets the completion byte regardless of the status argument. A display transition of one toggles the buffer selector and increments a 16-bit counter. Other nonzero transitions clear both and select entry drawing. Both paths restart the display clock.

The normal path draws a fade on ordering-table slot 3 from tick 30 through 210 inclusive. The shade drops from 4096 to zero in steps of 64, stays zero through tick 146 and returns to 4096 at tick 210. Preserve the packet cursor returned by each draw. The menu clears five slots and submits from slot 4 on unfinished frames. Full restoration uploads the 320 by 16 strip and a 256 by 284 texture. Menu restoration uploads only the strip.

Overlay 2 keeps the 12-byte picture request in the view at offset 0x169C. The queue retains its address. Keep that storage alive through consumption. The menu timer scales the remainder of a 30 Hz counter to hundredths with integer division. A disabled fraction prints zero. If the stored seconds trail the counter, the display substitutes a value from func_800ADD48 instead.

### Shared text and menu labels

The pointer tables below are reconstructed in C. Their strings come
from the disc. Count a string once per stored address within
its program, even when several slots use it. Identical text at two
addresses occupies separate storage. The byte counts below include the
terminating zero of each string. The alignment column counts trailing
zero bytes separately.

| Program | Directory | Non-null pointers | Strings | Bytes through terminators | Alignment |
|---|---|---:|---:|---:|---:|
| Resident | `displayMessages` | 104 | 63 | 530 | 106 |
| Overlay 2 | Record missions and groups | 67 | 65 | 882 | 110 |
| Overlay 2 | Save missions, factions and difficulties | 73 | 69 | 909 | 119 |
| Overlay 2 | `soundTrackNames` | 33 | 33 | 350 | 58 |
| Overlay 2 | `statPanelLines` | 111 | 63 | 557 | 95 |
| Overlay 2 | `menuBgNames` | 40 | 40 | 280 | 39 |
| Overlay 2 | Debrief rating format | 0 | 1 | 19 | 0 |
| Overlay 4 | `consoleLines` | 16 | 16 | 223 | 21 |
| Overlay 4 | `purgeNames` | 332 | 320 | 4,504 | 484 |
| **Total** | | **776** | **670** | **8,254** | **1,032** |

The 52 display records contain two text pointers apiece, including
the second slot of a single-line record. The last of the 333 purge
slots is null. In overlay 2 the call at 800F6C04 passes the start of
`debriefTextPool` to `printOverlayQuadText`. The background directory visits the
following 40 identifiers in reverse address order. The bytes at
800CD243 and 800CD383 are nonzero and fall outside the counts above.

Of these 9,286 bytes, 8,967 are display resources. The 319 bytes in the
background directory remain unclassified. Its 40 slots follow the order of
the first 40 resident mission music list heads. On the first occurrence
of each stream ID, all 32 codes agree with the corresponding sample
player entries. Eight slots repeat earlier stream IDs. No display or
lookup consumer of this directory has been identified.

Overlay 4 stores 34 codes separately, with pointers visiting eight-byte
slots in descending address order. The sample player passes the playing
label to `queueTextf` at 800CDD90. The ordinary console entry points at
800CED74 and 800CEEFC have no known path into that player.

The [asset inventory](../config/jpn1/assets.tsv) also covers 3,198 bytes
of other display text, including prompts, score labels, card captions,
debrief labels, sample codes and console suffixes. The 48 debrief unit
pointers and five target pointers name 48 distinct slots. For the file
difficulty, model ID and reboot labels the inventory ends at the
terminator. Seven nonzero bytes after those labels remain unclassified.

The resident stage directory has 60 entries for 55 titles. Five short
titles occupy small data at 800BCBE4, followed by the blinking marker
at 800BCC0C. The other 50 start at 80023638. In overlay 1 the save screen
looks up 61 missions, six units, four difficulty levels and two control
settings. Mission slots 19, 49 and 60 share a label. The control settings
reuse the first two difficulty labels. The 61 mission-to-unit indices
remain separate from these 73 pointers.

The account editor in overlay 1 presents the initial name stored at
800CC4BC. The overlay 2 save menu initializes a separate copy at 800CCD6C.
Overlay 4 has a fallback at 800CD6FC for an empty
console name. Each copy uses five bytes including the terminator. The
remaining three bytes of each aligned slot stay outside the copy.
The account options, autopilot prompts and sample player status labels
also come from the disc. The keyboard entries define input mappings and
the format strings control argument consumption.

The 39 text ranges receive no matched data credit. The report counts
the C pointer tables independently. The title menu difficulty label at
800CC004 occupies a five-byte object. Three bytes of linker fill before
the next object at 800CC00C belong to neither object.

### Picture catalog and briefing pages

The menu, viewer and a third block at 80111C10 have identical
1560-byte catalogs. They retain separate storage. The menu reads
the icon at byte 5 from the copy beginning at 80109D90. The viewer
reads the same field in its own copy. No reader has been identified
for the third copy. The tables describe resources and contain no
image payloads.

The save menu has its own pointers to mission text. Mission indices
19, 49 and 60 share a label. They map to the same faction index, 5.
The two-entry difficulty table reuses the first two pointers of the
four-entry table. A host should resolve the pointers against the
save menu string pool independently of the record viewer.

Overlay 2 reads 176 eight-byte records at 8010B400. The first two
halfwords are the file and resource IDs. Byte 6 selects the category.
Only records 8 through 25 use category 10. The viewer uses the record
index to unlock details but subtracts eight before fetching the byte
for context offset 0x3A8 from 8010B368. The two trailing zero bytes
are outside that selection range. Validate both the record index and
the category before a host lookup.

The list cursor at viewer offset 0x189C points to a four-byte entry.
The viewer reads its first signed halfword as the picture index.
At 800F2820 the game rewinds the allocation cursor to the start of the
viewer before reading the count and current entry. A host must keep
those values available through selection, even with immediate memory
reclamation.

The briefing viewer searches six file IDs at 8010B37C. A failed lookup
returns the same index as the first file. Each 20-byte row at 8010B388
gives a page count and two arrow values per page. The first five files
use two pages each. File 400 uses eight pages and belongs to record 68,
the sole category 11 entry. Preserve zero resource IDs and the repeated
resource ID 0x19CD when indexing by picture.

The single-picture entry at 800F0DC4 points both list cursors to
the selected halfword at +0x124. Both category lookups write +0x1C,
unlike the list viewer which writes the first result at +0x28.
The first helper at 800F0144 returns one for categories 3 through 10
and zero for the other unsigned byte values, including 11. Its three
callers load unsigned bytes. Negative inputs leave the return register
untouched and are outside this contract. The second lookup replaces
the first result with action 17 for category 11.

Once record 68 is available, selecting it in the single viewer takes
steps 0, 4, 5 and 6 into step 7. File 400 skips the introductory audio.
Step 7 still checks ramp 3. When it is idle, 800F199C loads the category
and 800F19A0 calls the ramp selector. The list and stage viewers share
the same handlers for steps 4 through 8.

The selector at 800F0174 resets ramps 1 through 5 before checking the
category. Its jump table covers 0 through 10. Category 11 takes the
unsigned range check at 800F01E8 straight to the return with zero in
`v0`. The delay slot at 800F19C0 saves that zero at +0x16AC as the
caller starts ramp 1. It skips the extra ramp and advances to step 8.
Action 17 stays in the draw slot field at +0x1C.

### Sight projection

The first projection of (0, 0, 256) supplies the center and signed depth for all four sight corners. A nonpositive depth suppresses the corners regardless of the radar range in the adjacent word. A nonzero pitch or yaw offset triggers a second projection with negated offsets. Its depth gates two short lines independently. Preserve the first center and depth across that second projection.

### CD commands and stream playback

resetCdCommand clears both callbacks, the request flags, its callback and status, and the channel busy mask. It issues a command only after CdSync reports 2. Modes zero and one choose commands 9 and 7 respectively. Other modes choose 8. tryCdStandby requires the status bit 0x10 clear, a phase of one or two and both state words equal to two. It clears those words only after command 7 succeeds.

The slot query checks for pending work and excludes the priority command. When a channel has a valid slot, the two optional outputs are full words. The first receives the word at offset 4. The second receives the sign-extended halfword at offset 2.

Stream opcode 4 clears flag 0x1000 unless the ID also has that bit. It waits for a successful submission before advancing. The callback result -2 restarts submission. Any other completion clears the active ID to -1 and finishes the command.

### Voice defaults

Each 20-byte game voice keeps a second stereo pair and note. Initialization copies the sample settings into both sets. Restoration copies the initial settings back and sets flag 0x10 without clearing other flags. Both operations return immediately on index 255. The caller must keep other indices within the 24 slots.

### Overlay 2 stage lists and map target

The 60 records at 0x80111784 each contain a group, a count and seven entry IDs. The flag writer falls back to record zero for an out-of-range stage. Record 55 stores ID 22 with count zero. Preserve the stored ID for indexed readers and ignore it when iterating by count.

The map target advances in X and Z while ticks remain. Its signed sine and cosine products divide by 4096 with truncation toward zero. An arithmetic right shift alone would round negative fractions differently.

### Effect phases and delayed updates

dispatchEffectPhases takes a snapshot of the 32 active bits at entry. Changes to that mask during a handler do not change which slots it visits on this pass. For phases 0 through 2 the index comes from the corresponding byte at offset 5, 6 or 7 in the 0xA4-byte record. Each phase has five handlers. Other phases call the empty handler. The dispatcher increments the halfword at offset 0xA after each call, so a handler that writes -1 leaves zero for the next pass.

The separate delay pool has 32 slots of 12 bytes. tickDelayedEffects decrements the signed halfword countdown before testing for expiry. It frees an expired slot even when the target fails the 0x4200 flag check or shares a filter bit in 0x1C0. The target index uses six bits. The value ORed into the target at offset 0x54 is the zero-extended halfword at slot offset 2, independent of the countdown.

### Picture script dispatch and rectangle count

Overlay 2 uses 13 handlers at 0x8010B980. The dispatcher advances past the command and time halfwords before invoking each due handler. Opcode zero executes its handler and stops the loop. initPictureList allocates 0x18A0 bytes and positions its current entry after the count word and the selected number of entries.

The viewer relocates four parts. Entries zero and two are the
script and texture headers. Entry one is the base for each glyph
step's pair list. Entry three is the base for each texture's pixels.
These target pointers are 32 bits. Preserve the distinction between
the two bases on the host.

Opcode 12 at 0x800EDAD4 supplies five arguments at the call at 0x800EDBB4. The callee at 0x800EC6B4 reads a sixth word from the caller's stack at offset 0x14 and forwards it to 0x800EC4EC as a rectangle count. The other caller at 0x800EDDD0 supplies that word. The opcode handler does not initialize it. The command table alone does not establish whether a script uses opcode 12. Confirm reachability and the intended count before translating this path to a host renderer.

### Stream cancellation and ring release

At 0x8002C6A8 the priority request replaces every queued opcode with zero. It leaves both queue indices intact. The request at 0x8002C71C clears only opcodes 3 and 4, from the first index through the last inclusive, wrapping each index modulo 16.

The ring release at 0x8002BBE0 reads the count from byte 2 of the first header and advances by the configured number of header words. Each header in state 2 becomes free immediately. If a later state is wrong, earlier releases stand. The error path logs the original and failing headers, pauses the drive, stops callbacks and returns 1. The PS1 diagnostics pass pointers as 32-bit hexadecimal arguments. Adapt that formatting for a wider host.

### Voice pairs and stage defaults

mixVoicePair uses a signed 16-bit offset. Both endpoints of the interval from -0x400 through 0x400 use the sine table. Beyond the interval one voice receives zero volume. The destination's previous channel signs influence which new channel is negated.

Overlay 2 stores 37 records of 12 bytes at 0x80111A54. defaultStageOption maps out-of-range entry indices to record zero and searches all four slots for the first default ID. The counts limit flag updates separately. For list B, stage 13 selects index zero and stages 14, 28, 29, 43 and 44 select the count itself. The option reader maps that extra index to ID 7 before the list-mode adjustment.

### Turn and approach

Action 51 at 0x8004A0C0 turns by at most 0x40 per tick in a 14-bit circle. The turn phase advances only if the difference was already zero before the update. Movement adds the scaled sine and cosine before comparing the signed position differences shifted right by 12. Both absolute differences must be below five to snap to the target. The next tick marks completion.

### Overlay 2 segment transforms and menu timing

The six functions at 0x8010AEAC operate on a scratch cursor. Slot 4 applies the squared fraction of the span remaining. Before the start it rejects the draw, at the start it applies the whole offset, and from the end onward it accepts without moving the cursor. Status 0 rejects and status 2 accepts before testing the span. Preserve signed division toward zero and 32-bit product behavior.

Menu record 5 uses the timer at 0x1A4 in the overlay state. The first sound test compares against 43, using the constant loaded in the branch delay slot. The later test compares against 33. On the transition to phase 1 the handler also sets record 7's velocity to -44.

Page 18 uses three steps at 0x8010B300. A stage mask of 3 or a drive status of 3 accepts either disc, after the check for status zero. For a mismatch, the prompt uses the previous byte at offset 0x18 before the handler stores the halfword 31 at that offset and advances the step. The resident status query maps 5 to -1.

The turn, menu record and disc handlers use integer signatures to reproduce branch scheduling. The callers discard the result. A host port should use void callbacks throughout those paths and avoid pointer truncation in the menu record and segment lookups.

### Action 17 and heading oscillation

On each active step the object copies its target position. Above 0x2000 it adds a signed displacement along its own heading. Both components use the same sine amplitude, with the clock shifted by seven and wrapped to a 14-bit angle. Below 0x200 it calls the resident helper on the first slot. Both thresholds are strict.

### Overlay 2 debrief replay

The trail pass uses sample `time / 4` as its center. The caller must
supply a valid center index in the 450-entry path before drawing. The
segment loop checks the recorded sample count only after reading that
center. It connects up to 40 samples to their predecessors. Brightness
starts at 128 and drops by two per segment. A draw-mode packet follows
the lines in memory even when the loop draws nothing. Prepending it to
the ordering table makes it execute before the lines.

The replay starts at context offset 0x3B8. The range from +0x0C to +0x38F fits 450 coordinate pairs. The renderer at 0x800F5388 selects a pair by dividing replay time by four. The 64 eight-byte events at +0x390 end at context offset 0x948. Each due event activates the marker at the same index. Even an unknown ID advances the cursor. The caller draws the lists immediately after stepping events and ignores the return value, which reports whether events remained on entry.

The marker pass stops at the first inactive slot or after 64 markers.
Each marker queues a draw mode, six semitransparent lines forming an X
and a second draw mode. The center follows the current path sample at
(83, 192), with the vertical difference inverted and doubled. Colors
0 through 4 select white, blue, black, yellow and red. Preserve the byte
truncation between strokes. A full channel takes the values 255, 255,
254, 127, 127 and 254 in submission order.

The mission recorder seeds the first coordinate pair without advancing
the sample count. It then samples every 120 ticks while fewer than 450
pairs have been written. Coordinates saturate at 0 and 255. Each
accepted event stores the frame count divided by 30 and the originating
object slot. The recorder writes the ID before checking eligibility.
A host implementation must check capacity before that first write,
even for an event that might be rejected.

Mission command 0x4A sets the rank mode, two score thresholds and
the penalty limit. Command 0x4C sets the mode and two unsigned
halfword thresholds. Each command leaves the other thresholds intact.

| Mode | Rank rule |
|---|---|
| 0 | Return 4. |
| 1 | Return 3 if the color-3 penalty count plus the second goal count exceeds the limit. Otherwise the player and opponent scores are added. Below the rank-2 threshold gives 3, below the rank-1 threshold gives 2, and the rest gives 1. |
| 2 | Compare elapsed frames against the two thresholds in order. Strictly below the first gives 1, strictly below the second gives 2, and the rest gives 3. |
| 4 | Compare points against the same fields. At least the first gives 1, at least the second gives 2, and the rest gives 3. |
| 255 | Return 5. |

For other mode bytes the branch at 80054E7C reaches the return at
80054EB4 with 4 in `v0`. The C source falls off the end on this path.
A native implementation must return 4 explicitly. The event recorder
increments the color-3 penalty counter only when the low six source bits
are clear. Events for object type 0x2D have a separate counter that
increments even when the first three events are skipped.

For time-based ranks the game compares the full signed frame counter
against two thresholds. It then saves only the low 16 bits at replay
offset +2. The debrief timer reads that value unsigned, while the
mission tally reads it signed. Preserve both interpretations and the
little-endian order on a host.

IDs 0 through 47 and 0x70 through 0x74 use separate eight-row lists and distinct sounds. Rows accumulate by ID, so two IDs sharing one of the 48 font strings can produce separate rows. Preserve the font punctuation and the five shared pointers. A host loader should check the event count, coordinate indices and distinct IDs per list before replay. The original assumes those bounds. The two mode thresholds are 15 and 3599 ticks.

### Debrief path length

In stages 1 through 3 the mission clock counts unpaused scene 4
updates. Goals run before the increment. The timeout test at
`80037498` runs afterward. For a 27,000-tick limit the last winning
goal check is at 26,998, giving 26,999 counted ticks. In stages 1 and 2
the first goal can open another phase through pre-increment clocks
5,400 and 7,200. The script ceilings are 32,400 and 34,200 ticks.
Stage 3 checks for timed exits before incrementing at 2,700, 9,000
and 6,900, for a ceiling of 18,603 ticks. Radio and fade waits in scene 8 add no mission ticks.

Without early dismissal the overlay draws the final whole second.
Its last center index is the saved unsigned tick count divided by
120, rounded down. Sampling starts at local tick zero of each combat
phase. When every phase length is a multiple of 120 the last center
can equal the number of recorded pairs. Only the trail segment
endpoints check this count. None of these three success routes reaches
index 450. At a supplied duration of 54,000 ticks the original center
lookup would read the first event's ID and color at replay offset
0x390. A native reader must check the index before accessing a pair.

### Tracked slot initialization

The two callers of 0x8002F500 request two slots and ignore the return register. The first slot gets channels 6 through 8 and the second gets 9 through 11. Initialization writes 0xFF into all unused channel entries without resetting the unused slot records. The target signature keeps the original scheduling. Use a void initializer and check the count against the four-slot capacity on a host.

### Overlay 2 menu selection and details

The three callbacks at 0x80109884 dispatch on the phase at +0x1C4. The secondary dispatch uses +0x1C6 immediately afterward. Bit 0x10 at context offset 0x96C restricts navigation to two choices instead of four. Confirmation runs before navigation. The handler checks the phase again after querying the script.

The next 66 pointers at 0x80109890 run in reverse storage order from SC000 to SC065. The resource and detail tables that follow have 62 entries each.

The stage and picture searches compare four unsigned stage bytes or eight signed picture halfwords per detail. Both source tables contain 66 rows. The loops stop after row 61. A match changes status 0 to 1 without resetting a viewed entry. Opening a detail writes 2. The searches compare every field, including zero stage bytes and −1 picture entries.

Both overlays save 80 two-bit statuses in 20 bytes at record offset 0x27A, low pair first. In memory each status occupies one byte starting at game state +0xD48. The reset at 800CE3F4 clears only the first 60. The separate resetMenuRecords and 800F60A4 routines clear all 80.

The list builder at 800D0588 accepts nonzero slots 0 through 78. A restored nonzero slot from 62 through 78 can therefore enter the list even though neither search sets it. A host should preserve all 80 saved values and validate IDs before the first label upload and before indexing the resource or detail tables. No normal unlock path into those extra slots has been identified.

Each detail record has a page count and two script values per page. The renderer draws the current page before input changes the page index. Both directions can fire in one tick. The second nonzero script value takes priority when both scripts start. Zero-page entries skip the draw and set the indicator to 3. The exit test still runs.

### Stream sectors and controller pulses

In ace3, `readStreamSector` consumes three header words before filtering for XA
data. Even a rejected sector sets bit 24 and clears bit 4. Only bit 12 enables
the byte channel. Otherwise the sentinel 256 cannot match the selected byte.
Channel zero with bit 14 takes the 129-word read ahead of ordinary dispatch.
The final data sector is handled before callback removal and pause. Preserve
signed division in the deadline calculation when the stream overruns.

The resident pad parser at 80028C24 indexes `padMotorPatterns` by the high
nibble of the mixed small-motor level. It selects one bit using the low five
tick bits. Keep the exact pulse spacing and the jump from 12 to 16 active
ticks. A linear duty approximation changes the output.

### Overlay 1 menu streams

The word at 800DD9DC starts null. Setup at 800DC810 installs a pointer
to a 0x58-byte menu context. Its field at +0x24 first receives space
for 32 page pointers, then the relocated initial script. When the
external list arrives, 800CCFA4 copies the first word of item 0 into
the context before relocating the item and replacing the page list.
A host implementation must keep the backing script storage alive
while the dispatcher holds these pointers.

The initial script at 800DCE68 has one entry with offset 8.
The first menu setup relocates it before requesting the larger
external list. The embedded stream contains 23 tiles and 20 lines.
Opcodes 0 and 6 both advance by one opcode word and a 20-byte
payload, even when a condition suppresses drawing. The terminator
ends at 800DD27C exclusive. The following 12 zero bytes are outside
the stream.

Each of the 32 pages has an opcode stream and a callback. At 800DC6C4 the
dispatcher reads a word, passes the payload, ordering table and page offsets
to one of seven writers, and resumes at the returned address. Slot 5 stores
the payload pointer at offset 0x2C and advances by 16 bytes. The terminator
0xFFFFFFFF triggers the page callback. An unknown opcode would stall the
original loop, so validate streams before exposing external data in rena.

The 16 counters at 800DA8E0 use separate current, limit and state arrays.
State 1 advances to the limit and state 3 retreats to zero. Each changes
state on a subsequent tick that starts at the boundary. Text modes 3 and 4
select separate 96-byte glyph advance tables.

### Menu textured quads

Overlay 1 dispatch slot 3 at table 800DD934 consumes a 32-byte record.
`appendMenuTexturedQuad` skips packet allocation on a failed flag check.
A rejected rectangle still consumes 40 bytes without linking the packet.
Offsets use bytes 4 and 6 of the 12-byte placement entry. Signed dimensions
affect sampling, and endpoints exactly at 256 contract by one texel.
Preserve the packed little-endian writes and the 24-bit ordering-table link
when adapting the renderer to host pointers.

### Terrain projection and gradient storage

The resident terrain loops at 800616B0, 80061768 and 800626E0 advance the
output address by 48 bytes before storing three 16-byte points. In the
scratchpad version the first store is at offset 32. The biased address is
16 bytes below the scratchpad and must never be dereferenced. The two
pipelined loops read the following five vertex words before testing the
remaining count. Check for readable lookahead and room for whole triples
when adapting a model buffer. The distant path in 80061768 projects a
single corner into point 3 instead.

The scratchpad view starting at 1F80001C contains six consecutive color
words. The interpolated segments use colors 0 through 4. Color 4 holds
a flag in the high byte at offset 10B. The flat band writer also receives
index 5, reading the separate outer color at 10C. Its four corner tests
combine two adjacent clip codes. Emit quads from the end of the clipped
list, keeping vertex zero fixed, then a triangle for three remaining
points. Retain only the low 24 address bits in each packet link.

### Shared display control

At 8002580C the resident initializer stores the address of the control block
at offset 0x150 in the display allocation. The offsets at 8 and 12 in that
block are signed words. The menu saves their low halves. The next three
bytes at 0x10 through 0x12 are unsigned color channels. At 80107200 overlay
2 selects a 32-step fade for a first channel of at least 143, otherwise a
single step. Preserve the unsigned comparison on hosts with signed plain
char. The byte written at 0x44 is also in this allocation. Its purpose and
the extent of the unused space before the frame buffers remain unconfirmed.

### Sample banks and SDK return values

The resident sample bank loader at 8002D96C is also called by overlays 1
and 2. Its 12-byte header starts with a destination slot and descriptor
count, then a signed word offset to the payload, a transfer address and a
byte count. The 20-byte descriptors follow the header. The transfer offset
is relative to the start of the bank. Check both the 144-slot destination
and the input extent before using external buffers on a host.

In both programs the SPU completion poll returns the event result and
latches completion on 1. Waiting repeats until a nonzero event and returns
1. The boot sound wrapper consumes the low 16 bits. The interrupt table
entries at indices 3, 4 and 6 return the environment address or zero.
The VSync setter returns the previous callback word for slot 4. The SDK
entry points expose these as 32-bit values on the target. Preserve pointer
width separately when representing the callbacks on a host.

The resident card clear routine forwards the write result for block 63.
OpenTMD saves and returns the same primitive count.

### Difficulty and mission results

The resident word at game state +0x394 starts at 1. The menu offers 0 through 2. Its highlight clamps an out-of-range value locally without necessarily writing it back. Both overlays can restore an unsigned byte from McSaveRecord +0x112. Keep the byte on disk distinct from the word in memory.

The options dispatcher at 800DC0A0 passes the bytes starting at mode
offset 0x13A to the handler indexed by the word at 0x140. Result 1
advances the index. Only result 2 sets the completion byte at +1,
resets the index and starts the transition. The handler can change
the mode pointer, so writes use the current state after the call.

The record screen indexes 61 mission labels and six group labels.
Mission slots 19, 49 and 60 share a string. The group list ends at
0x8010A4C8, where the first non-pointer word is 1. The 20 bytes before
the mission pointers are a separate copy of the picture selection IDs.

The record menu builds a list of mission indices in ascending order.
`initRecordPage` includes an index once when any of the four best-rank
rows has a nonzero byte there. It ignores times and last ranks. The
68-byte allocation holds up to 60 entries. Only the first `count`
entries are valid. On confirmation, 800FE584 reads entry
`page * 4 + row` into the selected mission at game state +0x38C.

The record block at +0x95C has 60 mission slots per row. The result handler at 800F5CA4 handles four difficulty rows, including index 3. A nonzero time replaces the last time and can lower the best time. Rank updates separately, with zero in a best slot indicating no previous rank. The full save loops at 800E2AB4 and 800E30F4 transfer all four rows of halfword times and four rows of packed ranks. Even slots occupy the low nibble. The last time and rank arrays are separate and travel with McSaveRecord. Retain row 3 even when presenting only three choices.

The stage title and save labels include a fourth difficulty.
Navigation from 0 through 2 stays within those choices. Loading an
occupied file at `800D3370` calls `800D4DF4`, which restores the
difficulty byte without clamping. The record viewer can confirm
an inherited 3 or decrement it to 2. A normal route to select 3
from the initial values remains unconfirmed.

Panel mode 5 at `800DC144` collects nonzero last ranks for slots 0
through 58 and appends the low byte of the current mission at +0x38C,
including duplicates. Slot 59 fits only as that last entry. The panel
at `800DC43C` loads a best time for difficulties 0 through 2. On the
path through `800CE1DC` and `800DE420`, an unhandled difficulty leaves
s2 holding 0x80110000 from `800CDF54`. The signed test at `800DC540`
then gives zero frames. The draw selection still receives the low
difficulty byte. A host must model the register input explicitly.

### Inputs to check during a host port

- 800DC43C selects a time only for 0 through 2. The angle selection in 8005B654 assumes a nonnegative difficulty. Check the mode and restored value before using either path. The existence of a fourth results row does not establish that the three-way display accepts it.
- 8005BC64 and 8005BE0C rely on at least one bit in mask 0xFF00 of missionGuidanceFlags for message selection and timing. A zero flag word is possible during setup. Trace mode entry before assuming those handlers always have a selection.
- 800EF4F4 can leave the incoming s1 in the result register when the panel state is neither 1 nor 2. The call at 800F1E7C in 800F1D04 tests only outcomes 1 and 2. Its incoming s1 matches neither. Preserve the caller's no-action path for those states without treating the incidental register value as a new result code.

### LIBC2 memory and string calls

The target uses 32-bit counts. Both copies of `memcpy` and the resident
`memset` test the count as a signed word. With a nonpositive count,
the copy returns its destination and the fill returns zero. Neither
writes anything. Both return zero for a null destination. The fill
uses the low byte of the value. The two GPU system objects each call
`memcpy` three times, including the snapshot of the volatile display
environment. Keep those calls when building the target. The compiler
also emits a call to the resident `memset` for the 254-byte buffer tail
in overlay 4.

Both `strcmp` implementations compare signed bytes and treat a null
pointer as less than a non-null pointer. Two null pointers compare equal.
Both copies of `strlen` return zero for null. Resident `strcat` refuses
a null argument or two strings with the same terminator address, including
a suffix of the destination. On success it returns the original destination.
This check does not establish the available storage or rule out all overlap.
Preserve these cases with separate functions on a host where the
standard library or compiler assumes other behavior.

The two card menus select the first enabled slot with both a matching
player name and a matching save identifier. The three enable bits are
in byte 8 of the card index. The record starts with a checksum, then
the identifier at +4 and the 12-byte name field at +8. The active
name and identifier are at game state offsets 0x948 and 0x968.

## Stage setup and packet cursors

The stage setup callback at 0x800339E0 takes no arguments. Two callers
also have the draw state in a1 at the call, but the callback needs only
the shared state. The draw at 0x8009754C chains 0x80096A48 into
0x800962B8 and returns the second packet cursor to the stage renderer.

The stage draw passes the same TerrainGrid to the terrain list builder
and, in mode 2, through 0x8009754C to the cell renderer. The first
pass uses the camera position. When flag 8 requests a second pass,
the shifted position and its grid replace the first result.

[`projectTerrainFootprint`](flight.md#terrain-footprint-and-tile-coordinates) at 0x8005F90C can return with zero points when the origin
is below Y = -3000 and no corner ray intersects either plane. In that
case `rasterizeTerrainGrid` (0x80060CB8) clears the dimensions but copies one
unwritten stack word to the first mask. Both 0x8005E4CC and 0x80096A48
check the row count before reading a mask. A host can skip this copy
for an empty grid. A zero count and a skipped grid setup are separate
cases. Check the stage flags before relying on the grid in mode 2.

At 0x80096A48 each word from grid +0x60 selects occupied cells in one
row, low bit first. An empty bit breaks edge reuse. The two projected
edges alternate in four scratch vertices at +0xFC. Colour index 15
selects the fixed boundary colour next to the 15 depth-cued entries.
The direct path emits 13 words per textured quad. The subdivision path
calls 0x80096630 with depth four. It decrements before testing for
recursion, so depths four through zero each consume five vertices and
four more corner pointers. The last level ends at scratch offset 0x340
(exclusive). An empty draw leaves the ordering table alone. Otherwise
two partial stores splice the chain without changing either length byte.

The fade dispatcher at 0x80037108 passes the ordering table at game
state +8 and the current packet cursor at +0x14 to one of three draws.
Each returns the next cursor. Mode zero skips 0x8005E40C when the flag
at +0x39E is set, then passes the resulting cursor through the rectangle
and border draws. Preserve full pointers when moving this code to a
host with wider pointers. The offsets describe the target layout.

## Position effect playback

The dispatcher at 0x8007F9E8 clears the low 12 bits of each coordinate
before calling the effect. A negative coordinate between -4096 and -1
therefore plays back as -4096. Immediate calls use unquantized positions.
Keep the selector separate from the position pointer.

| Selector | Parameters in the recorded words (numbered from zero) |
| --- | --- |
| 0, 3, 4 | Word 2 bits 4–11 |
| 1 | Word 2 bits 0–3 and 4–11 |
| 2 | Word 1 bits 8–11 |
| 5 | Word 2 bits 4–11, with bit 4 choosing between two XYZ callbacks |
| 6 | Word 2 bits 4–11 and word 1 bits 8–11 |

The selector 2 recorder at 0x8008276C skips both recording and drawing
when stage flag 0x100 is set. The effect at 0x80082594 tests only the
low bit of the parameter. The draw at 0x80085204 passes different views
of the same work area to its helpers. Preserve their relative offsets
when changing the layout for a host build.

### Packed position and velocity effects

The recorder at 0x8007ED9C and playback at 0x8007FB24 share a 16-byte
record. For each little-endian axis word, sign extend bits 0–19 for
position and bits 20–31 for velocity. Scale both by 4096. A host reader
should decode these fields explicitly because C bitfield order depends
on the compiler.

`dispatchReplayMessage` routes class 3 to `applyReplayEffectMessage`
at 8007F048. The low four bits of the header select the layout by
word count. The handler ignores the playback array. For a three-word
record it reads the selector from the second word and forwards the
original base so the handler can still recover the first coordinate.

| Words | Selector | Effect |
| --- | --- | --- |
| 1 | Header bits 9–16 and 17–28 | Set the gun timer to 1 and write kind and duration at stage effects +0x394C and +0x394E |
| 3 | Byte 4, values 0–6 | `dispatchRecordedPositionEffect` uses the high 20 bits of each word for a coordinate |
| 4 | Byte 3, values 0–9 | `dispatchPackedEffect` uses the three position and velocity words |
| 5 | Byte 3, values 0–1 | `dispatchExtendedEffect` also reads two 12-bit fields from the last word |

Other lengths dispatch no effect. The caller advances by the encoded
length even when no effect ran. A zero length would leave the cursor
in place.

For four-word messages, selectors 1, 2 and 6 pass byte 2. Selectors
4 and 5 take bits 9–15. Selector 5 also passes the full unsigned
header shifted right by nine. The immediate selector 7 path through
0x80082BAC interpolates position a quarter of the way toward contact
and forwards the original velocity pointer.

## Resident calls from the overlays

The resident allocator at 0x80027410 rounds the byte count up to a
four-byte boundary and advances the cursor at game state +0x1C. It
returns the old cursor as a pointer. If the new cursor exceeds
0x801FB700 it reports overflow and returns null, leaving the advanced
cursor in place. Overlay 2 also stores results in 32-bit address fields.
Keep those fields in the guest address space on a host with wider
pointers. Truncating a native pointer loses its upper bits.

The resident heap rewind at 0x80027538 writes the requested address to
game state +0x1C before comparing it to the heap base at +0x18. Underflow
prints a warning and returns zero, leaving the new cursor in place.
Compare target addresses as unsigned words.

The resident routine `relocateOffsetList` at 0x80027338 takes one
pointer, reads the count from the low halfword of its header and
returns a pointer to the first relocated slot. The two upload units
containing `uploadMenuTimList` and 0x800ECEC8 also load the header
into a1 at the call. Their local declarations preserve this extra
register write. The resident code overwrites a1, so a host caller
must derive the count from the header.

Overlay 1's `uploadTitleMenuTimList` (0x800D8BA8) reserves 0x30000 bytes
even for uncompressed lists. The call at 0x800D8BF8 relocates the list in
place. Its loop leaves the unsigned 16-bit count in a1 and returns the
entries in v0. The next call passes v0 in a0 and consumes a1 directly.
The empty assembly constraint captures that count without a reload.
A host can pass the low halfword of the header explicitly. The loader
waits for the draw to finish before rewinding to the scratch allocation.

On a jpn1 disc 1 cold boot, file 112 item 4 expanded to 0x50680 bytes at
0x80171BD0. The 0x30000-byte cursor advance does not bound the write.
Of 474 image transfers, 156 read from addresses beyond the advanced
cursor. The final pixel transfer ended at 0x801C2250. The header and
the count in a1 both equaled 237. Relocation cleared a1 and counted
back up to 237, changing only the 237 offsets in the list. The expanded
list still matched byte for byte at a separate title-exit checkpoint,
before overlay 2 loaded.

In overlay 2, graphics state +0x20 points to the ground bundle. Entry 3
supplies a texture list to 0x800ECEC8 during map setup. The debriefing
step selects entry 4 or 5. Entry 6 goes to 0x8002D6E0 on one map path.
That resident function ignores the word and returns zero in jpn1.

## Resident ULZ decompression

`func_800AFD08(source, destination)` returns the address immediately after
the expanded bytes, without rounding. `unpackStageBlock` chains eleven
expansions and `unpackSecondaryStageBlock` chains two. Overlay callers can
ignore the result and read scratch directly. The decoder does not validate
the file signature. The dispatcher indexes three handlers by byte 7 without
checking the range.

At +4 the high byte selects the mode and the low 24 bits give the output
size. At +8 the high byte holds the width and the low 24 bits give the
literal offset. Read both words as little-endian. The low 24 bits at +12
give the match offset. Both offsets are relative to source. Flag words start
at +16 and run high bit first. A set bit emits a literal. A clear bit reads
a little-endian match halfword. Split the halfword into low k bits d and
remaining high bits n. Copy forward from the indicated distance behind the
output cursor so overlapping matches can reuse newly written bytes.

| Mode | k | Literal bytes | Distance in bytes | Length in bytes | Stop condition |
| --- | --- | ---: | --- | --- | --- |
| 0 | width | 1 | d + 1 | n + 3 | Zero flag word |
| 1 | width − 1 | 2 | 2(d + 1) | 2(n + 2) | Zero flag word |
| 2 | width | 1 | d + 1 | n + 3 | Output size reached or exceeded |

Modes 0 and 1 discard the lowest set bit of each nonzero word as a marker
and ignore size. Mode 2 uses all 32 bits, prefetches flags even for empty
output and reads literals in aligned words, low byte first. A host reader
should bound each read and account for word padding. Matches always finish
in full. Validate distances and available output space before copying.

Nearby entries at `800AFF74` and `800AFFF0` initialize and step a single
48-byte context at `ulzStepContext (800BCB44)`. No external caller is established. They use
mode 2 rules regardless of selector and read literals individually. With a
positive byte budget, a step decides completion **at entry** by comparing
budget with signed bytes remaining. A partial step saves input progress,
subtracts actual output and returns zero, even if a match exhausted the
stream. A final step advances the output pointer and returns it without
refreshing input cursors or remaining size. Stop on that first nonzero
return.

The [step context](../include/ace3/ulz.h) stores PS1 addresses. At entry
the next flag word follows the one already loaded. Initialization leaves
the final two words untouched. A step writes a completion flag at +0x28
and the planned byte count at +0x2C before consuming tokens. A match can
produce more bytes than planned. Entry 800B0118 sets the distance bit
count at +0x18 to −1. Further steps return zero without emitting bytes
until the next initialization. The single-call decoder uses no slot.

## Target tracking and orientation

The flight controller selects a 20-byte record by the low byte of the
mode word. It contains an object index and a local offset. The player's
aircraft kind selects a separate 16-byte offset. At 0x800765B0 the
two rotations transform the offsets into world space. The 64-byte
output holds the target point at +0, a distance at +0x20 and the
relative position and rotation at +0x24 and +0x34. The last two fields
form the pose consumed by 0x80075084.

The alignment check at 0x80076924 accepts absolute angle errors through
0x16C on each axis. The inclusive position limits are 0x32000 for X,
0x50000 for Y and 0x96000 for Z. In the second steering phase each
position correction is limited to ±0x1000. A frame advances the timer
only when the sum of the three absolute corrections is below 0x3000.

In overlay 2, both view resets write -0x100000 at graphics state +0xFC
and angles (0xC00, 0x2800, 0) at +0x100. Held buttons move depth by
0x1000 and supply pitch and yaw steps of ±0x80. Opposing pitch or yaw
inputs are processed in sequence, so the second assignment wins.

### Target site selection

The lowest set bit from 0x100 through 0x4000 selects modes 0 through 6
in 80073928. Modes 0, 1, 5 and 6 use the low byte to select one of 13
target sites. Modes 2 and 3 use it for one of four object offsets and
take the aircraft offset index from the lead object's signed halfword at +0x48.
There are 31 aircraft offsets. Mode 4 leaves the previous pointers alone.
The selector assumes valid indices.

Each 0x38-byte site holds a position, rotation and two X/Z rectangles.
The check at 80076428 first requires the allowed rectangle at +0x28
and Y no greater than the site's Y. It then checks the preferred rectangle
at +0x18. Both use inclusive limits from origin through origin plus extent.
Test both independently. Site 2 (zero-based) has preferred points outside
the allowed rectangle. With valid angles, a point in both gives 1, allowed
only gives 2 and outside allowed gives 0. A yaw error can change 1 to 2.

### Overlay resource requests

Overlays 1 and 2 and the resident loader share a 32-bit slot at +0x60 of the
object pointed to by displayScene. The overlay writes a file ID. 8002C63C
sums the sizes without changing the IDs. 8002C82C replaces each ID with
the destination address before queuing its read. Only the last read gets
the completion callback. The routine always submits a final read, so the
count must be positive. Overlay 2 requests one file at a time here.

When moving this code to a wider host, keep the slot four bytes wide and
resolve the stored guest address before accessing its contents.

### Overlay 2 frame buffers and statistics pages

The graphics state at menuGraphics occupies 0x284 bytes. The frame index
selects one of two 0x8000-byte packet buffers at +0x278 and +0x27C.
The word at +0x274 is the moving packet cursor. Reset it from the
selected buffer before drawing. The same frame index selects the
ordering tables at +0 and +0xC.

The word `panelConfirmGuard` at +0x90 blocks Start on rows 4 and 5
and confirmation on the other rows only when it equals 5. Cancel
is independent. In a trace from the opening movie, the decoder's VLC
table had occupied the same memory at `80112EC4`. Its value 0x2FFF
survived allocation and all 123 panel updates through confirmation.
The guard describes the read at `800D29EC` and `800D2A7C`. There is no
evidence for initializing it to a specific menu state.

With flag 0x10 at context +0x96C, initStatPanel builds the list of
page IDs at graphics state +0x1E0 from 64 unlock bytes at context +0x974.
It normally skips ID 24, even when unlocked. Mission 0x2A instead uses
only ID 24. The halfwords at +0x260 and +0x262 are the initial index
and count, separate from the 64 slots. Navigation changes the current
index at +0xC0. A page ID and its index can differ.

The resident allocator returns a pointer, but this overlay also uses the
result as an address word. Stream requests write that word back into the
file list. Texture decompression passes a scratch address to the decoder
and heap rewind. The frame buffers, ordering tables and scene allocations
also store addresses at four-byte strides. Do not widen these fields in
place. A host port needs an address translation step at each access and
must preserve the arena overlap described above.

## Resident field output and overlay menu drawing

The resident formatter at 80028074 passes a byte span to 80027E80.
Precision sets a minimum length including the sign and prefix. Zero padding
follows the sign. Left alignment wins over zero padding. The helper counts
the prefix bits even when a sign suppresses prefix output. Bit 0x400 alone
does not enter the prefix branch. Preserve the returned width separately
from the number of bytes actually written.

Overlay 2 routine 800E2124 draws a 128 by 4 strip, advances the counter at
menuGridState + 0x60 by one and draws 20 small tiles. Each consumes two random
values, horizontal first. Both vertical offsets use a 156-row range.

The 19 pointers in `menuPageBanks` at 8010B30C select the step
banks for pages 0 through 18. Page 18 selects the disc checks.
These are addresses of banks with distinct layouts. The dispatcher
reads one function address per step and ignores the return register.
Use each entry's own signature for a native call.

The first callback in `menuBank6` at 8010B358 (800EB9EC) allocates a 28-byte menu record
and two 0x2000-byte packet buffers. The context word at offset 4 selects the initial
cursor at record offset 0x0C. The two buffer addresses at 0x10 and 0x14
remain separate from that mutable cursor. Byte 8 starts at one. The setup
leaves byte 11 untouched.

Both 800DCBE0 and bank 6 of 800E6954 dispatch this table. Step 1
at 800EBBD0 waits for the request word at +0x14 to clear. It sets
byte 7 to 32 when the current red channel is 143 or to 1 otherwise.
Step 2 decrements that byte and scales the channels from (143, 135, 83)
to black. Both callers ignore step 1's result. Its C body has no
return statement, so a host must discard the result and use compatible
callback signatures.

The resident packet decoder calls 8002685C for a new device or a retry.
A disconnect clears the device mapping, actuator mask, extended ID and
setup phase. Pad state 2 in phase zero binds two output bytes immediately.
State 6 advances one phase per poll through mode selection, actuator
alignment and binding. The mode list has room for seven entries and a zero
terminator. Alignment records up to six recognized actuator indices in
discovery order, with unused slots set to 0xFF. Binding counts distinct
bits in the low six mask bits. A zero result keeps the decoder waiting.

## Object hit processing and parent selection

applyObjectHits checks slots 2 through 63. Hit bits 0–5 and 6–14 select
separate damage passes. Source zero uses fixed values doubled at difficulty
zero. Other sources read an unsigned halfword at offset 2 in the selected
weapon record. Slot 32 starts the second table. The two passes clear the
low 15 hit bits and leave bit 15 intact. Mission 42 selects effect 88 in
both passes. The usual effect depends on the target slot.

chooseObjectParent only acts for the slot selected by the low six bits
of the frame field at 0x0C. Slot zero has a single available child slot at
difficulty zero. Other difficulties allow its second slot. The fallback
search requires object flag 0x4000 and rejects occupied or cyclic links.
The X and Z bounds use an arithmetic shift before absolute value.
Equal distances retain the earlier slot.

## Small menu text

Overlay 1 drawSmallMenuText rewrites unsupported bytes to spaces in the
caller's writable buffer. A newline resets the horizontal advance, adds one
to Y and skips the character counter increment. The supported interval is
0x21 through 0x7A. Flag 1 uses the first advance table and four pixels per
space. Otherwise every character advances six pixels. Flags 2, 4 and 8 apply
the pulse, bright sweep and dark sweep in that order. Each rendered glyph
links one sprite. A final draw mode is linked even for an empty string.

## Radar packets and target distances

At 8003E69C the player position selects a 128-unit window on a 256-unit
map. The origin clamps to 0 through 128. Seven textured quads use half
that origin as their UV offset. The four eight-byte arrays at 800BCC70
each have one unused trailing byte. The two heading quads share the
middle endpoint across iterations. Preserve the signed right shift of
each table sample by ten bits.

The map checks slots 2 through 63 twice. Slots with flag 0x100 go first,
with an opaque red tile offset by one pixel on both axes. The second
pass chooses translucent blue, yellow or grey by object flags. Both
passes reject projected coordinates outside 0 through 127.

At 8003F2CC the selected slot alone can advance to state 2 or 3 in
the scanned range. At 8003F520 a nonzero state other than 1 with a
distance record consumes four sprites at once. The allocation at
8003ECBC ends after the four sprites at offset 0x1508. Check slots 0
and 1 and the counter before assuming that capacity is safe on a host.
The first digit uses the entire thousands quotient of the shifted
distance. Only the remaining three digits use a remainder by ten.

The diagonal marker at 800401AC consumes four two-point lines, or
nine with flag 0x20. The ninth has identical endpoints at the center.
The hexagon at 8003FD48 consumes six three-point lines, or three with
flag 0x100. The two pools hold 64 and 128 entries respectively. Check
the cumulative counts across slots before appending on a host. Both
functions return 1 when the target is missing. The dispatcher ignores
the result and neither drawing path defines one.

At 80042544 view flag 2 takes precedence over flag 1. The sustained
condition for panel 6 must hold for 30 updates. A byte counter wraps
after 255 and resets when another branch wins. Both four-byte indicators
advance before the countdown and both must finish before a zero timer
can release the selection.

## Overlay 2 grid and page 14

The first 0x64 bytes hold the menu grid prefix. At offsets 0x50, 0x54
and 0x58 it points to three arrays of 16 signed halfwords. These hold
the current value, upper limit and state of each menu ramp. The pointer
at 0x5C selects a separate 64-byte block. Its meaning depends on the
page and the draw command. The scroll counter at 0x60 advances once
per update and the tile offset uses its remainder modulo 156.

The 0x5718-byte allocation at 800DE924 contains the timer at +0x170
and both packet banks. The pointer at +0x3C points back into the block
at +0x40 after setup. Rebase it if the block moves. Each of three
separate 0xD8-byte arrays holds 18 records. Setup clears only the first
two halfwords of each record.

At 800DE79C both packet banks receive 273 translucent cells and a
separate opaque cursor each. In `drawMenuGrid` the intersection of the 32
column masks at 8010AD2C and the live words at offset 0xF0 selects
cells. The masks contain 273 set bits in total, bounding the packet
count even when every live bit is set. The cursor is submitted first.
The cells fade from frame 30 through 120. Both callers draw before
`updateMenuGridTimer` and ignore its result. The timer pauses in states
0 and 2. State 1 advances to 120 and signals completion on the following
update. State 3 counts down, then clears the mode. The active paths set
byte 2 of the flag buffer when the updated timer is at least 31.

Page 14 dispatches its third step through 8010B2DC. Results 2 and 6
switch to page 3, step 0 and bypass both input checks. Result 0 keeps
the current page and also skips both checks. The dispatcher ignores the
return register. Use a void callback on the host and preserve the two
independent checks for other results.

## Overlay 2 results list, audio meter and choice frame

The results initializer at 800DC144 scans last ranks for indices 0
through 58, then always appends the low byte of the current selection.
The appended entry can duplicate an earlier one. The 60 slots suffice
for 59 ranked entries and that final selection. The two separate tallies
count bytes equal to 1 in the 64-byte and 16-byte flag arrays. The
initial highlight uses the appended slot. Keep the rank index distinct
from its position in the list.

The audio meter at 800DCE0C uses a 0x23BC-byte block. Each display
buffer has two banks of 18 columns of six sprites, five orbiting sprites
and three draw modes. The signed angle steps are 32, -48, 56, -24 and
64. At 800DD1D0 both banks use the same 18 levels. Before porting, check
the last two groups of five samples. The accumulator index stops at 18
and only elements 0 through 17 are explicitly cleared. A level of 7
would also exceed a column's six packets. Check the sample range before
assuming that level is unreachable.

The table at 8010A5EC has 34 twelve-byte rows including a final all-zero
row. The selector at 800F7524 passes the row address to 8002C8D8. The
two menu step arrays at 8010ACD8 and 8010ACF0 use no arguments. The
dispatcher at 800DE3CC passes a state pointer through its generic entry.
Use adapters for the differing callback signatures on a host.

The choice frame at 800E18B8 takes its counter from 800DEEA8 and its
state from 800DEE84. States 1 and 3 animate the frame. State 2 draws
all 18 tiles and 17 lines immediately. The caller ignores the result
register. The primitive at 800E0F88 uses command 0x40, so the last
two coordinates specify the second endpoint.

### Target cycling, lock and radar bounds

The resident selector at 8003AFC0 considers slots 2 through 63. A score
of at least 0x400000 restricts cycling to that priority group. Direction
zero steps down and wraps to the highest score. The other direction
steps up and wraps to the lowest. Automatic selection starts with slot
0xFF and excludes objects with bit 0x100.

The eight bytes at 800BCEC8 hold the lock state, slot, size and screen
coordinates. During pursuit the reticle moves by at most its old size
on each axis and changes size by at most four per update. It can lock
on the same update. Once locked it follows the marker directly. The
caller ignores the result register, which has no defined result on the
pursuit path. Sounds 0x2D and 0x32 use the low three frame counter bits.

The radar quad at 8003D5C0 needs a nonzero range. Snap the world edges
to a 4096-unit grid before rotation. Clamp X to [-262144, 262143] and
the other axis to [-262143, 262144]. Preserve arithmetic right shifts,
32-bit wrapping and division toward zero when converting to the screen
coordinates around (44, 46).

### Controller profile conversion

After polling, ACE3 passes the input buffer, the 60-byte state at
context offset 0x120 and the profiles at 0x15C to 80028C24. The state
contains six consecutive signed axis words starting at 0x13C. The
camera subtracts slot 4 from pitch and adds slot 5 to yaw. The motor
pair at 0x154 feeds the pad output, followed by status at 0x156 and
repeat and hold counters at 0x158 through 0x15A. The first Japanese
pressing also uses the counter at 0x15B during input mapping.

`resetPadProfiles` clears the effect timers even with a null profile
pointer. With storage it initializes the first five profiles for masks
1, 2, 4, 8 and 16, leaving the sixth alone.

The second overlay reads six 92-byte profiles at context offset 0x15C.
Only profiles 0 through 4 participate in button and axis conversion.
Their menu pages are 2, 0, 0, 3, 1. Profile 2 overwrites profile 1 on
load and applying the page updates both. Menu action 20 is unbound.
If two buttons select the same action, the later mask replaces the
earlier one. Axis reversal uses opposite polarity for codes 0 and 6
versus code 8.

The lowest set bit among the six low bits at context offset 0x124
selects the profile for sensitivity and flags 8 and 16. With no active
profile these settings are skipped. Only mask 4 exactly uses steps of
38 instead of 16. Load reads the first sensitivity byte, divides and
subtracts one without clamping. Apply writes all four sensitivity bytes
for menu values 0 through 2.

### Score display and menu page 3

At 8003A68C, mission 30 copies 16 bytes starting at context offset
0x948 into the uppercase display buffer when both counters are zero.
The name field occupies only 12 bytes. The copy also uppercases ASCII
lowercase bytes in the following four positions. Native pointers can
move this field, so use the original record layout when reproducing
this behaviour on another host. Bound text reads separately. The player
and opponent rows each show two digits, including a leading zero.
Mission 3 prints the points label and emits digits from right to left.
Zero emits no digits.

The second callback of menuPage3Steps at 8010B228 updates two choices.
Status 2 or 6 disables a choice. If both are disabled, page 1 replaces
the current page immediately. Otherwise the confirm and cancel paths
use pending values 1 and 2 to reach pages 5 and 0. A forced selection
only plays the cursor sound when there was a direction input and the
selection changed. The callback result is unspecified and ignored.

### Target range updates

At 80045278, slots 2 through 63 first lose object bit 0x2000.
Inactive and excluded slots keep their previous tracking flags. For
the others the routine clears the flags even on frames that skip a
distance test. A previous distance of 0x100000 schedules one check
every 64 frames. Other distances above 0x84D0 schedule one every 16.

Only distances below 0x8000 reach the rotation and angle tests.
Object positions have 32-bit components. Subtract them before the
12-bit shift. The routine compares the narrowed angle against 0x600
and against the limit at 800C6EC0. Distance limits at 800C6EC4 and
800C6EC8 gate the independent lock and tracking bits. Preserve the
different thresholds for bit 0x80 on either side of slot 32.

### Viewer upload buffers

The viewer at 80112DFC is a pointer. The context draw index at +4
selects one of two banks of four textured quads and one of two
0x6600-byte upload buffers. Each glyph uses two 52-byte packets.
Each packet transfers 32 bytes of pixels for a 4 by 4 VRAM word
rectangle. Keep packet words 32 bits on wider hosts. The upload
cursor follows both buffers at viewer offset 0xCDC0.

Setup at 800EC4EC copies paired UV and destination rectangles without
checking the count. Each array holds four entries. The quad builder
uses only the low byte of each UV component. Setup clears the image
area before loading the palette, skips the script count word and
divides signed image dimensions by eight with truncation toward zero.
Keep the opcode 12 count issue above in mind when validating scripts.

The caller at 800ECC70 selects the buffers, runs the script and queues
the quads. It reports the resulting step and advances both counters
even on the update that returns completion.

## Decimal text and the overlay 4 sample player

queueDecimal uses the low byte for a field width of zero through nine. Higher digits drop off the left. Bit 8 pads with zeroes, bit 9 prefixes a sign outside the field and bit 10 suppresses padding. A zero width emits only the optional sign. The position display passes 0x207. Retail reserves nine bytes before the terminator, so a full nine-column field plus a sign underflows the buffer. Allow room for both on a host and handle the most negative integer without signed overflow.

The sample player selects one of 34 three-word requests at 800CF2B0. Each label pointer at 800CF448 addresses an eight-byte slot in descending order from 800CC0F4 to 800CBFEC. Preserve the explicit order and skipped IDs. The displayed index follows selection while the label follows the last stream request. Elapsed time uses 60 ticks per second.

An idle stream advances selection during playback. Holding either selection direction defers the switch. Explicit start, pause or stop takes priority that frame, with stop winning simultaneous pause and stop. The pause indicator reflects stream status bit 30. Keep the two volume controls separate, with limits of 32767 and 255.

## Overlay 1 intro menu

The second handler in menuIntroSteps draws 25 gradient triangles on each
of the first 30 updates. Its triangle writer consumes the first three
corners of the same gradient input used by the quad writer. The three
callers reserve 48 bytes each. The purpose of the last 16 is unknown.

During input phase 2, the selector wraps across three choices. The middle
choice needs either card port to report 5. The last needs bit zero of
the word at context offset 0x964. A card state change can invalidate the
middle choice without a direction press. Cancel returns to group 1 and
resets the card ports. The stream request remains live in the menu state.

## Boot executable transfer

At `801233E8`, the boot program reads the first sector of `ACE3.BIN` into
`bootHeaderSector` and copies the EXEC fields at offset 16. A negative
header poll restarts the seek at the same position. The body uses the
header's text address but takes its sector count from the directory entry,
dropping the header and any partial sector.

The animation runs during the body transfer. A negative poll sends the
loader back through the sector increment on the next frame. This increments
the raw sector byte **again** on retry, without a BCD or minute/second
conversion. A host implementation using linear offsets should account
for this distinction when reproducing error paths.

Voice 0 starts on frame 1 and voices 1 and 2 on frame 115. The loop waits
for both the completed read and the completed fade before releasing the
three handles, shutting devices down and passing control to Exec.

## Overlay 3 sequence state

The allocation at `8011BB7C` covers 0x1894 bytes. Two packet buffers have
separate six-word ordering tables. The frame routine selects a pair and
stores the current packet cursor and table pointer at offsets 0x3C and 0x40.
The 339 records at offset 0x354 use separate arrays for positions, dimensions,
texture coordinates and pages. Their elapsed frame counter immediately
precedes the sequence start frame at 0x1890.

Overlay 3 takes the stream ID from record 30 of menuStreamRecords.
The resident pointer at 800BCD94 selects the same eight-byte records
as the menu code. ID 0x823 selects entry 35 of ACE.SPH. On jpn1 disc 1
the request spans 39,088 sectors of ACE.SPB. Channel 4 carries 907
complete chunks numbered from 906 down to zero. Use the XA data bit
before decoding the chunk header.

The update at 8011CB5C applies the previous chunk's page command before
drawing. It calls the marker at 8011CC80 and consumes the next chunk
at 8011D42C. The mode 1 start command arrives at relative sector 1,688.
Chunk zero at sector 39,080 sets the stop flag during consumption.
A skip or completion callback can also set that flag.

The marker and the picture list measure elapsed presentations using
the counter at game state offset 0x24. It advances even when the
counter at 0x28 pauses. The drive uses the VSync sample at 0x20.
At the drive estimate of 6 ticks per 15 sectors, the gap between
commands is about 14,957 ticks. That leaves about 83 ticks before
the marker's 15,040 transition assuming one presentation per tick.
Each data sector updates the drive deadline. Delays and buffering
can change the gap, so the estimate cannot exclude the transition.
For a host trace, log both clocks at command consumption and check
the leg index within the marker call itself.

The source table at 80119FCC stores the same 339 pictures as 14-byte
records. The last ends at 8011B256, followed by two alignment bytes.
The initializer at 8011B39C copies 13 halfwords each from `ovl3PageX`
at 8011B258 and `ovl3PageY` at 8011B274 onto the stack. Both tables
start on word boundaries. The word at 8011B290 remains unidentified.
The switch selects page origins directly.
Those copies have no subsequent reads. Keep the layout records separate
from the 18 image uploads when preparing a host renderer.

## Movie commands and menu stream tables

The resident dispatcher at `800393B8` takes the low seven bits of
each command word. A zero ends the list without advancing. Entries 1 through
8 in the nine-pointer table at 800B0F10 return the next command address.
For example, 6 advances one word and 8 advances eight. The target has no
bounds check for opcodes above 8. Keep the cursor pointer-width on a host.

The two 96-entry movie tables use the stage index at offset 0x1038 of the
resident state. The first selects a stream ID and the second selects one
of four slots in the scene table. The last two
IDs break ascending order. They are 0x184D and 0x1888.

The loader stores table counts from headers 3 and 5 at offsets 0x103C and
0x1044. The first count bounds an index scaled by four, while the second
bounds an unscaled index.

Overlay 2 indexes a separate table with four variants per stage. Byte zero
selects one of 36 three-word requests. Index zero suppresses playback in the
debrief state transition. Byte one selects ground bundle 4 or 5. The last
request uses 0x195D, skipping 0x195C. The six words beginning at 8010EA04
each point to the empty function at 800F6CB4. They follow the 36
requests and precede the single mode 4 entry at 8010EA1C. The mode
directory skips all six. Their original grouping and use are unknown.

The card renderer at 800F8FA8 scales the first three bytes of each four-byte
record by 38/15 for the bars. It copies the fourth byte separately. Preserve
the value 2 in row 6. The adjacent stat panel has its own request at
8010EB00 and a zero-initialized 24-byte previous record at 8010EB0C.

## First stage read and title fade

The first-stage loader at 800358F8 clears the stage crash count at +0x958
and the halfword at +0x3AC, then submits one file. Set the busy flag
before submitting the read. The callback clears it even when completion
is immediate.

### Mission scripts and phase transitions

80053E08 adds the signed word at +0x0C of the selected block
(`missionBlock`) to the block base to get `missionOffsets`. It builds
a separate runtime table at `missionScriptState`. For four phases and sixteen
timed slots per phase, let `j = 16 * phase + slot`.

| Value | Relative to `missionOffsets` | Relative to `missionScriptState` |
| --- | --- | --- |
| Script | +0x28 + 2j, signed halfword displacement from this base | +0x48 + 4j, resolved pointer |
| Frame | +0xB0 + 2j, halfword | +0x158 + 2j, copied halfword |

In mode 4 with display bit 0x20000000 clear, 800540E0 scans all slots
in order before both goal checks and clock increments. It zero-extends
each frame to compare with the full signed 32-bit `phaseFrame` at
mission state (`missionPhaseState`) +0x10. Thus -1 compares as 65535.
Two slots can fire on the same tick. The cumulative clock at state
+0x0C skips the increment on stage 9 with a nonzero scene argument.

Opcode 03 writes `nextPhase` (+0x23). Opcode 01 writes `route` (+0x29).
In mode 4 this queues mode 8 with `interludeArg` (+0x27) and leaves
the rest of the tick to run. Mode 8 uses the previous scene argument
to select the exit script. The scene request bit set by 80032F18 is
separate from the display pause bit. In mode 0, opcode 01 calls the
dispatcher directly.

The mission dispatcher at 80037E50 increments `dispatchCount` (+0x3F),
then consumes at most one bit from `pendingFlags` (+0x2A), in priority
order 1, 2, 4. When these bits are clear, route 0 copies `nextPhase`
to `currentPhase` (+0x3D) and selects mode 2 with that phase as its
argument. Phase entry runs the script before resetting `phaseFrame`
and applying object activation masks.

In initialized jpn1 missions, script opcode 1 supplies routes 0 through 5.
Initialization clears the route and resident overrides can set it to 9.
There is no default transition. For any other unflagged route the original
passes two inherited register values to 80032F18. Reject malformed mission
state before dispatch on a host.

Routes 4 and 9 finish replay and audio cleanup. Route 5 restores the
stage from replay between those calls, then reads the route and stage
again before applying the special case for stage 0x36.

In jpn1 stage slot 34, movie command exit 0 selects replay slot 54
(0x36) with opcode 8 and immediately sets route 5 with opcode 1. Slot
54 uses archive entry 59. Its only link has type 5 and connects object
slot 0 to slot 9. This script gives a way to test the transition.
Whether normal play triggers that exit remains open.

### Stage movies, streams and fade modes

The dispatcher reads the stage at context +0x38C. Its
movie choice indexes four bytes per stage at 800B0DA0 and updates
stageIndex at +0x1038 for the 96-entry movie table. Its stream
choice indexes two bytes per stage at 800B0E94 and writes +0x3A8
for the 31-entry stream table. Each lookup covers the 60 stage IDs
used by the menu. The four trailing bytes in each range are zero,
with no confirmed entry beyond stage 59. Validate both selectors
before indexing on a host.

The loader indexes 60 fade modes at 800B0C64. The file array has 61 entries,
so a host must validate the fade index separately. The stage cycle advances
before the lookup and overrides the selected mode with 1. Mode 1 draws a
zoom with 17 pairs of signed scale factors. The index clamps to 0 through
16 for drawing, while the stored counter continues to increase.

The difficulty label appears for the first 40 ticks. The stage name uses
eight pixels per byte for centering. Flag 0x10 at offset 0x20 adds an
underscore twelve pixels to its left without changing the center.

## Player transitions, replay offsets and the altitude display

Mode 0x10 calls stepSiteLaunch. It overrides the input axes, starts
at a fixed offset behind the site, and waits 31 updates before the
climb phase. The pitch blend reaches its endpoint on frame 75.
Completion at frame 121 or on flags masked by 9 returns before the
usual velocity conversion and player update.

Modes 0x20 and 0x40 share stepSiteDeceleration. They scale horizontal
velocity by 4084/4096 and 3936/4096 respectively, rounding toward zero.
The fast mode advances the pitch phase twice as quickly. The transition
out of phase three requires the counter to fall strictly below -512.

The input path calls `engageFlightAutopilot` on bit 0x40. It clears state +0x10
and output +0x24 even when the mode has no handler. Mode 8 selects the
first variant for site selection 0. Mode 0x100 selects the first variant
for selection 2. The mode and selection are separate values.

`stepZeroGravityDescent` caps the ramp at 300 frames. It installs a temporary
vertical velocity, calls the motion helper, measures the resulting
vector and restores the saved vector. The signed counter at +0x4E
advances only above zero on the Y axis. Mode 0x4000000 writes -1 to
the player's +0x4E after 300 counts. Mode 0x8000000 sets state bit
0x200 after 30 counts. Both comparisons are strict.

`stepReplayBankOffset` reads the low four bits at gameDisplayState + 0x24
on entry. It uses the subject's roll and pitch for the camera offset, then
optionally copies or negates the roll. A zero duration suppresses the
completion signal while the frame counter continues to advance.

`initAltitudePackets` initializes 13 sprites. It links 0 to 1 and 2
through 6 as separate chains. The final six sprites get the same packet
length, translucency and palette without links. Preserve the 20-byte
sprite stride and the 24-bit link field on hosts with 64-bit longs.

## Stage directory and replay sweep

`unpackStageBlock` starts from the completed request in the resident
stream slot at +0x60. It sends section 16 to the sample bank loader.
Sections 15 down to 11 each expand into the following section's space
and synchronize with the GPU before the next upload. The packed prefix
ends at section 11. The loader copies it just below 0x801FB700 and
adjusts the first eleven pointers by the displacement in words.

The output cursor starts after 17 directory entries. Each unpack returns
the next output address. The eleven destinations are published at
+0x18 of the stream state. Table 2 retains its count and uses one-based
indices. Tables 3 through 5 start at the first item. Table 4's entries
also populate table 3 from index 96. Treat all these addresses as guest
words when inspecting the format on a wider host.

`stepReplaySweep` uses the low byte at +0x24 in gameDisplayState. Bits 7 and 5
enable the two sweep axes and bits 6 and 4 select their signs. A duration
of zero repeats a 320-frame sweep. Positive durations need at least two
frames because half the duration is the divisor. The mode table uses
270 and 450 frames, subject to the caller's time limit.

For kind 1 the camera copies position and eases rotation separately.
Only Y and Z wrap by 0x4000. The final comparisons in `smoothReplayPose`
store the step itself. The site check has different yaw arithmetic.
`classifySitePose` compares against positive 0x2000 twice. It returns
0 outside the allowed limits, 1 for the preferred region and heading,
and 2 for other accepted poses. The player passes adjacent position and
rotation fields starting at +8.

### World distance and sound release

- `worldDistance` (ace3 0x80083DFC) takes two positions with three leading
  signed 32-bit coordinates. Subtract modulo 32 bits before shifting right
  by 12. The sum of the absolute shifted components selects the scale.
  Above 0xB000 it recomputes from the deltas shifted by 15 and restores
  three bits after the square-root lookup. Above 0x58000 it returns
  0x100000. Preserve signed low-halfword GTE inputs, the nonpositive
  sum check and lookup truncation for replay and visibility thresholds.
- `resetVoiceReleaseOffset` (main 0x8012F5D8) clears one halfword at
  0x801CEB78. The voice allocator reads it at 0x8012F57C to adjust the
  low five bits of the release parameter, capped at 31. The stop path
  resets this shared offset. The name describes its observed behavior.

### Scrolling pictures and sound ticks

- Overlay 3 at 0x8011E474 takes the records at state offset 0x354,
  the active ordering table and the packet cursor. Even frames move the
  remaining pictures up two pixels. The scan stops at y >= 501 and
  advances the first index past entries with y < -49 before the last one.
  Each selected picture consumes five sprite words and two texture page
  words. The final two words are present even for an empty range.
  The ordering table links packets in reverse emission order. Keep GPU
  links as 24-bit addresses separate from native pointers.
- In main, the sequence tick calls 0x8012E0B8 at 0x8012DC68. This wrapper
  sign-extends both 16-bit indices and forwards them to `_SsSeqPlay`.

### Effect callbacks and movie input

- The resident pool at effect-state offset 0x36C4 has one allocation
  mask followed by five-word slots. A slot starts with two halfwords
  packed into one word, then three coordinates and a callback. The
  callback receives an integer and the slot pointer. A failed allocation
  for the first effect does not cancel the second attempt under flag 2.
  Preserve the conditional random draws for the particle pools at
  0x600 and 0x1098. Allocation failures change the random sequence.
- Overlay 2 passes 0x40 for kind 9 and 0x10 otherwise to 0x800FD408.
  When the wrapper polls `stepPictureMoviePlayback` (0x800FD028),
  case 2 masks the input word at
  game-state offset 0x12C with this argument. A hit sets the decoder
  flag at offset 4. The wrapper handles states 0x4000 and 0x10000
  without polling.

### Replay timing and marker trail

- `advanceReplayFrame` compares the old and requested targets after
  decoding a frame. The first selection takes effect immediately.
  Later changes start a 150-frame countdown. The update decrements it
  on the same frame, and switches targets on entry with a zero count.
  Compute position differences before copying the 64 playback records.
  The original cursor wrap uses a signed comparison of 32-bit addresses.
  Use offsets into the replay buffer for a native implementation.
- `resetMessageChannels` clears both masks and sets two arrays of 32
  signed slot numbers to -1. It leaves message payloads alone.
  `tickNarrowChannels` ages every pending entry but removes at most
  one expired head per tick, just like the wider queue.
- Overlay 3 stores 100 trail X positions at marker offset 0x14, then
  100 Y positions at 0xDC. Half widths and brightness start at 0x1A4
  and 0x26C. The initializer clears widths and brightness only.
  At the end tick the store at 0x8011DC1C advances the leg index.
  The check at 0x8011DDDC reloads that index and uses an eight-byte
  stride into the stack. Index one reaches the packed X endpoints and
  a word at stack offset 0xC with no visible initialization here.
  `drawCreditsMarkerTrail` at 0x8011D8F4 has just one timing pair.
  The second lookup at leg one is out of bounds in C. The original
  instructions use 0xFFE00136 as the signed lower bound. If the word
  at stack offset 0xC is at least 0x3AC0 as a signed integer, they emit
  two more shaded quads for the head of the trail (72 bytes). This is
  conditional on reaching the end tick. No second leg is established.

  Two interpreter runs starting at scene 7 with no button input exited
  at elapsed ticks 14938 and 14940, before 0x3AC0. Delaying both the
  zero-key header and the completion callback let the marker reach
  the end tick. In this control, 8011DE00 read the previous ready
  header pointer at 801FFF3C, last stored at 8002BB20. Its value
  0x80158594 was negative as a signed word. The extra pair was absent.
  The cursor advanced from +0x60 to +0x770 for the marker and to
  +0x78C after the picture.

The marker moves from (310, 180) toward (−32, 80) from tick 0x30FC
through 0x3ABF. The moving tile is 16 by 24 pixels. Its color and code
come from the four bytes at +0xC. The routine advances past the tile
without changing its tag. Each 100 ticks it records another trail point.
Fading starts 1,050 ticks into the move. Each segment has two shaded
quads linked into ordering table entry 3. The caller receives the cursor
after the final draw mode packet.

### Particle bursts and animated quads

- The callback at `0x80088A84` emits four bursts only at age
  `lifetime - 1`. The X offsets start at -0x1F4000 and advance by
  0xFA000. Sound 24 uses the original position when flag 2 is set.
- At `0x80080A94`, a failed central allocation still allows up to
  20 particles. The first failed particle allocation ends the loop
  before the next random draw. Preserve that order for replay.
- At `0x80085A94`, a zero frame divisor becomes one. Sizes below
  eight reset rotation. Sizes through 16 use 32-pixel cells, larger
  sizes use 64. The upper texture endpoints are inclusive. An even
  mode appends a draw command after the quad, advancing the packet
  cursor by 44 bytes. Odd modes advance by 40.
- Overlay 2 passes both the packet cursor and the ordering table to
  the map passes at `0x80106ABC` and `0x80106AE0`. The terrain pass
  reads the global table. The timer returns the input cursor unchanged.

### Effect noise and line slots

- `initEffectNoise` consumes 2,328 random draws. Each of the first 528
  halfwords uses a magnitude and a separate sign draw. Each of the 106
  words at 0x420 uses three groups of four draws. Average the low 11
  bits within each group, then subtract 0x400. The middle field omits
  its low bit. The next state field begins at 0x5C8.
- At `0x80088748`, early callbacks pass all three coordinates, including
  a possible negative Z offset. At age 80 sound 24 is conditional on
  flag 2. Ages 80 through 95 request four particles per tick, stopping
  early on allocation failure.
- The line dispatcher reads the low 16 bits of the mask at 0x3964.
  Bit zero selects the first 28-byte entry at 0x3968. Kind 3 packs
  widths into the low bytes of the first X and Y coordinates. Preserve
  the other 24 bits even for negative positions.

### Effect pool lifetime and flare layers

- `resetEffectPools` clears the allocation masks and all 32 callback
  pointers. Particle positions and callback arguments survive the reset.
  Only inspect a slot when its allocation bit is set.
- At offset 0x1098 ten masks precede ten groups of 32 particles. The
  update at 0x80084D04 also accepts the three groups at 0x600. It ages
  each live particle before moving it. Expiration clears the bit immediately.
  A zero low flag byte freezes motion while age continues to advance.
  Otherwise the position advances by velocity times 256 before drag and
  vertical acceleration modify the next tick's velocity.
- `emitFlareLayers` (0x8008B7AC) selects flare layers whose threshold is
  strictly below the input level. Kinds 0 and 1 emit four quads each,
  the others one. The caller checks for a positive level and the final
  entry has threshold zero, so the chain always has a last packet.

### Camera selections and tracked voices

- The seven-way switch at 0x80076F04 uses the first pair of modes for
  each of the three paired handlers. Selection 4 calls the single handler
  with zero. Values outside 0 through 6 leave the selection alone.
  The dispatch at 0x80073A30 uses the next phase of the same handlers.
- The voice selector at 0x8002F70C treats the object type as unsigned.
  Types 0 through 47 select one of five tracked voice presets. Other
  values leave the previous preset in place. The three sample IDs feed
  the channel initializers. Each preset ends with four parameter pairs
  whose first bytes are read individually by 0x8002F9AC.

### Projected part packets

- The quad writers at 0x800628BC and 0x80062A38 read a count followed
  by six-word or nine-word records. The projected coordinate array has
  165 packed words before the halfword depths. Keep a quad if the first
  clip result is positive or the second is negative.
- The quad writers average four signed depths before applying the supplied
  shift. The flat writer accepts depths from 16 and the shaded writer from
  31. Both reject depths at or above 0x77F8. The final record word packs
  the last two UV pairs. The two packets occupy 10 and 13 words.
- The shaded triangle path at 0x80062D68 takes eight words per record
  and uses MAC0 after AVSZ3, shifted by the part shift plus 10.
  It accepts the same depth interval as shaded quads. Only accepted
  triangles advance the cursor by 10 words. The ordering table keeps
  the low 24 address bits, so a native renderer needs a packet mapping.

### Coordinate effects and cell colours

- The callback at 0x80087C18 passes all three coordinates to 0x800878B4.
  Three vertically spaced particles precede eight randomized ones.
  Each successful allocation consumes one random draw. An allocation
  failure ends this stage, leaving the next two callback stages active.
- The position selector at 0x8009423C uses the same array for choices
  0 and 1. Choice 1 uses just the first five of seven positions.
  The other choices use groups of five, twelve and ten positions.
  Coordinates have twelve fractional bits. Each allocated callback
  starts with a staggered counter of twice the position index plus
  one random bit.
- The cell renderer reads a repeating pattern of 16 rows with two
  32-bit words per row. Each word contains eight four-bit colour indices
  in low-to-high order. The row index wraps after subtracting six.

### Mission and replay music

The mission selector at 80056964 reads a byte from 800B23D8. The 64 bytes
before the next object all index the 41 list heads at 800B2334. Trailing
zeros do not establish how many missions are playable. Of 43 records at
800B2124, records 19 and 37 advance once and the others loop back to
themselves. The separate 08E7 record at 800B2328 has no successor.

Replay setup at 8007F448 uses the first of seven looping records at
800B4334 by default. On the mission path it checks the selected track ID
and falls back on a zero result to entry 1 plus the signed mission
remainder modulo six. Preserve the high ID bits when queuing playback.
Rebuild the links by record index on hosts with wider pointers. The disc
stride is 12 bytes and the last word is a target address.

The preceding channel offsets are four vectors at 800B4124 and 31 pairs
at 800B4144. The wide path at 8007C9E8 loads only the packed XY word
in the rotation loop. Loading a full vector there would also overwrite Z.

### SPU voice attributes

Both programs have the same voice setter. A zero attribute mask selects
all fields, while the voice bitmap still gates each of the 24 slots.
A sample note updates the per-voice center before pitch conversion.
An explicit note overrides direct pitch when both bits are present.
Initialization walks the center notes backward from slot 23, writing
0xC000. The boot envelope reader reads halfword six of the same register
bank used by the setter.

Sweep modes 1 through 7 clamp signed volume to 0 through 127. Without
a sweep the low 15 bits pass through. Full ADSR words are written before
the individual fields. Updating the sustain rate also replaces bits 6
through 15 of ADSR2, including clearing bit 13. Preserve the order of
the volatile accesses. The trailing delay has no result consumed by
callers. A host audio backend needs the write ordering and device timing,
not a duration inferred from the host speed of that loop.

### SPU pitch conversions

The boot and game programs each use 12 semitone ratios and 128 fine
ratios. Entry i is the integer part of 32768 multiplied by 2 raised to
i/12 or i/1536 respectively. Note conversion carries every 128 fine
units into the note, corrects a negative remainder before indexing the
semitone table, rounds the final shift and saturates at 0x3FFF. The
voice setter supplies the high and low bytes of each packed note.

The inverse clamps large pitches to 0x3FFF and normalizes a positive
pitch until bit 15 is set. Both descending searches then have a lower
bound of 0x8000 at index zero. The fine result is rounded to an even
value, with carry into the next note. Zero pitch violates the first
search's precondition and leaves the index unset. Handle a stopped
voice separately before calling this routine on a host.

### SPU initialization and key changes

Both executables reset callbacks and run the low-level SPU setup before
starting the DMA event path. Only a cold start resets all 24 center notes.
Both paths clear the reverb settings, select the first of ten reverb work
area addresses (0xFFFE in register 0xD1), and reset the allocator, voice
masks and environment. The reverb mode selector checks for a mode below
ten before indexing the table.

SpuSetKey accepts modes 0 and 1 and masks the voice bitmap to 24 bits.
With environment bit zero set, the selected pair of buffered halfwords
is replaced. Overlapping bits are cleared from the opposite pair and the
pending voice mask accumulates the change. Otherwise the writes go to
the SPU registers and update live key status.

The ten buffered halfwords begin at 800C7EA0 in the game and 801CEDA8
in the boot program. The indexed SDK access uses a base 0x188 bytes
earlier so that register index 0xC4 selects halfword zero. On a host,
subtract 0xC4 from the index before addressing the buffer. The biased
address in the game lands inside the pad region but no controller data
is accessed by those register indices.

### Reverb depth and cached state

The resident game record at `800C65F0` occupies 12 bytes. Its first two
words are the mask and mode, followed by signed left and right depths.
The 20-byte stack record used when disabling reverb passes this same
prefix. Do not read the delay and feedback fields from the short record.

ACE3 selects one of ten 68-byte presets at `800B4D84` by mode. Each starts
with a zero mask followed by 32 halfwords in register order. A zero mask
writes the whole bank at `1F801DC0` through `1F801DFE`. Otherwise bit 0
selects the first halfword and bit 31 the last. In modes 7 and 8 a delay
update without a mode change selects bits 10–12, 16, 26 and 27. Feedback
selects bit 7. These updates can be combined without rewriting the other
registers. The caller's parameter mask and this register mask are distinct.

`SpuSetReverbDepth` updates both channels for mask zero. Otherwise bits
1 and 2 enable left and right independently. Each selected channel is
written to its hardware register and then copied to the SDK cache.
The cache at `800B4768` in ACE3 and `8019487C` in boot starts with the
mode and has no mask. The pending keys and request mask immediately
follow its 16 bytes.

## CD stream ring

`initStreamRing` divides the supplied byte count by 2048 in mode zero
or 2328 otherwise. Only whole sectors contribute. Each header takes
eight 32-bit words. All headers precede the payloads, leaving 504 or
574 words of payload per sector. All three cursor pairs start at the
same two bases. A host buffer must preserve this split layout.

The producer at 8002B760 rejects occupied slots (2) and wrap markers
(4) before reading a header. Byte 1 is the sector index within the
frame. A different frame starts only at index zero. A continuation
must advance by exactly one. Only the final sector publishes the
frame, marking all its slots ready and incrementing the frame count.
If the frame would span the end, the producer marks the tail with 4
and restarts at slot zero unless the head is still occupied.

## Lead guidance and terrain correction

The slots at 0x800692C4 and 0x800694CC predict a target from its position
and velocity. A zero speed uses one step. Flag 0x100 suppresses prediction.
The pose passed to [`getTargetAnglesIgnoringRoll`](flight.md#rotation-products-and-signed-target-distance) at 0x800319C8 starts at +0x1C, with rotation at +0x2C.
Preserve the three contiguous output halfwords at +0x58. Guidance replaces
the third with roll correction and clears flag 8 once the full correction fits.

0x800696D4 keeps the initial pitch when the returned distance is at most
0x1000 or the absolute roll is at least 227. Otherwise it projects twenty
steps ahead, clamps to world bounds and indexes the 256 by 256 terrain grid.
A zero cell ID clears pitch. For other cells the quotient narrows to signed
16 bits before the final limits apply.

The separate player check at 0x80076AC0 reads rotation immediately after
the position vector. It accepts nonnegative Y, pitch within 227 of 0x71C
and absolute roll at most 455. Its caller uses the result in mode 0x10.

## Common SPU mixer attributes

Both copies of `SpuSetCommonAttr` use the same 40-byte record. A zero mask
updates all channels. A master volume mode bit alone leaves the register
untouched. If the volume bit is selected without the mode bit, the write uses
the low 15 bits directly. Modes 1 through 7 clamp signed levels to 0 through
127 and encode the sweep in the high nibble. Other modes use direct volume.

The CD and external mix flags update bits 0 and 1 of register 0xD5.
Their reverb flags update bits 2 and 3. Each selected flag reads the current
register and preserves the other bits. Retain that order for device emulation.

The game initializes the CD path at 0x80025E38 with mask 0x3C3.
The mute toggle at 0x8002999C selects only CD mix (0x200). It leaves
reverb and external input intact. The separate CD matrix at 0x800299D8
clamps volume to 0 through 150 before optionally halving it across all
four routes.

## Display requests and calibration

At 0x80025BC8, `applyDisplayRequests` processes bit 0x40 before bit 1.
Bit 1 restores drawing and requests display restoration for the next call.
Mode 0 uses a pair of environments and mode 1 shares the third environment.
Movie playback sets 0x30 to override both frame pointers using DISPENV at
control +0x18 and DRAWENV at +0x2C. Their combined extent ends exactly at
the first frame. The overlay write at +0x44 enables background clearing in
the movie draw environment. When bits 4 and 8 coincide, the color clear wins.

Overlay 2 dispatches `drawColorRamps` from the table at 0x8010ACB8.
It emits four opaque quadrilaterals with black upper edges and red, green,
blue and white lower edges. The shared source at mode offset 0x10A begins
on a halfword boundary.

## Card format workspace

The formatter at 0x800AD808 clears a 128-byte staging frame. It visits
15 directory entries of 32 bytes starting at 0x800CBC98. Each starts
with status 0xA0, size zero and next link 0xFFFF. The second loop
initializes 20 replacement sector numbers at 0x800CBE78 to -1. The
following 16 bytes have no proven role. The frame at 0x800CBED8 holds
the write payload and the XOR of bytes 0 through 126 at byte 127.
The routine writes the header after the directory and replacement
records, then reads the header back and asks the BIOS to load the card.

## Card header writers

Both overlays build the same 0x280-byte header. The icon directory uses
byte offsets from its count word. The first image supplies the palette.
Only the active 128-byte frames are copied, followed by a separate
128-byte preview at +0x200. The writers assume one to three frames and
leave inactive frame bytes untouched. Validate external input before
calling equivalent host code.

### Mission block selection

The resident loader at 80038B2C reads the mission data pointer at state
offset 0x260. A leading word of 3 selects a container. The next three
words are byte offsets from the container base, indexed by rand() % 3.
Otherwise the input is already a mission block. The loader publishes the
selected block before calling 8004D1AC. Keep the random draw conditional
when replaying this sequence. The separate pointer at state offset 0x264
addresses the object index table.

### GPU queues and movie buffers

The control writer sends the entire word to GP1, then saves its low
byte at the index selected by the high byte. The getter reads this
unsigned byte from RAM. Direct GP1 writes bypass the array. Reset
clears 256 bytes, leaving an eight-byte gap before the draw queue.

Each program has a zero-initialized 128-byte GPU environment,
followed by separate width and height tables indexed by GPU type.
ResetGraph reads the low halfword at a four-byte stride. Types 0
and 1 use 1024 by 512, and type 2 uses 1024 by 1024. These bounds
apply to the drawing area independently of the display resolution.

Changing the GPU queue setting resets the driver with argument 1 and
clears DMA channel 2's callback. Setting the same value again skips both
actions. The draw-sync callback has its own slot at GPU state offset 0x0C.
Both setters return the previous value.

The boot ordering table ends in two five-word packets at 80192FE8 and
80192FD4. ClearOTagR first asks the driver to clear the table, then links
its first entry to 80192FE8 and that packet to 80192FD4. The low 24 bits
hold each address. A host implementation needs to translate those links
before using them as pointers. DrawOTagEnv keeps the packet length when
it inserts the caller's table address, queues 64 bytes and caches the
resulting drawing environment.

ACE3 uses the same packet contents at 800BBA24 and 800BBA10 respectively.
The draw-mode builders at 80127054 and 800A9448 keep page bits 0–8
and 11. Dithering
sets bit 9 and drawing into the display area sets bit 10. The command
byte is E1.

The resident and second-overlay movie players share a 0x44-byte request
layout. The two points at offset 0x24 are frame origins in VRAM. Overlay 2
starts with 192 by 128 rectangles at (832, 256) and (832, 384). It allocates
two 0x400-byte command buffers. Those buffers are separate from the pair
of two-word ordering tables inside the request.

### Resident resource flags and streamed quads

At 8002CB58 only stream modes 1 through 3 consult the resource index.
The result is bit 31 of its first word. The adjacent helper at 8002CBA4
reads bits 29 and 30 separately.

The 11 inputLayouts at 800B03AC have 20-byte entries. Layout 10 uses the
textured quad path at 8002D10C. Each nonzero slot selects a one-based
frame. Divide the zero-based frame by the row count to get the column
and use the remainder for the vertical texture coordinate. The column
advances the CLUT by 64 modulo eight columns and the page every other
column. Screen height is twice the texture height minus one. Empty slots
consume no packet space. Layout 9 uses the separate VRAM copy path.
The 30 four-byte entries in inputSpriteRects at 800B0488 feed
queueExtraInputSprite at 8002D560.
In the sprite path at 8002CE70, bit 4 at layout offset 0x0F enables an
extra sprite after at least one slot has drawn. A nonzero selector at
800BCE8E chooses the rectangle using a one-based index. No bounds check
precedes the table access. A port should validate the selector before
looking up the rectangle.

The extra sprite uses the layout color and transparency. Layout 0 places
it at (132, 56). Other layouts subtract (4, 6) from the first position.
The selected rectangle supplies UV and dimensions, with CLUT 0x7FD8.
The sprite and texture page consume seven words. The page command
0xE1000236 links last, so the GPU sees it before the sprite.

The 512 signed pitch adjustments at 800B0500 run from -1113 through
zero at index 256 to 2326. The caller clamps to the table before adding
the adjustment to the packed note through 8002E64C.

### Memory card status in overlay 2

`saveSlotName` at 800E425C reads the active record at index zero and
the three card records at indices one through three. The name starts
eight bytes into each record. Indices four and above return the same
empty string at 800CCDB4 as `emptyMenuText` at 800E4560. Both return
read-only views. The observed callers use only indices zero through
three. A host menu should check the index before lookup and display
the 12-byte name field as bounded text.

The state machine and its reset path use one 0x360-byte allocation.
Offsets 0x348 through 0x351 hold five pairs of bytes indexed by port.
The status query at 800E267C follows the same nested switch as 800D3D90
in overlay 1. With the first flag clear, only a primary status of 2
returns 6. All other primary values return 0 on that path.

### Replay records and motion messages

The group 1 writer at `8007E1CC` reserves four words before checking the operation. Operation zero
writes a six-bit slot starting at bit 9, followed by X, Y and Z. Each
axis stores an arithmetic right shift of the angle by two in the low 12
bits and of the position by twelve in the high 20. Sign-extend each field
independently on playback. The unused header bits may retain old values.

The group 2 writer at `8007E2B0` uses a seven-bit slot. A launch
occupies six words. Velocity X,
Y and Z occupy signed halfwords at offsets 2, 4 and 6, in units of 64.
The pose begins at offset 8 and the final word holds the kind. Operation
2 uses four words, with a parameter at offset 2 and the pose at offset 4.
Operations 1 and 3 use just the header word. Only the low seven bits of
the slot argument are consumed. Two other argument words carry addresses
or scalar values depending on the operation. Preserve that distinction
when moving to wider host pointers.

The particle reader at `8007E998` selects the command with bits 7
and 8. It rescales angles by 4 and positions by 4096. Its callee
reads rotation 16 bytes after position, so pass a complete pose.

The object copy at `8007E6D8` always replaces the first word. Bit 14 of that
word enables copying the state word and three coordinates. The last three
words of the 32-byte destination survive both paths.

`8007ED9C` and `8007EEAC` reserve four and five words respectively. Both
write class 3, clear bits 7–8, preserve bits 9–23 and put the kind in the top
byte. Each following axis word contains position bits 12–31 below velocity
bits 12–23. Interpret the high 12 bits as signed. The longer form leaves
the fifth word to its caller. Portable readers should extract these fields
from little-endian words explicitly because C bitfield layout depends on the ABI.

### Overlay 2 panel options

`800D47DC` draws the option pair at (40, 335) and (122, 335). The byte at
context offset 0x8B selects the first rectangle. For indices 0, 6 and 8,
a value of 1 at 0xA0 reverses the pair. Both calls use style 2 when row 4
is selected and style 1 for the other rows. The second call continues at
the stream pointer returned by the first. The four line sets have 15, 10,
13 and 13 entries. Use those counts when reading their padded order arrays.

### Aircraft tuning and selection

`aircraftSpecForId` selects one of 24 pointers at 800B3AC8. IDs 1 and 12,
2 and 13, 8 and 28, 14 and 18, 15 and 19, 17 and 29, and 22 and 30
share records. The default selects slot 0 at 800B2DA8. The preceding
140-byte record at 800B2D1C is outside this table.

Each record starts with 29 signed flight parameters. The two flight paths
read the same pitch, yaw and roll rates at offsets 0, 8 and 12, speed cap
at 0x3C and thrust at 0x48. Player initialization caps the count at 0x7C
against the selected weapon capacity. The value at 0x84 is 100 in every
record. Difficulty 2 or higher overrides it with 30 during initialization
and on the reset path at 8006D078.

### Textured panel packets

The option and label calls to `800D1588` append one 40-byte textured
quad. The source x coordinate is in VRAM words, so the 4-bit texture
starts at four times its remainder modulo 64. The source and screen
rectangles both use inclusive end coordinates. The blend argument
selects the texture page blend bits. The palette is 0x55A. The packet
links into the second ordering-table entry. For a host renderer, keep
that table address distinct from the 24-bit links stored in packets.

### Terrain submission and grid ownership

`8005E6DC` starts the cell list in the caller's packet buffer. The list
builder terminates it with flag 0x200000 and returns the following address.
That address becomes the first primitive cursor. The draw routine reads
the list from its start, uses two temporary rows of 32 screen coordinates,
and advances the cursor. A final two-word draw mode packet links into
ordering-table slot 0xFFE. The caller stores the resulting cursor.

The scratchpad at 0x1F800000 holds pointers into those temporary rows.
Their lifetime ends on return. The three translation words at offset 0x14
end immediately before the projected points, so a host implementation
must avoid copying a padded four-word vector across that boundary.

The grid routines use GP-relative accesses to both terrain origins,
while submission uses full addresses. Splitting before the grid tests at
8005F124 reproduces both forms and places the grid diagnostic string
after the strip packet. The exact original object boundary remains open.

Camera flag 0x04 queues sixteen copies of the same 16 × 24 VRAM strip
from (320, 280) to (320, 256). At 8005EFF0, `queueStripMoves` consumes
the first sixteen entries produced by `buildRangeThresholds`. The caller
passes the ordering table starting at slot 1. The final 0xFFE sentinel
does not get a packet. Equal thresholds prepend multiple moves at
the same depth. The packet cursor advances by 96 words in either case.

When camera flag 0x200 is clear, `queueRangeCopies` at 800943A8
uses the same depths. Even entries copy a 16 × 64 strip. Odd entries
chain two packets of two 16 × 16 copies into the same destination
at (320, 256) through (335, 319). Each packet disables mask writes
before copying and restores the mode selected by bit 2 at offset 0x5C8 of the state pointed to by 800BCF90.
The single-copy link assumes an ordering-table entry with length zero.

The 17th depth (0xFFE) receives a drawing area, masked fill and restore
chain. The low 24 bits of the color come from the terrain state.
For the restore, the PSX reads aligned little-endian pairs from the draw
environment and offsets 0x298 and 0x29A. A host renderer should pack the
signed fields explicitly and use indices for links. The complete
sequence occupies 288 words, including all tags.

Overlay 2 copies a 64 × 256 strip from (704, 256) to (832, 256).
The picture viewer stores the backup from the destination and reloads
it into the source rectangle on return. The 16 × 1 sample at (1008,
209) is a separate read into the palette buffer at offset 0xBC.

At 80079564 the three camera preset indices select mode bits 0x10,
0x20 and 0x40 from 8002474C. All three use the first object slot.
The caller in player_flight supplies only indices 0 through 2.

### Mission cues and menu stream records

`80056A54` stops playback, then uses the mission and cue indices to locate
a 12-byte Track unless the cue is 0xFF. The 61 pointers at 800B29F4
select among 125 records. All next pointers are null. The completion
callback sets the flag at 800BD01C. The 0xFF path has no defined result
in the current C reconstruction.

A separate small-data pointer at 800BCD94 identifies 31 records starting
at 800B2AE8. The menu stream paths index these by the byte at offset
0x3A8 of the game state. The first short selects the stream, and the
second is tested against 1. The two handler arrays immediately following
these records are referenced separately from 800B0184 and 800B0194.

### Object flag counters

At 80045768 slots 2 through 63 require both 0xC000 bits and a counter
record. Bits 0x40 and 8 gate separate signed halfwords that saturate at
32767 and reset when their bit clears. Only slots below 32 update the
bit-4 counter. Its incremented value is compared against the signed
halfword at offset 12 of the slot parameter record. Reaching the threshold
sets 0x02000000. Clearing bit 4 resets this counter without clearing the
latched flag here.

### HUD labels and panel messages

At 80041120, `initPanelPackets` allocates a 16-byte directory and two
0x278-byte GPU packet buffers. The first two directory words hold the
buffer addresses. The separate sprite run at +0x68 has 16 entries.

The three sprite writes starting at +0 overlap the tile run. The last
sprite starts at +0x28, where the first tile later replaces its packet
length and command. The green channel and the halfword at +0x36 survive
that second initialization. Preserve the write order when translating
this shared storage to a host layout. The two portrait quads at +0x1E8
and +0x210 use texture pages 0x25 and 0x36, respectively.

The icon writer at 80040740 uses the low byte of the kind. Zero skips
allocation. Icons 1 through 3 are right-aligned two pixels before the
supplied X and have separate color choices. Their rectangles precede the
two label tables. At 800B1254 the 29 layouts select one or two rectangles
from the 30 at 800B1424. A second index of 255 omits that sprite. The low
style nibble controls blinking and the high nibble selects the extra strip.
The cue tick is signed and is compared before the live counter advances.

### Overlay 2 decoder workspace

800FC764 reserves the decoder, the stream buffer, two inputs and ten outputs
in order. Each buffer size rounds up to a word independently. The descriptor
passed to 800FC600 is 72 bytes on target. The two phase origins begin at
offset 64 after ten 32-bit pointers. Use the returned end pointer when
chaining allocations. Host pointer widths change the native layout.

Picture playback uses three separate states. The viewer sets
`pictureMovieState` at graphics offset +0x114 to 0x4000 to start playback.
`beginPictureMovie` sets 0x8000. When the playback poll returns nonzero,
`stepPictureMovie` writes 0x10000. The stream request has its own step
number, independent of these values.

In request step 2, a stop changes the request to step 3 but the current
poll continues. A nonzero return from `decodeAvailablePictureMovieFrame`
sets `decodeStopLatched` at decoder offset +0x11064. That routine returns
one for a stop already pending on entry. A timeout sets the stop request
and returns zero on that call. The latch and the output completion byte
are separate. The caller tests the output byte when it finds the latch
already set.

### Mission display and formation data

The mission cue selector uses a stride of 11 bytes. Event 3 at 80048C0C
rejects selectors 7 and above. Slot zero maps to 255, and the game reads
the mission byte before testing for 255. For a zero selector and a mission
index of 38 or more that read would pass the end of the 672-byte table.
The caller supplies the object type byte at offset 3. Reachability remains
unverified. Check the sentinel before indexing in a native implementation.

The group routines at 8004BD18 and 8004BD68 use separate index tables for
position and roll. The row is group size minus two. At 8004D4D0 two word
stores populate eight step IDs in target byte order. Each ID selects a
32-byte parameter record. Keep the byte order explicit on other hosts.

At 80046928, `advanceObjectStep` increments the signed index at slot
offset 0x24. Starting at -1 selects the first ID. Script command 0x1F
stores the requested index minus one and marks the actor ready for the
next update. An index already at seven or higher, or a next ID of 0xFF,
returns one without changing the slot or actor. On success the function
stores the new index and record pointer, copies the step fields to the
actor and returns zero. Only then does `updateObjectSteps` reset the
four actor bytes at 0x3C, 0x3D, 0x62 and 0x63 to 0xFF.

The 52 display records at 800B1A10 reference 81 active lines. The second
line of a one-line record still has a pointer to the empty string. Space
advances by ten without allocating a glyph. The 39 texture rectangles
cover letters, punctuation and digits. Flag 1 sends a byte selector, while
flag 2 selects one of eight 12-byte stream commands.

### Movie frame dispatch and screen strips

At `800396E8`, mode 0x10 starts a stream and mode 0x40 finishes it.
The waiting path switches to frame processing when at least four buffers
are ready or the callback has fired. A wait of 150 polls requests mode
0x40. Playback normally needs two buffers, but the callback allows the
last chunk to drain. The header byte at +8 gives the frame count. Frames
are 0x23C bytes apart. The first word gives a byte offset, rounded down
to a whole word for the secondary payload. Commands begin at byte four.
Stages 0x25 and 0x4B skip that secondary payload.

The frame count and current index at 800BCF88 and 800BCF8A are signed
halfwords. The poll count at 800BCF8C is a separate word. Switching to
frame processing resets the index and poll count. The next chunk supplies
its own frame count.

At `8008F950`, the GPU chain starts with a mask command followed by two
six-word packets at x = 0 and 256. Each draws a 256 by 240 strip. When
given an offset, the routine brackets the pair with draw-offset commands.
The cursor advances 14 words without offsets and 20 with them. The UV
write clears only the low halfword. Preserve the upper half and the
length bytes when splicing the chain into an ordering table.

### Movie slots and menu glyphs

The secondary payload passed to `applyMovieSlots` has a 24-byte listener
pose followed by 24-byte entries. Movie setup initializes two tracked
slots. Matching object IDs keep their slots when the entries change
order. Object zero is valid. Each entry supplies a signed ID at +0,
coordinates at +8, +12 and +16, and a starting distance at +20. The
mixer subtracts the current distance from this supplied value.
`updateSoundDirection` uses zero closing speed when the supplied
distance is zero or 0x100000, or the magnitude of the difference
exceeds 300. After mixing, the caller tests entry four (zero-based)
against −1. The branch
at 80030724 returns to the same entry without advancing the index.

In stage 3, movie index 1 selects stream 0x1848. Its 215 chunks supply
688 frames, with `movieFramesLeft` descending from 690 to 3. A waiting
poll skips the slot update. Each processed frame can call
`updateApproachSound` twice. For an untriggered slot with signed Q12 Y
below −0xC00000 and unsigned distance below 1024, closing by more than
16 selects a sound by sign. Closing by 9 through 16 draws a sample index.
Every eligible call then draws a note offset, even when no sound starts.
The check for an idle voice comes after this decision.

Mode 0x40 setup restores the saved scene before object drawing. The
restored aircraft can consume throttle-trail random draws on that poll,
before the next flight update.

Overlay 1 uploads one 4 by 16 VRAM rectangle per two-byte character via
`LoadImage2` at 800AA8E0. It reads the low byte of each glyph row first,
most significant bit first within each byte. The first bit goes in the
low nibble. The sixteenth row stays blank. A missing glyph uploads a
blank tile and advances normally. The seventeenth tile starts at (832,272).

### Secondary stage data and display lists

At 80035F98 the four-word header precedes two packed tables. The loader
moves the prefix ending at header entry 2 below 801FB700, fixes two
pointers by the word displacement, then expands both tables consecutively
after the header. It relocates six offsets per record in the first table.
The secondary record count at +0x1040 sits between the primary counts.
Keep the copy separate during expansion and translate PS1 addresses
before applying the displacement on a host.

The display copy queues a six-word DR_MOVE including a texture cache
flush. The fade command links a mask change, texture page, full-screen
tile and mask restore ahead of the previous ordering-table head. Negative
intensity selects subtractive blending and positive intensity selects
additive blending. The packet takes the magnitude in all three channels.

### Particle and map quads

- At 80082A3C a failed allocation consumes no random numbers. The first
  draw sets lifetime and size. One more draw supplies three overlapping
  eight-bit jitter windows at shifts 0, 3 and 6.
- At 80085EAC the high half of the animation word is a signed divisor
  with zero treated as one. The low half selects a 32-pixel tile. The
  ordering link covers nine payload words for odd blend flags and ten
  for even flags, including the trailing E1000220 draw command. Pass
  the original quad to 8008591C after advancing the cursor.
- Overlay 2 at 80102D1C updates both map buffers at offset 126C.
  Each row spans 24 screen pixels and 12 texture pixels. The lower
  texture coordinate stops two pixels short of the next row boundary.
  Preserve the row origin at view offset 86 across this command.

### Overlay 2 list transition and marker targets

The list keeps drawing while channel 2 is active. At 801092BC the
64-entry view ordering table is spliced into main entry 3. Once idle,
exit code 1 starts the load transition and code 2 clears both state
bytes and releases the list allocation.

At 801093E8 a missing file uses the image upload shortcut. Otherwise
wait for the shared loader flag to clear before relocating the four
entries. The list retains the original allocation at offset 4004.
The secondary records live in a new 64 KiB allocation, while the
effects still reference entry 1 of the original. Preserve both
lifetimes in a native implementation.

At 80102AA8 the heading uses signed 16-bit target coordinates minus
the current position. The distance instead narrows the differences
before squaring. The command duration is a signed divisor and must be
nonzero. At 801009AC each of 48 points consumes six random draws.
Horizontal offsets use independent angles and radii, round toward
zero, then move another 384 units away from the axis, positive at zero.

### Controller command transactions

Both boot and game reject a busy port before replacing the phase,
callbacks or alignment pointer. The six-byte alignment remains owned
by the caller through the receive callback. For each actuator the
receiver counts matching slots and checks byte 2 of its five-byte
descriptor, treating zero as a minimum of one. Insufficient slots
become FF, and slots outside the actuator range keep their prior
mapping. Completion sets phase FE even for an empty actuator list.

The mode and lock inputs are stored as bytes. Compare the low mode
byte to the port's current offset. Phase 2 sends those two bytes,
while phase 3 sends all six mapping bytes. Boot and game use different
command and length offsets in the port.

### Overlay 2 progress and glyph packets

The picture viewer at 800EDF84 draws a two-pixel-wide bar starting at
(107, 151). Its lower edge advances up to 106 pixels for a full ratio.
The denominator at F3C must be nonzero.

The sprite glyph writer at 800F3F2C indexes the font with an eight-bit
difference from the first character. It links a four-word payload,
advances by the width table or cell width plus one, and consumes one
sprite. Both the upper view and full state address the same cursor.

At 800F4C04 the replay draws two stacked textured quads per sample.
The signed time divided by four indexes the path. Each sample moves
both halves together. The quads use adjacent 64-row texture regions
and one ordering-table entry. Keep the second packet at the head.

### Stream zoom and HUD packet geometry

Stream kind 6 (80059E1C) draws one 256 by 280 quad at (32, 100)
on ordering-table slot 3. The entry's first two parameters give the
texture center in their low bytes. Its third parameter divides both
dimensions and must be nonzero. The origin wraps to eight bits before
packing. The right and bottom endpoints use the scaled span minus one.
The active set selects the texture page and palette together.

The HUD renderer at 8005C680 emits the low four decimal digits at most,
right to left, with a single digit for zero. The two quads share a
center at (20, 137) and use opposite offsets from that center. Preserve
the arithmetic right shift after negating the cosine product. The
prelinked quads and base sprite precede the digit sprites in the list.

### Stream frame ownership and menu indices

At 8002B9EC a successful read returns zero and hands out the current
header and payload before advancing either cursor. State 4 clears the
marker and restarts from the first pair. State 2 carries the sector count
at byte 2. The two strides are measured in words and need not agree.
When channel tracking is enabled the reader copies the last 16 header
bytes into the selected slot. Consumers still release the frame via
8002BBE0. The movie decoder can hold it across multiple calls.

Overlay 2's page uploader at 800D0830 and selection uploader at 800D0970
read the icon byte at offset 5 in the same eight-byte record. Both use
the absolute entry index. Only the page's separate label array subtracts
26. Keep the prefix when mapping entries to host resources.

### LIBGPU byte fill

The LIBGPU reset paths in both executables clear the 256-byte control
cache and the 64-entry drawing queue with a byte fill (8012892C in main,
800AAD20 in ACE3). Its count is in bytes, zero leaves the buffer alone
and only the low eight bits of the value are written.

## Overlay 2 scene palettes and trails

The 16 by 8 rectangle at graphics state +0xD8 starts at VRAM (1008, 248).
The fade at 0x800F7C24 interpolates rows from the buffer at +0xD4 to
the buffer at +0xD0 over 25 steps. The direct upload at 0x80108478
uses selector zero for the target and one for the source. Both return
the GPU queue result. Other selectors leave 1 in the return register
without calling the GPU. The list transition ignores that result.

The effect initializer at 0x80101570 allocates three histories of 15
angles and positions each. Its five local vertices are a centre and
four corners at quarter turns starting at -0x200. Divide signed sine
and cosine by 32 with truncation toward zero before packing X and Y.
The projection at 0x801017A8 consumes all five vertices.

## HUD packet buffers and target turns

At 80042938 the game allocates a 20-byte list with two buffer addresses
and three counters. Each 0x1450-byte buffer holds 128 three-point lines,
128 two-point lines and four triangles. The initializer sets green on the
three-point lines and triangles and leaves the two-point colors to their
emitters. All three groups use semitransparency. At 80042BF4 the game
resets the counters and selects a buffer. At 80042C2C it links the active
packets in group order.

At 80044474 the turn toward a target wraps over 0x4000 units. An exact
half turn becomes negative. An already aligned target returns zero so
the caller can advance from state 1 to 2. A step that reaches the target
still returns one on that call. The driver writes the difference between
the limited turn and the current Z rotation before applying the minimum
step and overshoot checks. Preserve the signed 16-bit narrowing of the
step after the fixed-point multiply.

## Special radar position

The caller at 0x8003DE5C copies a 24-byte record from 0x80023DEC when
`missionSlot` is 0x12 or 0x25 and `sceneArgument` equals 1.
`drawSpecialRadarPoint` (0x8003E274) shifts X and Z right by 12 before
subtracting the radar origin on X and reversing the subtraction on Z.
If either absolute delta reaches 0x4000, it shifts both deltas right by
four before squaring and shifts the integer square root left by four.
The range check accepts equality. The rotated offsets must also fall
between −31 and 31 before adding (44, 46). The wing angles subtract
the point's halfword at +0x12 from the radar heading.

## Overlay 4 console text

The console script at 0x800D0D50 has 157 four-byte commands including
the stop record. The second byte gives the delay before the command
runs. Opcode 1 emits the third byte. Opcode 3 uses the fourth byte to
select a player name character at context offset 0x948. Both passes
read indices 0 through 7. The script stays on disc. Opcode 2 selects
one of 16 lines by the fourth byte. The pointer table at 0x800D0D10
and the purge list at 0x800D0FC4 refer to separate, adjacent parts of
the overlay string pool. The pool stays in the disc input.

Opcode 4 at command 80 advances through 332 names in pairs. There are
320 distinct names by address. Keep the repeats in place because the
suffix depends on the slot, with boundaries at 10, 83 and 104. The
reader tests the *next* pointer for null after displaying each name.
On the last pair the interpreter advances once inside the handler and
again in the common step, taking the wait byte from command 82.

## Overlay scene entry

The dispatcher at 80026350 runs the loading steps until the requested
overlay is resident. It then selects a callback from that overlay's
table using the current scene step. All four overlays share the load
address 800CBFE8. A host implementation must resolve the table against
the loaded overlay before calling any entry.

| Overlay | Resident descriptor | Step table | Entries |
| --- | --- | --- | ---: |
| 1 | 800B0174 | 800DCB00 | 4 |
| 2 | 800B0164 | 801097A8 | 9 |
| 3 | 800B01A4 | 8011E854 | 2 |
| 4 | 800B01B4 | 800CF2A8 | 2 |

The resident descriptor at 0x800B0164 pairs overlay 2 with the nine
handlers at 0x801097A8. Slot 7 dispatches the five callbacks at
0x8010982C. Slot 8 uses a separate two-level table at 0x80109814
and ignores the selected callback’s result. Those inner callback
signatures still differ and need review before native dispatch.


## Flight HUD input

The frame path calls `submitStageHud` at 80033814 when stage flag 1 is clear. It builds the argument to 8003A0B4 at stack offset 10. The store at 8003391C passes the view pose pointer from 800BD0A0 in the last word at offset 38. The zero sight offset used for the fallback sits separately at stack offset 50. The pointer at offset 34 identifies the camera block. Keep these pointers distinct when reading the HUD fields.

With camera mode bit `0x100` set, the low six bits select an object.
Slots 0 and 1 use the control sight offset and pitch. Later slots take
pitch from the selected object and use a zero sight offset. Camera-only
mode uses the camera pose with zero pitch. The temporary zero vector
belongs to the caller and remains valid only through the HUD call.

`updateLinkedObjectFlags` scans slots 2–31. It clears object bit
`0x8000` before testing eligibility. For an active entry, either child
link can set this bit if the linked object carries bit `0x40`. The
sentinel `0xFF` means the link is absent. Child slots can be outside
the scanned range, so keep access to the full 64-entry table.

### LIBGPU horizontal display timing

Both copies of `PutDispEnv` select a pair of horizontal endpoints for
each video standard. The row stride is 20 bytes. The second halfword
at offset 2 is the right endpoint of the same pair. Width thresholds
281, 353, 401 and 561 select the five columns. The corresponding clocks
per pixel scale the horizontal screen offset and the four-pixel minimum
span. For a zero screen width the default span is the difference between
endpoints. Preserve the 384-pixel mode's 2688 clocks in both rows. The
other four modes each span 2560 clocks before adjustment.

The display origin goes to GP1 on every call. The mode check compares
the display rectangle and the four bytes starting at `isinter`, including
both padding bytes. On a change the driver reads the video standard,
sends the mode and sets the caller's `pad0` to 8. This forces the same
range update as a change to the screen rectangle. That path reads the
standard into `pad0` again before caching the whole environment.

### Lead guidance and delayed effects

The first two lead guidance entries let flag 0x100 suppress target
velocity. The fifth entry always uses velocity. All three start with
a prediction scale of one if speed is zero, then apply the same turn
limits and roll correction.

When a slot expires, flag 0x10 scans all 64 objects. The first distance
check subtracts each coordinate in 32 bits and shifts each signed
difference right by 12 **before** taking its absolute value. The sum
plus the signed halfword at object offset 0x4A must be at most three
times the range. The exact distance check includes the boundary.
Flag 0x20 instead selects one object by the low six bits at slot
offset 0x70 and uses the slot range to compute the delay.

Both paths require object bits 0x4200 and reject overlap with the
source mask 0x1C0. A full 32-entry queue drops new requests. A delay
of zero expires on the next tick because the countdown is decremented
before testing for a negative value.


### Stage disc check

The second callback in `discCheckSteps` treats status zero as pending,
even for a stage accepting both discs. Otherwise a mask or status of 3
finishes with result zero. A matching disc finishes with result 6.
A mismatch requests another read. The prompt depends on the required
disc and whether a retry has already occurred.

### Terrain row masks and cell list

`buildTerrainCellList` walks the 32-bit masks starting at TerrainGrid +0x60.
It samples a 256 by 256 table of signed halfwords. Coordinates outside
the map repeat within the nearest eight-cell edge strip. A zero low
nine-bit index suppresses the entry even when the grid mask is set.
The first emitted cell of a row sets bit 22. Later entries set bit 27
and also bits 25 and 26 when both the current column and its left
neighbor emitted cells in the preceding row. Preserve sign extension
when combining the index and flags. Only the flags word is written for
the bit-21 terminator. The next packet starts after that whole entry.

### Overlay 2 menu ramps

After drawing the active scripts, `emitMenuDrawScripts` calls `stepMenuRamps`
once. The menu pointers at +0x50, +0x54 and +0x58 select 16 signed
halfwords each for current value, limit and state. State 1 increments
toward the limit and state 3 decrements toward zero. The transition
to state 2 or 0 happens on the call that sees the endpoint already
reached. A value beyond the endpoint stays unchanged.

### Overlay 2 picture quad command

`definePictureQuad` consumes 16 bytes at the picture command cursor.
It copies the last four halfwords to the selected 32-byte slot at +0x1450
and initializes the corresponding textured quad in both packet banks
(+0xF4C and +0x11CC). Each bank fits 16 quads. Blend -1 disables
semitransparency. Values 0 through 3 select the texture page blend
mode. Other values still enable semitransparency with mode zero.

### Stage draw buffers

`renderStageFrame` selects the ordering table and packet buffer from the
two pairs at +0x18 and +0x20 before stage setup. Setup can change the
four signed offsets at +0x28C. The draw routine then derives the
origin and center offsets at +0x294 from the active draw environment.
The rotation matrix at +0x2C is also loaded by the effect renderers.

### Model setup callbacks

The game selects six plain-model setup slots at 0x800B2C48 and three
part-model slots at 0x800B2C60. Index zero skips setup in each table.
The part record has five vertex pointers and five model pointers.
Animation replaces vertex streams 2 through 4. The part renderer stores
the axis filter at scratchpad +0x3FC before calling the setup function,
which can use its own view of the scratchpad. The following 20 bytes
after the three part slots are zero and their ownership is unresolved.

### Overlay 2 loading bar

The bar uses the ratio at +0x1CC over +0x1C8, scaled by 115 and
clamped to a width of 0 through 114. After drawing the quad the loop
updates six script slots numbered 1 through 6. Each iteration reads
the ratio again and scales by seven. Preserve the divisor initialization
to one in the startup path.

### Overlay 2 scaled textured quads

Draw opcode 3 consumes a 32-byte operand. A slot mismatch skips the
command before it reserves a packet. A failed segment transform leaves
the reserved packet unlinked but still advances the packet cursor.
Texture modes 0 and 1 scale the horizontal source extent by four and
two respectively. Both embedded script banks use mode 0 for this
opcode. The original leaves the scale undefined for other modes, so
validate the mode before processing external scripts in a port.
Blend 255 disables semitransparency. A texture endpoint of exactly
256 is reduced by one before the coordinates are packed.

### Controller samples

Each of the eight 26-byte records starting at game state +0x50 owns
six actuator output bytes starting at +2. The controller driver binds
that region directly. The device and status bytes at +12 and +13
precede held and newly pressed buttons and four 16-bit axis samples.
The first sample feeds the frame input mapper. Its six mapped axes
are separate from the four raw values.

### Tracked voice updates

Each tracked slot keeps three stereo volume pairs at offsets 0x50,
0x54 and 0x58. A channel ID of 255 in any of the three positions
skips the whole slot before consuming its pending flags. Initialization
loads a preset and sets up separate envelopes for the first and third
channels. A release or an unassigned object mutes all three channels.

The update limits each stereo component to a change of 512 from its
previous value. When bit 0x20 of the game state flags at +4 is set,
the three target volumes are reduced to 30 percent and the limit rises
to 2048. The alternate voice takes a separate half-volume adjustment.
Preserve the signed division and the order of limiting and saving the
new values when implementing the mixer in a port.

### Overlay 2 map and preview dispatch

The first two entries at 0x8010B1E8 select the map introduction and
the map screen. The first pair doubles as phase zero of the screen's
own table at 0x80112BE0. Bytes +0x9D4 and +0x9D5 of the map view
select a phase and a step. The three phases have two, three and two
steps. The dispatcher discards callback results. Two callbacks still
have provisional integer returns, so a port should use typed wrappers.

The map reads the stage index at context +0x38C. The 64 tracks at
0x801127AC use the resident audio queue's 12-byte Track layout.
A signed ID of -1 skips map setup. The first track duplicates stage
one, while the separate 60-row table at 0x80112AAC has ID -1 at
index zero. The other 59 IDs agree. Keep those two lengths distinct.

Only stages 2, 14 and 31 set the second halfword of the shorter
table. Both flag values select input layout 2. A set flag also
passes ground bundle slot 6 to ignoreMenuBundleEntry, which simply returns
zero in jpn1. No extra loading behavior is implied by this call.

updateMapScreen reserves one tile before emitting the marker list.
Hiding the map suppresses the ordering-table links for the markers
and map quad. Preserve cursor advancement even when links are hidden.
The card panel uses slot 8 as its visibility and slide state. Its caller
must supply state 0 (hidden), 1, 2 or 3. The picture step at 0x800F26EC
returns zero only on its selection path. The menu dispatcher consumes
no result.

The middle phase starts at 0x801062B8. It clears the halfwords at
0x80112E2C and 0x80112E2E and initializes 32 textured quads in each
buffer at +0xB8C. Each frame bank in the map view gets two 60 by 69
semitransparent sprites, three draw modes and two 56 by 12 sprites.
The three arrays begin at +0x8D4, +0x924 and +0x96C. Keep their strides
of 40, 36 and 40 bytes when switching frames.

The last word of the overlay at 0x80112E30 starts null. It holds the
preview allocation of 0x4008 bytes after preview setup.

The separate dispatcher at 0x8010AD00 uses entry 8 for the preview
list and entry 10 for the fade. The 48 preview records use file IDs
0x1A0 through 0x1CF with 0x1CA placed ahead of 0x1C6. A zero
selection file skips the extra load.

The input handler at 0x80108E88 increments a selection below 0x30
and calls 0x80108298. From 47 this produces 48, exactly where the
seven preview callbacks begin. The next word is a code address.
Whether normal input can reach this path is unconfirmed. Check the
index before reading the preview list in a port. Keep the following
zero word at 0x80112DA4 separate until its role is known.

### LIBCD interrupt routing

The boot CdReadBreak waits for DMA in mode bit 0, clears the
remaining sector count, restores ready and optional DMA callbacks,
issues Pause (9), then restores the sync callback. In the resident
library CdReadSync also checks the pending pause after CdReady. A
zero sector count can therefore still return 1. The overall timeout
is strictly past 1200 ticks. A negative count or more than 60 ticks
without progress triggers a retry within that window.

The callback drains interrupts until cdGetInterrupt returns zero.
Each event consumes at most eight response bytes and zeroes the rest
before acknowledging the controller. Acknowledge can leave the drive
status unchanged, according to cdCommandInfo.ackHasStatus. With no error, an
acknowledge for a command awaiting completion returns 1 to keep draining
without calling a client. Bit 1 dispatches sync and bit 2 dispatches
ready. A disk error sets both bits. The callback delivers ready first.
A one-byte data-ready response bypasses the normal error mask.
Data-end updates both the ready and end buffers.

CD_datasync checks the timeout before reading DMA bit 24. A clear bit
returns zero. A busy channel returns 1 in nonblocking mode and keeps
polling in blocking mode. The deadline is strictly past 960 VSync ticks
or a previous poll count above 0x3C0000. Either timeout reports the
command and both interrupt states, flushes the controller and returns -1.

The boot program logs disk errors above debug level zero. The main game
logs them above level two. Each shares its own two timeout messages
between the sync, ready and command paths. Those messages precede the
interrupt handler's literal pool and its five-entry switch.

In each program the eight-byte sync, ready and end replies are followed
by the timeout deadline, poll counter and diagnostic caller pointer.
CD_sync sets its deadline 960 VSync ticks ahead. It also checks the
previous poll count against 0x3C0000 before continuing. The timeout
state is shared with CD_ready, CD_cw and CD_datasync.

Both polling functions check for timeout before servicing interrupts.
When CheckCallback permits it, they save the low two bank bits, drain
interrupts, deliver ready before sync for a combined event and restore
the bank. Even a nonblocking poll services this queue before returning.

CD_sync accepts completion (2) or disk error (5), then restores the sync
slot to 2. CD_ready consumes the end slot before the ready slot and
clears only the slot it delivers. Each copies eight bytes to a non-null
result buffer. With no result pending, nonzero mode returns zero and
zero mode continues polling.

### LIBCD sector delivery

The boot read state occupies 52 bytes. The game adds a pending Pause
word at +0x24 before the three saved callbacks and result pointer,
bringing its state to 56 bytes. The completion callback and read flags
are a separate pair of words in each program. Bit zero of the flags
selects DMA delivery.

CdRead selects 512, 585 or 582 words per sector from the original mode
bits 0x30 (zero, 0x20, or either remaining combination) before forcing
bit 0x20. Both programs save the callbacks before starting the read.
A retry pauses the drive, seeks to the last position and sends the mode
again. Failed seek and mode commands both set the remaining count to -1.

In the game, an outstanding Pause waits up to 120 ticks. A timeout
restores the sync callback and clears the pending flag. CdReadBreak
issues another Pause when none was pending or when that wait timed out.
It skips the second Pause if the pending one completed during the wait.

For a 512-word sector the game reads three header words and checks the
position first. In DMA mode it removes the data callback for this header
transfer, waits and reinstalls it. Only the payload completion advances
the buffer, remaining count and position. In synchronous mode the ready
callback advances them directly.

On completion the game restores the ready and data handlers and sends
Pause asynchronously. Its client can receive completion while Pause is
pending. The Pause callback restores the saved sync handler and clears
the pending word. Preserve that distinction when implementing drive
events in a port. The boot path instead waits for the Pause command.

## Mode 4 HUD markers

At 80043BF8 the first aircraft supplies both angles. Roll markers
appear at absolute values of 456 and above. The signed pitch error
wraps at 16 bits after subtraction from 0x71C. At magnitude 228 the
moving line turns red and a direction marker appears. Its displacement
uses the signed sine of the negated error shifted right by eight.
Three green lines stay at screen heights 120, 115 and 125.

The initializer at 80042938 allocates two 0x1450-byte buffers. Each
holds 128 three-point lines, 128 two-point lines at +0xC00 and four
triangles at +0x1400. At 80042BF4 the game clears
three shared counts and selects a buffer by draw index. The mode 4
writer appends markers without checking the available space.

## Object targets and debrief events

At 800455B8 slots 2 through 31 require both object bits 0xC000.
Bit 0x20 of the separate slot flags requests a fresh distance and
local vector to the stored position. Target index 255 copies those
cached results and resets the halfword at +0xB6. A live target updates
the second set of results and adds 16 to that halfword only at a
signed distance below 8192. The routine returns zero.

At 80046600 an active slot with a nonpositive +0x4E can follow two
paths. Flag 0x80000 restores the halfword from the slot parameters
and skips normal removal. Object type 0x1B in stages 0x21 and 0x3A
also sets 0x800 and records an event on this path. Ordinary removal
records the event before clearing the active bit and checking the
optional resource pointer at slot offset +0x34. Preserve that order.

In overlay 2 the pick menu at 80112E10 uses two sets of four sprites
at offsets 0x18 and 0x68. The initializer at 800F8AC4 steps by 40
bytes per pair and by 12 bytes per draw mode at offset 0xB8.

## LIBGPU registers and display masking

Both SYS objects store the same nine hardware addresses. GP0 and GP1
are followed by the GPU and ordering table DMA register sets, then
the DMA priority register. The queue producer and consumer use
separate indices. Queue insertion, execution and timeout recovery
each save an interrupt mask of their own. Keep these distinct from
the VSync deadline and poll counter. A host needs emulated register
reads and writes in place of dereferencing the device addresses.

Both versions of SetDispMask invalidate the cached 20-byte display environment
with 0xFF before sending GP1 word 0x03000001 on a zero argument.
Every nonzero argument sends 0x03000000 without that fill.

### Object contact scan

At 0x80070A80 the resident program scans all 64 object pointers in slot
order. The caller clears bit 0x20 before the scan. A candidate needs both
bits in 0x4400. The scan predicts the moving object's next position before
shifting to whole units. It uses the sum of absolute velocity components
in whole units as the motion allowance. The first distance limit is three
times the candidate radius plus this allowance. The squared distance limit
is radius squared plus the squared allowance divided by nine.

With both bits in 0x1020 and byte 5 bit 1 clear, the detailed test uses
scratchpad address 0x1F800000. A return of 0x7FFFFFFF skips the hit.
Other candidates that pass both distance checks use the moving object's
current position and surface zero. Every accepted hit sets bit 0x20.
Preserve scan order in rena because a later hit can overwrite contact
and surface.

### GPU image transfers

The boot and resident libraries each own a five-word VRAM copy packet.
The tag and command stay in place while the source coordinates,
destination coordinates and extent are rewritten. MoveImage queues all
20 bytes. MoveImage2 waits for DMA channel 2 and GPU readiness, installs
the callback and only then rejects a zero width or height. LoadImage2
uses the same wait and callback before dispatching the pixel buffer.

For rena, preserve this ordering and the lifetime of queued packet data.
The original word loads from RECT require alignment and little-endian
packing. Pack pairs of 16-bit components explicitly on the host.

### Direct pad and sequence callbacks

At 800AFA4C the priority 1 installer dequeues and then enqueues the
same 16-byte interrupt record at 800CBFB8. Its first word also marks
the initial heap boundary. The callbacks at offsets 4 and 8 handle
VBlank and poll for a pending interrupt.

At 8009E158 the direct pad mask covers at most six output bytes. A
mapped actuator uses either bit 0 or the full data byte to test for
activity. Its cost is charged once if the shared total stays below 61.
All bytes mapped to that actuator are then enabled, including any
inactive siblings.

The resident pad receiver at 0x8009E574 retains the previous controller
ID for replies with high nibble 0xF. For ordinary replies it copies bytes
2 through the receive count minus one. The send and receive callbacks
can override the load-information handlers. Preserve the order of the
reset callback and the later phase checks.

On the boot program's sequence tick, `_SsSeqPlay` compares the pending
delta to the tick length. For a longer delta, a positive countdown drops
by one. At zero the countdown reloads and the delta drops by one. A
negative countdown subtracts the full tick from the delta instead.
When the event is due, the loop consumes zero-delta events together and
uses the current tick length after event callbacks to carry the remainder.

The boot MIDI end handler distinguishes unlimited repeats from counted
loops. Only the counted repeat also updates the saved cursor. It reads the
selected pointer twice (0x8012E2D0 and 0x8012E2D4 for the alternate,
0x8012E2E0 and 0x8012E2E4 for the start). At the
limit, a next-sequence ID other than -1 starts that sequence and issues
a key-off before the common key-off. Keep both calls when chaining.

### Controller confirmation and sound interrupt chaining

The resident load-information receiver reuses the halfword at offset
0xEE to compare consecutive replies. Phase 2 compares counts and mode
offset, phase 3 compares mode IDs and phase 4 compares the total aligned
combination size. A return of zero retries without incrementing the phase.
The library accepts a 128-byte layout and calls the failure handler above
that limit. The boot library uses a single word at 0xEC instead.

InterruptCallback forwards the previous handler from setter slot 2.
The boot sound library saves that handler in the second callback slot.
The chained path invokes it before the sequence tick. The half-rate path
alternates between setting the flag and clearing it to run one tick.

### Replay offsets and MIDI timing

The replay initializer at 0x8007DBC4 takes a state pointer and a separate
word buffer. It sets the end marker 16 words before the end of that buffer,
resets the playback frame and writes -1 at +0x184C. The values at +0x10
and +0x0C are byte offsets when bit 31 is clear. A set bit identifies an
already relocated PS1 address. A host loader will need to distinguish
these serialized values before converting them to native pointers.

The boot sound driver reads sequence deltas in groups of seven bits,
most significant group first. Bit 7 requests another byte. The reader
advances the selected track cursor, returns ten times the decoded value
and adds that amount to the elapsed counter at +0x88. A zero byte consumes
one byte without changing the counter. The reader assumes a terminating
byte within the sequence buffer.

The sequence tick dispatcher at 0x8012DD58 calls the replay handler
when flag 0x08 is set. Replay sets playing and clears that request,
leaving the cursor intact. Stop clears bits 0x40B, sets 0x04, keys off
the sequence and resets the release offset before rewinding both cursors.
It restores the initial delta and tick interval and resets three arrays
of 16 channel values. The duplicate clear at track offset 0x1C is
present in the original driver.

The boot volume ramp at 0x8012DE08 advances the tick before testing the
duration. It computes the cumulative change with signed truncating division
and applies only the difference from the previous change. A zero difference
skips the write. Both channel values are clamped to 0 through 127. The driver
clears flag 0x10 on expiry or when both values reach the same endpoint.
Even without a write, it reads current volume (+0x58 and +0x5A) into the
track snapshot at +0x5C and +0x5E.

The gas rule uses the register division checks seen in GNU as 2.8.1.
The divide precedes the zero check, with a nop in the branch delay slot.
The signed form then checks for division of the minimum integer by -1.

### Boot tick selection and sound banks

The boot code calls SsSetTickMode(1) before SsStart. Mode 1 selects
60 Hz and uses the vertical sync path (mode 5) when the video mode
is zero. Otherwise it writes 60 as the timer rate. Mode 4 does the
same for 50 Hz on video mode 1. Modes 2 and 3 use 240 and 120 Hz.
Modes 0 and 5 follow the display rate. Bit 0x1000 selects the low
12 bits as the setting and sets a separate flag checked on startup.

In the boot program, the 20 bytes at 801946F8 hold the mode, external
flag, two callbacks and timer flags. The phase word immediately after
them belongs to the half-rate handler. Mode 0 leaves the clock off.
For mode 5, SsStart uses counter 3 with a period of one and chains the
old channel 0 handler before the sequence tick. SsStart2 registers the
sequence callback with VSync instead. For custom rates below 70, the
counter fires twice per tick and the half-rate handler skips its first
call when the phase starts at zero.

_SsVmVSetUp selects the header, program and tone tables for a ready
bank. The selected program's byte at +8 identifies the block of tones.
The driver checks the bank range and the program upper bound. It assumes
a nonnegative program number, so validate that before indexing external
bank data on a host.

The boot sequence table at 801CDB48 has 32 pointers, one per bit
of activeSequenceMask. Each row contains tracks with a 176-byte
console stride. In _SsSndPause the playing byte belongs to the
track selected before key-off. The flag update looks up the row
again after the call. Keep this order if callbacks can change rows.

The 16 VAB slots use separate program, header and tone pointer arrays.
_SsVmVSetUp selects all three after checking the bank and program.
The bank, pitch, sequence, sample and voice views share one 26-byte
selection at 801CEBD8. The sample at +22 is a signed halfword.
Keep interior pointers relative to this selection when adapting
the code to a host.

_SsVmFlush combines each low mask with the low byte of its high
half for voices 16 through 23. It applies key-off before key-on,
then reverb and noise. A flush clears the pending key and noise
masks. Reverb persists. The reverb depth prefix initialized at
801CEAE0 occupies 12 bytes. Its following bytes remain unassigned.

SsSeqCalledTbyT shares the voice manager's busy flag with SsUtKeyOnV.
It flushes once before scanning the active sequences. Track callbacks
can change flags, so each subsequent decision reads the current flags.
Both volume bits can trigger separate calls, as can both tempo bits.
Pause, replay and stop follow in that order. Stop clears the flags.

Boot voice state begins at 0x801CEBD8. The setup view starts one byte
later and the key-off voice selector is at +0x18. Key-on selects a tone
from groups of 16 records of 32 bytes each. Sample zero fails, 255
selects noise and other values use the pitch path. The pitch call passes
the low 16 bits of note and fine adjustment. The callee sign-extends
both. A host should validate the signed tone index before accessing
a bank and use a single backing object for all views of the state.

Sequence volume uses the low byte of the sequence ID for the track
array and the high byte for the track within it. The setter caps each
side at 127, skips reserved voices and checks both the sequence and
the signed bank byte at track offset 0x26. Mono takes the larger side
before the quadratic volume conversion. Both channel registers become
dirty. The key-on paths bypass the track volume for sequence 33.
A host should check that sentinel before looking up the track array.

### Boot sound initialization and pitch

_SsInit copies eight halfwords into each of 24 SPU voice register
blocks and sixteen into the shared registers, then initializes the voice
manager. It clears 32 rows of 16 words, selects 60 Hz and resets the
active sequence mask and busy flag. A host needs a register interface
in place of the two direct writes to SPU register ranges.

LIBSND keeps its own copy of LIBSPU's Q15 semitone and fine-step ratios.
SsPitchFromNote normalizes negative fine adjustments by borrowing one
semitone. The pitch path rounds right shifts and caps at 0x3FFF.
The voice manager can use either the center and shift cached next to
the current note or the values at offsets 4 and 5 of a selected tone.
On a host, validate the signed index before reading the tone and keep
the pitch views backed by the same voice state. The original code
expects musical note inputs with a shift count in range.

### Target cycling and turn recovery

The target cycle score uses the slot as a tie breaker in the low six
bits. For an active record the distance term is (0x8000 - distance)
times 64. Flag 2 adds a priority bias of 0x400000. An inactive or
absent record returns just the slot.

At 8004409C the controller clears the pending vector before correcting
roll, then pitch on a later call. The roll limit is symmetric. Pitch
uses separate signed lower and upper limits. The rate update at
80044884 halves motion in the opposite direction and applies the
per-slot frame check before accelerating.

## GPU drawing area

`SetDrawArea` emits the upper-left (E3) and inclusive lower-right (E4)
coordinates. It computes the latter as origin plus size minus one,
then narrows each sum to a signed halfword before clipping. Both
commands clamp each coordinate to the corresponding GPU dimension
minus one with a lower bound of zero. X occupies bits 0–9 and Y
occupies bits 10–19. The signed comparisons and unsigned halfword
loads read the same width and height fields at GPU offsets 4 and 6.

## GPU debug level

In both programs `SetGraphDebug` returns the old unsigned byte. It stores
only the low byte of the new level and tests that byte before calling the
diagnostic printer. For example, 256 disables logging. The diagnostic reads
back the stored byte and reports it with the GPU type and reverse flag.

## Polling the movie decoder and GPU

Overlay 2 initializes the decoder timeout to 300 at 800FC600. On an
unsuccessful nonblocking poll, 800FC89C decrements the counter and
sets the flag at +4 once it goes negative. The blocking path has its
own counter and waits at most 121 vertical blanks. It returns 1 even
on timeout, so the flag matters.

The boot and resident GPU polls at 80128198 and 800AA58C sample the queue distance modulo
64 before servicing the queue. A busy DMA engine or a GPU that cannot
accept commands makes an empty queue report 1. Blocking mode drains
the queue and waits for both devices, returning -1 on timeout.

## CD and sound transfer callbacks

The boot program's CD DMA handler at 8012C1E0 advances the buffer in
words and decrements the sector count. On the last sector it restores
the ready handler, optionally restores the data handler, then issues
a blocking pause before restoring the sync handler and signaling
completion. The resident handler at 800A5840 issues an asynchronous
pause and tracks that state separately.

The boot sound writer at 80131D18 takes a byte count, sends halfwords
and triggers the transfer every 64 bytes or at the end of a shorter
chunk. An odd byte count still reads a full last halfword. A port
should ensure that the source has room for this read. A busy timeout
prints a diagnostic and continues to cleanup.

The resident address helper at 8009FB28 rounds up when the SPU memory
mode requires alignment. Index -1 returns the shifted 16-bit value.
Index -2 returns the adjusted byte address. Neither writes a register.

### Resident SDK cursors and division

OpenTIM stores its input in timCursor. ReadTIM advances by the two header words
and the image and optional palette block lengths, which include their own
headers. A failed magic check leaves the cursor unchanged. The image and palette
pointers borrow the input storage. OpenTMD resolves offsets relative to the
object list following the three-word header. Its four shared words track
vertices, normals, the primitive stream and the remaining primitive count.
A host loader should validate block boundaries before exposing this data.

In the resident image, the BIOS pad patch interrupt record begins at
800CBFB8. Startup uses that same address as the initial heap boundary.
The patch record and its hooks therefore cannot be treated as permanent
allocations independent of the heap. Normal startup uses the separate
LIBPAD interrupt record.

The firstfile wrapper temporarily replaces the matching BIOS device handler.
The callback restores the saved handler before forwarding the request. The
device table and its size come from low memory. A host filesystem adapter
should preserve the lookup semantics without touching those addresses.

The signed division wrapper takes unsigned magnitudes, calls the unsigned
quotient routine without a remainder and applies the sign using a two-word
borrow. The word order is little-endian. divByteWidths supplies the bit length
of the high nonzero byte during normalization in the unsigned routine.


### Trail drawing

The resident wide trail renderer at 8007C00C uses 28-byte scratchpad rows
starting at 1F800000. Each of 32 channels uses a mask over retained points.
Visibility expands to neighbours before clipping. A connected pair emits a
five-word line when either point is distant, or three nine-word quads when
both are near. The latter reverse their submission order through the same
ordering-table slot. Keep the GTE completion read even when the last point
collapses all three edges to its centre. On a host, initialize scratch
storage and avoid consuming unused edge coordinates on the line path.

The overlay routine at 800E5F88 instead shifts two runs of ten 16-byte
packets back to front. Their heads orbit the supplied position with opposite
phases. The ordering-table links are rebuilt for all twenty packets.

## Effect rotation composition

At 80086948, composeGteRotation multiplies each input column by
the current GTE rotation. All three columns use the same rotation.
Only after the third product does the routine replace the five
control words, packing consecutive signed halfwords in row order.
Preserve that multiplication order and the intermediate GTE rounding
when implementing the operation on a host.


## Mission actors and formation positions

The mission and variant choose one of 24 rows at 800B1FC4. Each
row provides the mode and two object slots. A zero slot skips the
object. Preserve the order of the slots. Some rows activate slot
four before slot two. Difficulty selects both a pitch base and a
shift. The last shift is 10, skipping 9.

The position picker chooses one of two groups of three X/Z pairs,
then draws one index for both axes. A separate formation routine
finds the nearest of three centers with worldDistance and uses that
center for all four corner offsets. Script command 0x21 selects
one of two overrides or falls back to the object's normal parameters.

At 80045148, maxAxisAngle uses the greater absolute X or Y value
as the first argument to angleAtan2, keeps Z signed and returns
the absolute result. The neighboring routine uses radial distance.

## CD drive state and GPU clear packets

The CD state starts at 801931B0 in the boot program and 800B625C in
the resident program. The sync and ready slots hold independent callbacks.
Each setter returns the previous handler. Preserve native function pointers
when adapting these slots for a host. The interrupt path counts a lid opening
when status bit 0x10 rises. Repeated samples with the bit set do not increment
the counter. CdLastPos returns a pointer into this state, initially pointing
at the four bytes 02 00 00 00. Mode and command follow as separate bytes.

`CdSearchFile` compares that lid count with a cached copy, initially
−1, at 801934DC or 800B6578. On a mismatch it refreshes the ISO path
table before recording the new count. The word immediately before the
cached count holds the directory number. Path table loading clears it.
A successful directory read updates it, allowing the next request for
that directory to reuse the sector. Keep the two cache keys independent.

The clear routines at 80127338 and 800A972C build packets at 801C9D00
and 800CA308 respectively. Each reserves a tag and up to eight command
words. A separate four-word packet at offset 0x28 restores the drawing
area and offset. The intervening word has no established owner.

For clears, clamp width and height in the supplied RECT to the range
from zero through the corresponding GPU dimension minus one. If both
x and the clamped width are multiples of 64, GP0 command 02 fills VRAM
directly. Otherwise command 60 draws a rectangle with temporary drawing
bounds and a zero offset. The linked packet restores the saved settings.

`SetDrawEnv` builds six command words, plus three for an enabled
background. It always draws the background with command 60 and subtracts
the drawing offset from the upper left corner. The internal builders at
80126DE4 and 800A91D8 use the same alignment test as the clear routines
and keep the original coordinates for command 02. Both builders clip
a copy of the dimensions when building a background.

For a host implementation, pack each coordinate pair and dimension pair
as two little-endian halfwords. Compare signed dimensions before packing.
Keep the low 24 bits of the packet link when updating the word count.
Use a guest address for the link to the restore packet.

## Resident calls from overlays

The movie request at 8011C260 passes the fields at CC, D4 and D0 in
that order, then the flag 0x2000 and a completion callback. The callback
ignores the status argument and sets the byte at A0. It has no result.

The position query at 8002CA2C has two outputs. A non-null argument
receives the current position even for a zero-length range. The return
value is the fraction of the range traversed, clamped to 0 through 4096.
Overlay 2 uses the position to accumulate signed deltas at graphics state
offset 1CC and keeps the previous sample at 1D0.

The resident and overlay 2 draw paths share three record strides. Plain
records use 0x38 bytes and stop at a negative level of detail. Multipart
records use 0xA0 bytes. Far records use 0x14 bytes and stop at a null
model. The scratchpad starts with the ordering table and packet cursor.
In overlay 2 the call to 8002D3F4 reads graphics state offsets 8 and 274,
then reloads the state pointer to store the returned cursor. These fields
are 32-bit guest addresses. Host code must translate them before use.

## Interrupt dispatch and forward ordering tables

The interrupt dispatch records at 80194608 and 800B6114 each contain
eight words. The active record pointer follows, then pointers to I_STAT,
I_MASK and DPCR. Startup fills in the DMA and vertical sync entries.
The latter is used both with a selector and handler and as a no-argument
call. Keep those two call sites distinct when adapting the SDK to a host.

ClearOTag expects a positive length. It clears the length byte and links
each tag forward to the next one, then links the last tag to a shared
four-word command packet and returns that last tag. With one entry it
writes only the terminal link in the caller's table. All links contain
24-bit GPU addresses. At debug level two or higher the routine calls the
printf slot before advancing the table pointer.

## Resident voice slot

At 800BCFA0 the effect path uses the same eight-byte voice record as
the sound routines. The index at offset 3 belongs to that record. The
value 0xFF skips both the restore and the object audio update. Preserve
this alias when translating guest state.

## GPU queue and SPU addresses

The GPU driver entry at offset 0x18 starts a linked-list DMA transfer.
It writes the caller's address to the DMA address register without
reading through it. DrawOTag queues that operation with zero copy
length and zero callback data. The driver entry at offset 8 returns a
queue result, distinct from the transfer itself. The draw-sync callback
is a function pointer inside the environment. DrawSyncCallback returns
the previous address through a 32-bit SDK interface.

In the resident program, the two direct pad ports occupy 0x1E0 bytes
at 800C7CB8. The SPU code also forms the address 800C7D18. This is a
biased base for halfword indices 0xC4 through 0xCD. The first access
lands at 800C7EA0 in the SPU request buffer, beyond both pad ports.

## Overlay 2 preview draw

At 80108874 the preview sets a 320 by 480 camera with projection
distance 250. Both paths place a draw-mode packet at ordering table
entry 1, draw the model, then place a second mode packet at entry 0.
They reserve 12 bytes per mode packet in addition to the model data.

Mode 1 also brackets this sequence with draw areas. Entry 63 selects
a 155 by 147 window starting at y = 58. Its x position slides to 23.
A final packet restores the full 320 by 480 area at entry 0. Preserve
the previous top byte of each table entry when inserting a 24-bit link.

## Resident geometry controls and transform outputs

SetBackColor writes the three background components shifted left four
bits. SetGeomOffset converts screen coordinates to 16.16 fixed point.
Both setters shift unsigned words so negative inputs preserve the
target bit patterns.

RotTransPers returns SZ3 divided by four. Its output pointers receive
packed screen coordinates, depth cue and the GTE status word. RotTrans
writes the three MAC results, which can exceed the saturated IR range,
and the status word. It leaves the vector padding alone. These routines
use the existing GTE operations and preserve the coprocessor load delay.
The matching C describes their behavior without establishing the original
SDK source language.

## Memory card event handles

Overlays 1 and 2 open four events of class F4000001 and three of
class F0000011. Each enables and closes only those seven handles.
Polling reads two groups of four words. The last read uses the word
at offset 0x20, which neither setup routine writes. The allocator at
80027410 advances a cursor without clearing the returned block. The
value in that eighth slot depends on earlier writes. Preserve the
observed polling order and keep the extra read separate from registration.

Both overlays also use the resident directory API. Each directory
record is 40 bytes with a name at the start and byte count at 0x18.

## Resident index reads and video decoder state

The disc index reader owns two independent pointer slots at 800BCE78
and 800BCE7C. These are zero-initialized addresses of buffers for the two
reads. The buffers themselves live elsewhere.

The MDEC input path writes a command word and points DMA at the next
word. Both setup packets have 32 payload words. In the first packet
at 800BBAB4 the two 64-byte quantization matrices start equal.
`DecDCTPutEnv` overwrites each from a different half of its input.
It submits both packets without changing the second packet's 64 signed
scale coefficients at 800BBB3C. Keep the matrices independent across
calls. The 15 words starting at 800BBBC4 hold hardware addresses.
A host implementation needs register accessors for those targets.


## Resident display state

The two bytes at 800BD070 select the newest saved point and the one
to draw in a 32-entry ring. The draw index wraps with a mask of 31.
The display pointer at 800BD074 owns two packet buffers. The pointer at
800BD078 selects one of them. Preserve these as distinct variables
when replacing the console's 32-bit addresses with native pointers.

The flight HUD separately allocates a two-pointer table at runtime.
800BD060 holds the address of that table. The byte at 800BD05C counts
saved pose uses. The three intervening bytes have no established use.

## Overlay readback buffers

Overlay 2 reads three different rectangles through the resident
`StoreImage` at 800A84A0. The rectangle uses 16-bit VRAM coordinates.
Each row below counts two bytes per pixel.

| Call | Source (x, y) | Width × height | Bytes | Destination |
| --- | --- | --- | --- | --- |
| 800ED0F8 | 1008, 248 | 16 × 8 | 256 | Graphics state `paletteTo` at +0xD0 |
| 800F1688 | 832, 256 | 64 × 256 | 32768 | Pointer at page state +0x1694 |
| 800FF42C | 1008, 209 | 16 × 1 | 32 | Inline at +0xBC |

The palette path waits for the read before uploading `paletteFrom`.
Page setup allocates 0x8100 bytes for the second transfer. The later
`LoadImage` reads that same buffer and restores at x = 704. The last
transfer stores 16 colors directly in the object. Keep that inline
array distinct from the two pointer slots.

In overlay 4, `consoleFrameRects` at 800D1504 selects 320 × 240 frames
starting at y = 256 and y = 0, respectively. The frame selector chooses
one for `MoveImage` to (704, 0). The pointer at 800D1518 holds the
allocated sample player. The console resets `purgeIndex`, `consoleFade`
and `transitionStep` at 800D1520–800D1528. Keep the words at 800D1514,
800D151C and 800D152C separate until their ownership is established.

On picture 157 with menu flag 0x20, scene 5 requests a black
background for stream 29 and selects scene 8 before RGB24 setup. The
loader retains the interlaced 320 × 480 display. At 800CE9DC the copy
uses the index toggled at 80026064, including loader polling frames.
Index 1 reads consecutive rows 0–239. Index 0 reads 256–495. Its last
16 rows lie outside the shared display and retain the contents of
that VRAM. Both indices occurred in staged debrief traces. The visible
display was clear in each run and the extra rows happened to be zero.


## Japanese resident revisions

Both Japanese releases load `ACE3.BIN` at `0x80010000`. The first
pressing (`REGION_JPN`) uses a different scene table, global pointer
and cleared data range. Use the table for the selected build when
following a scene into an overlay.

| Resident field | Original | Rev 1 |
|---|---|---|
| End of code (exclusive) | `800B0124` | `800B0130` |
| Global pointer | `800BCBA0` | `800BCB74` |
| Cleared range (end exclusive) | `800BCE70–800CC018` | `800BCE40–800CBFE8` |
| Game and stream index versions | `510`, `19990510` | `427`, `19990427` |

The archive versions are hexadecimal. The original checks both values
in `loadCdArchiveIndices`. The version words do not follow the order
of the pressing dates.

* **Input.** With profile flag `0x10`, the original also delays mapped
  bit 22 until release or the seventh sample. A hold emits `0x2000`.
  Releasing it with a nonzero third counter tests the **first** counter
  against seven before emitting bit 22. Rev 1 passes bit 22 through.
* **Weapons.** In slot `0x16` the original override reads the current
  target. Rev 1 reads the locked target. The original impact marker
  checks the override first, then the selected primary or alternate
  weapon. Rev 1 checks the primary even when the alternate is selected.
* **Damage messages.** The original has 54 records at `800B1A04`.
  In mission slot 9 the hit handler checks object flag `0x40` and
  selects ID 52 at 70 hit points or below, or ID 53 at 71–299.
  Rev 1 shares the thresholds and messages of slots 41 and 43.
  The two extra records reuse strings from the same text pools.
* **Mission state.** The original requests a stream fade on the route 9
  exit from the mission scene. In scene state 2 it copies elapsed frames
  into the timer when timer mode is zero and otherwise clamps a negative
  timer to zero. The formation hazard resets blend strength on the first
  tick of state 4. Approach setup sets control authority to `0x1000`.
* **Collision.** Both face walkers in the original check the preceding
  edge before issuing the next GTE `NCLIP`. Rev 1 issues it before the
  test with two delay slots. The second triangle also prepares its
  vertex pointer in a different order. The original clears the output
  vector before clearing the hit normal on a model miss.

## Japanese menu revisions

The original Japanese release and Rev 1 share the overlay sources.
The first pressing uses the following behavior under `REGION_JPN`.

* **Title and saves (overlay 1).** Confirming the account name also
  resets the pad profiles, sets input flag 1, clears flag 4 and updates
  the bytes at display-state offsets 0x39C and 0x95A. Choosing a new
  file difficulty clears the total mission frame count. Both overlays
  pack the same save fields. Only Rev 1 prints a diagnostic with the
  destination address in each packer.
* **Graphics (overlay 2).** The map input field at 0x270 shifts the
  packet cursor from 0x274 to 0x278 and the packet buffers from 0x278
  to 0x27C. The allocation grows from 0x284 to 0x288 bytes. The two
  palette buffers are reserved during overlay initialization, before
  the packet buffers. Rev 1 reserves them during scene buffer setup.
* **Map transitions.** A value of 1 marks an advance and blocks cancel.
  A value of 2 marks cancel and blocks the intro skip and playback
  advance. Map setup clears the field. Rev 1 has no such latch.
  The map and picture stream countdowns start at 600 in the original
  and 180 in Rev 1.
* **Menu details.** The first release previews alternate labels while
  assigning buttons, waits for the palette upload in the text viewer,
  and checks ramp 5 before closing the last briefing
  page. The save menu resets draw slot 12 in bank 1 while waiting for
  the disc lid. The ground loading indicator caps its width at 115
  instead of 114.

## Console player names

Overlay 4 script opcode 3 reads a byte at the command index in the
player name (display state + 0x948). In the original Japanese release,
`writeConsolePlayerNameChar` at 0x800CE4C8 loads that byte before calling
`strlen`. It returns if the index exceeds the length. At the terminator
the byte is zero and both revisions return.

Rev 1 at 0x800CE498 omits the length check. A printable byte after the
first zero can therefore reach the console and trigger sample 0x3F.
This describes a difference on synthetic input. It does not establish
that a retail script encounters such a name.

## GPU diagnostics

Each 64-byte `gpuDriverTable` has a revision pointer and fifteen
entry points. The following word, `gpuActiveDriver`, selects this
table at startup. The queue executor at +0x24, `gpuDrainQueue`, also
serves as the channel 2 DMA callback. It returns 1 if DMA is busy
on entry and otherwise returns the remaining depth. The callback and
four direct callers in each SYS copy discard the result.

`gpuSubmitCommand` keeps one of 64 slots free. It can run an idle
command directly when no draw-sync callback is installed. Disabling
the queue also selects the direct path. Each queued command retains
its argument pointer for a zero size or copies whole words into a
21-word buffer. The driver publishes the producer index last.
The executor restores the interrupt mask before calling the pending
draw-sync callback and clears the pending flag before the call.
Both an empty queue and an idle DMA channel are required.

`SetIntrMask` uses a word argument and result at the SYS call sites.
LIBETC still reads and writes a 16-bit device register. Timeout recovery
restores the saved mask after dropping the queue and resetting DMA and
the GPU command buffer. The timeout trips when the frame counter exceeds
the deadline or the previous poll count exceeds 0xF0000. The first
test short-circuits the counter update.

`gpuReadVramRect` clips the caller's dimensions and rounds the pixel
count up to pairs. It reads the remainder through GP0 first, so the
DMA address follows those words in the destination. Each DMA block
then transfers 16 words.

The first word of each GPU driver table (80192EE0 and 800BB91C) points
to the same revision of SYS, 1.140, at 80122908 and 80025064 respectively.
Each string occupies 56 bytes including padding. The boot copy follows
the banner pixels, which occupy 48 × 12 halfwords starting at 80122488.

Each GPU driver has a 488-byte pool of 23 word-aligned diagnostic
strings. The boot pool starts at 80122940 and the resident pool at
8002509C. StoreImage, MoveImage and DrawOTag each share a string with a
second caller. The rectangle check uses the operation name and prints
x, y, width and height as signed values. The second field in the
DrawOTagEnv format is a literal `&08x`. It consumes no argument.

## CD interrupt state and stream uploads

The three CD interrupt bytes start at 8019348C in the boot program
and 800B6538 in the resident program. One alignment byte separates
them from six diagnostic pointers. In order these point to the interrupt
bytes, sync result, last command, drive status, last position and BIOS
revision string. The pointers refer to live state. They are not a
snapshot of one interrupt.

The resident menu stream handler at 80058938 takes an unsigned byte
at header offset 0x0F as the source index. For upload blocks it stores
a pointer 20 bytes into the payload and submits the same address to
`LoadImage`. Each group on the two jpn1 discs has 18 uploads, in
descending index order.

| Slots | Rectangle | Use |
| --- | --- | --- |
| 17 through 2 | 32 × 70 | Image tiles |
| 1 and 0 | 256 × 1 | Palettes |

The 20 tile flags are separate. Four image indices each set two flags.
The arrays at 800C7800 and 800C78A0 describe only the 18 observed
entries. The code has no upper-bound check on that byte. A host reader
should check the index before addressing either array. Original storage
capacity beyond those entries is unknown.

One disc 1 header for image 13 reports height 58. The upload code still
uses 70. Preserve the transfer rectangle and check available payload
space independently of the reported height.

## CD names and TMD packet diagnostics

The command table has 32 pointers and the interrupt table has eight.
Both share a question mark for reserved slots. The public lookups
stop earlier than the tables. `CdComstr` returns the fallback for IDs
0x1C and above. `CdIntstr` does so for 7 and above, so 6 still returns
the question mark. Treat returned names as read-only even though
the SDK API returns `char *`.

At 800AB330 `unpackTmdPacket` clears the output and retains the full
header. Dispatch ignores bit 25. The 32 accepted keys form 16 pairs
differing in bit 17, with one layout and debug label per pair. An
unsupported packet reports the masked header and returns -1. At
graphics debug level 2 each supported case prints its label. Preserve
the trailing spaces. An unsupported type has its own format at
800253A0. The diagnostic strings do not form a packet dispatch table.

## Pausing and resuming video decoding

`DecDCTvlcSize2` stores the limit in halfwords at 800BBC04. Values above
one specify a word count, so the stored limit is twice that argument.
Smaller values select 0xFFFFFF. The per-call budget and the output end
derived from the frame header are independent.

A return of 1 from `DecDCTvlc2` means the decoder paused after a DC
coefficient. At 800BBC08 it saves the next input and output addresses,
the bit window and offset, the shifted quantization bits, block phase
and three DC predictors. The output end at 800BBC2C survives the pause.
With null input the next call restores that state and continues at the
first AC lookup. Preserve the buffers across calls. The lookup table
must still be supplied. This single shared save area cannot hold two
suspended streams.

## Boot MIDI callback slots

The sequence reader at 8012E428 uses the first five words of
`SsFCALL` at 801CDAA8. The first two arguments are signed 16-bit
sequence and track numbers. Note-on adds two bytes, program change
adds one, and pitch bend adds none. The meta and control callbacks
each take one extra byte. Use a matching function type at each call.

The 0x94-byte SDK layout has four leading callbacks, 13 control slots
and 20 data entry slots. Only the first control slot is observed here.
The other 32 slots are represented as guest addresses. Their target
functions and runtime use remain unknown.

## ISO and CD read messages

The path table reader uses the five bytes of `CD001` to check the
volume descriptor. This string participates in the comparison even
with diagnostics disabled. It follows the search messages in both
programs, at 801230A0 and 80024EDC.

The read callback reports a sector error if the sector position
disagrees with the requested one. With the lid bit set, the retry
path reports the open lid when the low six bits of the vertical
blank counter are zero. With the bit clear, a nonzero retry argument
selects the retry message.

## Vertical sync and audio transfer storage

Both drivers read the GPU status at 1F801814 and the horizontal blank
counter at 1F801110. `VSync` samples the counter until two reads agree.
Negative modes return the vertical count. Mode 1 returns the low 16
bits of elapsed horizontal blanks. Neither updates the saved counters.
A wait returns the elapsed count sampled **before** the wait, then
leaves the next interval measured from the post-wait sample.

The six audio register pointers begin at 801948D8 and 800B47C4.
They select the SPU halfword bank, three DMA channel 4 registers,
DMA priority and bus timing. The transfer start uses eight-byte SPU
units. The last three words of each 92-byte region hold the DMA
direction, RAM address and count of 64-byte blocks. Keep these units
distinct when replacing hardware transfers on a host.

## Controller identification and stage effects

The controller mode records at 800B01C4 point to zero-terminated
lists of signed halfwords. The pair 4, 7 selects device 8. The pair
4, 0x300 selects device 9. Additional nonzero entries invalidate a
match. An unknown list returns −2. The three actuator records at
800B01D4 instead compare exactly three bytes. They return bits 1, 2
or 4, with zero for no match.

The stage rendering pass uses three different callback signatures.
Five handlers at 800B4388 take no arguments. Four at 800B439C receive
the point work area, projected coordinates and frame data. The seven
three-word color entries at 800B43AC separate that array from the
three burst handlers at 800B4400.

Stage effect 5 calls 8008F580. The count byte at stage table +0x1C
has a minimum of one. A seed word supplies width and height from bytes
0 and 2, each biased by 800. Bits 9 and 10 select texture orientation.
The first projection uses the current origin. The other three corners
combine its X and Z with the two extents. The same iteration prepares
the next origin by wrapping each axis to 14 bits and subtracting 8192.
Even a rejected quad consumes its seed and advances that origin.

The first point must lie within ±250 horizontally and ±160 vertically.
Both projection depths must be positive. The first depth supplies the
ordering table index, shifted right two and capped at 4094. Only an
accepted packet advances the output cursor. A native implementation
must preserve the old corner values across the next-origin update and
map the low 24-bit packet links separately from host pointers.

Each burst handler receives one 24-byte record and a scratchpad view
at 1F80001C. The mask at effect pool offset 0x33C0 selects up to 32
records. The dispatch uses an unsigned comparison against 3, so negative
kinds are skipped. The callbacks update memory. The enclosing renderer
returns the packet cursor.

Burst kind 2 uses `drawBurstFan` at 8008ABF0. The projected radius
must be positive and is capped at 180. Radii 1–4, 5–9, 10–43 and 44–180
select 4, 8, 16 and 32 triangles. The angle step skips 8, 4, 2 or 1
samples respectively. The setup copies the start of the ring after
sample 31 so the second component can read eight samples ahead.

The chain has two commands before and two after the triangles. It sets
the mask and draw mode, links seven words per triangle, then writes
draw mode E1000220 and restores the saved mask. The last triangle
shares its outer endpoint with the first. A host needs space for up to
232 packet words per visible kind-2 record.

## Overlay 2 menu directories

The dispatcher at 800EBD48 uses the page and step bytes to select a
callback. Pages 0 through 15 contain 57 slots for 54 different routines.
Pages 7 and 10 share three steps. The dispatcher ignores results, but
22 slots point to functions that return an integer. Use the actual
signature for each slot when making native calls. The nine bank
pointers before these pages form a separate directory.

The sound selector wraps through indices 0 to 32 inclusive. The random
path uses modulo 32, so only manual selection reaches the last title.
All 33 names are passed as format strings. A host that accepts edited
labels should render them as plain text.

The 40 background name pointers at 8010EA20 run backwards through
six-character names at eight-byte intervals. They are separate from
the callback at 8010EA1C, which receives a state pointer at dispatch
even though its empty target currently declares no parameters.

## Interrupt counters in both executables

The interrupt trap keeps a retry count at 80194638 in the boot program
and 800B6144 in the resident program. It compares the old count with
0x801 before the increment takes effect. This count is independent of
the frame clock.

On vertical blank startup the SDK writes 0x100 through the timer 1 mode
pointer, clears the live count and eight callback words, then installs
the handler on interrupt 0. Each trap increments the count before it
walks the slots in ascending order. The live counts at 80194668 and
800B6174 are distinct from the previous samples kept by VSync.
The DMA handler uses a separate register pointer to 1F8010F4. A host
implementation needs native callback storage in place of 32-bit slots.

### Menu state and record labels

The 61 mission slots and six group slots refer to 65 strings before
the track titles. Mission slots 19, 49 and 60 share one label. The
record renderer also passes the labels to the formatter, so use a
plain-text path for externally supplied names.

The debrief allocation at 80112E04 is a pointer to 0x3D8 bytes. Two
eight-row lists start at offset 0x110. The sound menu uses a separate
0x101C-byte allocation through 80112E0C. Keep these pointer slots
distinct from the pointed-to storage. The zero words at 80112DA4,
80112DCC and 80112DF4 have no confirmed owners.

## Root counter interrupt masks

StartRCnt and StopRCnt use the low 16 bits of the counter ID. They
update I_MASK one word past I_STAT, leaving the status word alone.
Indices 0 through 2 control timer bits 4 through 6. Index 3 controls
the vertical blank bit. StartRCnt sets that bit even though it returns
zero for index 3. StopRCnt returns one after clearing any of the four
bits. Neither checks the index before looking up its mask.

## GPU image uploads

The helpers at 80127568 and 800A995C clamp the supplied rectangle in place
to the full GPU dimensions. The clear path has a different upper bound.
An empty area or a timeout waiting for GP1 bit 26 returns −1 before any
packet is written.

Command A0 transfers two pixels per 32-bit word. An odd area consumes
the entire final word. The CPU writes the remainder of the word count
modulo 16 through GP0 first. DMA starts at the next source word and sends
the remaining full blocks. For a host implementation preserve this order
and translate the DMA address from guest memory.

## Shared resident game state

The game accesses the same storage through both GP-relative instructions
and full addresses. Dedicated storage units use `-G0` and strong BSS
definitions. Some callers retain tentative definitions so maspsx emits
GP-relative accesses under `-G8`. Keep one instance of each object when
changing toolchains. These groupings describe storage ownership and do
not establish the original source file boundaries.

Movie setup clears `movieSkipRequested` at 0x800BCF70.
`updateMovieTransition` sets it on a press of 0x40 at display +0x12C.
This suppresses the letterbox decrement when fewer than 25 frames
remain. The press also changes transition state 1 to 3 or 2 to 4.
A press in state 0 leaves the state unchanged. The latch alone cannot
start the fade-out on a later poll.

## Resident pointers and subfields

`gameFrames` points at both frames in `gameDisplay`. The display setup
and draw code use the same `GameFrame` layout, with three ordering table
words followed by 1024 packet words. Preserve the frame stride of
`0x1014` when reading guest memory.

Several addresses inside resident storage also appear as individual
accesses. Treat them as views into the same object.

| Base | Layout |
| --- | --- |
| `800BCE94` | Three one-byte codes decoded from the packed input word |
| `800BCFA0` | Object sound state with a voice handle at byte 3 |
| `800BCFFC` | Three signed halfword formation counters initialized to `0x4000` |
| `800BD038` | One rectangle with four halfword fields used when clearing buffers |

## Loading overlays and selecting guidance presets

See [the two wait words](account-menu.md#scene-changes-and-two-independent-reads) for callback order and the separate asset request.

When the requested overlay differs from the loaded one, the scene
dispatcher uses `overlayLoadSteps`. The first step starts the read and
returns `0x04000000` to advance to the second. While the read is pending,
the second returns zero and the dispatcher stays on that step. Completion
returns `0x02000000` and the dispatcher resets the step index. The two
entries end at `0x800B467C`. The following words have no observed use
as callbacks.

The guidance setup at `80068800` uses the low byte of its flags to select
near or far presets. Mode 2 selects far at a distance of 5000 or greater.
Bits 8–15 index lifetime. Bits 16–23 index both turn limit and launch delay.
Each table holds three nonzero values and a zero fourth element. The game
does not mask these selectors to two bits. Preserve the separate indexes
and check their range before using externally supplied parameters.

## Overlay 2 callback contracts

`menuLoadSteps` has 14 entries. Four call sites supply an integer mode.
Only the first step needs the mode to choose whether to allocate a buffer
or reuse one. Keep passing it when the halfword at offset `0x1C6`
selects a later step.

The bank dispatcher at `800DE3E4` uses two bytes of the current menu
context to select a bank and a step. It passes that same context in
the first argument register. Bank 2 selects the calibration pair and
bank 9 selects the record confirmation pair. Those handlers read the
global context directly. Their unused parameters reflect the caller's
contract. The separate eight-entry `recordPageSteps` list takes no
arguments. Its dispatcher reads the result from state after the call.

The first 16 pointers at `8010B30C` select 57 callbacks. The next three
point to the page 16, page 17 and disc step lists. Preserve the actual
handler return types when adapting this directory. For example, the page
3 callbacks differ in return type and the dispatch site ignores the result.

## Mission object section

See [primary mission objects](mission-objects.md) for phase masks,
movement eligibility, steering, range refresh and the object link pass.

`initMissionObjects` starts from the selected mission block. Its
`objectOffset` and offset at byte 8 count bytes from the block base.
The object section starts with four counts followed by fourteen offsets
in 32-bit words from the section base. The final two locate these lists.

| List | Entries | Nonnegative values |
| --- | --- | --- |
| Steps | 16 | Record indices starting after the 16-word directory |
| Paths | 4 | Byte offsets from the start of the four-word directory |

Both lists use `-1` for a missing entry. The group and link counts are
narrowed to bytes before allocation. Group records have a 12-byte stride.
For links of type 4 the game clears the entire state word. For other
types it sets bit zero and preserves the other bits. The arena allocator
advances its cursor without clearing storage, so reuse can matter here.

The two object lookup pointers at `800BCF1C` and `800BCEE0` refer to
the same backing buffer. The latter starts 32 bytes after the former.

## Movie display ownership, chase view and fade state

The resident movie player and overlay 3 replace the display pointer
at `800BD050` with separate allocations. The resident display has two
tables of five entries each. Overlay 3 uses six per table. Select the
display type according to the active player. Both use the same 216-byte
stream state through `800BD054`. Its stop flag is at offset `0xA0` and
its three request words start at `0xCC`.

The chase view at `800BD0A0` points to a 56-byte allocation. Its first
24 bytes hold a pose, followed by the distance, relative pose and result.
Resetting the leading pose does not clear the rest of the view.

The stage fade pointer at `800BCBE0` refers to the 60-byte state at
`800C68A0`. The last word counts frames. The next word at `800C68DC`
has no established role in the fade.

## Shared object table and scene camera

The game and overlay 2 both allocate 64 object pointers at `800BCE5C`.
The pointer at `800BCE4C` starts at entry 32 of that same table.
Reconstruct the alias by entry number on hosts with wider pointers.

| Entries | Allocated bytes per target object |
| --- | ---: |
| 0–1 | 88 |
| 2–31 | 92 |
| 32–63 | 148 |

Only the last 32 objects have the full record layout. Copying a full
record from either earlier group would read beyond the allocation.

Both setup paths allocate a scene of `0x2BC` bytes through `800BCE54`.
The pointer at offset `0x28` initially targets the scene's own camera
at offset `0xB8`. Rebind it when moving a scene. The resident display
state at `800BCE60` instead points into `gameDisplay` at offset
`0x2200`. Each overlay imports this slot and uses its own view of the
fields it needs.

The vertical blank clock at +0x20 is sampled with VSync(-1). Stream
fades measure elapsed ticks against that clock, and the save menu can
reuse it for an account identifier. The frame counter at +0x28 is separate.

## Object action 5

The dispatcher at `80046DFC` passes slot indices 2 through 31 to
`stepPlayerFollowAction` at `8004F0C8`. Action 5 records the player's Y coordinate, follows
a point ahead of it for a countdown, chooses a turn and then waits for
the completion flag. At difficulty 2 and above the initial countdown is
halved and the aim point moves with the low byte of the stage clock.

The integer declaration is inferred from the scheduling of the two
exit branches and from handlers 10 and 16. No return value is defined.
The only identified call at `80046EF4` rejoins the dispatcher at
`80046FCC` and overwrites the return register before using it. Keep the
call as a statement. A host implementation can use a void handler.

## Scrolling stream picture

Stream entry kind 7 uses the draw count before incrementing it. On each
pass the texture origin advances by three columns and four rows. The
first quad starts at screen position (32, 100). While the picture crosses
the bottom of the texture page, a second quad draws the remaining rows
from the next page. Count 6 still emits the second packet with zero height.
Count 7 emits just one. Both texture banks use ordering table slot 3, with
the second packet prepended to the first when present.

## Movie sprite and caption timing in overlay 3

State 2 calls `drawMovieFrame` at 8011CB5C. A stream event of 1 swaps
banks and advances the sequence index. Other nonzero events restart the
sequence and capture the current frame. Both paths reset the local timer.
The marker and scrolling pictures use elapsed time since the restart.

At y >= 190 for picture 336, the scrolling renderer takes over. Below
that line the display draws 336 and 337 at full intensity until sequence
index 23. It then fades both for 128 ticks and switches to picture 338
at y = 400. The latter brightens on ticks 200–263, holds at 128 through
975 and fades on 976–1039. A separate 256 by 20 caption at (32, 200)
brightens from tick 180 before playback and fades during index zero.

Each sprite consumes seven packet words. The two-word page command goes
on the ordering table last so it executes first. The frame driver polls
the stream before incrementing the local timer and checking the stop flag.

## Overlay 2 stage groups

`selectMenuStageGroup` at 800FB2A0 maps stage IDs to a four-way index
used by results and the ground cue table. Stage zero also writes 1 to
the word at offset 0x80 of the menu state. The setup caller stores the
return value for every stage. Other callers use the result directly.

| Group | Stage IDs (decimal) |
|---|---|
| 0 | 1–19 and values outside 0–58 |
| 1 | 0, 20–34, 54 |
| 2 | 40–44, 49–53, 55–56 |
| 3 | 35–39, 45–48, 57–58 |

## Menu allocations and console music

Overlay 1 holds the port buffer at 800DDA30. Four more pointer slots
at 800DDA50, 800DDA58, 800DDA60 and 800DDA68 refer to the small packet
pool, text renderer, audio state and history buffer. The eight-byte
spacing doesn't establish that each object occupies two words. Only
the pointer words have known owners. The three words at 800DDA70 form
a separate state object reached through the pointer at 800DD910.

In overlay 4, console script opcode 5 queues `consoleTrack` at 800D14F8
through resident stream opcode 3. The stream handler reads the ID
0x9E5, three zero halfwords for fade, time and skip, and a null link.
There is no next track. The two frame rectangles start at 800D1504.

## Five-part model drawing

Both the resident scene and overlay 2 send lists of `DrawParts` to
`drawModelParts` at 800637B0. A negative level of detail ends the list.
Each entry reserves 39 ordering-table words. The middle word anchors
the part lists. The renderer links the table at depth divided by eight
only for depths 31 through 0x77F7, but projects vertices in either case.

Each of the five streams begins with a count. A projection step consumes
five packed words for three vertices, so the last group needs a complete
triple. Screen coordinates start at scratch offset 0x10 and depths at
0x2A4. The screen table fits 55 triples. These offsets assume a 32-bit
target and must follow the fields if host pointers widen.

After the 16-byte model header, offsets 0x10, 0x14 and 0x18 hold the
normal base and the triangle and quad lists. Part zero uses a separate
pair of writers and sets the depth cue from the filter when present,
or 0xE00 otherwise. The other four parts supply their own normal bases.

## Rotation reference vectors

The rotation helpers at 80030F64 and 800313A8 share two 16-byte vectors.
Forward at 800234D8 points along positive Z. Up at 800234E8 points along
negative Y. Both have magnitude 0x4000. The helpers apply the change in
orientation and then the current rotation. Forward yields pitch and yaw.
Removing those two rotations from up yields roll. The second helper can
write back into its input, so preserve the original angles while computing.

## Stream tile crossfade

For kind 1, `drawStreamEntry` draws the current bank first. Then
`fadeStreamTiles` at 800598BC overlays the opposite bank. Each of
the four columns spans 64 pixels. The five rows have heights 70, 70,
70, 46 and 24, so the last row starts on a new texture page at V = 0.
The overlay adds 140 packet words to ordering-table bucket 2.

The shade rises from 0 to 128 using the pass counter divided by the
entry end minus its start minus one. The caller increments the counter
after drawing. A one-tick interval would give a zero divisor. Validate
durations before rendering external streams on a host.

## Resident panel transition

The eight bytes at 0x800BCFD0 contain a word, a state byte at +4 and a
signed timer at +6. The reset at 0x80041640 clears all three. The step
at 0x80041698 skips updates while bit 29 of the frame flags is set.

State 1 adds 16 per update. At 200 the timer saturates, the state becomes
2 and the word clears. State 3 subtracts 32 per update until the timer
and state reach zero. Starting at either endpoint takes 13 updates to
open or 7 to close. Sound requests 0x3E and 0x36 occur on the first
update from the respective endpoint. The caller ignores the zero result.

## Resident arena and temporary storage

Startup and scene changes pass the selected heap start to
`resetResidentArena`. It sets the base at game state +0x18 and the cursor
at +0x1C. All four overlays call `allocResidentBytes`. It advances the
cursor by the byte count rounded up to four and returns the old address.
If the cursor passes 0x801FB700, the allocator returns null and leaves
the cursor advanced.
`residentBytesRemaining` subtracts the cursor from that limit without
clamping the result.

`peekResidentArena` checks the same rounded request and returns the
current address on success without advancing it. Callers can save their
position by requesting zero bytes.
`setResidentArenaCursor` writes an absolute address without alignment or
an upper bound check. A position below the base triggers a warning and
a zero return after the write. Restoring a saved position makes the
temporary space available again.

`probeResidentArenaLowerBound` leaves the cursor unchanged despite its
MemFree diagnostic. It clears the low two bits of the argument and adds
the result to the cursor using 32-bit arithmetic. It returns zero if the
unsigned sum falls below the base and the original cursor otherwise.
Overlay 1 maintains a separate menu cursor and usage count.
`releaseMenuBytes` subtracts the rounded-up size from both.

The stage loaders give `unpackAndUploadTimList` a destination. It
expands there, relocates the offsets and passes the full header word
as the count to `uploadTimList`. Each image sends pixels before its
palette when both are present. The wrapper returns the decoder's end
address. The stage loaders wait for drawing to finish before reusing
the space.

## Overlay 2 draw slot motion and menu controls

`setActiveDrawSlotMask` replaces one bank’s entire mask. The motion
helpers take the bank first and the slot second. They leave the mask
and the first two halfwords of the slot record alone. `initDrawSlotMotion`
loads the slot’s starting offsets and velocity, sets phase 0 and clears
the shared timer at +0x1A4. Setting or resetting the offset selects
phase 1 and clears velocity. `reverseDrawSlotMotion` preserves both
offsets, negates the velocity in 16 bits and selects phase 2.

Draw commands with a nonzero selection index compare the requested
value with the corresponding byte in the 64-byte menu table. Index
zero bypasses the comparison. The byte accessors still read and write
entry zero normally.

`setMenuRamp` always writes the state. A negative current value or
limit preserves that field independently. After the active scripts
run, `stepMenuRamps` advances all 16 ramps. State 1 counts up to the
limit and state 3 counts down to zero. Each switches to state 2 or 0
respectively on the next update that finds the endpoint reached or
passed, leaving the value unchanged.

## Game samples and SPU voices

`playGameSample` takes a sample index and returns a voice index (0–23)
or `0xFF`. The descriptor's first byte selects a voice. A selector of
`0xFF` requests the first free voice from 12–23. For samples `0x2E`–`0x31`,
the game first tries playback with reuse of a matching pooled voice,
discards that result and still runs normal selection. The second attempt
can return `0xFF` even if the first succeeded.

`playGameSampleOnVoice` uses the supplied voice and rejects only `0xFF`.
`playGameSampleOnFreeVoice` always uses the pool. Reservation changes
state 0 to 2. Initialization sets state 1 and queues key-on.
`requestGameVoiceKeyOff` replaces the flags with 2 and leaves the voice
allocated until release. `stopAllGameVoices` releases all 24 and sends
one key-off mask.

The descriptor's signed default note is distinct from its SPU center
note. Voice volumes retain negative values and clamp only above
`0x3FFF`. Stereo scaling preserves the signs. Mono combines the absolute
values. The level target stores 100 percent as 128, with a signed frame
count. A nonpositive count selects the target on the next update.

Reverb setup selects mode 3 and saves the depths. Enabling voice reverb
clears the work area before applying the depths to the mix and enabling
all voices. Disabling it zeros the depths and clears the work area last.
Selecting mode 0 and switching reverb off is a separate operation.

## Overlay 2 viewer dispatch

The halfwords at +0x84 and +0x86 select a bank and a step. The nine banks
have different lengths. Banks 5 and 7 run the list and stage picture viewers.
Bank 8 runs the record viewer, whose second callback returns an integer that
the dispatcher ignores. The single picture path uses a separate 16-slot bank,
starts at step 4 after initialization and leaves steps 1 and 2 empty.

The three picture banks share callbacks 4 through 14. Their last steps differ,
including the return type. Steps 6, 9, 10, 11, 12 and 14 take a pointer. The
PSX lookup views reproduce the original indirect calls. For native dispatch
use the individual signatures and pass the state explicitly where required.

The phase directory above the viewers uses two byte selectors at +0x7C and
+0x7D. Bank 3 step 2 invokes the single picture viewer. Its return register
is forwarded to the phase dispatcher, which discards it. Banks 3 and 4
retain their integer initialization callbacks alongside void steps.

## Overlay 1 menu transitions and drawing

The menu draws pages before stepping 16 transition counters. Phase 1 counts up to a limit and phase 3 counts down to zero. Each stays in its counting phase on the tick that reaches the endpoint. The next update switches to phase 2 or 0 respectively. A negative tick or limit passed to `setMenuTransition` preserves that value, so a page can reverse direction mid-transition.

The draw filter can always allow a command, require phase 2, or expand a rectangle horizontally or in two stages. The two-stage filter first grows a strip two pixels high, then scales its vertical position and height. Tiles and textured quads use the filtered destination rectangle before adding page offsets. Lines treat the last two components as their second endpoint.

`appendMenuSprite` uses the filter only for visibility. A failed script condition skips allocation. A failed filter consumes packet space without linking the sprite. The sprite adds page offsets to its draw position, multiplies width by four and leaves height unchanged. Its texture coordinates are four times the horizontal remainder modulo 64 and the vertical remainder modulo 256. The separate draw-mode command uses its coordinates to select a 4-bit texture page in VRAM.

## Overlay 2 picture playback

The list and stage viewers fade in, wait for the opening effect and check draw slot 15. Single-picture entry starts at step 4. All three share steps 4 through 14. The frame opens over 60 updates and advances on the next call. While the file read is pending, the viewer keeps drawing the frame. Once the read finishes, it saves a VRAM strip before uploading the picture textures and keeps a copy for restoration on exit.

An optional introductory stream runs before the picture's own request. The two waits handle the countdown differently. The intro can check stream status and input once the counter reaches zero, then waits for ramp 3 to go idle. The main request advances on the first nonzero stream tick. With no tick, it advances only when the counter falls below zero and marks text for cleanup.

The display step draws up to 16 panels. Opening and moving panels settle at their target rectangles. A closing panel draws its last rectangle before disabling itself. Active text advances through the glyph script, and category 0 also draws a progress bar. Text completion or confirmation selects cleanup for the next update.

## Overlay 2 picture playback and disc changes

Three picture viewers share steps 11 through 14. Step 11 draws the frame and handles the current picture. When page processing is active and drawing is enabled, each pair of screen and texture rectangles adds one textured quad at ordering table slot 2. The input drawing pass receives the resulting primitive cursor and the table base even when the quad loop is skipped. Its return value becomes the next primitive cursor.

On ordinary completion the viewer advances the list cursor by two halfwords and decrements the remaining count. Step 12 looks back one entry to choose an optional request. Step 13 reads the new entry’s category before testing the remaining count. Step 14 waits out the viewer counter, then returns to step 4 or advances to the viewer’s own exit at step 15.

The picture and stage disc checks use separate callback lists. A picture retry returns to step 2, while a stage retry returns to step 1. Both use display variants 0 and 1 on the first request, 2 and 3 on retry, and 4 while the drive reports a change in progress. Only the picture callbacks in these lists check for a standby request.

The overlay text position setter writes both the current coordinates and a saved pair. Line breaks restore the saved x coordinate. The color setter writes a full packed word. Neither setter consumes a glyph sprite or links a drawing primitive.

## Overlay 2 text and debrief playback

`beginOverlayTextFrame` selects the current buffers and links a one-entry ordering table. A caller can redirect text to another table and pass −1 to restore the frame default. Sprite text queues draw modes around the glyphs. Quad text carries the texture page in each glyph and supports a vertical reveal. In tween mode 1, a glyph before the start time consumes neither a quad nor horizontal space.

Both paths process a saved byte count. Tab returns to the initial x coordinate. Line feed also advances by the scaled cell height. `printZeroFilledOverlayQuadText` replaces every space in the formatted span with a zero digit, including spaces between fields.

During debrief playback, the map, trail and event markers follow the same path sample, selected by dividing elapsed replay seconds by four. The two event lists each stop at the first zero count or after eight rows. Once mode zero ends, `advanceDebriefTime` advances one second per call until it reaches the recorded tick count divided by 30.

Before results are tallied in mode 1 of the mission context, `checkFiveMissionRanks` accepts a nonzero rank on any difficulty for each of five missions. The current mission counts even if its rank has yet to be saved.

## Ground view commands

The command cursor advances in 16-byte records. Setup consumes frame −1
records. The per-frame loop consumes all consecutive records equal to the
current frame before updating the map target and marker positions. Both
loops dispatch by the byte at +2. Marker commands use +3 to select a slot.
The meaning of the remaining halfwords depends on the opcode.

The PSX passes the signed frame to all ten entries. Only opcode 1 reads it,
as an integer. The other nine handlers have no parameters. Opcode 9 points
back to the per-frame dispatcher. Preserve that target even if a given
command stream never selects it.

## Mission faction copies

The 61 faction indices following the record group labels match the save
screen table and overlay 1's mission table. The record screen obtains its
display group from `selectMenuStageGroup`. The saved faction is 5 at
indices 19, 49, 59 and 60, where that routine returns 0, 2, 0 and 0.
No direct read of the record copy has been established.

## Overlay 2 menu modes

The first two bytes of the menu state select a mode and a step. The
directory contains eleven banks and 41 slots. The PSX dispatcher passes
the state pointer and discards the result. Only the calibration and
record confirmation steps declare that parameter. The remaining steps
use no arguments. Native dispatch must also respect the integer returns
in modes 0, 1, 3 and 6. The mode 4 bank has one entry. Its presence
does not establish a normal route into that mode.

## Menu disc checks

Overlay 1 keeps the result, retry flag and selected stage in a 12-byte
state. Reset clears the first two words and preserves the stage. The
60 stage masks agree with overlay 2. After the drive reports phase 3
and then phase 1, the last step sets both result and retry to 1 and
returns bit 2 to restart the check. This is separate from the four
drawing filters selected by a menu slot.

## Account setup before slot selection

Overlay 1 dispatches one group 3 page step per update. Page 6 draws four
gradients and offers screen adjustment. Confirm snapshots the current
offsets and opens page 5. Cancel returns to sound options on page 4.

On page 7, confirm starts the card check. Cancel opens page 8, where
confirm continues without writing and cancel returns to page 0. Continuing
without writing resets the menu records, assigns a save ID, copies the
working name and enters the disc check on page 19.

Page 9 waits while either port reports 0 or 6. Page 10 offers to continue
without saving if both ports report 2 or 6. Otherwise page 11 offers port
selection. Page 10 restarts page 9 if either port leaves that pair of
statuses. Page 11 returns to page 10 if both ports report 2 or 6. These
checks take priority over confirm and cancel.

The selected port passes through three checks. Status 1 on page 12 opens
an error prompt. Status 3 on page 13 offers formatting with input 0x40.
Status 4 on page 14 triggers a free space check. Having fewer than two blocks
opens another prompt to continue without saving. Other statuses at the
last check lead to the index read on page 15.

Formatting has a shorter route. A zero result keeps the menu waiting.
Both 1 and −1 advance directly to page 14 step 3, bypassing the free
space check. File creation then waits on zero, advances to the header
write on 1 or opens the error prompt on −1.

## Record viewer and stage selection

The record viewer runs one page callback per frame. A completed disc
check sends the mission at `page * 4 + row` to the stat panel. A successful
standby request on cancel returns to the menu. Both exits restore the saved
resident arena cursor. Completion takes priority over drawing a new prompt.

The stat panel normally reads entry IDs and counts from the selected
stage's list. With mode bit `0x10` set, it reads IDs from the page list
and counts flags equal to one within the current group. Entries 1–9,
10–17, 18–25, 26–30 and 31–36 belong to groups 1, 0, 2, 3 and 4
respectively. The resource lookup uses index zero in this mode.

List B maps the first two positions beyond its stored count to IDs 7
and 6, in that order. Stage 13 always supplies ID 8 for list B.
Selector 2 adds six after resolving the ID.

## Overlay 2 ground marker timing

The ground view runs commands for frame −1 during setup. During playback it runs all commands for the current frame before moving the camera target and markers. A move can therefore take its first step on the frame that starts it.

Placing a marker sets its growth time to the command frame plus 15 and updates the texture coordinates in both packet buffers. Drawing advances growth only when the marker lies within 1024 units of the target on each horizontal axis. At the boundary the marker still draws. Beyond it, the renderer sets both screen coordinates to −1 and leaves the growth counter alone. A moving marker uses a full-size quad and keeps moving even outside this window.

The menu effects use a separate workspace. The first two effects can draw in succession. Trails draw only when both are idle, including the final frame that clears the trail state.

## Overlay 2 ground view timing

The map allocates 32 markers and runs commands dated −1 during setup.
During playback the camera updates first. `stepGroundViewFrame` runs all
commands dated for the current frame, advances the target and moving
markers, then increments the frame. The marker pass projects the active
markers before the selection pass queues up to two pairs of sprites.
Command slot 8 does nothing. Slot 9 points back to the frame step, which
dispatches before advancing the command cursor.

`updateMapScreen` runs the phase step before it checks whether the grid
is visible. In the intro, the panel opens horizontally at counter 60,
expands vertically from 66 and reaches full size at 82. A tile appears
from 82 through 113. The panel fades to black at 114 and still takes a
packet until the phase changes. The grid starts at 83 or immediately
outside the intro. Its 17 by 17 quads use the same four-bit samples for
height and color, with fractional adjustments along the outer edges.

The projected timer runs even when the grid is hidden. A negative value
suppresses the text. Otherwise it prints minutes and seconds ten pixels
left of the projected point and returns the packet cursor unchanged.

## Overlay 2 save file and account selection

Page 8 looks for an account matching both the player name and the save ID. If the file or the matching account is missing, page 9 offers to create an account. Accepting leads to page 10. An existing file goes straight to account selection. Creating a file requires two free card blocks. Pages 7 and 10 share the steps that create the file, write its header and write an empty account index.

Page 11 wraps through three accounts. Page 12 asks for confirmation before replacing an occupied account. If the file is missing at this point, page 12 creates it and writes the header before updating the index. It then writes the account with `stepAccountWrite`. Modes 2 through 4 continue to page 16 on success. Other modes continue to the six game save slots on page 13.

The error handlers differ. Cancel on a page 8 read error or page 10 setup error selects page 0 without clearing the step. On page 12, any new input after a nonzero card status returns to page 0 at step 0.

### Back after a save read error

A failed index, account or slot read can select page 8 step 6. Back
clears the page byte at 800E8FB0 and leaves step 6. Without a pending
exit, the next page dispatch at 800EBEE4 reads the word at
`8010B20C + 6 × 4`. That is 8010B224, the first entry for page 3,
outside the two-entry page 0 table.

`beginSavePortSelection` at 800E7B8C selects page 1 step 0 if each
port reports either 2 or 6. Otherwise it advances to step 7 while the
page stays zero. The next lookup at 8010B228 calls `updateMenuPage3`
at 800E7CDC. A host can handle these two states explicitly while
keeping the page 0 lookup within bounds.

A retry can also preserve an occupied bit from the index after its
account file failed to open. If the file probe fails on return to port
selection but recovers during the new account prompt, page 10 can
advance to page 11 without replacing the initialized slot name. In
that case the call at 800E6B48 draws the default from 800CCD6C.
This path was reproduced with simulated card responses.

## Map playback, menu fade and model preview

The map screen skips stages without a track. Otherwise it runs the initial commands marked with frame −1 before starting the intro. The intro advances at frame 121 or earlier on an eligible skip. Playback prepares both draw buffers and runs timed commands even while the countdown delays the exit check. The exit steps keep drawing until the screen dispatcher rewinds the resident arena.

The menu fade waits for the effect to stop. A red channel of at least 143 selects a 32-frame fade. Lower values select a single frame. Each step decrements the counter before scaling all three channels, so the last step writes black.

The preview queues the selected file and waits for both read completion and an idle ramp before installing the model and resetting the view. Drawing excludes the current camera object, culls the remaining candidates and separates plain models from animated and static parts. Interactive mode adjusts depth and rotation from held input.

## Resident stream commands and CD volume

The stream queue has 16 ordinary slots and one priority slot. A nonzero
argument to `syncStreamQueue` returns the ordinary backlog. With zero,
it pumps the queue and waits one VSync per pass until that backlog is
empty. A priority command alone does not keep the wait running.

`requestStreamReset` clears all 16 ordinary opcodes. `requestStreamFadeOut`
clears only track-list and playback opcodes, scanning through the next
write slot inclusively. Both leave completion pointers in place. When
the queue reaches a cleared slot, opcode zero returns success and the
dispatcher can still call its completion function with the stored result.

`setStreamVolume` stores a level from 0 to 255. Applying the mix caps it
at 150 before calling `CdMix`. Stereo routes each input to its own output.
Mono sends half the capped level to each of the four routes. Fade-out
scales the stored level over 64 ticks. When the scaled level falls below
five, the handler writes silence and starts trying to reset the CD command
on the next pass.

## Movie command order and first acquisition

At `80026208` the scene runs before `pumpStreamQueue`. Each pump
dispatches at most one command. Movie startup at `80039430` requests
a priority reset and queues playback. Reset clears ordinary opcodes
but preserves both queue indices. For example, normal mission replay
queues a looping track at `8007F520`. When replay restoration at
`8007F818` cancels that track immediately before a movie, its queue
entry still takes one ordinary dispatch after reset.

The sector callback publishes complete chunks directly to the ring.
`getReadyStreamChunkCount` returns zero outside drive state 0x40.
At `800398A0`, four ready chunks or read completion prime playback
and the movie update returns. A fourth chunk arriving after the count
was sampled cannot satisfy that check. On the 150th failed check,
`800398E4`–`80039918` requests scene 0x40. After successful priming
the next update checks for two ready chunks or completion before
attempting the first acquisition.

## Resident CD drive and stream ring

The stream queue steps the drive before dispatching a command. Startup and disc recovery both load the game and stream indices, then add each archive’s starting sector to its entries. A missing file returns a lookup failure. A signature or version mismatch sets an error status even though the load step reports completion.

An index entry selects a direct read or a stream. Direct reads advance a destination cursor. Stream polling estimates elapsed ticks from the sector position and the time since the last sector arrived. A pause or resume request sets a pending bit when the requested state differs from the current state.

The ring stores headers and payloads separately. A chunk that would cross the end starts at the beginning, leaving a marker for the reader. The writer marks all sectors ready together when the final sector arrives. Acquiring a chunk returns both pointers and advances the reader. The caller releases the headers separately.

## Overlay 1 card records and menu text

Before creating a file, the account menu scans the directory for two free blocks. It starts with 15 blocks and rounds each file up separately to a multiple of 8192 bytes. The file starts with a 0x280-byte header and a 0x80-byte index. The index selects up to three accounts at 0x300 with a stride of 0x480. Each account selects up to six saves at 0x1080 plus 0x900 per account and 0x180 per save.

The readers return 0 while waiting, retrying or advancing through slots, 1 on completion, 2 for invalid data and −1 on retry exhaustion. The index reader checks the record before handling a completed error event. The account and save readers handle the event first. After slot 5 the save reader checks mask bit 6 on a final pass, even though only six save slots are allocated.

Menu text uses a separate quad buffer from the two-byte glyphs uploaded by `uploadMenuGlyphs`. With vertical reveal enabled, a glyph before the start tick consumes no packet and leaves the cursor in place. At the start of a nonempty interval it occupies a zero-height quad and advances the cursor. It reaches full height at the end tick. Fonts 3 and 4 use separate advance tables.

## Overlay 2 picture menu and panel controls

Bank 3 lists pictures with nonzero status in index order from 26 through 174. Each page holds four rows. Moving to the next page keeps the row when possible and clamps it to the last available picture on a short page.

Confirm starts the picture resource disc check in phase 4. Once the disc matches, phase 2 starts the single-picture viewer at step 0. The viewer uses the selected index as a one-entry list and jumps to step 4. On exit, phase 3 reloads the menu resources and restores the same page and row. Cancel from the menu enters phase 5, which checks the stage disc mask.

The control panel has four pages for five pad profiles. Resetting a page replaces its 15 button assignments and sets both shared profile switches. Pages 0, 1 and 3 also reset the axis assignments and reversal settings. Page 2 leaves those settings untouched.

## Stream queue and sector ring

In `StreamQueue` at 800C5658, `writeCount - readCount` gives the number
of ordinary commands pending. The queue masks each counter with 15 to
select a slot. Enqueuing advances `writeCount`, and a successful ordinary
dispatch advances `readCount`. A priority dispatch leaves both counters
alone.

`stepStreamMode` stores the argument passed to `requestCdStreamPause` in
`requestedMode` even when the helper returns -1. A nonzero value
holds both the track-list and fade-out handlers. Both handlers measure
elapsed ticks from `fadeStartTick`. During fade-in the track-list handler
refreshes that tick while request flag 0x01000000 is clear.

In `StreamCursor` at 800C5408, `readyChunkCount` counts complete chunks
awaiting acquisition. The writer keeps the start of the chunk in
`writeChunkHeader` and `writeChunkPayload` while the sector pointers
advance. After the last sector arrives, the writer marks all headers in
the chunk ready and increments the count once. A successful
`acquireStreamChunk` advances the reader by the chunk's sector count
and decrements the count once. Releasing the headers later leaves
the count unchanged.

## Panel portraits, HUD messages and chase guidance

`drawHudPanel` selects the current packet buffer and clears its two
message counters. Frame flag bit 29 skips the paired messages. The
separate cue can still draw at its current tick. The panel always links
its first sprite, even when closed. As the panel slides left, the two
horizontal strips start growing after the first 14 pixels.

`setPanelPortrait` takes a one-based ID. Repeating it preserves the
position and animation. Zero requests a closing animation. The window
opens through 43×6, 12×41, 21×20 and 43×41, centered within the full
rectangle. Animated closing quarters the height each step. Cancelling
radio cues hides the portrait immediately.

`selectPanelMessagePair` accepts a lower choice index or an idle slot.
The pair uses layouts 0 through 11. Independent cues start at layout 12.
`stepAndDrawHudMessage` checks sound before advancing the tick and tests
blinking afterward. Expiration clears the live flag, but the final tick
can still draw. Layout 255 returns zero without changing the indicator.

`drawGuidanceHud` dispatches by mission actor group. Modes 0 and 1
project left, right and center markers at 16 depths along a curved path.
A failed projection skips only that marker. Two moving lines show the
player's displacement from the chase pose, clamped to 64 pixels on
either side of the fixed cross at (160, 120).

## Overlay 1 account setup

The rank display feeds 52 sorted mission ranks to the menu script. From the intro menu, the first choice opens account setup. The third choice runs a stage disc check within the intro menu.

Name entry accepts up to eight characters and rejects a leading space. Moving right from key 38 lands on key 26. Confirming a nonempty name opens a second prompt. Accepting it copies the name, resets the mission times to 36,000 frames and clears the ranks. Only the first 60 of 80 detail entries are cleared.

After difficulty selection, the player can skip directly to the save prompt or open sound options. The two volume controls move in steps of 16 and stop at 0 and 255. The next prompt opens screen adjustment or returns to sound options. Adjustment allows horizontal positions from −12 to 12 and vertical positions from 0 to 8. Reset sets the position to (−2, 0).

## Overlay 1 account loading

Group 4 waits for both card ports to report a nonzero status. Status 6 ends that wait, but counts as unavailable alongside 2. If both ports are unavailable, the menu shows the no-card prompt. Otherwise, when exactly one port reports a game file (status 5), the menu selects it on entry.

After confirmation, the menu checks for a card error, an unformatted card and a missing game file, in that order. Dismissing either of the first two notices restarts the status wait. Dismissing the missing-file notice returns to port selection. A status of 2 or 6 takes priority over dismissal and restarts the wait in all three cases.

The menu reads the index and occupied accounts before offering the three account slots. Confirming an occupied slot copies the account into the working record and restores its settings and file cursor before the save reads begin. Successful reads open file selection. Invalid save data and exhausted retries enter the same error step, but only exhausted retries hide the account list immediately.

## Overlay 2 viewer selection and save pages

`selectInitialViewerBank` chooses the first viewer and resets its step.
The picture list request takes priority over the save menu request.
Both take priority over the record viewer shortcut for stage 59.
`dispatchMenuViewerStep` invokes one callback from the selected bank.

The save menu opens with a prompt. Accepting it starts the card check.
If both ports already report nonzero status, the menu skips the wait
and goes straight to page 2. Otherwise it waits for both results and
finishes the transition before advancing. Page 2 shows another prompt
if each port reports either 2 or 6. Otherwise it moves to page 3.

Each of three accounts has six save slots. On page 15 the menu writes
the account first, then packs the selected save. `stepSaveRecordWrite`
writes one 384-byte record and polls for completion without issuing a
second write while the first is pending. Open and completion failures
share a budget of three retries. Success advances to page 16.

## Overlay 2 menu entry and frame dispatch

Scene step 7 selects the current packet buffer and initializes the menu. Entry skips to step 8 if flag 0x08 is set or the mode is neither 0 nor 3. The longer path fades the background over 33 updates, including both black and the target color. It then starts the trail and checks for state 1 on the next update. On this path, modes 0 and 3 with flag 0x20 start the trail twice, so the start sound is requested twice.

Step 8 links the ordering tables, calls one menu phase and draws the effects before checking for an exit. A nonzero scene command takes priority over the two requests for scenes 4 and 5, in that order. Only the explicit command path individually keys off the five menu voices and disables reverb. All three exit paths stop the voices and request a stream reset.

The stage group read waits for the pending flag to reach zero before relocation. The detail, picture and record page loaders wait only while it equals one. All four paths finish at load step 3, which does nothing and can be called repeatedly.

## Chase guidance inputs

`submitStageHud` passes the current `ChaseView` to the HUD. A mode
change can set or clear its pose while leaving the distance, relative
pose and result intact. The HUD also receives signed ground clearance
from the last player terrain update.

Modes 0 and 1 project the path from the chase pose. The moving cross
uses the transformed difference between the player's position and that
pose. Direction cues use the stored relative position and yaw. A result
of 1 skips the vertical cue and can replace a horizontal message.

Modes 2 and 3 use the relative X and Y offsets for the two bars and Z
for the moving diamond. The direction cues require a distance above
`0x2000`. The bars and diamonds remain visible at closer distances when
guidance is enabled.

## Overlay 2 memory card operations

The menu polls both card ports. Before starting a file operation it asks
polling to stop and waits for both ports to go idle. On page 10,
`scanMenuCardDirectory` starts with 15 blocks and rounds each file size up
to a whole 8 KiB block. The save file needs two free blocks.

Page 8 reads the account index, then reads only occupied accounts.
`findCurrentPlayerAccount` takes the first account matching both the
player name and save ID. If none matches, the menu opens the new account
prompt. The save reader skips empty slots. With a normal six-slot mask,
it finishes on the call after slot five.

Pages 7 and 10 can initialize an empty index. Page 12 marks the selected
account occupied and writes the index before writing the account.
`stepAccountIndexWrite` increments the counter before each attempt to
open the file for a selected account. A retry can increment it again.
Polling a write already in progress leaves the counter unchanged.

## File selection and disc checks

The secondary menu reads the selected account’s saves before showing six file slots and a new-file option. Simulation becomes available when missions 18, 34, 39, 48 and 53 each have a nonzero best rank. The four difficulty rows can contribute different missions. With simulation enabled, moving forward from slot 5 visits simulation, new file and slot 0 in order. Moving back from slot 0 goes straight to simulation.

Confirming an occupied slot restores its record. A new file starts at mission 1 after difficulty selection and resets the last results for all 60 missions. Both paths check the stage’s disc requirement. A mismatch starts a CD stop and prompts for a change. The menu retries the check after the lid opens and recovery begins.

Card information and load requests share one event group. Clear requests use a second group. Each group has four positions in the polling loop even though setup opens only seven events in total.

## Overlay 2 card prompts and save reads

Page 2 shows the no-card prompt when both ports report 2 or 6. Otherwise page 3 opens port selection. Page 4 checks the selected port alone on entry, but its prompt starts returning to page 5 if either port reports zero. Page 5 waits for a nonzero result from the selected port. Page 6 handles status 1 as an error.

On page 7, status 3 offers formatting. Input 0x40 closes the prompt and formatting waits for ramp 3 to reach state 2. A zero result keeps the menu waiting. Success advances to file creation. A result of −1 advances two steps, skipping creation and entering the header writer even though the display switches to the error message.

Page 8 reads the account index before the occupied accounts. Once it finds a match, it copies the account into the working record. Modes 2 through 4 repack it and enter page 12 at the account write. Other modes read the account’s occupied save slots before opening page 13.

## Tracked voices and delayed sounds

Each tracked slot drives three voices. The first and third have independent sine cycles for volume and note. The mixer attenuates these voices by distance and pans them using the listener-relative angle. On the first voice it then replaces the modulated note with the initial note adjusted by the change in distance. The first two voices crossfade as the source moves between the two sides of the listener’s local Z plane.

The approach sound uses the previous distance minus the current distance. The update discards changes larger than 300 in either direction. Within range, closing faster than the preset threshold selects one of two samples by the sign of the crossfade offset. Closing faster than half the threshold but no faster than the full threshold selects a random sample from 10 through 12.

Eight independent timers play a sample when decrementing its delay reaches zero. A zero starting delay expires silently. Script commands 0x2A and 0x2B instead append one or more sounds to a 32-entry queue. Only the head counts down. It plays when the delay is already zero and waits for its voice to finish before advancing.

## Resident movie decoding and display pages

The stage movie scene and the RGB24 stream scene share `stepMoviePlayback`.
After queuing playback, the player waits for frame slot zero before trying
to expand the first frame. Only a failed attempt consumes one of the 120
initial polls. During playback the decoder starts MDEC on the current
buffer, then expands the next frame into the other buffer. A zero frame ID
sets the stop flag but still goes through expansion and chunk release.

The output callback uploads one 16-pixel slice at a time. Each slice spans
16 VRAM words in 16-bit mode or 24 in RGB24. The callback alternates slice
buffers after every upload and changes the destination page only at the
right edge. The display selects the page opposite the destination. In
RGB24 mode the display stays 320 pixels wide while the drawing area spans
480 words. The stream scene saves the extra 160 words across both pages
before clearing them and restores the strip after playback.

## First directory lookup

The resident firstfile wrapper copies the leading device name while the
signed input byte is greater than ':' and terminates the prefix. It
installs a temporary handler on the matching BIOS device. On the first
lookup the handler changes a zero file word to one, restores the original
handler and then calls it. A nonzero word passes through unchanged.

The prefix buffer starts at 0x800CBF90. The copy loop provides no length
check, and the distance to the next known symbol does not establish the
buffer capacity.

## Radar range and target markers

`updateRadarRange` normally uses the selected contact. With no selection it searches slots 2 through 31. A selected slot with distance −1 skips that search and leads to the widest of the three normal ranges. While button mask `0x8000` is held, the radar prefers a selected contact with flag `0x100` and a valid distance. Otherwise it searches slots 2 through 63 for the nearest such contact. It adds one quarter to the distance in this mode.

The range moves halfway toward the requested value each update. An odd result rounds to the even value in the direction of change, then clamps to `0x2000` through `0x40000`. At exactly `0x8000`, object contacts already use small blips and the radar still projects secondary contacts.

The range at 800C6D7C is the last word of `sharedHudState`. Startup
clears it. `initMissionHud` leaves it intact, including on a full retry
at stage step 6. A guidance retry stays in step 10. `renderStageFrame`
submits the HUD when stage flag bit 0 is clear. Each submission updates
the range once after contact distances, including visible entry frames
and paused flight. Markers can update while the HUD is hidden and the
range holds its previous value.

`updateTargetHud` checks markers before moving the lock reticle. A lock reached during movement first appears as a locked marker on the next eligible scan. `drawTargetHud` queues both shapes in the same buffer. A box uses four corner brackets or two lines that trace the full outline. The red reticle uses a diamond for slots below 32 and eight short segments for slots 32 through 63.

## Overlay 2 save slot selection and completion

In overlay 1, file cursor 6 bypasses the occupied-slot test even with
all six bits set. It opens difficulty selection and stores 6 at display
offset +0x95D. Overlay 2 starts the save picker at zero at 800EBAB4. On
a matching account in modes 0 and 1, page 13 keeps that separate cursor
until the player moves it. Declining an overwrite returns to the same
slot before either write. Creating or replacing the account can already
have written its index and account data before the picker opens.

Page 13 wraps the cursor across six slots. Page 14 tests the selected
slot in the account mask. A clear bit selects the empty-slot prompt
and a set bit selects the overwrite prompt. Both accept input 0x40
to proceed or 0x20 to return to slot selection after the ramps close.

Page 15 packs the resident selection, then passes the picker cursor to
`stepAccountWrite` at 800EB0A0. The writer replaces the packed selection
with the slot and sets its mask bit. Page 12 passes −1 at 800EA128,
preserving the packed selection and mask even when the selection is 6.
Passing 6 as the writer's separate argument would clear both fields.

Page 15 writes the account first. Only a successful account write
packs the save record for the second write. Either failure enters the
same error step. Success on the second write opens page 16, which
remembers the slot and waits for input or a counter of at least 121.
The counter increments even on the update that resets it.

One return route opens page 17. Confirm starts the stage disc check
on page 18 and cancel requests exit. After a disc mismatch, recovery
phase 3 advances the wait step and phase 1 restarts the check.

## Primary object attacks, voices and mission links

`updateObjectForwardSpeed` reads the same flight profile as the steering
code. Speed modes 0, 1 and 2 select the cruise, maximum and minimum
speeds at +4, +8 and +0xC respectively. The acceleration limit follows
at +0x10. The mode selects a target, so the current speed can differ.

`updatePrimaryGun` lets `updatePrimaryLauncher` run when the gun rule
is absent or the target reaches or exceeds gun range. Inside that range
the gun counter advances even when the firing angle fails. The launcher
timer stays unchanged. The launcher accepts equality at its own distance
limit but rejects equality at its angle limit.

After steering, `updateNearestObjectVoices` selects up to two eligible
primary objects strictly closer than `0x8000` to the camera. Earlier
slots win distance ties. The voice allocator can retain an existing
assignment, so the pose copy follows the assigned object in each slot.

Script command `0x24` enables or disables one mission link. After hits,
a source with no health left reduces a surviving destination to zero
health and releases a type 5 link. During range refresh, an enabled link
copies the whole range record from a nonzero source. Source zero sets
only the destination distance to one. An eligible destination uses its
own threshold when updating counters.

In jpn1 stage slot 38, link 11 connects object 13 to object 2. This
type 4 link starts disabled. Phase entry script 1 ends with command
`0x24` enabling it. In every variant of slot 8, object 4 supplies both a
type 1 link to object 5 and a type 6 link to object 6. These make useful
checks for activation timing and multiple links sharing a source.

Panel cue requests record use immediately. A second eligible request
can replace the pending sample and delay before playback. The first
request's use bit stays set until reset.

## Overlay 2 menu texture uploads and picture commands

The menu can receive a compressed TIM bundle or a list whose individual
images may be compressed. The bundle loaders check the outer header and
wait once after uploading the list. `uploadMenuTimsIndividually` checks each
image and waits after each upload, so the next decode can reuse the same
scratch space. The palette fade setup saves the uploaded palette as the
target and loads a uniform gray palette as the starting point.

Picture commands 2 and 6 initialize textured quads in both frame buffers.
Command 3 sets up a quad to expand from a centered 1 × 2 rectangle.
Command 4 takes the previous target rectangle as its starting point and
sets the center as its new 1 × 2 target. Command 7 sets up the same
expansion for a panel. The center calculation halves the signed dimensions
with truncation toward zero and subtracts one from the resulting Y coordinate.

## Overlay 2 loadout selection and ground loading

The stat panel normally stops at the ends of the stage list. With mode bit
`0x10` set, browsing wraps through the available pages. Stage 42 blocks
movement in either mode. Confirming an entry opens the gun and weapon
lists once ramp 6 is idle. The panel accepts the next confirmation after
ramp 8 reaches its upper limit.

When ramp 8 returns to zero, cancel restores browsing and confirm commits
the displayed choices. `commitStatPanelLoadout` uses selector 1 for the
weapon, while the cards use selector 2 for artwork. Weapon options 3 and
7 both select primary weapon 1. Their alternate weapons are 3 and 5,
respectively.

Two loading sequences share the reads for the stage ground bundle and the
common menu bundle. The loading screen adds a group-specific image and
cue. Both reads contribute cursor deltas to the bar, but only the ground
read adds its size to the divisor. The common menu read stops the cue on
completion. The screen can close on confirm or when ramp 1 finishes.

## Overlay 2 debriefing and menu audio

The picture viewer keeps its stream ID at graphics state +0x12C.
The next five words hold voice indices returned by `playGameSample`
for samples 0x5D through 0x61. Fades and key-off requests use those
returned indices. Some transitions replace only the first three,
and ground loading reuses slot zero for its own cue. Preserve the
other slots when updating part of the group.

`initOverlay2Scene` sets up the menu graphics and sound state before
deciding whether to allocate the debrief screen. `runDebriefFrame`
advances one phase when the current step returns 1 or 2. On entry to
phase 7, a nonzero stream choice requests playback. The screen accepts
a button press in that phase only when the low four held bits are clear.

The debrief renderer inserts two draw areas around the map, trail and
marker packets. It prepends each packet to the ordering table, so the
GPU sees the 128 by 240 area at (20, 70) first and the full 320 by 480
area afterward. The menu line helpers also prepend packets. For a
four-point line pair, the second copy moves the first three points down
one pixel and leaves the fourth point in place.

`measureMenuCdLevel` reads each channel separately. Each read selects
a window starting at sample 100 when the decoder returns zero, or at
sample zero otherwise. The meter averages 100 absolute sample values
per channel, truncates each mean, then averages the two results and
casts to a signed halfword.

## Overlay 2 menu drawing and card polling

`emitMenuDrawScripts` inserts a draw-mode packet before and after the active
scripts, advances the ramps once and returns the next packet address. Each
script calls its completion function after the end marker. Bank 0 slot 15
and bank 1 slots 0 and 4 each have a distinct empty completion function.

`drawAccountSaveSlotDetails` narrows the account and slot to eight bits
before checking the account's save mask. An empty slot gets a single
fallback label. For an occupied slot the routine passes the slot number
to every label helper, even the short difficulty lookup that indexes
accounts.

Card operations request a polling stop and wait for both ports to reach
phase zero. Each event poll tests its group in order and advances the
selected port only on the first result equal to one. A miss returns
−1 and leaves the phase unchanged. The drain routines always test all
four positions in their group.

## Flight transitions and camera motion

`startSelectedFlightControl` starts a site approach for selections 0 and 1,
an object approach for 2 and 3, zero-gravity descent for 4 and takeoff for
5 and 6. The takeoff hold keeps the aircraft at the site with zero speed.
On exit from takeoff, the game enters armed flight, sets flags 0x280 and
then writes control mode 4. The resulting flags are 0x281.

`setCrashCameraPreset` selects one of three views of the player. Mode 0x10
starts half a turn from the current camera yaw. Mode 0x20 starts at the
current yaw and increases the orbit radius twice as fast once the ramp
reaches full speed. Mode 0x40 pulls back at a fixed yaw. The latter two
reduce roll in steps of 16, leaving an exact roll of +16 or −16 unchanged.
All three stop advancing while game flag 0x20000000 is set.

After site deceleration, mode 0x100 sweeps from a half turn toward the
player's heading. Its sine inputs stop changing after 128 updates, but
the camera continues to follow changes in the player's yaw. Replay mode
0x200 uses a separate copy of the player's pose and position delta so
the replay camera can swap subjects with its target.

## Stage loading and mission prompts

`stepStageLoading` tracks the two stage files in order. If neither ID
matches, it keeps the last phase and progress. The read callback clears
the pending flag for any result. On the completion tick, the loading step
still updates the display and increments the tick before returning the
advance command.

Tick zero initializes the selected display. Ticks 1 and 2 queue a fade
tile. From tick 3, mode 0 draws the title, optional HUD, rectangle and
four edge gradients. Read progress controls the HUD reveal. The edges
move independently and meet at the center on tick 64. Mode 1 uses the
stage zoom. Mode 2 starts by copying the display buffer.

The five-row pause menu and two-row confirmation prompt keep separate
selections. Both wrap in either direction. On the pause menu, input
mask `0x40` returns the cursor to the first row before the game checks
`0x10` for confirmation. In the retry prompt, `0x40` requests a retry.

## Menu account and save records

The card menu keeps three account records and a working copy. A match copies the full 0x480-byte account into the working buffer. The index tracks occupied accounts separately from the six save slots in each account. Setting the player name clears the target account’s save mask. Both the name update and the save-slot check accept −1 for the working copy.

The menu opens and enables seven card events. Both menu exit paths close those seven handles. A polling stop request clears the repeat flag and leaves the current port step intact.

Save details show elapsed time as zero-padded hours, minutes and seconds. The formatter clamps negative frame counts to zero, drops fractional seconds at 30 frames per second and caps the display at `999:59:59`. Each call reuses the same buffer.

## Panel menu and draw scripts

The panel menu has two entry paths. Normal entry installs the four panel layouts and starts in mode 0. Returning from a confirmed record selection starts a reload. When the load step reaches idle, the menu restores the layouts and enters record confirmation directly. Confirm stores the first record selection ID. Cancel returns to mode 0 and restores the saved arena cursor.

Draw scripts select a segment transform and an ordering table bucket. For tiles, sprites and scaled quads, a failed selection check skips the operand before reserving packet space. A rejected transform consumes packet space but leaves the ordering table unchanged. Tiles and scaled quads use the transformed dimensions. Sprites use the transformed position with four times the source width and the original height.

## Mission HUD warnings and target visibility

`drawMissionHud` updates the warning colors before drawing the score, panel, radar and target markers. Damage reloads a 15-tick flash. An approach warning takes priority and holds the countdown while the HUD stays red. When the countdown runs, the HUD flashes red for four ticks out of each six on the mission clock.

`projectTargetMarkers` accepts screen coordinates from (0, 0) through (320, 240), including both edges. During active tracking, a visible object normally qualifies for its first script after 90 counted updates. A second script can qualify on the same update when `stageScene->f8` is positive. Each has its own one-shot flag. Losing visibility resets the counter and leaves those flags intact.

`drawRadarHud` links the small radar first. Holding button mask `0x8000` with `gameDisplayState->radarMapDisabled` clear adds the larger map using the same packet page.

## Player flight controls and weapon launches

`updatePlayerFlight` selects a flight mode each frame. In winged modes 1
and 4, button bit `0x80000000` selects automatic leveling ahead of input
flag 4. Otherwise flag 4 enables bank assistance. A centered roll input then
steers the aircraft back toward level. At a bank magnitude of `0x800`,
the assist suppresses further stick input into the bank while still
allowing input in the opposite direction.

`resetPlayerFlightAtPose` sets full output throttle and speed `0x21000`.
It rotates a forward vector of length `0x1080` into the supplied orientation
then shifts each component left by five. It preserves health,
ammunition and weapon timers. The retry path separately restores health
from the aircraft specification, using 30 at difficulty 2 and above.

Weapon slots 5, 6 and 9 launch ballistic projectiles with effect radii of
1024, 1260 and 400 respectively. Slots 5 and 6 add half of each inherited
velocity component using a signed right shift. Slot 4 launches a missile
whose guidance can release four smaller missiles once it crosses a
distance threshold.

Slots 7 and 11 use the aircraft pose directly. Slot 7 rejects a missing
target before reserving a timer. Slot 11 can spend a round without a
target, in which case the effect queue skips delivery. With an eligible
target, the two slots request delays of 16 and 1 respectively. The queue
decrements the delay before testing for a negative value.

## Overlay 2 panel selection and control labels

Panel rows 0 through 3 accept a press of 0x10. Rows 4 and 5 use 0x40
and both lead to the menu fade. Row 2 starts the results list read.
The third entry of the separate three-way choice starts the record
confirmation read. Both menus wait for ramp 1 and the panel load step
to become idle before switching modes.

The control menu draws button labels in each page's line order. The
selected row uses blend mode 2 and the other rows use mode 1. Pages 0
and 3 draw four axis pairs each. Page 1 draws only the fourth pair and
takes its reversal flag from the first axis. Page 2 has no axis display.
Only pairs starting at rectangle 0, 6 or 8 can reverse.

## Stage 13 secondary model selection

On an unpaused start, scene state 2 updates secondary motion before
drawing. Movement kind 9 writes the model byte at 80052CD8. Slot 32
selects a counter shared by four objects. On tick zero the player is
outside the acceleration radius, so the counter remains at 0x4000.
The resulting model IDs are 254, 6, 14 and 22. The first odd tick
decrements the counters, giving IDs 0, 8, 16 and 24 with interpolation
fraction 4095. Entering state 4 resets the clock and keeps the counters.

Each camera-relative coordinate difference is shifted right by ten
with sign extension before taking its absolute value. A sum above
0x22018 skips the object at 800675D0. All four fail this distance test
on the first update. The far model pointer read at 800681A0 comes after
that test and before depth and screen clipping. No special mapping for
254 is needed on this path.

## Scripted steering and secondary object updates

Task 5 loads the first steering row and returns before requesting action 13.
Later updates can advance one row when steering finishes, the sampled goal
distance falls strictly below the row limit, or the steering timer reaches
its limit. A new steering ID of `0xFF` ends the task and leaves the completion
flag set. Task 7 selects an action by profile and stage. Task 8 ends when
the requested action is `0xFF`.

Action 16 chooses a spawn point and requests a climb, leveling and
point steering in turn. Its phase checks run in sequence, so one update can cross
both position thresholds and start the mission script. Action 20 waits
through a stage-dependent delay. The update that observes zero advances
the phase, and the following update requests acceleration and pitch-up.

After the primary pass, `updateSecondaryObjects` refreshes eligibility,
runs behavior, then applies motion. A running frame sequence advances
before the live-status check. Destruction can stop the slot before its
attack. Except on stage `0x29`, the behavior pass also selects the nearest
eligible sound source of kind `0x23`, `0x24` or `0x2B`. Equal distances favor
the earlier slot. The voice requires a distance strictly below `0x2000`.

## Ground explosion timing and placement

Ground effect numbers are one-based. Effect 2 calls
`emitRandomlyOrientedRingExplosion`. It requests one stationary flash,
eight fragments and a ring with two random angles. Effect 4 calls
`startScreenFlashExplosion` for up to 12 flashes, 24 fragments and a
ground ring. Its separate screen flash fades through age 21. At age 22
the intensity falls below 256 and the callback sets its count to the
limit without drawing.

Effects 13, 15 and 16 schedule `emitFinalFlashAndSparkRow` at ages 120,
140 and 150 respectively. Each row has four clusters spaced 0xFA000
apart along X. The third cluster sits at the saved position. With flag
2 set, the callback requests sound 24 there after the fourth cluster.

Effect 14 starts two rows separated by 0x5DC000 along Z. At ages 80
through 95, `updateTwoRowExplosion` requests two flashes per row at
increasing offsets on either side of the starting X coordinate.

Effects 17 and 18 start with a ground ring explosion. Their callbacks
request sound 24 at age 82 if flag 2 is set. At ages 83, 85, 87, 89
and 91 they place successive clusters along positive Z and positive X
respectively. Both slots expire at age 93.

## Overlay 2 menu choices and detail pages

Each choice update runs the choice step first, then reads the load step.
A confirmation can therefore queue its read in the same update. The choice
takes effect once ramp 1 is idle and loading has reached step 3.

The detail list shows four entries at a time. Moving past the last row
continues on the next page if another entry exists. Jumping directly to
a shorter page clamps the cursor to its last row. The page arrows keep
their transition state for a twelve-update countdown.

Confirming an entry resets its detail page and requests the selected
resource. The load step marks the entry viewed even while the read is
pending. Once the pending flag reaches zero, the viewer uploads the
bundle. It draws each nonempty detail page as eleven horizontal strips.

Closing the viewer preserves the list page and row. On the first update
back, the menu uploads the saved page’s labels but sets the highlight to
row zero and reads status from the first four list entries. The next
selection update refreshes the highlight and status for the current page.

## Account and file selection in overlay 1

Selecting an account copies the entire record into a working buffer.
The menu restores the player name, best results, controller profiles
and settings from that copy. The saved file number sets the initial
cursor position. Confirming an occupied file restores its difficulty,
mission, elapsed frames and most recent results. Each packed rank byte
holds two ranks, with the earlier entry in the low four bits.

The account list numbers stored names from 1 to 3 and uses 0 for the
working name. The save mask lookup uses 0 to 2 for stored accounts
and −1 for the working copy. Each of the six files has its own bit.
Cursor positions 6 and 7 select a new file and simulation respectively
and bypass the occupancy check.

## Overlay 2 loading notices and picture movies

Scene handlers 2 and 3 prepare and display notices before the ground loading screen. Both notice conditions can apply on the same frame. Handler 4 clears the notice state even when it skips loading. When it runs a loading step, it draws progress before interpreting the result. A result of 1 advances the step index and 2 marks loading complete.

The picture viewer plays movies into two 192 × 128 rectangles in VRAM. The decoder holds a stream chunk while VLC expansion is pending and releases it when expansion finishes. Each output callback uploads one vertical slice and advances through a ring of ten buffers. At the right edge it switches the write destination to the other rectangle. The viewer samples the page opposite the current write destination.

## Memory-card polling in overlays 1 and 2

The pointers `cardState` and `menuCardState` each select a 0x360-byte
record. Reset sets `pollingEnabled` to 1, starts both ports at step 1
and selects port 0 in `pollingPort`. A stop request clears the enable
word. A port can still finish work or retry before it reaches step 0.
The idle check succeeds only when both steps are zero.

Overlay 1 names the two bytes `port0PollStep` and `port1PollStep`.
Its polling loop views them as `pollStep[2]`, as does overlay 2.
Each port has a separate `pollEventResult` byte. A missed event
stores 0xFF. The clear loop polls again immediately on that value.

Both ports share one signed `infoPollCountdown`. Step 1 starts a card
information request and sets the count to 300. Step 2 stores the event
result before checking the count. Zero decrements to −1. A count
already below zero forces step 1 even if the event just advanced the
port to step 3.

## Boot voice exclusion mask

The word at 801946B8 starts at zero. A set bit excludes the corresponding
voice from sequence volume updates and sequence key-off. Noise setup
also skips that voice when clearing flags across the active range, then
writes the selected noise voice separately. The mask ends at 801946BC.

## Trail particles and terrain-clipped lines

With scene flag 2 set, the surface wake runs first. If the player still
has positive HP, `tryEmitPlayerSpeedTrail` tests the filtered throttle
and `gteVectorLength` of the velocity components shifted right by 12.
Both thresholds include equality. The slot 58 rule takes precedence.

| Condition | Minimum throttle | Minimum speed | Preset |
| --- | ---: | ---: | ---: |
| Mission slot 58 | 1920 | 30 | 5 |
| Other slot, entry 25 | 3072 | 60 | 6 |
| Other slot, entry 26 | 3072 | 60 | 7 |

All other combinations return. The entry is the aircraft selection.
For example, route 5 can restore slot 54 and assign entry 25. The
ordinary stage lists contain neither 25 nor 26.

Entries 25 through 27 use the player position directly. For other
entries, subtract `v - (v >> 2)` on each axis before recording packed
effect 6. A full particle pool still leaves the replay event in place.
On success the emitter subtracts `v + (v >> 2)` from that input, stores
`v >> 8`, and uses one random value for size. Presets 6 and 7 share the
same parameters but keep distinct replay IDs. The particle update runs
later in the same frame.

Packed effect 6 records the selected trail preset after remapping preset
1 to 10 outside stage 0x2A. Playback uses the stored index directly.
Effect 7 records a parameter byte that the scrape spark ignores. Effect
8 places a particle one velocity step behind the object and gives it
randomized motion against the direction of travel.

`emitTerrainClippedForwardLine` casts from a rotated offset toward a
forward point. A miss keeps the far point. With scene flag 2 set, the
recorder stores the start and a delta to the chosen endpoint. If any
component falls outside the inclusive range ±0x800000, all three deltas
shift right by four. Extended effect 1 restores that scale before adding
the decoded start. Kind 1 moves the immediate line's start **after**
recording, so the two starts can differ even before quantization.

Packed effect 9 starts a timed strike eight velocity steps ahead. A
terrain hit replaces the lower endpoint. The upper endpoint then moves
farther away. The update draws a kind 2 line at ages 4 through 16 and
adds a screen flash at ages 4 through 8.

## Overlay 2 panel settings and save return

Control pages 1 and 3 enter calibration. Page 3 draws two axis pairs
and records their ranges. After either page updates, controller status
2 or a changed controller mask sends the panel back to control setup.

Panel row 1 opens four settings pages. Sound and screen position edits
take effect immediately. Cancel restores the saved mode bit and volumes
on the sound page or the entry coordinates on the position page.
The color ramps accept either exit button. The fourth page stages three
choices. Confirm applies them on the next step and cancel skips that
step. They affect the radio panel, controller feedback and expanded
radar map.

Panel row 3 runs the save menu. When the save page requests bank 7,
the panel starts its return fade. It scales each color channel by the
ramp value divided by 29, then starts the trail and a second ramp.
The panel returns to mode 0 when that ramp finishes.

## Replay camera timing and trail sampling

The first two ordinary replay views predict the subject's position once.
`stepReplayFixedPose` also keeps the initial rotation and starts counting
on the next update. `stepReplayFixedPositionTracking` aims at the moving
subject and counts the setup frame. With the table limits of 90 and 150,
they finish on calls 79 and 120 respectively. `stepReplayFrontOrRearView`
recomputes its position along the subject's local Z axis on every call.
A zero duration lets it continue past its stored 240-frame limit.

`probeCameraGroundHeight` returns zero for both an empty terrain cell and
a missed cast. Both paths supply the same default normal. An empty cell
leaves the caller's surface value untouched. A missed cast clears it.

`updateWideEffectTrails` appends the first sample immediately. Once an
effect has a channel, it appends when the low two bits of the scene tick
and effect index agree. Other ticks replace the newest sample. Both
wide and narrow queues return the existing channel number when all 32
entries are occupied, leaving the queued samples intact.

The 16 line effects at +0x3968 use two masks at +0x3964. The low half
selects lines for drawing. The high half marks fresh slots. Allocation sets
both bits and stops if the high bit of slot 15 is set. Each aging pass first
retires the fresh bit of an active line, then clears its active bit on the
next pass unless it was allocated again.

The stage effects allocation is 0x3B54 bytes. A single terrain strike occupies
its final 0x2C bytes at +0x3B28. The reset clears only the active word. The
initializer resets the signed age and writes three packed XYZ triplets. It
casts the shorter segment against terrain before extending the first endpoint.
The last endpoint has no fourth word. The step reads the old age, draws lines
at ages 4 through 16 and clears the active word at age 49.

## Resident sprite and sound updates

The picture viewer uses `getResourceDiscMask` to choose a disc prompt.
Masks 1 and 3 take the first branch, and mask 2 takes the second.
The separate availability check also considers drive status.

`updateAndDrawInputSprites` reads three seven-bit frame codes from a
changed stream value. A value of −1 updates the remembered word but
leaves the codes intact. Slot timers run through the same update even
when drawing is disabled. Layout 9 copies a VRAM strip. Layout 10 draws
textured quads with a vertical span of twice the source height minus
one. Other layouts use sprites and may add a portrait.

`initGameSound` resets 24 voice records, configures the mixer with CD
mixing off, then initializes timers, reverb and the sound queue. For a
pending key-on, `applyGameVoiceAttributes` supplies the sample address,
envelope, notes and channel levels before the batched key command.
Stereo preserves the sign of each level. Mono averages the magnitudes
with a single shift after scaling. `offsetPackedNote` adds the pitch
adjustment in units of 1/128 of a note and repacks the signed result.

## Overlay 2 movie playback, ground loading and record selection

`stepPictureMovie` starts playback on one call and polls on later calls.
When a poll reports completion, the next call finishes playback and
returns 1.

Only a call entering picture request step 2 checks for a skip.
At 0x800F1DE8 the viewer passes 0x10 except for category 9, which
uses 0x40. With the default digital profile, Circle and Start share
0x10 and Start also sets 0x40. The game maps held buttons before
each scene update even when there is no new pad packet. A button
held through the transition from step 1 to step 2 produces no new
press. A fresh press on the first step 2 call can stop playback
before any video submission.

Step 1 attempts one VLC operation when the display buffer index
is zero. Graphics word +0x118 starts at 1 for acquisition. An
unavailable chunk leaves it at 1. Acquisition clears it and toggles
the input bank. While it is zero the decoder resumes the same chunk.
Completion releases that chunk and restores the word to 1.

The first completed chunk primes input bank 1 without submitting a
video frame. Step 2 attempts expansion on either display buffer.
The next completion submits bank 0. The last output slice flips
the write page from 0 to 1, making page 0 available to the viewer.
A zero chunk key sets the stop flag during acquisition. In step 2,
a chunk that completes on that call still reaches the decoder.
If it needs a continuation, the next call handles the stop first.

For picture streams 0x1816 and 0x1817 on jpn1 disc 1, sector offset 0
carries XA audio. Channel 20 data at offsets 1 and 8 completes the
chunk used for priming. Offsets 9 and 16 complete the first chunk
eligible for display. These offsets count all physical sectors from
the start of each stream.

`acquireStreamChunk` requires CD request state 0x40, a positive ready
count and a ready header after any ring wrap. The second chunk can
already be waiting when priming finishes. The keys count down to zero.
The completion callback can set the stop flag independently.

Scene step 5 resets the menu phase. Flag `0x20` selects stage 59 even
when flag `0x08` is also set. Flag `0x08` bypasses the loading screen
and forces the ground loader to run in step 6. On that path, the scene
advances as soon as the loader starts the ramp.

The record viewer shows four missions per page. Moving down from the
fourth row continues at the top of the next page when one exists.
Paging forward keeps the row where possible and stops at the last
entry on a short page.

Confirming a mission opens the difficulty menu. The three choices run
from 0 through 2. Confirming the difficulty starts the disc check
sequence. Canceling returns to the same page and row and keeps the
changed difficulty. Canceling at the mission list exits the viewer.

## Movie frame effects

Before reading each frame’s commands, `clearMovieFrameEffects` releases the
points reserved by the previous frame and clears the burst and line masks
and the active terrain strike. Other points and particles keep their own
lifetimes. Movie command 5 takes 24 bytes. Its subcommands 0–5 and 10–12
reserve points for one frame. Command 8 takes 32 bytes and packs two line
widths into the low bytes of the first endpoint’s X and Y coordinates.

For a positive count, `emitSeededMoviePoints` saves one random draw and
seeds the generator from the command. A candidate outside its lifetime
still consumes the two draws for placement and size. A live candidate
that cannot get a slot skips both draws. The final reseed uses the saved
draw.

Stage `0x26` pulses a red overlay at movie times 11 through 735. It also
emits particles on odd times through 389. At 390 the pulse range narrows.
The separate movie fade uses addition or subtraction and skips drawing
when the input reaches 4096.

## Mission setup and movie playback

`initMissionRuntime` selects a mission block before it initializes objects and resolves scripts. A leading count of three selects one of three relative offsets at random. Other counts leave the block pointer at the start. Setup initializes the primary and extended slots and binds the camera to the player pose.

`dispatchNextMissionScene` uses route 1 to select a stage movie and routes 2 and 4 to select a stage stream. On entry to scene 0x10, the mission script runs before `saveSceneForMovie` saves the camera and the first 32 bytes of each of the 64 object slots.

Before processing a movie command list, playback clears the active effect mask and the draw flag on every slot. Opcodes 1 and 2 load camera and object poses respectively. Opcode 2 also copies command bit 14 into an object flag. Opcode 3 leaves that flag alone. Opcode 4 starts or stops an effect when bits 8–10 are zero. All four commands advance by 24 bytes.

At cleanup, `restoreSceneAfterMovie` restores the camera and its range. Movie indices 2, 4, 20, 30, 68 and 85 restore only the first word of each slot and reset player flight at the current pose. Other indices restore all 32 saved bytes per slot. The game then rewinds the arena, resets the effect and particle pools and dispatches the next mission scene.

## Overlay 2 menu rings, sprites and save trails

The menu ring trail and its sprites share a 64-point path. Each time the accumulated distance reaches 390 units, the path advances and keeps the remainder. The first pass draws rings at every eighth point from 0 through 48 and queues six depth-cued palette uploads. The second pass draws consecutive rings from 48 through 63. Both passes use point 48, so the two sections meet there.

The sprites start at random path indices from 0 through 63. A nonzero path step advances those indices modulo 62. The sprite transition finishes at 64 steps. The ring transition takes 96 steps and starts five voices when extension finishes.

The save menu draws three separate trails only when the ring and sprite effects are both idle at frame entry. Each trail keeps 15 positions. If none lies inside the view, the renderer resets the entire trail at a randomly chosen edge. Otherwise it joins adjacent sections with four shaded quads per segment. A stop request still allows a final draw on the update that clears the state.

## Stage effects and screen noise

`updateStageEffects` runs scheduled callbacks before aging the points and
particles they can create. A point starting at age −1 reaches zero on that
tick. A slot reaching its lifetime expires before it moves.

`drawActivePointEffects` projects up to 96 points in three groups of 32.
Only the first two groups reach the quad drawers. The third group still
uses slots and ages normally. The four drawers animate a flash, an
expanding square, a frame from a horizontal strip or a pulsing quad.

`drawActiveParticles` takes a separate path. Style zero draws a dot for
projected sizes below three, a flat triangle for sizes three through six
and a textured triangle from seven up. Other styles select clusters of
dots. Each cluster packet carries six dots in three color pairs.

`appendNoiseSprites` tiles a rectangle in rows of 32 × 48 sprites,
trimming the last column and row to fit. Each sprite consumes one random
draw for its texture coordinates. A full 320 × 240 pass consumes 50 draws.
`drawScreenNoise` skips zero intensity and uses the sign to select additive
or subtractive blending.

## Sortie file read timing

The first file requests a priority stream reset before its read.
The aircraft file skips that reset. In two sortie traces, counting
enqueue as update 1, the call to `CdSync` at `8002AC84` returned
0, 0 and 2 at the successive checks at `8002AC90`.
Update 3 issued Pause. Update 4 dispatched a cleared opcode at
`8002BDC4`. Update 5 issued Setloc, Setmode and ReadN. The aircraft
read issued all three on update 1. The 300-count watchdog monitors
first data. It does not set the seek duration.

The final sector advances the cursor and issues Pause. Its ACK
leaves the read pending. In all four transfers, completion reached
`recordStreamReadResult` at `8002BDB0`. The first queue sample at
`8002BEA0` that saw the result called `clearStageReadPending`. The
scene runs before the queue pump, so it advances on the next loading
update. Full progress can appear during the wait. Capture the ratio
at `8002CAC8`, since another sector can arrive during a draw.

## Boot sequence clock

`runChainedSoundTick` invokes the previous interrupt handler when present,
then advances the sequence. `runHalfRateSoundTick` alternates the word at
0x8019470C instead. Zero arms the next tick. A nonzero word is cleared
before advancing the sequence. The previous handler is skipped on both
phases of the half-rate path.

## Scene object pose and camera

The resident scene and the overlay preview both use a 64-entry object pointer table. Entries 0–1, 2–31 and 32–63 have different allocation sizes. The common pose fits even in the smallest allocation.

| Object offset | Field | Use |
| --- | --- | --- |
| 0x00 | `s32 flags` | A packed word. Resident code uses the low six bits for the slot and higher bits for state. The preview tests mask `0x14000` before submitting a model. |
| 0x08 | `VECTOR position` | World coordinates. A pointer here can also address the start of the complete 24-byte pose. |
| 0x18 | `SVECTOR rotation` | Object angles used to rotate local vectors and orient the rendered model. |
| 0x38 | `VECTOR velocity` in the resident object | World displacement per update. Both primary and extended motion passes add the three components to position when movement is requested. The preview has no confirmed use of this vector. |

In `StageScene` and `Ovl2Cam`, `activeCamera` at 0x28 points to the camera used for view updates. Both initializers set it to the embedded `camera` at 0xB8. The two fields remain separate, and consumers read the pointer.

## Overlay 2 picture commands and briefing pages

`runDuePictureCommands` consumes a four-byte header for each command whose
time has arrived. The handler advances past its own arguments. Command 0
runs before dispatch stops. Command 8 moves and resizes a panel from its
previous target rectangle. Command 9 closes it toward a centered 1 × 2
rectangle. Command 10 defines one texture frame. Command 11 starts cycling
frames at the previous target rectangle and resets both counters.

Command 12 passes five arguments to `initViewerTextResource`, leaving the
rectangle count unset. The layout path supplies the count and saves the
returned number of script steps. Category 0 uses completed steps to draw
the text progress bar.

Briefing pages queue eleven sprite rows using the current page before
checking ramp 5. When the ramp is idle, category 8 advances through the last
page and category 11 stops one page earlier. The arrow selections use the
page index after this check. If both arrow ramps start together, the second
arrow takes precedence.

## Flight sounds and camera angles

Flight and movie playback each initialize two tracked sound slots. When the nearest objects trade places, each keeps its slot and volume history. Movie playback uses the same assignment order and supplies a starting distance before the mixer computes the change in distance. A missing channel skips the whole slot and leaves pending changes for a later update.

The first flight audio update tries to start three engine voices. Later updates adjust their notes and stereo levels from the sample defaults. Stopping the engine voices clears their handles but leaves the start flag set. The next start requires another initialization. Movie shutdown stops all game voices before it resets the tracked slots.

The camera can compose a rotation into a separate result or update the original angles in place. Both paths amplify small pitch and yaw steps near vertical. Target angles include the camera's roll. The camera caller clears the third output angle after the calculation. Replay aiming converts a Q12 displacement directly to pitch and yaw with zero roll.

## Display scene and save-menu storage

The resident display initializer stores the address of its embedded
scene at +0x32CC in the pointer slot at 0x800BCE50. Both menu overlays
read the same pointer. Their stream operations reuse the word at +0x60
as a request and then as the result.

The save menu has a 0x1C-byte state allocation and two separate
0x2000-byte packet buffers. The page and step select the callback.
Exit request 1 closes the card event handles, switches to bank 7 and
restores the arena cursor. Request 2 closes the handles and changes the
draw mask. The current cursor returns to the panel or the parent menu
after drawing.

## Input sprites and sound queue

The packed word supplies three seven-bit input codes, a six-bit portrait
code and a three-bit value in bits 2 through 4. The portrait code is
one-based, with zero suppressing the extra sprite. The bytes at 0x800BCE8C,
0x800BCE8E and 0x800BCE8F have independent stores. The intervening byte
has no established role. The sound queue uses separate byte indices at
0x800BCE98 and 0x800BCE99, both advancing modulo 32.

`stepSoundQueue` visits only the head entry on each voice update. A live
voice holds the slot until it stops. The next visit clears that slot
and advances the read index, even with display flag 0x20000000 set.
That flag pauses the countdown for entries still waiting to start.
At zero the game attempts playback, stores the returned voice and
decrements the countdown to −1. An entry with voice 0xFF and countdown
−1 resets the write index to the read index, including after a failed
playback attempt.

## Replay frames and stage effects

During recording, a target change enters the ring before `recordReplayFrame` compares the 64 object slots and writes the frame marker. The first frame resets both ring cursors and copies each slot into two snapshots. One advances as old messages leave the ring. The other supplies the comparison state for recording. Position comparisons discard 12 low bits and angle comparisons discard two.

Playback dispatches messages through the next marker. It computes player and target motion before replacing the live slots, then passes the poses and motion to the camera. On a restart, `resetReplayPlayback` derives the initial camera motion from the player rotation still in the playback buffer **before** copying the starting snapshot back. The replay scene updates the wide and narrow trails after stepping playback. Drawing passes the packet cursor from the wide trails to the narrow trails.

Terrain changes carry both the previous and replacement cell values. Entry and loop restart scan the recorded frames in order using previous values. Exit scans in the same order using replacements. Repeated writes to one cell can therefore leave an intermediate value at restart. A zero value only queries the cell.

## Mission frames and playback

`renderStageFrame` runs the scene callback before updating the camera. It
then queues trails and effects, particles, object models and the environment
in that order. Messages and input sprites run before the optional HUD.
The confirmation prompt uses an empty callback, so the scene still draws
while the prompt handles input.

During flight, a change in the locked target goes into the replay before
the frame is recorded. Guidance and radio also update targeting without
recording a frame. At the retry prompt, guidance skips flight and object
updates. Accepting a retry requests state `0x400` with the current argument
and restores player health.

Stage step 8 applies movie commands to the 3D scene. Steps 11 and 12 use
the movie and stream players respectively. Each of those players manages
its own ordering table and returns to the scene transition check.

## Gun flashes, projectiles and rounded lines

A gun effect starts at count 1. `drawGunFlash` uses the count minus two,
so the first visible step is count 2. In camera mode 1, camera flag
0x200 suppresses the flash. Kinds 0, 1, 2 and 4 add a short textured
segment at count 2 only. Kinds 0 through 2 also draw an animated strip,
while kinds 3 and 4 draw four quads around a common center. Other camera
modes apply lighting for kinds 0 through 5. Kind 5 can also emit a
terrain-clipped line during the update, including the tick that clears
the count.

The projectile pass draws gun 1 as shaded lines, guns 2, 3 and 6 as
textured strips, and gun 4 as squares centered on the second projected
point. Projection fills a separate list for gun 5 that this pass skips.

`drawLineEffectSlot` clips both ends against the near plane and four
side planes, then draws a full-width stroke followed by a half-width
stroke. When the difference in radii reaches the distance between the
projected centers, the larger disc covers the smaller one. Otherwise
the renderer joins two rounded caps with a pair of shaded quads.

## Mapped controller input

`GameDisplayState.input` starts at 0x120 and spans 0x3C bytes. After polling, `mapPadInput` maps the first controller sample through the selected profile. The action masks include analog directions and the results of tap and hold processing. A tap can produce a mapped press when the physical button is released.

| Display offset | Input offset | Field | Meaning |
| --- | --- | --- | --- |
| 0x120 | 0x00 | `flags` | Feedback settings in the low two bits and a flight control setting in bit 2 |
| 0x124 | 0x04 | `deviceKind` | Device and mode class used to select controller settings |
| 0x128 | 0x08 | `held` | Current mapped actions |
| 0x12C | 0x0C | `pressed` | Actions that changed from clear to set |
| 0x130 | 0x10 | `pressedOrRepeat` | All new presses plus any directional repeat for this tick |
| 0x134 | 0x14 | `released` | Actions that changed from set to clear |

The six fields are signed 32-bit words. The byte `repeat` at display offset 0x158 counts consecutive ticks with the same nonzero low four bits of `held`. A change or zero direction resets it. Starting at count 24, every fourth count adds those direction bits to `pressedOrRepeat`. The counter wraps at 256.

Overlay 2 reads the four words from 0x124 through 0x130 in `Ovl2Ctx`. Overlay 4 reads the three masks from 0x128 through 0x130. The masks can change after mapping. For example, cancelling a three-way choice clears `pressed` for later readers.

## Gun effect record

The gun effect starts at +0x3948 in the stage effects allocation. Its first
word counts from one. Live fire stores a packed command at +4. Replay writes
the kind at +4 and signed duration at +6. The live queue keeps only the low
four kind bits and the replay writer receives the decoded values. Expiry
clears the tick before the kind 5 emission check, which still uses the
previous tick.

The following 20 bytes come from the secondary effects table at +0x7C.
The first four halfwords are the initial segment coordinates. Two packed
XY words supply the strip for kinds 0 through 2. The final XY word is
the center for the four textured quadrants. Line masks start immediately
after this record at +0x3964.

## Flight guidance and autopilot

`selectMissionFlightControl` checks the mission flags from bit 8 through
bit 14 and takes the first match. The low byte selects a site or an
object offset. For an object approach, the player’s aircraft kind also
selects a second offset. Pressing Start at the autopilot prompt calls
`engageFlightAutopilot` for the current maneuver.

A manual object approach needs 46 consecutive aligned updates. Autopilot
places the aircraft behind the target’s offset point and skips that wait.
Both paths then match the target’s velocity before correcting the distance
between the two offset points. When all three corrections reach their
limits together, the timer pauses. It resumes on the next qualifying
update and finishes after 301 counted updates.

`stepTakeoffRoll` ramps the throttle from minimum to maximum over 91
updates. Once speed exceeds `0xF000`, the next update returns control to
the pilot. The takeoff mode continues until the aircraft leaves the
site’s preferred rectangle or rises more than `0x64000` above the site.
Autopilot places the aircraft directly in flight.

## Mission script branches and track selection

In `runMissionScript`, two displacement bytes follow the branch operands.
Each counts from its own address. The first locates the outer continuation.
The second locates the alternate script. When the condition holds, the
nested script starts immediately after both bytes. Either path returns
to the saved continuation.

| Opcode | Condition for the first script |
| --- | --- |
| 0x0C | Points meet or exceed a signed little-endian 32-bit threshold |
| 0x0D | The counter incremented by 0x31 meets or exceeds the operand |
| 0x0E | The second goal count is at most the operand |
| 0x0F | The first goal count is at least the operand |
| 0x10 | The mode 7 result equals one. The interpreter reads and discards a four-byte operand |
| 0x11 | The player leads the opponent |
| 0x12 | The indexed mission has a nonzero last rank |
| 0x13 | One random draw is odd |
| 0x14 | The object in the first operand’s slot has at least the HP specified by the second |
| 0x3D, 0x3E | The operand equals the low byte of the scene argument or difficulty, respectively |

Opcode 0x36 stores a track list index. Opcode 0x37 selects the stored list
and 0x38 selects an immediate index. Index 0xFF requests only a fade.
Otherwise, `selectMissionTrackList` fades and queues the list only when
the low 11 bits of its first track ID differ from those of the active stream.

## Impact and crash effects in replay

`dispatchRecordedPositionEffect` restores three coordinates in multiples
of 4096. Selector 0 replays a shot impact. Selector 1 also carries the
surface kind in the low four bits of the Z word. For shot type 2, surface
kind 1 produces a strip animation. Other surfaces produce a flash and
up to four particles.

Selector 5 uses the low bit of the effect argument. Even values call
`emitFanExplosion`, which can still emit 20 particles when the burst pool
is full. Odd values call `emitStaggeredRingExplosion`. A moving point
precedes up to seven flashes. Their starting ages decrease by two
from −1 to −13. The ring and ten particles are attempted even when
no point fits.

Packed selector 3 replays the player crash explosion. The crash sequence
requests it on entry and again on contact, before clearing velocity.
Normally the trail uses packed selector 4 on even ticks, with an extra
flash every eighth tick. Stage flag 0x100 replaces that trail on every
tick with preset 9 and velocity effect 1. After contact, position
selector 2 alternates a delayed flash with a moving point and an
optional particle, unless the same flag suppresses the effect.

## Model effects and camera motion

The model renderer runs a setup callback before drawing the mesh. Missile
flags select a textured square or a starburst made of six shaded quads.
Object types 0x2B and 0x23 draw three and five rotor blades respectively.
Type 0x24 draws two three-blade rotors spinning in opposite directions.
It only tries the second rotor if the first passes the depth and size checks.

For models with animated parts, positive throttle drives up to two trails.
Each draws two shaded quads. Alternating bits of a shared history word
select extra sprites for each trail. Type 0x19 instead uses a shaded fan
with 16 sectors, skipping triangles outside a common clip edge or with
nonpositive projected area.

Stage effect 1 projects 16 points with endpoints displaced in opposite
directions by camera motion. It shares `setSegmentQuadVertices` with gun
flashes and tracers. Each end has its own width. A zero width collapses
that end to a point.

A separate stage switch enables two layers of textured quads. Each layer
considers up to 128 points and changes texture coordinates with depth.

## Stage streaks, quads and frame blending

Stage effects 2 and 4 project the same points twice. The current view
supplies one endpoint of each streak. The previous camera rotation and
a translation derived from camera motion supply the other. Each packet
holds three shaded lines. Effect 2 moves the points down each frame and
caps the count at 85 packets before applying the height fade. Effect 4
always submits 64 packets and can add a full-screen tint.

Effect 3 shares the downward motion of effect 2 but draws textured
squares at least two pixels across. Effect 5 lays its quads flat in
the XZ plane and sorts each accepted quad by depth.

`drawFrameStrips` samples the display buffer in two 256-pixel strips.
`drawWeightedFrameStrips` narrows the second strip to 64 pixels and
pairs a subtractive fill with an additive texture draw for each strip.
`drawFrameBlend` skips negative values. Between 0 and 4096 exclusive,
it draws four textured quadrants over a full-screen fill. At 4096 or
above it draws solid black.

`recordAndStartGunEffect` starts the count at one and queues the kind
and duration for replay. `stepGunEffect` compares the old count with
the signed duration. On the last tick it clears the count and can still
use the old value for the kind 5 forward line.

## Resident point, particle and burst slots

Each allocation mask covers one group of 32 slots. All masks for a pool precede its first slot in `StageEffects`.

| View | Masks | First slot | Groups | Stride |
| --- | --- | --- | --- | --- |
| Point, `EffectPoint` | 0x600 | 0x60C | 3 | 28 bytes |
| Particle, `StageParticle` | 0x1098 | 0x10C0 | 10 | 28 bytes |
| Burst, `EffectBurstSlot` | 0x33C0 | 0x33C4 | 1 | 24 bytes |

All three views store signed 32-bit world coordinates `x`, `y` and `z` at +0x04, +0x08 and +0x0C. The particle view exposes signed halfwords `age` at +0x00 and `lifetime` at +0x02. The other two views keep the signed word `packedAgeLifetime`, with age in the low half. Negative ages allow delayed starts. The update increments age and clears the live bit on reaching the lifetime.

The point view has signed halfwords `velocityX`, `velocityY`, `velocityZ` and `motionFlags` at +0x10 through +0x16. Both 28-byte pools use this motion layout. When the low flag byte is nonzero, each position advances by its velocity times 256 before velocity adjustments. Some writers also use the particle view on burst storage, where those offsets have different meanings.

The signed halfword `baseSize` is at +0x1A in both 28-byte views and +0x16 in bursts. It sets the scale before projection. Burst `drawKind` at +0x14 selects one of three drawing paths.

## Mission object bindings

The mission section header supplies separate primary and secondary counts.
Each primary binding connects one scene slot to its controller, definition
and referenced tables. The controller allocation always reserves 32 entries.
Secondary bindings instead point into the extended scene objects and the
secondary definitions. Optional definition indices can be 0xFF.

Flight initialization allocates the axis state, filter, output, player state,
flight output and chase view separately. The preview renderer reads the
resident flight filter through the slot at 0x800BD090. Keep the player chase
view distinct from the active camera selected by the scene.

## Explosion callbacks, burst rings and stage flares

Coordinate effects 9 and 10 share a ground explosion that schedules a
row of four flash and spark clusters at age 90. Effect 11 schedules
the row at age 88. Both rows start at age −1. Each update increments
the age before checking expiration, so the row fires one update before
the slot is released.

Effects 4 through 7 and 9 through 11 can also schedule recurring sparks.
Every eighth age, the callback alternates between a spark with a flash
and a spark alone. In live play it records and emits the effect only
when the distance to the first scene object is at most 32767.

Burst kind 0 projects the center once. A radius below 2 pixels gives
a single dot, 2 through 24 gives a triangle fan, and 25 or more gives
a ring 24 pixels wide. Kind 1 rotates the ring using two stored angles
and a spin derived from age. It projects both edges in 16 segments.

The stage flare mode has two independent bytes. The high byte enables
a textured quad and four extra quads near the screen center. The low
byte enables flare layers. Near the center, a value of 1 adds a
full-screen flash and larger values set the background gradient strength.

## Secondary object destruction and mission events

When an active secondary object runs out of HP, slot flags `0x100` and
`0x200` independently increment the same two byte counters used by primary
objects. Both can advance together. The game calls `recordDebriefEvent`
before replacing the low 24 slot bits with `2`. It then applies the
destruction record and runs the slot's optional mission script.

Destruction stops the current frame sequence and disables velocity integration
even when the record is absent. A replacement value of `0xFE` starts a
150-tick removal countdown. The game still processes terrain changes,
a possible new sequence and the position effect in that order. Stage
`0x37`, phase 0 shuffles these sequence records within four pairs and six
triples. Movement records and mission scripts stay with their slots.

Movement kinds 4 through 6 get zero direction and distance when each
absolute coordinate difference is below `0x1000`. Kinds 4 and 5 advance
when distance is strictly less than speed. On stage `0x2B`, kind 4 tracks
the two arrival scripts with separate bits. Kind 6 tracks its arrival
in mission state, so clearing the stage's waypoint flags leaves that
event latched.

## Mission projectiles and playback

`updateMissionProjectiles` launches queued gun shots, updates active shots in
a pool of 128, processes up to 32 weapon projectiles, then ticks delayed
effects. A gun shot starts one velocity step behind its firing pose. Its
first unobstructed step brings it to that pose.

Weapon projectiles check collisions before moving. Their phase handlers
run after movement and can change the velocity for the next frame.
`finishWeaponProjectileFrame` emits trails before decrementing life. At
zero, recording still saves the pose. A negative count releases the slot.
Effects queued on expiry get their first countdown tick in the same frame.

Replay and movie frames step gun shots without repeating collision tests.
Commands supply weapon projectile poses directly. A projectile end clears
its active bit immediately. A gun shot end sets life to zero, leaving the
bit set until the next step. Guns 1 through 6 use shot kinds 0 through 5.
Guns 5 and 6 use flash kinds 5 and 4 respectively. The shot renderer
projects all six lists and draws guns 1, 2, 3, 4 and 6 in order.

`addCameraShake` adds the same displacement to the stage draw origin and
center when either low camera flag is set. Mode 1 adds the bonus pattern
before the nonzero pattern. Each component has an upper limit of six.

## Resident pad response and CD callbacks

After calibration, `mapPadInput` applies one of two sine curves to each mapped axis. Option bit 0 boosts the response and takes precedence over bit 1, which softens it. Both curves clamp the result to −4096 through 4095.

Gunfire selects one of six strength and duration pairs. Only gun 3 drives both motor channels. An out-of-range gun number cancels the slot it just claimed. Weapon launches skip effect numbers 7 and 11 and give 6 and 10 a second frame. A crash starts with a nine-frame pulse, adds a random large-motor pulse each descent step and requests a sixty-frame effect on impact.

Both CD callbacks save two response words before checking the event. When decoder output is busy and deferral is enabled, `cdStreamSectorReady` leaves the sector for `uploadMovieSlice`. On a retryable error, `handleCdRequestSync` advances the restart position past the last recorded sector if one exists, then calls the request’s next step.

## Stage scene and display requests

The resident stage record occupies 0x2BC bytes. Each of the first six fields occupies one word.

| Offset | StageScene member | Role |
| --- | --- | --- |
| 0x00 | `flags` | HUD suppression, replay recording, drawing options and transition requests |
| 0x04 | `sceneState` | Active mission state, tested by value and by mask |
| 0x08 | `sceneArgument` | State-dependent value, including a phase index or exit flags |
| 0x0C | `sceneTicks` | Unpaused transition updates since initialization or the last committed request |
| 0x10 | `activeOrderingTable` | Base of the selected stage ordering table |
| 0x14 | `packetCursor` | Address where the next stage packet can be written |

`DisplayScene.pendingState` at 0x70 and `pendingArgument` at 0x74 hold the requested pair. A request sets bit 0x20000000 in the stage flags. On consumption, the transition handler clears the bit, installs the pair, resets `sceneTicks` and passes the previous pair to the scene change handler. The display words retain their values. The same bit in `GameDisplayState` controls the pause gate on the tick increment. The display frame counter and mission phase timer advance independently.

At the start of a rendered stage frame the display buffer index selects entries from `orderingTables` and `packetBuffers`. Drawing links packets into table entries and advances the cursor. Overlay 2 selects its own table and cursor at the same offsets in `Ovl2Cam`. The resident view uses word pointers and the overlay view stores addresses as integers.

### Sortie entry and retry

At startup 8002572C clears `gameRandSeed` at 800CBF58 with the resident
BSS. The display initializer clears `playerCameraChoice` at +0x39F.
Both survive the arena reset. Press 0x4000 in camera mode 1 or 2
switches modes and stores 1 or 0 respectively. `initCamera` reads the
preference when constructing the next camera.

`loadFirstStageFile` clears the halfword at display offset +0x3AC.
At zero, `initStageScene` runs another loading display update before
camera, mission and effect setup. A full 320 × 240 noise rectangle uses
50 random draws. The restart command for state 0x10000000 increments
the halfword and returns to stage step 6. A nonzero value skips that
display update. Both paths still consume 2,328 draws in `initEffectNoise`.

`drawProjectedDotField` and the positive-count path of
`emitSeededMoviePoints` each save a `rand` result before seeding their
own sequence. On exit they pass that 15-bit result to `srand`. This
loses the original 32-bit state.

### Stage 58 dot field

In a staged 39 → 58 transition with the first objective completed by
the diagnostic, command movie 58 left two white pages with background
clearing off. Tick zero copied the selected draw page to the other page.
Two zero-intensity additive tiles set mask bits on alternating pages.
The RGB24 video at stream index 28 comes later, after stage 58. With
menu flag 0x10 clear it returned to scene 7.

From tick three `drawStageLoadDotField` at 800364C4 uses the preceding
presentation's VSync sample at display offset 0x20. Each call subtracts
(3, 3, 1) in RGB555 from one page, then adds single pixels to it.
Keep the result until that page comes up again. The first point uses
the wrapped center. Each of 512 projections prepares another random
XYZ triple, including the last. Surviving points remain in scan order,
including x = 320 or y = 240 before raster clipping. The final reseed
also occurs on the step 6 loading draw before `initEffectNoise`.

## Archive sector bases

The index loader reads two four-sector headers into separate halves
of the same buffer. The base sectors at +0x10 and +0x14 of the drive
state come from the third and fourth file locations. The loader adds
each base to the entries from the corresponding index. Keep those
absolute sector numbers separate from the current read position.

When decoder output is busy, the ready callback leaves a sector
pending. The slice uploader services that request. Starting a new
read clears the flag.

## Shared effect flags and flare geometry

The flare initializer receives the address of the flag word at +0x5C8
in `StageEffects`. It clears that word and leaves the gradient strength
at +0x5CC alone. The next 48 bytes hold six short vectors. The first
and last use lengths 0x4000 and 0x1000 along the same rotated axis.
The four corners use ±442 in each transverse direction before rotation.
The point masks at +0x600 are separate. Keep the original two-word
copies of the endpoint vectors, including their fourth halfwords.

The flare can set bit 1 and supply a gradient strength. Bit 2 controls
GPU masking for several draws, including the burst pass. With a nonzero
signed halfword at environment +0x6C and a nonzero word at +0x70,
`drawStageEffects` chooses between two paths. For entry 25 and camera
mode exactly 2 it sets bit 2 at 800853A0. Otherwise it draws the
mirrored fan. Entry 25 is the aircraft selection, separate from the
stage number.

In a stage 54 trace with entry 25, the player model reached
`drawMaskedPartFan` before `drawGradientSky` cleared the flags.
The fan reads the first row of the model's light matrix. Take the
signed low and high halves of GTE control 8 and the low half of
control 9 in that order. The other half belongs to the next row.
The same scratch space then holds pitch, yaw and zero, followed by
(0, 0, 240) for the in-place rotation. Preserve the three E6 mask
commands even when all triangles are rejected. Steering in chase
view produced two triangles on the first draw that passed clipping.
The cockpit control followed the mirrored path.

## Credits stream startup and shutdown

While waiting for the first chunk, `stepCreditsPlayback` increments the
stream timer every frame but polls only when buffer zero is active.
A successful read enters playback even if that chunk also sets the stop
flag. A missed read with the flag set goes straight to cleanup.

Cleanup requests a stream reset and clears a 320 × 240 rectangle at the
origin. If buffer one is active, it repeats both operations on buffer
zero. The next step clears the same rectangle again. On completion,
`tickCreditsScene` restores the saved VRAM regions and returns the scene
change without submitting the ordering table.

## Movie command effects and the exit list

`readMoviePointAndParticleCommand` selects an emitter with bits 8–12.
Selectors 13 and 17 share the short point emitter. Selectors 14, 18 and
19 share the delayed one. Selectors 21–23 choose three trailing particle
variants, while 31 requests four scattered particles. An unhandled selector
still consumes the entire record.

`finishMovieCommandPlayback` reads the command list immediately after the
selected scene slot’s first word. It clears the active effect mask and
object draw flags before dispatch and stops movie sounds afterward. This
list runs even when playback exits without processing a streamed frame.

## Chase path brightness and alignment colors

`appendChasePathCorner` adds the depth index to the scene tick and
uses the low four bits to set green intensity in steps of 16. The center
marker stays bright green. Its two polylines share both endpoints and
pass through opposite sides of the marker.

`drawChaseBarsAndDiamonds` shifts the relative coordinates right by 12
and divides X, Y and Z by 50, 80 and 150 respectively. Each bar turns
blue when its own scaled offset reaches zero. Both diamonds use the Z
result for color, even though only one changes size. Nonzero offsets
select green.

## Credits marker and picture placement

`initCreditsMarker` starts a 16 × 24 marker at the origin with no lit
points and no fade in progress. `initCreditsPictures` adds 680 to each
signed source Y coordinate before storing it in a 32-bit slot. This
includes the final picture, whose draw path later supplies its own Y
coordinate. Both initializers reset elapsed time to zero.

## Credits scene entry

`initCreditsScene` waits for frame buffer one before requesting the
interlaced display and a black background. It saves two VRAM regions
before clearing 480 × 240 words at Y positions 0 and 256. The first
saved region overlaps both clears. The second starts at their right
edge. Once the clears finish, the scene uploads the pictures and then
samples the presentation counter.

## RGB24 movies and streamed pictures

`tickRgb24Movie` runs after `prepareRgb24Movie`. Each call selects the current packet buffer and clears a two-entry ordering table. While playback continues, it draws the optional input sprites and submits the table. On completion it restores VRAM before returning the next scene code.

Stage and menu pictures share `stepPictureStream`. The stage path saves both a screen strip and the texture area. The menu path saves only the strip. Startup polls for a chunk on buffer zero, and only an unsuccessful poll decrements the countdown.

`processStreamPictureChunk` fills one bank while the display selects its bank separately. The picture covers 256 by 280 pixels. The last 70 pixels cross a texture page boundary, so `drawStreamTiles` splits that row into strips of 46 and 24 pixels. Kinds 2 through 5 add a fading rectangle. Kind 6 enlarges a region with one textured quad. The animated border also runs during the noise effect before the first picture appears.

### Stream border timing

[drawStreamBorder](../src/ace3/stream_pictures.c) can select a fifth
profile when the random draw reaches 32767. In Rev 1, side zero then
reads the width row before writing it. During stage stream 12, bytes
32–35 overlapped the word saved at 800A20C4 by [VSync](../src/ace3/libetc_vsync.c)
during an immediate GPU upload. The caller `gpuArmTimeout` requests
`VSync(-1)`. Although it uses the VBlank count for the timeout, the
function first saves the raw HBlank counter until two reads agree.

The [resident loop](../src/ace3/resident_startup.c) resets counter 1
after synchronization, immediately before `presentGameFrame`. It runs
display submission, input, audio and scene processing before the next
upload sample. The value depends on elapsed scanlines. Neither the
upload descriptor nor the VBlank count gives that interval. A replay
with measured samples reproduced all 3,040 side-zero widths. The value
30 seen on one upload is not a constant.

## Stage streams, mission guidance and flight instruments

`tickStageStream` handles setup, playback and screen restoration. During playback it clears the current five-entry ordering table. A completed stream requests restoration and skips drawing that frame. The menu path waits for the second frame buffer before `beginMenuStream` saves a 320 × 16 strip and hands playback to `tickMenuStream`.

`initMissionGuidance` selects an actor group and flight controls by mission and variant. The introduction waits until after tick 60 and for an idle radio. During the maneuver, modes 2 and 3 keep the autopilot offer beyond the first 300 ticks. Mode 7 uses its own result checks. On exit, the result selects the delay and whether to advance or return to the retry prompt.

The flight HUD draws speed with mirrored quads and scrolls five altitude marks through a clipped strip. In timer mode 1, `drawHudTimer` switches from seconds and truncated hundredths to minutes and seconds at 1,800 frames. `drawHudDamage` subtracts the whole percentage of remaining health from 100. The ammunition display reserves six marks and three digits.

## Movie state shared by the resident and overlays

All four overlays use the resident display control pointer at 800BCE48.
It points into the display allocation at +0x150. Screen offsets and the
movie display and draw environments live there. Those offsets are
distinct from the pending scene request in the display scene.

The resident and overlay 2 can both allocate a movie request and a pair
of packet buffers. The shared pointer at 800BD044 selects the request.
The decoder workspace at 800BD048 has a different lifetime. The upload
page selects the vertical location of the VRAM transfer.

For overlay 3, the table at 800BCD94 is a pointer to the menu records.
The pointer at 800BD050 can refer to either the resident stream display
or the larger overlay display allocation. The stream state at 800BD054
is a separate pointer and uses the same 0xD8-byte layout in both images.

## Flight instruments and stage depth palettes

`drawFlightHud` selects one of two instrument buffers. The stage fade uses
`appendHudInstruments` to build the same packets at the current draw cursor.
It can show the upper-left frame before the lower-right frame appears.
Normal flight enables only the lower-right frame of the pair. Both use
half-intensity lines. Only the upper-left frame halves its sprite colors.
`drawHudAmmo` dims a mark to quarter intensity if its index falls below
either the busy slot count or the number of marks without ammunition.

`drawTerrainGrid` puts the cell list before the primitives in the same
buffer. The stage also uses sixteen ordering-table depths for palette
changes. At load time, `initStageDepthPalettes` alternates one tall upload
with four square uploads and saves the original colors for animation.
Each frame, `queueAnimatedPaletteUpdates` interpolates each animated color
once, then queues a one-pixel upload at each depth. The load-time fade
preserves bit 15. The animated path tests the shifted red channel for that
bit, so it always leaves the bit clear.

## Model part lighting and HUD indicators

For parts one through four, `drawModelParts` sends projected vertices to
`emitLitPartQuads`. A quad passes the facing test if the first triangle
has positive signed area or the second test gives a negative result.
The renderer averages four depths, shifts the result and subtracts the
model depth. Values from −75 through 76 select one of 39 local ordering
table entries. Each accepted quad uses four normal indices and 13 packet
words including the link.

`drawMissionHud` draws the avionics between the target markers and the
flight instruments. The avionics have two packet buffers of their own.
Looking away from center by more than two angle units on any axis enables
a small marker showing the player's orientation relative to the camera.
The pitch ladder projects nine pairs of ticks. Both current-pitch projections
must succeed for the degree labels to appear. Compass labels use one
textured quad at cardinal directions and two at intermediate directions.

Target cues have a separate enable bit. An on-screen target within 64
pixels of center suppresses the direction pointer. The predicted aim
point comes from a history of predictions based on the player's position,
orientation and velocity. Target distance selects how far back to sample,
up to 31 entries.

## Display message animation

`updateAndDrawDisplayMessage` clears the current message when no scene
bit in `0x2C0E` is set. Otherwise it rebuilds the selected buffer. Display
bit `0x20000000` suppresses submission and glyph counter increments while
the game still builds the packets.

Each glyph brightens over eight ticks as a textured quad, holds as a
sprite, then shrinks about its center. Width and height halve independently.
The game emits a final quad with both dimensions zero. When the last
glyph retires, `getDisplayMessageId` returns `0xFF` on that same frame.

## Mission guidance actors

`prepareMissionGuidanceActors` puts each nonzero group slot on task 8.
Modes 2 and 3 copy the player's motion and request action 19. Modes 5
and 6 restore the actor's mission pose and request action 20. They also
enable eligible secondary models for event codes `0x10` and `0x11` without
activating their slots.

Mode 7 adds 150 times the player's horizontal velocity to the player's
position and copies the rotation. The first and second entries request
actions 21 and 22 respectively. On exit, `restoreMissionActorTasks` reads
each actor's current step, restores its task and marks the action complete.

## Mission HUD clock and target projection

The shared HUD mirrors the mission timer and its display mode. The warning
color update uses the same timer to alternate the palette during the
15-tick warning tail. The two RGB triples feed full and dim draws. The
current target and the camera target are separate byte slots. Each uses
0xFF for no target, so a camera hold can outlast a target change.

Each live target has a 12-byte marker record. Projection writes the
depth-derived marker size at +6 and a packed screen position at +8.
Horizontal rejection uses an unsigned comparison with 320. Vertical
rejection checks both signed limits, 0 and 240. Zeroing a marker clears
the projected values but preserves its configuration bytes.

The radar map uses its own smoothed range. It averages the requested
range with the last value, rounds odd results toward the request and
clamps the result to 0x2000 through 0x40000.

## Resident HUD buffer ownership

The radar, target markers, panel and guidance draws each select their
own active packet base. The list allocations start with two buffers
and retain counts used to link packets into the ordering table. The
target lists have four counts after the two buffer addresses. Selection
ticks belong to the panel. Display messages have their own buffers.

The minimum projected terrain X and Z are shared by pose transforms
and terrain drawing. The former adds 0x8000 and the grid adds 0x7C00.
Preserve this difference when moving between the two views.

## Overlay 1 menu drawing and account text

`drawMenuPagesAndStepTransitions` resets the packet cursor for the current
display buffer, draws the selected script pages, then advances the transition
counters. Page callbacks see the old ticks. The menu group handler runs
after the counters advance.

Page 7 draws the three intro options. The second appears dim unless either
card port reports status 5. The third follows the same availability bit
that controls navigation. All three use transition 3 for the text reveal.
The callback leaves the text renderer on transition 4.

Name entry uses transition 15. After printing the working account name,
`drawAccountName` can draw a grid at the resulting text cursor. Three
horizontal and three vertical strokes each get a second line one pixel
lower. The account list has its own visibility setting. Mode 2 shifts the
primary list 25 pixels left and leaves the secondary list in place.

The screen position prompt draws four vertical gradients from black to
red, green, blue and white, in that order.

## Overlay 1 working account settings

The working account stores audio flags at +0x45C and two volume bytes
at +0x45D and +0x45E. The first scales game voices. The second sets
the initial CD mix. During playback the stream ID selects which of the
two levels controls CD volume. The signed screen offsets start at
+0x460, with X followed by Y. Difficulty belongs to the separate
working save at +0x112.

`findCurrentPlayerTitleAccount` scans occupied slots in ascending order.
It returns the first zero-based slot whose name and save ID both match
the player, or −1 if no slot matches.

## Overlay 1 file preparation before account slot selection

Group 3 reaches the write slot menu on page 16 by two routes. For a new
file, page 14 writes the header and then an index with the occupied mask
and write count cleared. For an existing file, page 15 spends its first
update advancing the step, then reads the index and the occupied accounts.

A failed setup write opens step 6 on page 14. Read errors open step 3
on page 15. The handler sets script condition 1 to 0x25 for invalid data and 0x23
after exhausting retries. Only an invalid account record resets menu
slot 6.

At either prompt, port status 2 or 6 restarts the card scan before input.
Otherwise 0x10 continues to the disc check without saving and takes
priority over 0x20, which returns to the save prompt on page 7.

## Overlay 1 title menu text, drawing and audio

`printMenuText` passes the formatter’s byte count to the text renderer.
A tab returns the cursor to the starting X position on the same line.
A newline also advances Y by the font height times its vertical scale.
A space advances X by one cell for fixed-width fonts or by a separate
space width for proportional fonts. None of these three bytes emits a glyph.

The account name grid uses pairs of lines. The second line sits one pixel
lower, and the caller’s endpoints retain the offset. The three-point
helper shifts all three vertices. The four-point helper shifts only the
first three, so both lines end at the same point.

The intro and account pages draw two textured quads around a common
center. They rotate in opposite directions over 64 vertical blank ticks.
The renderer halves each horizontal displacement after rotation.

The sound options gauge uses `measureTitleMenuCdLevel`. It takes the
mean of 100 absolute sample values for each CD channel, dropping each
remainder before averaging the two means. The result narrows to a signed
halfword, so a full window of −32768 on both channels yields −32768.

The gauge, both volume markers and both fills use opaque tiles
(command 0x60) on the title route. Although `updateSoundOptions`
never initializes either `MenuBox.semi`, `dispatchMenuPage` calls
`queueCounterRotatingTitleMenuQuads` at 800D1930 before dispatching
page 4 at 800D1978. Both calls start with the same stack pointer.

| Byte read | Sound frame (−0x60) | Quad frame (−0x68) | Last write |
| --- | --- | --- | --- |
| Gauge flag | +0x33 | +0x3B | High byte of palette row 10 at 800D9A74 |
| Shared bar flag | +0x1B | +0x23 | Zero blend flag at 800D9A8C |

The second quad keeps both values. Each update repeats these stores
before the gauge and four bar draws, including after a volume change
or a return to page 4. `drawMenuBox` reads byte 11 at 800D941C. Any
nonzero value selects 0x62. A host implementation of this page can set
both flags to zero explicitly. Other callers can still request blending.

In a jpn1 disc 1 title run, all 175 tiles in 35 updates were opaque.
The two volume fills changed width independently, each from 180 to
166 on the update after the button press. Both retained their new
widths after canceling and reopening the page.

### Menu text and resident strings

The second overlay keeps separate label arrays for the account summary and
the memory card slot. Each has its own text order and addresses, even for
identical words. Empty slots use a third label. The network record diagnostic
prints the destination address. The first overlay builds a numbered TIM
filename for its debug dump.

The resident stage title table points into the small-data pool for entries
2, 17, 29, 47 and 52. The underscore following those strings is drawn beside
the title prompt. The formatter's null substitution and the camera diagnostic
label have separate storage. Their callers load full addresses, so inlining
either as a short literal would change the generated instructions.

## Overlay 2 draw slot motion and pointers

The first two words of `menuGraphics` point to the two frame ordering
tables. The word at +0x08 points to the table selected by the display
buffer index. The menu clears 16 entries and links the frame through
entry 15. Packet emitters index the table in 32-bit words.

Before reading a bank 0 script, `runDrawScript` steps the slot's motion.
Slot 1 slides horizontally. Slot 7 waits for slot 5 to reach phase 1
before moving vertically. During slot 12's opening motion, input masks
0x04 and 0x08 each reverse the velocity if both held and newly pressed.
When both qualify, the two reversals cancel and the slot still enters
phase 2.

Command 5 keeps the segment operand by reference. Command 6 checks
the selection byte before reserving a line packet. If the segment
transform rejects the line, the packet cursor still advances. An
accepted line adds the slot offsets to both transformed endpoints.

The graphics state stores four signed (x, y) origins at +0x184, then
four angles at +0x194 and four angular speeds at +0x19C. Each angle
starts at 0xE00 with zero speed. After slot 1 ends, `drawMenuChoicePointers`
adds that slot's signed displacement to each origin and draws four
black quads. The selected pointer accelerates up to 128
angle units per update. A slowing pointer whose speed drops to 5
subtracts 32 from its angle before adding the remaining speed.
Below 5 it stops. Slot 12 has its own empty completion callback.

## Overlay 2 preview positioning and return

The preview list and stat panel slide the model and its clipping window independently. Ramp 2 moves the projection center from x = −245 to 80 at y = 132. Ramp 1 moves the window. Each uses the square of the remaining ramp distance, so the model can slide while the window stays open.

The interactive view centers the projection at (160, 240). With a separate selection file, it rotates object slot 0. Returning to the list restores slot 2, rewinds the arena and queues the list model again. Without that file, the view rotates slot 2 directly and returns to browsing by restarting the ramps.

## Overlay 2 stat panel transitions

Before reusing the stage group buffer, the stat panel copies the displayed 24-byte record into the picker. When the new preview is ready, the chart interpolates from that copy to the new record. The preview draw helper submits the model for every nonzero state of ramp 2, including its upper limit.

The gun and weapon cards use ramps 9 and 10. Starting a scroll selects the new card’s stats immediately, while the arrows still describe the displayed card. With the other ramp idle, the list can accept input as soon as a decreasing ramp reaches state 0. When an increasing ramp reaches state 2, the list commits the choice and clears the ramp, then accepts input on the next update.

## Overlay 2 panel options

`stepOptionMenu` passes four bytes starting at panel state +0x13A to
the initializer, input handler and apply step. The first three are
choices and the fourth selects the row. The draw script reads a separate
copy in `MenuDrawSelection.view.options`. Other pages reuse those bytes.

| Row | Display setting | Editor choice | Highlight at +0x32 | Account bits |
|---|---|---|---|---|
| 0 | Input panel, +0x39C | 0 for enabled, 1 for disabled | 0–1 | 0 |
| 1 | Controller effects, +0x120 | 0, 1, 2 encode low bits 3, 1, 0 | 2–4 | 1–2 |
| 2 | Expanded radar map, +0x95A | 0 allows the held-button map, 1 suppresses it | 5–6 | 3 |

The first callback, `initOptionMenu` at `800DBAEC`, selects row zero,
resets bank 2 slot 16 and replaces that bank's active mask with bit 16.
It tests the whole input panel byte against 1. A controller setting of binary 10 reads
as choice 2 because the low bit is clear. Radar values other than 0
or 1 leave the editor's third byte untouched.

On an ordinary input frame, +0x33 records the held direction. Bit 0
takes priority over bit 1. Bytes +0x34 through +0x37 mirror the four
editor bytes. Confirm advances to the apply step. Cancel exits without
writing the settings. Both exits replace bank 2's mask with bit 12.

`applyOptionMenuValues` writes the whole panel byte and preserves the
upper 30 bits of the controller flags. It skips unrecognized controller
and radar choices. Account packing and unpacking instead transfer only
bit 0 of the panel byte and preserve the two controller bits independently.
Thus loading and immediately confirming can change controller bits 10 to
00. Cancel preserves them.

## Overlay 2 control options and button assignments

Moving left or right on the first control row opens the binding editor.
Page 2 skips the response and sensitivity rows and stays in button view.
The other pages can switch between axes and buttons.

Assigning a button clears the same action from the other buttons on
that page. For actions 0 through 7 it also clears the axis covering
that pair of directions. Actions 14 and 15 share a tap and hold switch.
Action 19 has its own. At that prompt, confirm enables the switch and
cancel disables it. Both choices keep the new assignment.

The four button lists show 15, 10, 13 and 13 rows. The axis editor
uses those counts when checking button conflicts. Both button
assignment and the tap and hold prompt scan 15 order entries on
every page to mark actions in use. On page 1, indices 10 and 11
are zero. Indices 12 through 14 read the first three entries of
page 2 at `8010A7A0`. This includes binding slot 0 even though
page 1 has no row for it. After a page reset, that slot holds
the unbound code 20, which sets draw selection byte 30.

The editor checks the edit step again after handling input.
Steps 0 and 2 look up the current binding. Step 1 uses the action
being edited. Moving past either end of the list sets the button
row to zero before the lookup at `800D8308`. The byte before each
order is zero, so the lookup selects slot 0 on the current page.
The editor writes the resulting draw selector at `800D8450` and
clears it at `800D8C88` before the draw scripts run. This lookup
does not change the action being edited.

A native implementation can use one byte array with a leading zero
and the four orders including their padding. Starting the orders at
decimal offsets 1, 17, 29 and 45 keeps both lookups in bounds.

## Overlay 2 control page refresh and axis assignments

A change in controller kind requests a page check. With controller
status clear, the menu selects the page and returns. For pages 0 through
3, a later update uploads the page, clears the binding cursors and
reloads the profile settings.

In the panel state, +0x1C selects the axis or button view. On control
row 2, +0x1D selects apply (0) or reset (1). The six 16-byte button
rows start at +0x24. The six four-byte axis rows start at +0x84 and
the six reversal rows follow at +0x9C. The two tap/hold flags at
+0xB4 and +0xB5 affect action 19 and actions 14 and 15 respectively.

The axis editor stores twice the chosen action index. Before writing
the new binding, it replaces matching codes with 12 across 15 bytes
starting at the current four-byte axis row. On page 3 this scan reaches
the first three reversal flags of page 0. Choosing action zero replaces
any zeroes there with 12 and leaves the fourth flag alone.

Leaving the axis list sets the one-based cursor to zero before the
highlight update. The PS1 reads the preceding byte at panel offset
`0x83 + 4 * page`. For page 0 this is the last byte in the button
storage. A native reader should address the full panel here. Indexing
a four-byte C array at −1 is undefined.

## Console cursor and preview storage

Overlay 4 uses the first word of the console text state to advance the
sequence. The 44 by 25 character cells precede the column, row, cursor
mode and cursor frame. Controls 1 and 2 select a blinking block and a
four-character spinner. Drawing advances the frame before testing bit 4
for the blink or bits 3 and 4 for the spinner. Printing resets the frame.

The preview buffer in overlay 2 reserves its first 0x4000 bytes for the
model. Selection and installation state follow it. The exit choice at
+0x4003 and saved allocation pointer at +0x4004 remain outside the model.

## Display state and mission selection

In `GameDisplayState`, `missionSlot` at +0x38C selects the first stage file
and the row of movie and stream choices. The menu resolves a cursor position
to `stageEntryId` at +0x38E. That ID selects the second file and equipment
options. A separate lookup maps it to the player aircraft. On a return to
the title menu, overlay 1 restores the pair from `savedMissionSlot` and
`savedStageEntryId` at +0x390 and +0x392.

`runMenuSceneFrame` saves both signed halfwords when the low byte of the
pending result is 4. With no pending result, the branch that returns
0x60000004 also saves the pair. Other exits can leave the previous pair
intact. The intro disc check uses the current mission slot at +0x38C.

The movie choice writes `stageIndex` at +0x1038. The stream choice writes
`menuStreamIndex` at +0x3A8. Playback reads the stream ID from the selected
`menuStreamTable` record.

Each frame, `beginGameFrame` toggles `displayBufferIndex` at +4 and sets
`frameOrderingTable` at +0xC to the first of three ordering tags in that
buffer. Text and the loading fade link at the first tag. Presentation starts
at the third tag unless bit 2 of `flags` at +0 is set.

## Sky packet order

`drawStageEnvironment` uses ordering table slot 0xFFF for the sky.
Mode 1 calls `drawGradientSky`. Mode 2 builds the textured cell quads
first, then `drawCellSkyBands` links the bands ahead of them.
`renderStageFrame` prepends the centered drawing offset, so the GPU
sees the offset, the bands and then the cells.

Both band passes reserve two words for a mask command. With geometry,
they enable mask writes before the first primitive and set the final
mask from effect bit 2 after the last. An empty pass uses the reserved
words for the final command alone. Both paths clear the effect flags
and return the next free packet word.

## Cell and tunnel skies

In mode 2, `drawCellSky` passes the terrain visibility masks to
`drawCellSkyGrid`. Adjacent occupied cells reuse a projected edge.
A gap forces the next cell to project both edges. The grid uses the
packed color indices in `cellColourRows` and emits textured Gouraud
quads, subdividing selected cells before linking the chain.

Mode 4 calls `drawTunnelSky`. It queues weighted frame strips at
ordering table slot 0 and a black tile, textured tunnel and four
layers of grid lines at slot 0xFFF. The tunnel joins 25 rings of 20
points each. The grid ends each row with an invalid point. Two valid
neighbors produce a three-point line and consume two random draws.
One valid neighbor produces a single segment without advancing the
random sequence. Both forms skip lines that share an outside clip bit.

## Terrain face selection

`castTerrainRecords` walks translated cells until bit 21 of a record
ID is set. The low nine bits select the terrain model. Each cell
reuses the same vertex buffer, and the closest accepted face across
all cells wins. Equal distances keep the earlier face.

`transformCastVertices` adds the supplied translation before rotating
each group of three vertices into ray space. Terrain casts read the
cell's vertex list directly. Object casts can supply blended vertices
while retaining the selected model's face lists.

## Object model contacts

`castSegmentAgainstObject` takes a starting position and a displacement.
It subtracts the start from the object's position before shifting each
difference right by 12. It shifts the displacement separately. A fractional
model selection blends the vertices in scratch space and keeps the face
lists of the lower model.

`castModelFaces` accepts distances from zero through the segment length.
The first face wins a tie. For a result above 0x7FFF, including a miss
at 0x7FFFFFFF, it clears the relative point and `hitNormal` but leaves
`hitSurface` unchanged. The wrapper adds the start back even in this case
and returns the distance unchanged.

## Terrain and model packets

`buildTerrainVisibilityGrid` saves the footprint vertices before grid
placement shifts the points. `drawTerrainCellList` reuses projected corners
across cells and rows. When a cell's transformed origin lies beyond
0x7000 in Z, the renderer still projects one corner for the next cell.

Terrain cells and far models share two textured quad writers. They select
the ordering slot from the greatest corner depth shifted right by three.
Below slot 0x38F, `drawNearTerrainQuad` starts with four subdivision levels.
Smaller projected areas reduce that limit. A split produces four child
quads, each of which can add a triangle along the parent edge.

`drawPlainModels` projects each mesh and emits triangles followed by quads.
The five-part renderer uses a separate 39-entry ordering table centered
on the model depth. It depth-cues the first part and lights the remaining
four using indexed normals. Only the depth-cued writers add four before
subtracting the model depth.

## Ballistic impact marker and scene models

For weapons 5, 6 and 9, `drawBallisticImpactMarker` projects an X and a
diamond at the predicted impact point. It uses the selected target's Y
when eligible and at or below the player, falling back to ground Y under
the player. Each simulated frame adds 0x29D to vertical velocity before
accumulating displacement. The prediction adds half the initial velocity
on each axis, except that weapon 9 keeps the original X and Z velocities.

`drawSceneObjects` collects primary objects, active projectile models
and extended objects in that order. `buildSceneDrawLists` culls them and
separates plain models, animated parts, fixed parts and far models.
Animation frames and distance detail are independent. A fractional frame
blends packed vertex triples between adjacent frames, stopping at frame 4.

For animated parts, the first two vertex lists pass through unchanged.
The last three use the filtered Z and X axes together, brake, and signed Y,
respectively. Centering both Z and X gives the base shape even though the
two directional shapes are first blended at equal weight.

## Mission entry and exit scripts

`handleMissionSceneChange` indexes entry scripts with the new scene
argument and exit scripts with the previous one. Guidance runs its entry
script before initializing guidance. Stage movie entry resets the camera
before running its script. The stage movie and picture stream paths
share the exit script table at mission script state offset `0x228`.

After either playback path, `initStageDrawBuffersAndReplay` rewinds the
arena and allocates a `0x4000`-byte ordering table followed by a
`0x1B800`-byte packet buffer for each frame. It sets bit `0x2000` on
slots carrying `0x4000` before initializing the replay ring. Stage entry
with a prerecorded replay allocates the buffers alone.

## Resident startup and pad mode selection

`initResidentRuntime` starts the stream queue before loading entry zero.
`loadResidentStartupResources` waits for that read, loads the sample bank
and uploads the textures. It waits for drawing to finish before initializing
the text queue.

Pad setup uses the device returned by `findDeviceByPadModes` to look up
two arguments for `PadSetMainMode`. Device 8 selects mode 1 and lock 2.
Device 9 selects mode 0 and lock 3. An unrecognized device still reaches
the call with both arguments zero.

## Resident pad setup, profiles and text formatting

`stepPadSlotSetup` returns the SDK pad ID when it binds the output
buffer. The device code it saves comes from a separate lookup. For pad
state 2, `mapPadIdToDevice` translates a single ID. For state 6, the
terminated list of up to seven modes selects a device. The first matching configuration
row supplies both the main mode and the lock argument. Two actuators
with the same recognized triple occupy two alignment slots but share
one motor bit, so they add only one byte to the output length.

`initPadProfile` uses `copyPadButtonMap` for all 32 button masks.
Modes 2 and 4 share that map but use different dead zones.
`copyPadAxisOptions` copies the four calibration records, option flags
and six axis selectors together.

`formatTextBuffer` takes an explicit argument pointer. It calls
`appendFormattedText`, writes a terminator at the returned count and
returns that count. The text queue and both menu overlays use this
entry point. An explicit integer precision of zero suppresses even
nonzero digits. For strings, precision limits the bytes read.
An unknown conversion emits its conversion byte, and a trailing
percent sign emits nothing.

## Splitting missile timing

`spawnSplittingMissile` sets the split threshold from the initial target
distance `d`. Slots 0–31 use `(d * 972) >> 10` and slots 32–63 use
`(d >> 2) + (d >> 1)`. Each guidance update compares the new distance
to the predicted aim point with this threshold. Equality skips the split.

Below the threshold the parent attempts four launches and sets its own
lifetime to zero even if the pool fills. Each successful child allocation
draws a launch delay and then a roll offset. Phase dispatch uses the
original active mask, so the children skip that dispatch. The frame
finisher reads the mask again and counts down their lifetimes immediately.

## Object removal during scene changes

During flight, `processObjectRemovalsHitsAndLinks` ticks removal timers
before applying hits and propagating destruction across mission links.
A countdown started by that propagation keeps its full value through
the rest of this pass.

On the scene change path that resets flight sounds and effects,
`flushPendingObjectRemovals` first starts countdowns for dying objects
in slots 2–31. It then clears all pending countdowns and the corresponding
presence bits in slots 2–63. A dying object in slot 32 or above needs
an existing pending removal for this cleanup to clear its presence bit.

## Boot stripe offsets

The boot loop calls `advanceBootStripeState` twice per frame, even outside
the stripe animation. Each call shifts the signed halfword right by one.
If the old low bit was set, the routine sets bit 14 and toggles bit 3.
The loop scales the first result for rows 2 and 3 of each four-row group,
then scales and negates the second for rows 0 and 1. All five items share
the same pair.

## Interrupt string ownership

The boot and resident images use the same string layout. The 16-byte
VSync timeout string ends just before the interrupt module revision.
That revision, the unexpected interrupt message and the timeout message
occupy one 112-byte read-only section after normal SDK alignment. The DMA
interrupt strings follow at 801232A8 and 80024B64 respectively.

## GPU dispatch and immediate commands

In both programs, driver slot +0x08 takes a routine, a parameter pointer,
a byte count and a second argument for the routine. When work goes into
the queue, a zero count keeps the pointer. Image clears and uploads copy
the eight-byte rectangle and pass the packed color or pixel pointer
separately. The executor calls the routine with those two arguments.
It clears the pending flag at `gpuEnv` +0x08 before invoking the
draw-sync callback at +0x0C once the queue and DMA are idle.

`DrawPrim` calls slot +0x3C with mode zero. Even if the wait times out,
it passes the words after the tag and the tag's eight-bit length to
slot +0x14. That writer selects CPU transfer mode even for zero words.

On a full reset, `gpuProbeType` queries GPU parameter 7. A low 24-bit
reply of 2 selects type 1, or type 2 if reset flag 0x08 is set. That
flag also triggers GP1 command 0x09000001 on the type 2 path. Other
replies select type 0 after a draw-mode write and a GP0 read.

## Boot and resident GPU call sites

The boot loop clears eight ordering-table entries and submits entry 7.
In ACE3, `beginGameFrame` clears three entries. `presentGameFrame` applies
both environments and submits entry 2 only when display state bit 0x04
is clear. Both use the reverse links built by DMA channel 6.

Boot `SetDrawMode` calls the SYS texture-window helper. ACE3 builds the
same word inline in `SetDrawMode` and uses the helper in its two draw
environment builders. A null window emits zero. A rectangle with all
fields zero emits the E2 command with a zero payload.

## Controller serial steps

Both images use the same five entries in `padSerialSteps`. Each receives
the current port. `beginPadTransfer` lets the sequence callback inspect the
previous reply before clearing its first byte. A nonzero callback result
schedules the same callback for slots 0 and 1 in `sendPadSerialCommand`
and slots 2 and 3 in `readPadReplyId`. Slot return values do not change
that decision. `checkPadReplyAck` checks the next incoming byte while
sending the first data byte. `finishPadTransfer` reads the last byte into
the reply buffer before reporting success to the completion callback.

## Boot and ACE3 multitap selection

For a type-8 reply with no custom command, boot passes multitap mode
to the transmit callback in `checkPadReplyAck` even when the multitap
request is off. `finishPadTransfer` prepares the port, then checks the
request before selecting the slot loop. The two steps can therefore use
different modes for the same reply.

ACE3 checks the request during acknowledgement and saves the decision
at `800B4708`. The final step reuses it. Changing the request between
these steps does not change the saved mode.

## Resident controller handoff

ACE3 installs `pollPadVsync` and `handlePadVsync` in separate fields of
the interrupt record at `800C7BF8`. A successful interrupt poll alone
does not make a frame available to `pollGamePads`. The handler sets the
flag at `800B46EC` after its serial control check and before testing
whether communication is enabled. `PadChkVsync` consumes that flag, so
it can report a frame even when neither port ran a transfer.

## Boot controller dispatch

The boot handler passes `0xFFFF` to the completion callback if initial
serial setup fails. It then reads the current port again before entering
the transfer loop. Within that loop, `dispatchPadSerialStep` reads the
cursor at `80194EEC` again after the step returns. On success a cursor
still at five backs up to the final entry. A callback that reset it to
zero leaves the next port ready to start at the first entry.

## Controller command callbacks

Boot and ACE3 use two query passes. In phases 2 through 4,
`_padSendAtLoadInfo` requests capabilities (0x45), the current mode
(0x4C) and combination sizes (0x47). Once `_padLoadActInfo` lays out the
tables, `sendPadActInfoQuery` requests each mode (0x4C), actuator (0x46)
and combination (0x47).
A partial combination selects 0x4B without an index. The builders prepare
the port for the serial steps. `receivePadActInfo` fills the tables read
by `PadInfoMode`, `PadInfoAct` and `PadInfoComb`.

`PadSetMainMode` installs a separate callback pair through
`_padSetMainMode`. When the requested mode matches the current offset,
`advancePadModeSequence` returns one in phase 2 so phase 3 can resend the
mapping saved by `applyPadActAlignment`. A mode change calls the port
reset hook instead.

## Boot and ACE3 actuator reply differences

Boot accepts mode and actuator records on the first reply. ACE3 ignores
both kinds of record if reply byte 2 or 3 is nonzero. Otherwise it stores
the new value and keeps the same index if the value changed. For a mode,
the comparison uses the saved halfword at +0xEE. For an actuator, it uses
all five bytes of the existing record. A change to bit 7 of reply byte 5
alone triggers a retry because that bit becomes the fifth actuator byte.

## Direct controller sequence gates

In ACE3, a reply with high nibble 0xF preserves the previous controller
ID. The command sequence has a narrower check. In phases 2 through 0xFD,
`processDirectPadReply` requires the exact header 0xF3 before dispatching
a pending command's receive callback. A different header at that check
calls the reset hook. With no pending command, the function returns
before the check. After a callback, the receiver reads the phase again
and adds the callback result. Returning zero therefore preserves a phase
change made inside the callback.

When the previous header is 0xF3 and the port has no ID or is in phase
0xFF, `prepareDirectPadCommand` requests parameter mode zero (0x43)
and skips the send callback.

## Direct controller command history

ACE3 runs `latchDirectPadCommand` after processing a port reply. It moves
the command byte from +0x37 to +0x38 and clears +0x37. For an otherwise
ready direct port in state 6, `PadGetState` still reports 4 while that
saved byte is nonzero. Latching the next default poll replaces it with
zero and lets the query report 6.

## BIOS controller patch shutdown

The priority-1 patch record pairs `isPadVBlankPending` with
`handlePadPatchVBlank`. The handler clears the serial control halfword,
waits ten loop iterations and returns zero. `StopPAD` calls `DisablePAD`
and `StopPAD2` before `dequeuePadPatchInterrupt` removes the record in a
critical section. The initialization flag clears after that section ends.
LIBPAD's priority-2 polling record has its own shutdown path.

## GPU environment references

The two graphics drivers read their debug printer through a function
pointer immediately before the GPU environment. The queue, debug and
reverse bytes are at offsets 1 through 3. Width and height are read as
unsigned limits at +4 and +6. Keep those reads separate from the signed
halfword view when checking draw coordinates. The display environment at
+0x6C starts with the display rectangle and then the screen rectangle.

## Interrupt dispatch in main and ace3

Both programs use the same eight-word dispatch table. The indices below count from zero.

| Word | Role |
| --- | --- |
| 0 | Revision pointer |
| 1 | DMA channel setter, filled at startup |
| 2 | Interrupt handler setter |
| 3 | Start |
| 4 | Stop |
| 5 | VSync slot setter, filled at startup |
| 6 | Restart |
| 7 | Interrupt environment pointer |

A fresh start clears the environment, installs the exception hook and registers handlers for VBlank (IRQ 0) and DMA (IRQ 3). Stop saves I_MASK and DPCR, zeros I_MASK and I_STAT, clears the DMA enable bits and removes the hook. Restart hooks the saved context and restores I_MASK and DPCR before leaving the critical section. Each transition returns the environment pointer, or zero if already in the requested state.

## Interrupt use differs between programs

The interrupt helpers behave identically in main and ace3. Both shutdown paths clear the VSync callback before calling `StopCallback`. The resident program also stops interrupts when `releaseStreamChunk` finds an unexpected sector state. In main, the sound startup code can pass a callback to `VSyncCallback`. Only ace3 provides decoder callback wrappers for DMA channels 0 and 1. Movie playback registers its slice uploader on channel 1.

## VBlank callback order

`dispatchVBlankCallbacks` increments the counter read by `VSync(-1)` before it scans slots 0 through 7. Empty slots do nothing. Each slot is read when the scan reaches it, so an earlier callback can remove or install a later callback for the same VBlank.

## VSync registration

`startIntrVSync` sets timer 1 mode to `0x100`, resets the count and clears all eight callback words. It registers the dispatcher on IRQ 0 and returns the slot setter. `VSyncCallback` calls that setter through dispatch word 5 with index 4. It returns the previous word, and passing zero clears only slot 4.

## DMA callback routing

`startIntrDMA` clears eight handler entries and writes zero to DICR before installing the DMA dispatcher on IRQ 3. The dispatcher checks seven pending bits for channels 0 through 6. It acknowledges each pending channel before calling its handler, if present. The eighth cleared entry has no corresponding bit in that scan.

## DMA channel updates

`DMACallback` returns the previous handler. An unchanged handler leaves DICR untouched. On a change, `setDmaChannelHandler` writes the low 24 bits with bit 23 set and bit `16 + channel` set for installation or cleared for removal. The write supplies zeros in the high byte. Removing the last handler still leaves bit 23 set.

## VSync wait limits

In both images, `waitForVBlankCount` returns as soon as the live count reaches the target. A budget of one allows 32,768 missed polls. The next miss prints a timeout and calls `ChangeClearPAD(0)` followed by `ChangeClearRCnt(3, 0)`. A zero budget takes that path on the first miss.

## Boot and resident VSync targets

Boot calls `VSync(3)` on both sides of the drive mode command. Resident startup calls it before resetting the GPU. Both first wait for the saved vertical count plus two, then sample GPU status and wait for one tick beyond the **live** count. Even if the first wait times out, the second uses a fresh target. The interlaced field loop has no such timeout.

## Default CD event callbacks

Both images keep separate callbacks for data ready and read completion. Replacing one leaves the other installed, even though both signal the same event. All three default handlers ignore the reason and result buffer. A read completion event alone therefore cannot distinguish success from a timeout.

## Pause ordering on the final CD sector

On the last DMA sector, boot calls `CdControlB` to pause the drive and restores the saved sync callback before reporting read completion. The resident driver issues `CdControlF` and marks the pause pending before reporting completion. Its pause callback restores the saved sync handler and clears the pending flag.

## MDEC waits and recovery

The resident decoder checks status bit 29 for input and DMA control bit 24 for output. After 1,048,576 consecutive busy samples, one more triggers recovery and the blocking wait returns `-1`. Recovery reports the stalled side, clears both DMA controls and resets the decoder without reloading the tables. The DMA starters ignore the wait result and continue programming the transfer. Output uses whole blocks of 32 words and drops any remainder.

## TMD object selection

`resolveTmdObjectTables` uses the object index to select a seven-word record. Even for a later object, all three byte offsets start at the first record. The helper uses the file ID, flags and object count only for debug output. `ReadTMD` advances the primitive address by the unpacked packet size and leaves the count saved by `OpenTMD` unchanged.

## SPU write paths

Both programs use `writeSpuFifo` for cold initialization and for
programmed I/O. It saves the low eleven status bits before setting
the transfer address. A busy timeout reports the stalled burst and
allows the next burst to proceed. Even a zero-byte request sets the
address, clears the transfer mode bits and waits for the saved status.

DMA writes use `setSpuWriteDelay` before programming channel 4. It
clears bits 24–27 of the bus delay register and sets bit 29. The read
path also sets bit 25.

## Sound bank transfer modes at boot and in ACE3

Boot selects mode 0 in `SsVabTransBody`. After the transfer address
check succeeds, `SpuWrite` reaches the DMA path, which rounds the byte
count up to whole 64-byte blocks. ACE3 selects mode 1 in
`writeGameSpuRam` and feeds the FIFO directly. Its final burst reads
only the requested halfwords, rounding an odd byte count up by one byte.

## Video mode storage and drawing limits

Boot and ACE3 each keep a zero-initialized video mode word.
`exchangeVideoMode` stores the full integer and returns its previous
value. `readVideoMode` returns it unchanged. Neither accesses the GPU.

`SetDefDrawEnv` allows drawing to the displayed area through height
256 for mode zero and 288 for any nonzero mode. `PutDispEnv` uses
only the low byte and sets the PAL bit when that byte equals one.

## Video mode at startup and during sound setup

ACE3 explicitly selects mode zero after resetting callbacks. Boot
also reads the video mode when `SsSetTickMode` configures the sequence
clock. For tick modes 0 and 5, only a full mode word of 1 selects
50 Hz. A value such as 0x101 would select 60 Hz even though its low
byte would select PAL in the display command.

## Particle writes and callback slots

Several emitters use `StageParticle` for three pools. The allocation
stride determines how to read the four halfwords after the position.

| Offset | Point or particle, 28 bytes | Burst, 24 bytes |
| --- | --- | --- |
| +0x10 | X velocity | Pitch for kind 1 |
| +0x12 | Y velocity | Yaw for kind 1 |
| +0x14 | Z velocity | Draw kind |
| +0x16 | Motion flags | Base size |

The particle view’s `drawParams` at +0x18 exists only in 28-byte slots.
Point rendering uses bits 4–7 to select a drawer. Particle rendering
draws a shard for zero and a dot cluster otherwise. For clusters the
low byte selects a color triple, bits 8–11 give the dot count and
bit 12 enables a cap based on projected size.

The mask at +0x36C4 in `StageEffects` precedes 32 callback slots of
20 bytes each. The update scans a snapshot of the mask, increments
signed `age` and clears the live bit if `age` reaches `lifetime`.
Otherwise it calls a nonnull `callback` with the new age and the slot
pointer. Position effects use the three words at +0x04 through +0x0C
as world coordinates. The screen flash leaves those words untouched.

## Active camera pose and projection

The terrain view at scene +0x244 starts with pointers to the
environment, tile map and cell models. Terrain queries use the low nine
bits of a tile to choose its model. The model renderer also reads beyond
this three-pointer prefix. Keep the full table block when passing it on.
The far models at +0x258 also supply the vertex pointers for face casts.
The settings at +0x268 are shared by the sky and falling effects.
The movie command table at +0x26C contains addresses. Each selected
stream starts with a frame count and the first command follows at +4.

The environment stores sky flags at +2 and signed depth cue thresholds
at +0x0C and +0x0E. A separate pair of menu rows starts at scene
+0x29C. Its second halfword at +0x29E selects the confirmation prompt.

The pointer at scene +0x28 selects the 0x18C-byte camera in both layouts.
The position words at camera +0x04 have 12 fractional bits. The three
angle halfwords at +0x14 use 0x4000 units per turn. The stage builds a
YXZ rotation in `cameraMatrix` at scene +0x2C and transposes it into
`viewMatrix` at +0x4C.
Overlay setup also halves rows X and Z of the transpose.

The renderer clears two pairs of offsets at +0x28C and +0x290 before
calling the frame setup function. It adds the first pair to the drawing
origin and the second pair to the unshifted center of the clip area.
The resulting coordinates occupy +0x294 through +0x29B. Some effects
move only the center, so the two offsets can differ.

Stage initialization fills two rows of `lightMatrix` (+0x6C) from
the two sets of light angles. It clears the third row. Gun flash
lighting rotates a direction by the player rotation and writes the
three halfwords at +0x78 through +0x7C, which form that third row.
The light colors occupy columns of `lightColorMatrix` (+0x8C).
`drawStageTrailsAndEffects` installs this matrix and the three
background color words starting at +0xAC.

When bit 0x100 of `flagsAndSlot` is set, the HUD takes the object slot
from the low six bits. In that case the camera copies the pose from
`sourcePose`, adds its offsets, then normalizes the angles.
The separate `mode` word at +0x50 selects the camera update.

Both draw lists use half the screen width and height at camera +0x20
and +0x22 for culling. The preview writes 320 × 480 and a projection
scale of 250. The resident scale setter also uses the depth cue limits
at +0x28 and +0x2A to update the fog ramp.

## Video mode storage

The boot executable stores its mode at 801946A8. The resident game uses
800B61B4. Each SDK unit defines one initialized word. Normal object
alignment accounts for the remaining twelve bytes. Exchanging the mode
returns the previous value. Reading it does not change the word.

## Mission terrain cell lists

The object index pointer at scene +0x264 starts with 32 byte-sized
indices. Each selects a list in the eight-byte records immediately
after the indices. A zero first halfword ends that list. Initialization
visits all 32 lists with the model at +4. Applying a change visits one
list with the model at +6. The column at +2 advances one halfword in
the terrain grid and the row at +3 advances 512 bytes.

A zero model leaves the cell untouched. For a nonzero model the game
preserves the high seven bits of the old cell and ORs in the argument
without first masking it. Replay recording sees the previous low nine bits.

## Overlay 2 menu state

In `Ovl2Gs`, `sceneEntryStep` selects the entry callback. Once the menu
runs, `menuBank` and `menuPhase` select a callback together. The choice
bank uses `menuChoice` for the highlighted item. Entry sets it to 4,
which the opening code changes to 0. The choice dispatcher runs
`choiceStep`, reloads `menuGraphics`, then uses the current `loadStep`.
A confirmation can start a read in the same frame.

The viewer uses `viewerBank` and `menuStep`. The picture disc checks also
use `menuStep`. Interpret each index in its active table. The menu loader
idles at `loadStep` 3 and the panel loader at 0. Debriefing indexes
`groundLoadSteps` with `loadStep`, while the ground load scene uses
`menuPhase` for that table.

The frame selects `activeOrderingTable` and `packetCursor` by display
buffer index. Both hold 32-bit addresses. The menu links its 16-entry
table into the display table and advances the cursor as it emits packets.

## Weapon projectile slots

The 32 weapon slots start at `ParticlePools` offset 0xC8. Each occupies
0xA4 bytes. The active mask follows at 0x1548. Gun shots and delayed
effects use separate arrays.

| Slot offset | Use |
| --- | --- |
| 0x00 | `flags` records hits and requests motion updates, trails and effects on expiry. |
| 0x04–0x07 | `phase` selects launch, guidance or impact. Each phase has its own table index. |
| 0x08, 0x0A | The handler controls `substate`. Dispatch increments `phaseTicks` after the call, so a handoff that writes −1 leaves zero. |
| 0x18, 0x1A | A negative result after decrementing `life` releases the slot. Hits and delayed effects pass the bits of `effectMask` to the affected object. |
| 0x1C, 0x2C | World position and pitch, yaw and roll form the pose used for guidance, drawing and replay. |
| 0x34, 0x35 | Replay packs `modelSelector` in the low byte and `renderFlags` in the high byte. A zero selector skips the model. For a nonzero selector the renderer adds 0x17 to get the model index. |

Movement adds world velocity at 0x38 to position. Ballistic launch adds
0x29D to world Y velocity. Far missile launch applies the same increment
to local Y velocity at 0x4C. Flag 0x4000 rotates the local vector at
0x48 into world velocity for the next step. On collision the slot saves
world velocity at 0x8C before clearing it and entering the impact phase.

### Delayed target strike

Weapon 7 at 80071DE4 requires ammunition, a lock and a free timer.
The player spends one round and arms the timer for 180 ticks before
allocation. The effect at the locked target starts even if all 32
projectile slots are occupied.

On success 80068F34 leaves the projectile at the player's position
with zero velocity and life. At 8006AF20 collision precedes movement,
phase dispatch and the life decrement. The strike gets one collision
pass. An object hit can select phase 2 without writing a normal.
The subsequent bounds or terrain checks can still supply one. The
handler at 80069E10 copies the pose of the locked target, which
may differ from the object hit.

Neither pool reset at 8006C530 nor allocation at 800685C0 clears
the three signed halfwords at slot offset 0x10. Their first value
can come from stage loading or from an earlier menu allocation.
Controlled direct hits passed the old normal to 800809F0 and a retry
retained the last replacement. Those checks supplied the lock and
overlap. They do not establish contact during ordinary play.

## Overlay disc and detail callbacks

The picture viewer and stage entry paths use different callback tables.
The picture path has six entries including separate start and retry
callbacks. The stage mask path has four. The three callbacks in
`stageDiscSteps` belong to the save menu. Keep those indices separate.

The detail list uses six steps, including its load completion and close
handlers. Panel loading has its own five steps. It can queue or poll
a results list or a record confirmation read.

## Primary object controllers

Setup allocates 32 `ObjectController` records of 0xB8 bytes each. Each
configured primary binding points to the controller at the same slot
index. A `taskId` of `0xFF` asks for the next mission step. Successful
advancement loads the step parameters, clears `taskPhase` and resets
the current and requested action and steering IDs to `0xFF`. It leaves
`taskCounter` alone. Task 5 resets that counter on entry and uses it
as a steering row index. Task 6 divides it into eight ticks per path
segment.

The step supplies `stepTargetSlot`. An action can follow a different
`actionTargetSlot`, such as the group leader. After motion, the range
pass samples `pursuitTargetSlot` for attack decisions. When that slot
is `0xFF`, the pass copies the stored goal distance, local displacement
and angle into the target sample and clears `closeTargetCounter`.
The goal sample itself only refreshes when slot status bit `0x20` is set.

Actions and scripted rows can set both `steeringGoal` and `speedMode`.
A change of steering ID clears the object's turn vector and the
controller's steering completion bit (`flags & 0x400000`).
The controller's `pendingTurn` can survive the change. The later turn
pass subtracts the pitch, roll and yaw steps from that remainder before
the speed pass runs.

### Controller storage on a fresh load

At 80035F98 the loader expands the aircraft texture list from section 2
into the original address of section 3. It expands sections 0 and 1
consecutively after the count and four offsets. The end of that pair,
20 bytes plus both expanded lengths from the pack base, becomes
`displayScene->secondaryEnd`. At 800327E4 setup restores this cursor.
The allocator at 80027410 rounds each request up to four bytes and
leaves the contents in place.

The scene, slot pointers, objects and range table take 0x21D8 bytes.
Display messages add 0x120 and two buffers of 0x788 bytes each. With
group, link and primary counts G, L and P in the selected mission
object section, the first controller is at
`secondaryEnd + 0x3208 + 12*G + 4*L + 64*P`.

For slots 2 through P−1 the stores at 8004DA50–8004DB0C cover 75 bytes
per controller. They leave the weapon counters at +0x5C, goal distance
at +0x88, local delta at +0x8C and angle at +0x9C untouched. Check the
whole extent of each field against the decoded TIM, starting at the
original section 3 address plus the first TIM offset. Include the eight
header bytes, the CLUT block if present and the twelve image header
bytes before the first pixel. Account for intervening stores. Activation
at 8004E124 leaves these fields alone. A return directly to stage step 6
reuses the arena without decoding the aircraft again.

#### First use of slot 2

Two controlled emulator loads used the retail loader with stage and
aircraft selected at 8003593C and neutral input afterward. Aircraft
index 5 uses pack 71. Its first pixel is 0xE0 bytes into the TIM.
For both loads the four fields above still held the decoded bytes at
8004DB10 and on entry to 8004E124.

| Stage | Slot 2 base | First pixel | Address of +0x5C | Source |
| --- | --- | --- | --- | --- |
| 13 | 801357A8 | 8013580C | 80135804 | Image rectangle, 8 bytes before pixels |
| 39 | 8012242C | 801224D0 | 80122488 | CLUT, 72 bytes before pixels |

On stage 39 the first active update read the inherited angle at 80049650
and local Y, Z and X at 800441F0, 800441F4 and 80044204. It replaced the
goal distance at 80045654 before reading it. The first observed accesses
to +0x5C and +0x5E were zero stores at 80047D2C and 80047F2C on update
63. On stage 13 the first update replaced the goal distance, local delta
and angle before their first reads. Neither counter was accessed in the
observed stage 13 window. Preserving bytes through activation does not
imply that the weapon code reads them before writing.

With aircraft index 7 the decoded layout gives 0x80000000 for stage 16
slot 8 local X at 801467A4 and stage 20 slot 9 local Y at 8014B0B8.
The SUBU negations at 80030DC4, 80030DD8, 800441FC and 80044254 wrap
modulo 2^32, leaving this bit pattern unchanged. Use unsigned arithmetic
to model that behavior in portable C. These are layout examples only.
They do not establish that either value reaches a negation unchanged.

## Player flight state and output

Ordinary flight maps logical pad slots 0–3 to pitch, roll, yaw and throttle.
The flight step reads pitch, yaw and roll at axis output offsets
+4, +6 and +8, with throttle at +0xE. Digital requests use ±4096.
In manual zero gravity with input flag 4, yaw takes the roll accumulator.
Roll takes the yaw accumulator plus the roll accumulator shifted right
by five, clamped to ±4096.

The aircraft receives the clamped turn for this tick. At +0x30 through
+0x34, `PlayerFlightState` keeps the damped pitch, yaw and roll rates
for the next tick. A full turn is 0x4000 angle units. The relative aim
angles at +0x38 express the reference forward direction in the aircraft
frame. Pitch and yaw use forward Z as the second argument to `angleAtan2`.
Roll is cleared. Winged flight stores the capped magnitude of forward
speed at +0x48. Zero gravity stores the velocity magnitude. Both use
Q12 world units per tick.

`PlayerFlightOutput` supplies the sight half-angle in the same angle units
and two target ranges in whole world units. The weapon selector chooses
a range and a bank of slot timers. The HUD dims busy slots and displays
remaining ammunition separately. `groundClearance` is ground Y minus player Y
in signed Q12 units. The ground probe supplies its own normal and
surface, independently of the contact recorded in `PlayerFlightState`.

## Mission phase counters and transitions

Scene 2 runs the entry script before resetting `phaseFrame` and copying `timerMode`. Only timer mode 1 reloads `timerFrames` at reset. Both goal counts survive. Scene 4 checks each nonzero goal target for exact equality with its count. The first goal script can change the second check on the same tick.

Route 1 selects a movie by `movieSlot`. Routes 2 and 4 select a stream by `streamSlot`. Route 3 passes `guidanceVariant` to scene 0x400. Guidance saves the variant after the entry script and can restore it on retry.

Opcode 0x48 sets `blendMode` and `blendDuration`. Opcode 0x49 sets `blendActive` and clears `blendFrame`. A busy radio holds the frame. With the radio idle, modes 1 and 2 draw before advancing the frame. Other modes advance without drawing. The active byte clears when the incremented frame reaches or exceeds the duration. Interlude dispatch can therefore wait beyond its minimum scene tick.

## Resident display updates and movie startup

Before scene dispatch, the frame loop processes `DisplayControl.requestFlags` (+0x00). For resident drawing and display, `displayMode` (+0x04) selects two alternating 320 × 240 buffers (0) or one shared 320 × 480 interlaced buffer (1). Request 0x08 enables clearing and copies `clearR`, `clearG` and `clearB` (+0x10 through +0x12) to all three resident draw environments.

RGB24 movie setup selects mode 0 and requests a black clear with 0x09. Each movie flip requests both movie environments with 0x30 and sets the movie draw color separately. The override queues resident drawing (0x01), which queues display selection (0x40). If both are pending on entry, display selection runs first.

After scene dispatch, the loop passes `vsyncMode` (+0x14) to `VSync` before presentation. A scene can change the wait for the current frame.

## Scene object slots and tracking

The resident object header stores a model index at +4, flags at +5
and the Q12 model frame at +6. Replay compares the two bytes at +4
together. The signed type ID at +0x48 selects aircraft data and
identifies debrief events. Overlay 2 uses the same offset as a draw
list selector on its preview objects. Interpret that field according
to which system owns the object.

For initialized mission objects, the low six bits of the flags identify the slot. The 64 pointers in `sceneObjectSlots` address records of three sizes. Slots 0–1 have 0x58 bytes, 2–31 have 0x5C and 32–63 have 0x94. `extendedSceneObjects` starts at pointer 32.

Movie and replay snapshots copy the first eight words of each object. They include the position at +0x08 and rotation at +0x18. The alternate movie restore copies only the flags back and resets player flight from the current pose. The snapshot ends just before `localVelocity` at +0x20. Primary motion can rotate this vector by `orientationDelta` or the object's rotation to produce world velocity. The sign bit of `motionAndHitFlags` enables position updates. Hit handling reads the source slot from `hitSourceFlags & 0x3F` and updates signed `hitPoints`.

Each allocated `ObjectSlotState` occupies 0x28 bytes. It caches distance, local coordinates and angle relative to the player. The three counters at +0x1A through +0x1E follow masks 0x04, 0x08 and 0x40 in `trackingFlags`. Camera projection uses a separate word, `projectionFlags`, at +0x20. Its 0x20000 bit gates `onScreenTicks` during active play.

## Overlay 1 title menu state

Each title update increments `menuTicks` and resets `packetCursor` to the
buffer selected by the display index. After group dispatch, a rank screen
timeout takes priority over `exitRequest`. The timeout fires when
`rankIdleTicks` exceeds 600. Group 6 waits for card polling to stop, closes
the events and clears `cardEventsActive` before requesting exit.

The intro routes choices 0 and 1 to groups 3 and 4. Choice 2 stays in
group 2 and uses `introDiscStep` to dispatch the disc check. Account
and file disc checks use their own page steps. A retry adds 0x1F to the
next disc mismatch prompt code.

Loading an account copies the low byte at account offset 0x14 into both
`fileCursor` and the progress byte at display offset 0x95D. The cursor can
select six saves, new file (6) or simulation (7). During the closing
transition, `pendingFileChoice` records confirm (1) or cancel (2). A
successful account write starts a separate delay at 120. The delay ends
when either input bit in 0x30 is pressed or the counter is negative.
With no input, zero decrements to −1 before the next update moves on.

## Controller driver polling

The first and last enabled ports form an inclusive range. Turning off
both ports leaves the first greater than the last. A vertical blank
starts the serial state machine at the first enabled port when
communication is active. A disabled port can still accumulate wait
frames. Reading the pending vertical blank flag clears it.

The reply identifier gives twice its low nibble in bytes, with zero
standing for 32. The initial command callback result controls whether
the driver also prepares four multitap slots. In the resident driver
the acknowledgement step saves the multitap reply choice for the
finish step. The boot driver evaluates the choice again.

## Vertical blank tick

The interrupt handler reads the shared count once, writes the incremented
value, then dispatches the eight callback slots. A callback sees the new
count. Initialization clears the count and all slots. The polling loop in
the separate synchronization unit reads the same volatile word. It follows
the slot array at 80194668 in the boot program and 800B6174 in the game.

## Menu draw conditions

Overlay 1 selects a packet buffer and a 16-entry ordering table with the
same display buffer index. Each active page supplies its own script and
slot. The draw state starts inside `MenuDrawContext` at +0x30. Opcode 5
redirects `drawState` to the script operand itself.

For tiles, sprites, textured quads and lines, index zero bypasses the
condition check. A mismatch skips the command before the packet cursor
advances. A later rejection by the draw filter still consumes packet space.

Overlay 2 checks a separate 64-byte selection block through the grid
pointer at +0x5C. On the detail and picture lists, `listRowKinds` at
+0x39 holds one byte per visible row position. An empty position gets
zero, a detail entry gets one and a picture gets two. Other pages reuse
these bytes for their own commands.

## Movie decoder buffers and page selection

Both players reserve the stream sector ring immediately after the decoder
workspace. Two input buffers follow the ring. VLC expansion writes to the
input selected by `inputIndex`, which MDEC reads on submission. Each slice
upload advances `outputIndex` through two buffers in the resident player
and ten in the picture menu.

The decoder keeps `frameWidth` in pixels. A 16-pixel slice occupies 16
VRAM halfwords per row in 16-bit mode or 24 in RGB24. `sliceWords` counts
32-bit words requested from MDEC for one slice. At the right edge the
callback sets `outputDone` and flips `writePage`. A blocking wait can
also take those steps on timeout or when `stopRequested` is set.

## Memory card results and loadout

Each 0x480-byte account holds four difficulty rows of best times and
ranks. Each 0x180-byte save holds one row of last times and ranks.
Both formats store 60 halfword times per row and pack 60 ranks into
30 bytes, with the even mission in the low nibble. Both save loaders
first read 60 bytes from +0x7C, crossing into the event counts at
+0x9A. They then replace all 60 rank entries from the packed row.

The account stores the cumulative debrief event count at +0x2C0 and
reloads it as a signed halfword. The save stores the last event count
for each mission as an unsigned byte. The save also holds the mission
slot at +0x113 and the stage entry, gun, primary weapon and alternate
weapon IDs at +0x118 through +0x11B. The loader takes the save slot
from its argument. The mission slot selects the mission label.

## Picture and credits stream position

Both paths reserve 0xD8 bytes for `MovieStreamState` before the CD ring.
They queue `streamId`, `ringAddress` and `ringBytes` in that order. The CD
cursor advances on chunk acquisition. Display timing advances separately.

A chunk can fill one entry in `writeBank` and set `pendingTransition`.
The display loop handles the transition before drawing, then tries to
consume another chunk and increments `pictureTicks` even if none was ready.
Transition 1 flips `displayBank` and increments `pictureIndex`. Transition 2
zeros both and enables entry drawing. Both restart `pictureTicks` and
`entryIndex` and clear `effectKind`.

Each bank holds five 14-byte entries. When `pictureTicks` equals
`endTick + params[3]`, the dispatcher advances the entry index before
testing `startTick`. The next effect can therefore start on the same tick.

## Overlay 1 card transfers and file selection

Selecting an account copies its 0x480-byte record into the working
buffer. The menu restores the file selection from `fileCursor`.
The card reader uses `readSlot` to scan accounts 0 through 2, then reuses
it to scan the selected account’s `saveMask`. The reader tests bit 6 on
its final pass even though there are only six indexed save buffers.

After issuing a read or write, the menu sets `transferPending` and polls
for an event. Once the event arrives, it closes the file and clears the
flag. A successful index write leaves `retryCountInitialized` set, so the
following account write shares the remaining retries. On the account
creation path the menu passes 6 to the writer, clearing both the working
account’s `fileCursor` and its `saveMask`.

## Resident CD request counters

The drive calls `CdReadRequest.poll` with the sync status when installed.
The sync callback passes the response buffer to `advance`. The request's
`complete` callback records the result for the queue. A result of −2
sends the command back to submission.

For direct reads, `remaining` counts 32-bit words.
Each transfer advances `readCursor` by four bytes per word, even when
the sector number is unexpected. If the recorded `lastSector` is nonzero,
the retry path moves `startSector` to the following sector and clears
`lastSector`. It keeps the updated cursor and count.

A stream starts with a sector count. Each XA data sector sets
`remaining` to `endSector - lastSector`, so zero marks the inclusive
end. The same update records `lastSectorTick` and revises `deadlineTick`.
Polling estimates `streamTicks` from sector progress and the time since
that sample. It can also force `remaining` to zero at the deadline.
The separate `timeoutCounter` starts at 300 when the read
or stream enters its waiting state.

In each boot `SoundVoice`, `program` selects the program's volume and
pan. The program's index byte supplies `toneGroup`. The sequence volume
setter passes `bank` and `toneGroup` to `_SsVmVSetUp` and looks up tone
`16 * toneGroup + tone`. It scales the voice's `volume` by the gain at
`trackGainIndex` and applies the voice's `pan` after tone and program
pan. Direct key-on computes volume and pan from its stereo arguments
and stores them in `bootVoiceState`. It leaves the voice's mix fields
unchanged.

Direct key-on saves the requested `note` and the selected `sample`.
For a pitched voice, `pitch` holds the value queued for the SPU. Noise
stores 10 there and sets the noise clock separately. Flush reads the SPU
envelope into `envelopeLevel`. The driver uses `keyState` values 1 for
ordinary key-on, 2 for noise and 0 for inactive. Explicit key-off clears
`keyState`, `pitch` and `sample` together.

The boot driver calls `SpuSetNoiseClock` with the low six bits of the
difference between the note and its center. The setter itself clamps
a signed input to 0 through 63 and returns the clamped value. It replaces
bits 8 through 13 of the SPU control halfword at 0x1F801DAA, preserving
the other bits. The clock is shared by all noise voices.

## Slot identity and script triggers

A primary binding occupies 0x40 bytes and uses the scene slot as its index.
A secondary binding occupies 0x28 bytes. Its index is the scene slot minus
32. Both store the scene object pointer at +0x04. At +0x08 the primary
binding stores its controller pointer and the secondary binding stores its
definition pointer.

Both definitions select `kindParams` with byte +0x20. This record supplies
initial HP and marker settings. In a primary definition, indices +0x22
and +0x23 select the launcher and gun. In a secondary definition, +0x21
and +0x23 select the attack and frame sequence. Each of these four optional
indices gives a null pointer at 0xFF.

Primary `flightParams` supply speed and turn limits. The separate
`behaviorParams` include vertical bounds and launch timing. Mission
scripts can replace the primary flight parameters or the secondary
movement parameters without changing the slot.

| Script | Primary | Secondary | Trigger |
| --- | --- | --- | --- |
| `destructionScript` | +0x34 | +0x1C | After marking a primary object as dying or applying secondary destruction |
| `onScreenScript` | +0x38 | +0x20 | On-screen counter at or above the threshold |
| `positiveArgOnScreenScript` | +0x3C | +0x24 | Same threshold with a positive scene argument |

The two on-screen checks share a counter and use separate slot flags.
Both can fire in the same update. The threshold is 90 ticks, or zero
in mission slot 6. Swapping secondary sequence records leaves the scripts
and movement parameters with their original slots.

## SPU address units and reads

The DMA address register takes a main memory address. The channel control
register starts the transfer after the block count and direction have
been set. A read uses 16 words per block. The separate sound memory
address conversion uses an eight-byte unit, a shift of three and a mask
of seven when initialized. Keep these units separate from DMA words.

## Overlay 1 menu text state

`MenuTextState` pairs each display buffer with 1,000 textured quads and
a one-entry ordering table. At the start of a frame, `beginMenuText`
resets the packet cursor for that buffer and links its table into the
caller’s table. Printing another string uses the same packet cursor.

Font selection stores a texture page with blend mode zero and a packed
palette selector. Each glyph copies the palette selector but recomputes
the texture page from the font coordinates and current blend mode.
Proportional spacing changes the advance to the next character. The
horizontal span of each quad remains `cellWidth - 1`.

`FadeState` keeps three separate time values. `loadTicks` at `+0x00`
advances on every loading step. Each HUD fade or zoom draw increments
`drawFrames` at `+0x38`, even when the instruments are hidden. Zoom
clamps only its table index to 0–16. The HUD timer at `+0x34` takes
its value from the remaining reveal amount.

The title brightens with `readProgress` in phase 1 and dims with it in
phase 2. The HUD and zoom use full reveal throughout phase 2. The HUD
renderer reads a `HudState` starting at `+0x0C`. As the HUD appears,
the green channels for lines and sprites rise to 255 and 131 respectively.

## Overlay 2 detail and control menu indices

The detail list stores status slot numbers in `detailIds`. Its selected
slot is `detailIds[4 * listPage + listRow]`. That slot selects the
resource and detail record. Within the record, `detailPage` selects the
strip palette and the pair of script values. The six callbacks use
`step` for dispatch. Each update sets `stripBuffer` to one of two
252-byte areas at offsets 0x08 and 0x104.

The control menu uses `controlRow` for the options or editor cursor.
The button view walks `buttonLines` in display order. For a one-based
button row, `buttonRowOrder[page][row - 1]` selects the slot in
`buttonBindings[page]`. Axis rows index their four-byte page directly
after subtracting one. The menu checks the device and reloads the
selected page on separate updates.

## Replay ring cursors

`ReplayRing.bytes` gives the size of the separate message buffer in bytes.
The word pointer `wrapLimit` is `bufferBase + bytes / 4 - 16`. A packet
starts at the old `writeCursor` and can extend past the limit. If its end
reaches or passes the limit, the next reservation starts at the base.

Eviction advances `oldestCursor` by whole packets and applies object changes
to `records`. Discarding a header equal to 1 reduces `retainedFrameCount`.
Playback reset seeds `readCursor` from `oldestCursor` and restores the
starting pose from `records`. Each frame clears `frameMarkerSeen` and
dispatches until a marker sets it. The wrap check precedes dispatch,
so the saved `readCursor` can point exactly at the limit.

Recording compares live slots against `objectBaseline`. A nonnegative
`recordingTarget` selects a slot for comparison with its low six bits.
Playback tracks the requested and active targets separately.

### Campaign replay capacity

For live campaign recording, let `E` be `DisplayScene.secondaryEnd`.
With group, link, primary and secondary counts `G,L,P,S` from the selected
mission block, the saved draw cursor is

```
E + 0x3158C + 12*G + 4*L + 64*P + 40*S + 52*(max(P-2,0) + S)
```

The last term covers marker and slot state. Primary slots 0 and 1 skip
those allocations. The two draw pairs use 0x3F000 bytes and the replay
state uses 0x2054 more. The message buffer runs from there to 0x801F3700
exclusive. Retrying from the same secondary end and counts gives the
same capacity.

In word offsets, let `W` be the write position and `O` the oldest.
When a reservation of `n` words wraps, eviction runs if `O >= W` or
`O == 0`. Otherwise it runs if `W <= O <= W+n` and the retained count
is nonzero. Both paths discard whole packets totaling at least `n`
words. The first retained frame can begin partway through its messages
or consist of the marker alone.

### First replay camera delta

On entry to an automatic replay, `resetReplayPlayback` at 8007F298 computes
the player's motion before restoring the retained poses. It reads the
rotation in `playback[0]` at ring offset 0x1038, rotates (0, 0, 0x4800)
and multiplies each result by eight. It then copies `records` into both
`playback` and the live slots. The camera receives the restored pose and
the earlier motion together.

`initReplayRing` leaves that playback storage untouched. The first use
can therefore depend on a previous allocation at the same guest address.
For example, the two 52-byte packets per glyph from overlay 2's
`uploadViewerGlyphs` can leave pixel and cache-flush words there. The
aircraft allocation size changes which bytes overlap. Preserve the
guest bytes explicitly on a host. Later resets within that allocation use
the rotation left by playback itself.

The first camera update runs at playback frame zero. Mode 5 sends
the signed low halfwords of motion to `gteVectorLength` at `80083F40`,
multiplies the result by eight and applies a minimum of 0x4000 on odd
presentations or 0x31000 on even ones. The lookup matters. In a
stage 3 trace the inputs (19112, 11232, 29752) gave 296704 after
scaling. An integer square root would give 296816. The distance
stays fixed for the step even if the first marker yields zero motion.

### Where the initial rotation comes from

On a simulator launch the menu group is chosen from the incoming
aircraft before the player selects a new one. The record file 0x7B
follows that group. Bank 8 expands a 0x1480-byte preview. Confirmation
replaces its first 0x940 bytes with a label. At 800FE584 the picker
reuses the record file's address. It initializes only some fields.
A single rotation can span surviving and newly written bytes.

The picker puts its second packet buffer at record base +0x8D3C.
Three 16-byte stat bars precede the palette upload at buffer +0x30.
At +0x0C a six-byte sample spans the first width and height and the
low half of the next tag. At +0x12C it spans a cache-clear command
and an untouched halfword from file 123 at +0x8E6C. Retain gaps
inside each 0x44-byte palette reservation. Clearing the whole buffer
would erase the older halfword.

On scene 3 step 4 the splash path at 800FBF70 requires load step zero,
menu flag 8 clear, record confirmation other than one, picture index
zero and a slot other than 59. Rewinding to item 1 of file 113 at
800FB664 retains a 0xF88-byte prefix. Track this at each ground read.
Stage 1 with aircraft 10 first used viewer base 8016F8B0, then
8016E928 after the movie entered a fresh scene with index one.
Stage 34 with aircraft 8 kept the prefix on the account path.
Entering from results instead retained the 0x23D8-byte debrief
allocation.

At 80035A38 the loader copies a packed stage prefix ending at file
offset E to 0x801FB700 − (E − 4), skipping the count word. This copy
can supersede the menu data. In stage 4 with aircraft 4 the rotation
at 801C7D5C comes from offset 0x11D0 of stage file 9. With aircraft 3
the rotation falls below the copy.

Route 5 at `dispatchNextMissionScene` requests 0x02000000. Result
0x50000000 resets the arena and reloads both files at scene 2 step 0.
These are the six bytes at the new ring +0x1038 in four diagnostic
transitions. Aircraft and stage numbers are decimal.

| Stages | Aircraft | Address | Last potential writer |
| --- | --- | --- | --- |
| 34 → 54 | 8 → 25 | 801A7808 | Previous replay message buffer +0xE7C, if written |
| 39 → 58 | 28 | 8016A190 | Previous packet bank 0 +0x12ABC, if reached |
| 56 → 42 | 24 | 80168EA4 | Previous ordering table 0, entry 0xE03 and the first half of 0xE04 |
| 57 → 37 | 28 | 801C9964 | Packed prefix of file 42 at file offset 0x1BAC |

For 34 with aircraft 8, the window begins at message word 927. A
position and rotation record stores its header at 8007E234. It
preserves the old word's top 17 bits, including the yaw halfword.
Its three payload words replace all bits. Keep the previous physical
contents even after logical eviction. A write to an address alone
does not establish the resulting rotation.

The 34 trace supplied the movie selection after an early failure.
On 39 the supplied first objective led to a reload with the incoming
bytes intact. Two other simulator flights ended in failure. Their
largest sampled bank-zero cursors were +0x7574 and +0xA874. None
establishes a maximum for every flight.

On disc 2 the full command movie 88 left reverse links in the two
entries. A skip can change that. Counting `renderStageFrame` calls
from one, an edge at draw 773 finished on 818 with the links clear.
An edge at 774 finished on 819. On draw 818 `drawLayeredStageQuads`
at 8008DD84 had linked a packet into 0xE03. The last draw cleared
the other bank. In diagnostic replays requested after 48 destination
draws the even-count floor of 0x31000 hid the difference. After 49
draws the odd-count distances were 198624 and 186784, and the first
camera positions differed.

For the full stage 56 movie, cloud links can be overwritten by
terrain. The terrain table argument is one word beyond the physical
ordering table base. In the far path, maximum unsigned SZ values
0x7010–0x7017 select 0xE03 and 0x7018–0x701F select 0xE04. On draw
850 two cloud links at 0xE04 were followed by a 52-byte GT4 there.
A 40-byte FT4 linked into 0xE03. Keep both entries in draw order,
including intervening packets that advance the cursor elsewhere.

### Stage reload and in-place retry

A retry returns 0x10000006 and resumes at step 6. With the layout
unchanged the controllers can keep their previous contents. Primary
activation at 8004E124 leaves distance +0xA0 and angle +0xB4 alone.
The attack pass at 800384C8 precedes the geometry update at 800455B8.

In an interpreter run starting at stage 57 with aircraft 28, the game
selected stage 37. Primary slot 17 first gained movement on update
1089, mode 4 tick 818. Task 2 selected slot 6. The gun read +0xA0 at
80047B64 before the first geometry writes. It failed the unsigned
range test and cleared the counter. The launcher was absent.

A pause-menu restart reused the controller. On update 1092, mode 4
tick 834 of the new flight, the gun read both the retained distance
and the signed angle at +0xB4 before the stores at 800456BC and
800456D8. It emitted the kind 5 line alone. With that burst count,
an angle below 0x1000 would also have emitted a projectile.

### A retry that changes the layout

At step 6 the stage table can select a new layout. For stage 8 and
aircraft 10, five scripted pause retries with the original random
sequence selected layouts 1, 2, 1, 1, 0, 1 including the initial load.
Each selection used the three-way choice at 80038B54. The game reused
the loaded data and allocated the controllers, projectiles and replay
ring again.

| Layout | Links | Secondary actors | Controller base | Projectile pool | Replay ring | Message bytes |
| --- | ---: | ---: | --- | --- | --- | --- |
| 0 | 4 | 13 | 8014C838 | 80177AFC | 801BA16C | 0x37540 |
| 1 | 2 | 8 | 8014C830 | 80177928 | 801B9F98 | 0x37714 |
| 2 | 4 | 14 | 8014C838 | 80177B58 | 801BA1C8 | 0x374E4 |

With seven primary actors and no groups, each link adds four bytes
before the controllers. Each secondary adds another 0x5C bytes before
the projectile pool. On 0 → 1 the controllers moved back eight bytes.
The pool and replay ring moved back 0x1D4. The message buffer starts
at ring +0x2054. Its wrap limit stayed at 801F36C0, changing the
usable length from 0xDD40 to 0xDDB5 words.

* The six rotation bytes at the new ring +0x1038 came from the old
  ring +0xE64, within the recording baseline for object 50. The first
  copy at 8007F170 supplied zero Y and the low half of Z. A diagnostic
  playback request after 46 updates confirmed that 8007F2F0 used those
  bytes before the playback copy.
* Controller distance +0xA0 and angle +0xB4 inherited old +0x98 and
  the low half of +0xAC. No firing decision read those fields before
  the first refresh in this trace.
* The six-byte normals start at pool +0xD8 with stride 0xA4.
  Slots 2 and 3 retained zeros written by the user and owner array
  resets on different attempts. Slot 3 still held bytes from layout 2.

The trace used a staged entry. For another history, follow the last
writes at each incoming address across all earlier layouts.

### Projectile fields that survive a retry

For the stage 8 allocations above, projectile `i` starts at pool +
0xC8 + 0xA4 × i. The normal occupies six bytes at +0x10. Two changes
of layout place those bytes over the previous shot's targeting data.

| Layout change | Incoming normal | Previous projectile | Three halfwords, in memory order |
| --- | --- | --- | --- |
| 0 → 2 | i, 0–31 | i at +0x6C | Source low, source high, target low |
| 2 → 1 | i + 4, i = 0–27 | i at +0x70 | Target low, target high, position pointer low |

`allocateWeaponProjectile` stores the full source and target words.
The target store at 80068740 runs in the delay slot even for −1. In
that case both pointers at +0x74 and +0x78 refer to the shot's own
position at +0x1C. Otherwise the low six target bits select an object.
Its position and velocity are at +8 and +0x38. Release leaves these
fields in memory. A successful reuse of the slot can replace them.

For these loads the first object starts at 0x80149460 + 0x3BC. Slots
0–1 have stride 0x58, 2–31 have stride 0x5C and 32–63 have stride
0x94. Use the guest position address at allocation time. In two 2 → 1
retries, locking onto slot 32 and later reusing the shot for slot 33
gave position low halves 0xA39C and 0xA430 respectively. Selecting 33
without a lock left the target at −1 and the low half at 0x7CE0 even
after release. A forced NPC launch targeting the player retained the
full target flags 0x0001E240 and position low half 0x9824.

The first load also depends on earlier writes. A shortcut before the
title retained the startup image. At title exit all 96 candidate
normal locations fell in the pixel data of TIM 2 in file 112 item 4.
Two assisted campaign routes retained file 117 instead, based at
0x801705E0 after the loading screen or 0x80171A30 after results.
Previewing aircraft 12 and returning to 10 on the first route changed
layout 2 slot 25. Relocation at 80027364 wrote 0x8017B0AC to 0x80178C34,
replacing X and Y while preserving Z. The setup trace establishes the
initial bytes only. It does not establish a collision using slot 25.

## Mission script hit points

The script's hit-point command shares a single saved halfword between
objects. A value of −3 saves the chosen object's current hit points and
−2 restores the saved value to the chosen object. A value of −1 reloads
the default from its binding. Slots below 32 take that value through
the primary record and later slots use the secondary record. Other
values write the supplied halfword directly.

## Overlay 2 ground camera and markers

`GroundView` stores the target as three consecutive words at +0x20.
The camera rotates a Z offset by `orbitAngles` and adds the target to
get the eye position. It derives `viewAngles` from the target minus the
eye. The matrix at +0x30 holds that rotation and the negated eye.
To build `viewMatrix` at +0x50, the camera transposes the rotation,
halves the X and Z rows, then applies the resulting matrix to the
negated eye to obtain the translation.

Playback builds the matrix before it advances the target and markers.
The marker pass then checks `markerMask` and compares each enabled
marker with the updated target on X and Z. A marker can cross the
drawing boundary on that frame while projection still uses the
earlier camera position.

## Resident display state

In `GameDisplayState`, startup and scene resets copy `heapStart` to
`residentArenaBase` at +0x18 and `residentArenaCursor` at +0x1C. A failed
allocation or cursor set leaves the new cursor in place.

Each call to `presentGameFrame` increments `presentationCount` at +0x24,
even when drawing is skipped or `frameCounter` stays fixed. The credits
subtract a saved count to measure elapsed frames.

`voiceVolume`, `cdVolume` and `audioFlags` occupy +0x398 through +0x39A.
Bit 0 of the flags mixes voices to mono. The per-frame CD level uses
`cdVolume` when the low 11 bits of the stream ID are 0x23 through 0x46
or 0x1E6, and `voiceVolume` otherwise.

The normal camera selects mode 1 for a zero `playerCameraChoice` at
+0x39F and mode 2 for a nonzero choice. The stage cycle advances
`stageCycleIndex` at +0x3A6 before looking up the mission, entry and
replay file. The three bytes starting at +0x3A9 hold `gunId`,
`primaryWeaponId` and `alternateWeaponId` before firing overrides.

In `screenEffectFlags` at +0x3AE, masks 1 and 2 enable frame strips and
green noise. Switching noise off sets mask 4. The next call clears it
and sets bit 0 in `StageEffects.effectFlags`.

## Mission results and account progress

The block at display offset +0x95C holds the selected save slot and
mission results. The results screen shows the highlighted mission's
last debrief event count and cumulative player crash count. A tally
replaces the event count and adds to the crash count. The save
holds one unsigned byte per mission for each count. The account holds
the two totals as signed halfwords. The save also holds the accumulated
mission time in frames, which the screen displays at 30 frames per second.

The player damage check increments `stageCrashCount` before calling
`beginPlayerCrash`. Both tally paths sign-extend that halfword. The
normal tally indexes the event and crash arrays by the replay mission.
When the byte at +0x957 is 1, `initGroundLoadNotices` adds crashes to the
current mission slot and the total, leaving the event counts alone.

The same screen counts stage entry and option flags equal to 1 across
64 and 16 bytes. The account packs eight flags per byte. It also packs
four picture statuses per byte for 180 pictures. The viewer uses a
separate list index to resume after a stream.

## Object poses and replay camera steps

`ObjectPose` holds a 24-byte pose. The position starts at byte 0 and
the rotation at byte 16. The delayed follower copies both from the same
history slot before replacing that slot with the lead object's current pose.
Replay particle messages pack each position component with its angle.
Playback multiplies the signed position by 4096 and the angle by four.

In camera mode 0x200 the replay step receives a pointer to its 44-byte
state (`ReplayCameraStepState`) at camera offset 0x160. Within the state, X, Y
and Z occupy offsets 4, 8 and 12. The three angles start at 0x14.
The caller reads the resulting `CamPose` at camera offset 0x164 and
smooths it for kind 1. The fixed pose starts counting on the next call.
Fixed-position tracking aims and counts on the first call.

## Pad dispatch and boot voice state

The serial driver resets the port budget before dispatch. The resident
port code accepts a new total through 60. At the first port, a separate
enable flag calls hook 1 and then hook 2 before the command preparation
check. The hooks run in that order even though hook 2 occupies the lower
address.

The boot sound driver uses multiple views of the same voice state.
Program selection starts at +1 and pitch selection at +7. The sequence
number at +0x14 is a signed halfword. The voice index at +0x18 selects
a channel for immediate key off. A separate flag skips the silent voice
cleanup pass that intersects 15 masks of zero envelope readings.

## Wide trail samples

Each 0x40-byte `WideTrailSample` holds four world-space points. The
centre starts at +0x00 and edges 1, 2 and 3 start at +0x10, +0x20 and
+0x30. Each point has three signed words in X, Y, Z order. Both queue
writers leave the fourth word of each group untouched.

At 8007CAA0, 8007CAE0, 8007CB20 and 8007CB60 the guest loads
only XY. Each rotation uses the signed low half of GTE data register
1 already in VZ0. The table's Z halfword is never loaded. Neither
the rotation builder nor the four transforms replace VZ0. Preserve
this value when appending a sample and when replacing the newest one.

A live launch can leave the selected mount's Z at 800717E8. A later
terrain cast can leave the zero translation from 80099A74 or IR3
from the last rotated face normal, including a rejected face. When
flag 0x200 is set, the second normal supersedes the first. In a
recorded flight played back by the game and in command movie 72,
the last writer was instead the preceding frame's last call from
`projectTargetMarkers` to `RotTransPers`. The load at 800A735C
precedes the screen and flag checks. Preserve the actual transfer
order across frames.

Appending a sample sets its age to 0 and countdown to 90. Replacing the
newest sample changes only its coordinates. The same update then ages
all active samples and removes at most one per channel, once the oldest
countdown drops below zero. The renderer subtracts the camera position
before projection. For a visible pair that passes the depth check,
the renderer draws a line between centres if either row is distant.
Two near rows form three quads, each spanning the same two centres
and one corresponding pair of edge points.

## Sky and effect draw header

The 0x1C-byte draw header at 0x1F800000 holds an ordering table pointer
at +0x00 and a packet cursor at +0x04. The effects pass receives table
entry 1 and the sky passes receive entry 0xFFF. Emitters advance the
cursor as they append packets.

The three camera coordinates at +0x08 through +0x10 depend on the pass.
Gradient and cell bands shift each coordinate right by 12. Tunnel and
line effects use the unshifted values. The halfwords at +0x14, +0x16
and +0x18 hold the X, Y and Z camera angles when supplied. The projection
scale at +0x1A restores GTE register H after the tunnel draw. Each pass
can reuse the space starting at 0x1F80001C for its own work area.

## Title page dispatch

The account menu indexes 20 page tables. Loading uses a separate set of
12 tables. Each page supplies its own steps. The account file setup page
has seven steps, including space checks and separate file, header and
index writes. The load flow reads the account list before the player
selects an account and then a file.

## Particle radar markers

The radar writer tests one bit per particle slot and projects positions
into a bank of 32 blips. The renderer walks those records in 12-byte
steps. The separate bank of 64 blips begins immediately after them.

## Scene load and draw state

`DisplayScene.streamReadSlot` at 0x60 holds a file ID until the loader queues a single read. The enqueue helper replaces the ID with the destination address before the read completes. Stage and menu loaders track completion separately.

`StageScene.rangeThresholds` at 0x288 points to 16 signed halfword ordering table indices followed by 0xFFE. The stage builds them from the camera range. Strip moves, palette updates and range copies use the first 16 indices relative to `activeOrderingTable + 1`.

`StageScene.savedArenaCursor` at 0x2B8 records the resident arena position before draw buffer allocation. Stage movie and stream setup reuse that space. On return, both paths restore the cursor and rebuild the draw buffers and replay ring.

## Stream sector headers

Each sector has a 32-byte `StreamSectorHeader` header. The writer groups sectors
by `chunkKey` at +0x06 and checks their order with `sectorIndex`. When
the last index plus one equals `sectorCount` at +0x02, the writer sets
`sectorState` at +0x00 to 2 in every header of the chunk. Acquisition
advances the read cursors. Release clears each ready state.

The video decoders read `widthOrFrameCount` and `frameHeight` at +0x08
and +0x0A as signed dimensions. Command playback uses only the low byte
at +0x08 to count frames and subtracts the frame index from `chunkKey`
to get the remaining count.

Picture and credits uploads use `imageBlockIndex` at +0x0F to index
the source pointer and rectangle tables. When the low nibble at +0x10
is 1, the high nibble selects the entry that receives `entryStartTick`,
`entryEndTick` and four `entryParams` from +0x14 through +0x1F.

## Interrupt timeout and SPU transfer counts

Both interrupt drivers compare the old timeout count with 0x801 and
increment it before deciding to report a timeout. The driver clears
the count on the quiet path and after reporting the timeout.

The SPU transfer code keeps the main memory address and the number
of 64-byte blocks in separate words. These are the saved transfer
parameters. The DMA register pointers refer to hardware.

In both programs, `_spu_t` consumes 32-bit argument words. Mode 2 shifts the
SPU byte address to register units and writes its low halfword. Modes 0
and 1 select read and write respectively after waiting for that address.
Mode 3 waits for the direction bits, sets the bus delay, then reads the
RAM address and byte count. It rounds the count up to 64-byte blocks
and programs 16 words per block. It checks the direction again for the
final DMA command. A wait that fails 0xF01 times returns −2.

The CDK implementation reads the argument slots saved by the o32 prologue.
Native callers must pass the emulated RAM address as a 32-bit word. A host
pointer can be wider than the guest address.

## Point allocation and movie frame cleanup

In `StageEffects.pointPool`, three `activeMasks` at +0x600 select three
groups of 32 point slots starting at +0x60C. The three `movieFrameMasks`
at +0x108C mark reservations made by `reserveMovieFramePoint`. All offsets
are relative to `StageEffects`.

Expiry clears only the active bit. A movie frame mark can therefore
outlive the point. Before dispatching the next frame’s commands, playback
removes the marked bits from the active masks, clears the marks and zeros
`burstMask`. It leaves `particleMasks` and `callbackMask` alone. A full
pool reset clears all of these masks.

## Projectile reservations and targets

In `ParticlePools`, bit *i* of `weaponProjectileMask` selects
`weaponProjectiles[i]`. At radar ranges up to 0x8000, the radar pass
clears each of 32 blips and projects X and Z only for occupied slots.
A projected point outside the radar window leaves its blip clear.

`projectileTargetMaskLo` covers object slots 0–31 and
`projectileTargetMaskHi` covers 32–63. Several projectiles can share a
target. The last one to expire clears the target bit. A launch with
target −1 still takes a weapon slot.

Each word of `gunShotMasks` covers 32 consecutive `gunShots`. Queueing
reserves a bit before launch fills the record. Draining the eight-entry
queue clears the request count and leaves those bits set.
`delayedEffectMask` tracks the 32 `delayedEffects` independently. When a
delay drops below zero, the slot is released even if the target rejects
the effect.

## Menu selection bytes

The selection pointer at grid offset +0x5C can be viewed as a byte array
or as a selection record. A nonzero script index selects one byte for
comparison before a drawing packet is reserved. The meaning of that byte
depends on the page. The control page writes its row at index 1 and the
save page writes a one-based slot number at indices 9 and 30.

## Return slots used by assembly

Both startup routines save the incoming return address in the first
word of BSS and restore it after the program returns. The resident
startup also subtracts a 32 KiB stack reserve when sizing the heap.

The GTE initialization routine saves its return address in an initialized
word. The GTE patch uses another word in BSS. Three card patch paths all
use the same BSS word, separate from the one used by the card exit routine.
The assembly addresses those words directly, so nested calls using the
same slot would overwrite an earlier return address.

## Overlay 2 menu state across scene changes

In `Ovl2Ctx`, the mission script sets `debriefMediaVariant` at +0x956.
The debrief reads row `missionSlot * 4 + debriefMediaVariant` for its
stream and texture selection. Viewer bank 5 selects picture list
`debriefMediaVariant + 1`. Bank 7 uses list zero. Both resume at
`pictureListIndex` (+0x95E), counting entries after the list's count word.

Bank 5 sets 0x40 and clears 0x80 in `menuModeFlags` (+0x96C).
Bank 7 sets 0x80 and clears 0x40. When `menuEntryMode` (+0x954) is 2,
the viewer tests 0x80 for bank 7 first, then 0x40 for bank 5, and
defaults to bank 7. Three conditions can override any initial choice.
The first match wins.

| Condition | Viewer bank |
| --- | --- |
| `menuModeFlags & 0x20` | 5 |
| `menuModeFlags & 0x08` | 6 |
| `missionSlot == 59` | 8 |

A confirmed record selection sets `recordConfirmed` (+0x95F) to 1.
Menu entry then starts the panel reload at menu bank 4, phase 2.
Save page 16 copies the chosen slot into `selectedSaveSlot` (+0x95D)
for the results display. Menu entry sets bit 0 of `reopenFlags`
(+0x964), enabling the third title menu choice. Save return case 2
clears that bit.

## Overlay 2 card status and save transfers

### Japanese releases

Each port keeps the information and clear results in the same halfword.
The clear event replaces the information result before the load request.
When `statusReady` is zero, the menu reports status 6 for result 2 and
zero otherwise. With the gate set and both results zero, the menu reports
5 if `fileOpenSucceeded` is set and 4 if it is clear. A failed file probe
leaves that byte unchanged. Resetting the ports clears it.

The reader reuses `readSlot` for accounts and saves. It tests bit 6 of
the save mask on the final pass, even though the account has six indexed
save buffers. Packing and writing use a separate `workingSave` buffer.
While `transferPending` is set, the menu polls for completion without
issuing the transfer again. A successful account write leaves
`retryCountInitialized` set, so the following save write shares the
remaining retries.

### International auxiliary display

`ACE.EXE` loads its own TIM from the start of its data section. It clears
VRAM, uploads the pixels and palette, and alternates two packet buffers.
The first swap tests the incoming value of `s2`. Both buffers already have
the same draw and display settings. The US uses 640×480 with screen Y at
zero. Europe selects PAL and uses 640×512 with screen Y at 16.

The image moves up two pixels per draw from an initial Y of 550, reaching
40 on draw 255. The loop keeps drawing there. Each of the six sprites is
followed by a texture-page command in packet memory. Prepending both to
the ordering table makes the GPU execute the page command first. The last
sprite is 128×256 even though the other two on its row are only 224 high.

### International menu loading

The loader measures a mission-dependent file and common entry 0x48.
The first request saves the destination as the progress origin. The
second subtracts the completed count from its new destination so the
displayed position spans both reads even when they use different
buffers. The progress query clamps the displayed count to the total
while leaving the loader's count unchanged.

Each file supplies a relocated offset list. The mission TIM batch
uses entry 4. The common batch uses entry 10 and releases that buffer
before loading the bank from entry 9. Both batches process up to ten
images per step. The independent texture backup copies three image
and palette pairs to the arena and waits for GPU completion before
marking the new cursor.

### International menu callbacks

The 16 dispatch entries use 14 step lists and 31 callbacks. Pages 4 and
8 share the lists for 0 and 7 respectively. The inner state machines have
their own return codes. On page 1, bit 2 advances a step and bit 1 changes
phase. Page 2 reverses these meanings. The US starts the path sprites on
the alternate exit from page 5 and retracts them on the alternate exit
from page 2. Europe skips both calls and retracts them when entering page 1.

Page 0 starts the slide at 30 frames in the US and 25 in Europe. It uses
the selected stage to set a bit in a 32-word mask, substituting stage 59
under mode bit 0x10. Confirm during the slide skips the remaining
motion and sets bit 4 to finish the reveal. The choice step checks
the button again. US choices 0 and 2 retract the path sprites. On
exit, layer 3 slides even when the flags leave layer 2 stationary.

Page 1 consumes consecutive 16-byte commands with a
time of -1 before the first timed command. Its first three setup calls
reset 32 items, eight objects and a separate group of counters.

Page 6 restores the three texture and palette pairs before showing the
difficulty. During setup each unselected entry writes to draw entry 6.
The per-frame update instead writes to entries 5, 6 and 7 individually.
Page 7 counts stage and option flags that equal one. With mode bit 0x10
it allows indices 1 through 36 and difficulty 0 through 2. Otherwise the
current mission sets the last index and the difficulty is fixed.

Page 2 selects aircraft and weapons. Mission indices 12 and 19 force
aircraft 17, and index 16 forces aircraft 18. Otherwise both aircraft
are excluded. Mode bit 0x10 selects the account unlocks, with slot
unlocks used when that bit is clear. Mission index 18 forces gun row 6
and missile row 7. The final switch maps gun row 6 to ID zero and
missile rows 2 and 6 to different primary and alternate weapon IDs.

Aircraft statistics interpolate over 50 ticks and weapon statistics over
10. The displayed ID changes at the start of the blend. Reversing a
weapon scroll complements its position against 10. The scan can play
sample 61 twice for one press when another enabled choice lies farther
in the same direction. The motion check stops the second change after
the cue has already played.

Page 5 displays four missions at a time. Page jumps move by four and
clamp to the first or last valid row. The arrow flash starts at 30 ticks
in the US and 25 in Europe and decrements on the same frame. Only a
confirmed choice maps the selected mission back to a slot.

The results page updates the last rank even on a zero-frame run.
A lower rank replaces the difficulty record, as does any rank when
the record is empty. Only nonzero times update the last and best
times or add to the two frame totals. The page records the event
count and adds the crash count to both totals before clearing it.

Replay markers advance in event order. IDs below 64 count toward
aircraft and IDs 112 through 116 toward objects. Other IDs still
produce markers. Both groups combine repeated IDs into one row.
The clock stops randomizing the fraction at the same 30-tick
threshold on both discs. Europe scales displayed seconds by 30/25
and computes the final hundredths from the remainder modulo 25.

Page 7 uses the mission index for ranks and times but converts it to
a slot for the name. Flag 1 selects best ranks and the saved frame
total. Otherwise the page shows the last attempt and uses the current
frame total. Best times are hidden for ranks 0 and 5. The last time
is hidden only for rank 0. This page divides ticks at 30 Hz in the US
and 25 Hz in Europe.

Menu font spacing uses the current and following encoded bytes.
For example, fonts 0 and 1 tighten the pair `et` by one pixel in the
US and two in Europe. Fonts 6 and 8 skip the usual one-pixel shift
after the digit `1`. Keep the input bytes unsigned for the extra
European letter pairs.

Page 10 dispatches the controller editor, options and the two exit
sequences. Both discs have five option handler pairs. The US cursor
wraps after gameplay settings, bypassing the fifth pair. Europe exposes
the language selector, whose rows map to stored IDs 0, 2, 1, 4 and 3.
Cancel restores the ID of the initial row. Confirmation flashes the
selection using the twelve-item gameplay reset routine.

The controller editor uses four layouts with 15, 10, 13 and 13 cells.
The low five bits of a neighbor select the binding. Values 21, 22 and
23 mean stay, jump to the last tab and jump to the first tab. The high
bits drive the horizontal and vertical cursor slides. Confirming a new
binding clears any other copy of the same action. For actions below 8
it also clears the corresponding pair on an axis. The editor represents
an empty button with 20 and an empty axis with 12.

Left or right on the first options row enters the binding editor.
Profile 2 skips axis editing and the two analog settings. The US build
uses a separate label for device bit 16 on the calibration row and the
editor exit tab. Both builds save profile 0 into device slots 1 and 2.
The three sensitivity steps increment by 38 for slot 2 and 16 elsewhere.
Slots 0 and 2 retain their calibration. Slot 4 saves axis 1 alone.
Other slots save all four ranges. Each range stores the low endpoint,
the low byte of the current pad sample and the high endpoint in that order.

Screen adjustment clamps x to -12 through 12. The US version permits
diagonal movement and uses y from 0 to 8 with a reset value of 0.
Europe processes one axis per tick and uses y from 8 to 24 with a reset
value of 16. Both reset x to -2. Sound settings change voice and CD
volume by 16, clamping the endpoints. Cancel restores both levels and
the previous mono setting. Restoring stereo clears the full flag byte.

Page 12 scores each distinct mission in a group once. Ranks 1 to 3 give
three, two and one points respectively. In account mode the first rank
row seeds the comparison. A zero there survives even a first-place rank
in another row. Aircraft unlocks always update the account, while slot
unlocks exclude account mode and account-only aircraft. With mode bit 8
set, the US version sets a difficulty-specific bit (2, 1 or 4) and Europe
sets both low bits. The US reward browser advances or exits on a skip.
Europe allows backward navigation and has separate exit buttons. Both
versions leave a2 unspecified when sliding the reward image, even though
the offset setter writes both coordinates.

Page 9 polls port zero before dispatch and applies opposite scroll values
derived from the vertical sync tick. Handler bit 0x40 skips two steps,
0x100 backs up one phase, and 0x20 closes the card events before returning
0x100 to the outer dispatcher. The order of the tests matters for combined
bits.

Page 9 has 20 phases. The US slot list starts with two extra callbacks
that set a 100-tick delay and count it down while the card is present.
The US also checks for card removal during slot confirmation and while
waiting for acknowledgement of a write error. The European format success
call supplies only the label index in a0. The enabled argument in a1
depends on the register state at that call.

The slot display reads ranks 1 through 36 from packed nibbles, starting
with the high nibble of byte zero. An empty slot clears all 36 entries.
Both releases divide the frame count by 25 for seconds. The US divides by
1,800 and 108,000 for minutes and hours, while Europe uses 1,500 and
90,000. The US clock can therefore wrap seconds before advancing minutes.

### International mission slots and results

Overlay 2 maps 41 menu slots to 37 mission indices. Slots 16 and 17 share
index 16, slots 36 through 38 share 35, and 39 and 40 share 36. A reverse
lookup takes the first slot. The stage ID is a separate byte. The file
number is 73 plus the mission index unless both mode bits in 0x50 are
set, in which case the loader uses 110. On a failed search the file and
reverse lookups fall back to row zero. The index lookup reads byte two of
the first name pointer following the rows. Keep that behavior on PSX.

Page 13 resolves the slot through the reverse lookup. The US version adds
the signed low half of the stage crash count to the mission and overall
totals and clears the stage count. Europe skips this update. Page 14 draws
a 115-pixel loading bar and computes its six indicators separately using
`(done - 1) * 7 / total`. With a zero total both values are zero. Page 15
slides over 25 frames. Its two offset calls leave register a2 untouched.

Page 11 follows language, group and line offsets relative to each table,
dropping the low two bits at each step. It draws a pair of lines 20 pixels
apart. The US tick threshold is 115 with the first line at y = 374.
Europe uses 95 and y = 380. The seconds counter advances toward the replay
tick count divided by 30 in both releases. A skip starts a ten-step fade.
Europe checks input mask 0x30. The US checks pad mask 0xFF08, switching to
0x9C08 and axes 3, 0 and 2 above 128 for device bit 0x10.

The CD level meter performs a separate decoded SPU read for each channel.
It averages the magnitudes of 100 samples per side before combining the
two integer means.

### International menu pages

The first 16 pointers in overlay 2 data select lists of page steps.
Pages 0 and 4 share a list, as do 7 and 8. Two 16-byte tables follow.
A step result of 1 advances to the next callback. On 0x100 the menu
always resets the step index, saves the current page if the forward
entry has bit 7 set and applies the page-specific selection rules.
On 0x200 it consults the back table. Entry 0x7E restores the saved
page, and 0x7F keeps the current page.

On page 9, leaving mode bit 8 clears it. Only the US checks difficulty
here. If difficulty differs from 1, it sets bit 4 at display offset
0x964, stops all voices and returns 0x60000004. Europe goes straight
to the regular page choice. Both releases propagate nonzero results
from the page handler before drawing the frame.

### International mission briefing

Page 1 uses eight command slots and four groups of steps. Each command
occupies 16 bytes. Slots 0 and 4 share a no-op. Initialization runs
commands dated -1. The timeline dispatches commands at the current time
and checks the next opcode for zero. Fast-forward simulates intervening
ticks using a local clock, leaving the normal page time alone.

The text advances in groups of three lines. The line timer tests against
115 in the US and 95 in Europe. The gap between groups uses 15 in both.
The final wait tests against 30 in the US and 25 in Europe. Inspection
uses the mission slot and selected object to choose the displayed names.
Only the US draws the extra unit and coordinate labels.

Item X and Z coordinates use 128 units per grid step with a bias of 128.
Movement computes a heading from the X and Z differences. A focus change
spreads the distance over 50 ticks. Simultaneous direction presses give
the forward direction priority.

### International briefing map

The map reads two height samples per byte from the first menu resource.
Each row has 258 samples. Even X uses the low nibble. Each sample selects
one of 16 colors and gives a height in multiples of 128. The renderer
projects a 15 by 15 grid around the moving origin. Negative positions
decrement the cell and add 128 to the remainder, including at exact
multiples of 128. Preserve that boundary when reproducing an edge.

The GTE projects the first corner once per row. Each following cell uses
the previous right edge and the projection FIFO. Terrain packets go to
the next ordering-table slot. The timer and markers use the current
slot. Markers more than 896 units from the origin on either horizontal
axis set bit 1 and keep both screen coordinates at -1. Visible markers
store the midpoint of the first and last projected corners for the
two-line connectors. The timer uses the same distance cutoff.

### International menu geometry

Rectangle mode 1 opens horizontally first, mode 2 vertically first.
Mode 1 handles an exact Y origin. The first phase of mode 2 divides
the X difference by its magnitude even when that difference is zero.
In mode 3 only the width scales against the end threshold. Position
and height use the middle threshold. Mode 4 waits for the end.

A direct textured quad returns 2 and spans the full rectangle. The
rotated path returns 1. It subtracts two from the right and bottom
edges, rotates around the small entry’s origin and doubles the second
matrix row before transforming all four corners.

### International menu drawing commands

The title and main menus link the same command interpreter into
overlays 1 and 2. They also share the card routines, TIM uploads,
primitives, spacing, audio, label handling and geometry. Their
pointers resolve to separate addresses. All four overlays link the
three language and line lookups. Credits in overlay 3 only share the
spacing routine on the US disc.

The interpreter uses a 0x7C-byte scratchpad block at 0x1F800000. It copies
28 lengths and 28 condition flags there, then follows the selected draw
list. Lengths include the opcode and count 32-bit words. A zero opcode
ends the list. Conditional commands advance by the fixed length when the
current value differs from the expected value. Other commands execute and
add any extra words to the fixed length.

| Opcodes | Action |
| --- | --- |
| 1, 7, 9 | Draw a tile, sprite or textured quad |
| 2–5, 8 | Select or write a color, select blending, change the ordering table or issue a draw mode |
| 6, 20–22, 24–25 | Select and test a value or change the range flag |
| 10–12 | Move, run a nested list or select an offset |
| 13–16 | Populate and select full or small entries |
| 17–19 | Draw a two-, three- or four-point line |
| 23 | Set the draw area |
| 26–27 | Select a sprite or tile from a variable-length list |

Nested lists share the interpreter state. The call adds its displacement
on entry and subtracts it on return. A move inside the child persists.
For mode 2, the US can suppress a nested call based on the active entry
and its current value. Europe omits that check. The variable-length list
handlers account for six words per sprite and three per tile even when
the selection lies outside the range.

A draw-area x of -1 restores the full 320-pixel width with a height of
480 in the US and 511 in Europe. Both releases test the rectangle width
when checking whether its bottom edge exceeds the limit. The two border
tiles start at y = -1 and 511 on both title screens and in the US main
menu. The European main menu alone moves the upper tile to y = -2.

### International menu textures and draw state

The menu steps through a relocated list of TIM images. Raw TIM entries
upload directly and wait for the GPU. The ULZ decoder returns the next
free address for compressed entries within the same step. Each step
starts at the original scratch address. Unknown tags consume an entry
without uploading. At the end of the list both releases restore the
arena cursor. Only the US then waits for the GPU. The single-image
helpers restore the saved cursor even on their uncompressed path.

The 0x528-byte draw state holds two 16-entry ordering tables. The menu
selects one by the display buffer index, links its first entry to the
old parent link and points the parent at the last entry. The color
pulse goes from the second color to the first and back over 60 US or
50 European vertical blanks. Each channel uses signed division, so a
falling channel truncates toward zero before adding the start value.

### International card records

International saves one block. The US header holds three icon frames
and ends at 0x280. Europe reserves one frame and ends at 0x180. Both
releases then transfer a 0x424-byte account, six 0x12C-byte slots, a
backup account and a backup of the selected slot. The transfer ends
before the event handles, at 0x12FC in the US and 0x11FC in Europe.

Each record starts with a checksum. The writer starts at 0x41434533
and XORs every subsequent word in that record. On a read, a bad account
can be restored from its backup. If both copies fail, the reader returns
2. A damaged slot loses its flags unless it is the selected slot and
the backup is valid. A save ID mismatch returns 3. Only the US version
restarts polling on that path.

The account packs four rows of 60 best ranks, two per byte, with the
even index in the low nibble. A slot carries a separate row of 60 last
ranks. Unpacking the slot restores that row at display offset 0xD50.
The rank-set script branch checks only indices 1 through 34. Merging
accounts compares the first three best-rank and time rows and leaves
the fourth alone.

The menu opens four information events and three clear events. Clearing
a newly detected card can consume the countdown in one update. Once
the status is ready and both event results are zero, the file probe
distinguishes 0x0C from 0x1C by whether the file opened successfully.
After formatting, the US menu checks a fresh information event. Europe
uses the format call's result.

## Aliases inside resident records

The radar assembly reads the range at byte 0x1C in the shared HUD. It
uses that value as a divisor for both projected particle coordinates.
The left and right SPU reverb values are adjacent halfwords in the same
state record. In the boot voice manager, the labels for the first voice
are bases for indexed loads with a 54-byte stride. These aliases describe
existing storage and do not allocate another array.

## Draw script segment timing

Command 5 selects a 16-byte segment by reference. Each segment specifies
a transform, a ramp index and an ordering table bucket. The menu advances
the ramps after drawing the active scripts.

The four interpolating transforms suppress drawing while the ramp is idle
and leave the cursor unchanged when the ramp is complete. During motion,
values below `firstPhaseStart` also suppress drawing. Width expansion and
the two offset transforms finish at `firstPhaseEnd`. The two-stage
transform switches from width to height at that value. It finishes when
the ramp reaches `secondPhaseEnd`.

## Overlay 2 menu effects and draw slots

The menu frame links a 256-entry effects ordering table into bucket 15 of
the menu ordering table. The effects record holds the selected table at
+0x08. Rings and sprites share 64 path angles and positions at +0x80 and
+0x84. The save trails use separate angle and position histories at
+0xF0 and +0xF4.

Each draw command receives its packed operand and a separate 12-byte
runtime slot. The slot adds X and Y offsets at +0x04 and +0x06 after the
segment transform. The motion code uses +0x08 for velocity and +0x0A for
phase. The slot determines which axis moves. For example, slot 1 moves
horizontally and slot 5 moves vertically in bank 0.

## Radar pages and shared HUD primitives

The display buffer index selects one of two 0x1080-byte radar pages (`RadarDrawPage`). The radar list holds both page addresses followed by four counts for blip sprites, map marker tiles, lines and polylines. Two bits in its last word independently enable the special point’s two radar lines and three projected triangles. The small radar clips drawing to 64 × 64 and restores the full draw area. The optional map uses the same page, with separate markers and a blinking player sprite.

`HudLineOrTile` describes a 16-byte packet used for both guidance lines and panel tiles. Both carry a length, RGB, command and initial X/Y. The shorts at +0xC and +0xE give the other endpoint for a line and the width and height for a tile. The guidance line count selects entries from +0xC00. The panel uses three fixed tile slots starting at +0x28.

## Sky edges, point quads and movie coordinates

The sky and point passes reuse 0x1F80001C. In the sky view, the array at
+0x2C holds two packed XY words per edge. Both endpoints share a depth
from the array at +0x7C. Projection replaces successful pairs in place
and copies them to the array at +0x54 for clipping. Each bit in
`projectedEdgeMask` records projection success before clipping.
Corner classification uses the original projected pairs and reuses the
depth array for side codes.

In the point quad view, +0x1C holds the projected center. The vertex writer
applies the offset at +0x18 and uses half the width and height to form the
corners. The strip and pulse paths read `colorCommand` at +0x60. The strip
copies the word directly and the pulse shades it through the GTE.

Movie command 5 uses a separate 24-byte record. In the `MoviePointSource` view,
the signed halfword at +0x0A scales the emitted size. The words at +0x0C,
+0x10 and +0x14 give the origin before motion and scatter offsets.

## Terrain tables and cell sky projection

The stage keeps the environment pointer at +0x244, the halfword tile map
at +0x248 and the cell model table at +0x24C. Each map row spans 256
tiles. The low nine bits of a tile select the model for drawing and
terrain casts. A model ID of zero marks an empty tile.

The visibility footprint intersects rays with Y = 0 and Y = −3000.
The gradient sky folds the yaw difference around the reference direction.
At the opposite heading, slots 1 and 2 take the colors from slots 3 and 4
before the renderer overwrites both source slots with the far color.

The cell sky uses the grid masks to project pairs
of vertices at successive Z coordinates. Each occupied neighbor can
reuse the previous cell’s projected edge.

The passes reuse 0x1F800000. Terrain keeps its ordering table at +0 and
its packet cursor at +4. The cell grid keeps the cursor at +0. Direct
and subdivided quads each advance it by 13 words per packet. The band
pass reserves two words at the returned cursor, then stores its
ordering table at +0 and the advanced cursor at +4.

## Title page draw operands

The 16-byte operand for menu opcode 5 selects a draw filter, a transition
counter and an ordering table entry independently. The initial state uses
filter 0, counter 0 and entry 1. Page offsets apply to sprite coordinates
from the command even when the filter changes the scratch rectangle.

The expansion filters pack the thresholds at +4, +6 and +8 into the
signed halfwords of a temporary rectangle. The outer two fields have
unsigned storage, so a start value of 0xFFFE compares as −2. The horizontal
interval runs from +4 up to but excluding +6. At +6 the two-stage filter
starts scaling height from zero if the tick is still below the +8 threshold.

## Mission script addresses and phase parameters

The script directory stores signed 16-bit byte displacements from
`missionOffsets`. Resolution adds even zero and negative values directly.
The resident table holds entry addresses. Each call to `runMissionScript`
advances a local cursor and returns it at the terminating zero byte.
The scene and goal dispatchers discard that return value.

At directory offset 0x170 a signed word counts four-byte records starting
at 0x174. The first byte selects a primary slot below 32 or a secondary
slot starting at 32. The second byte selects destruction (1), on-screen
(2) or positive-argument on-screen (4). The final signed halfword uses
the same directory base as the fixed script tables.

The signed word at mission block offset 0x10 locates the parameter table
in bytes from the block start. The scene argument indexes the phase frame
limit, timer mode, countdown seed and display message. A message ID of
0xFF leaves the display unchanged. Reaching the frame limit exactly can
request scene 8 with argument 4. At 0x708 frames remaining, the scene
driver selects message 10 and starts a countdown independently of the
phase's initial timer mode.

## Overlay draw tables and ground commands

Overlay 2 passes the address of `Ovl2Cam.drawTablesPrefix` at 0x244 to both object renderers. The 12 bytes cover only the start of `DrawTables`. Its `near` pointer at relative offset 0x0C coincides with `nearModels` at 0x250. The preview renderer reads individual models by index and treats entry 3 as a list of parts.

Ground commands encode X and Z as signed values centered at 128. Each step represents 128 map units. Marker placement computes Y as `-mapY / 10` with truncation toward zero. The timer copies `mapY` unchanged. Opcode 1 interprets the word at 0x0C as yaw in degrees and opcode 4 uses it as a row count.

## Narrow trail samples

`updateNarrowEffectTrails` visits object slots 0 through 31 in order.
Missing either flag in 0x14000 or clearing model bit 3 sets the signed
channel number to −1. If the flags pass, a signed type outside 0–30
skips the slot and keeps its channel number. A retained number can
refer to a reused channel after expiry. This was reproduced with
synthetic inputs. Its reachability in play is unknown.

Each type selects two consecutive eight-byte offsets. The scratchpad
holds the rotation matrix at +0, the sample at +0x20 and a vector at
+0x40 reused for both sets of unscaled rotation results. Rotate both
vectors by the object's Q12 matrix, shift each MAC result left three
and add the position with 32-bit wraparound. When the tick and slot
have the same parity, append and store the returned channel number.
Otherwise replace the newest pair only for a nonnegative channel.
The narrow tick follows all 32 slots, leaving a new pair at age 1
with countdown 62.

Each 0x20-byte sample stores two XYZ endpoints at offsets 0 and 0x10.
The renderer tests their midpoint before projecting the endpoints
separately. Both writers leave the fourth word of each point untouched.

The movie path steps command playback before checking bit 0x20000000
of the display flags. When clear, it steps playback projectiles and
updates the channel queues. Drawing uses the active camera and view
matrix. Near and visible masks start with every bit set. After the
midpoint tests each keeps its immediate neighbors. The previous row
supplies the depth for the link. A distant pair contributes two
20-byte lines, a near pair four 36-byte quads.

In the uninterrupted stage 56 movie, slots 4 and 6 acquired channels
0 and 1 on draw 40. Slots 3 and 5 acquired 2 and 3 on draw 41.
At draw 850, scene tick 848, these four channels emitted 0, 16, 60
and 32 lines respectively. The cursor advanced by 2160 bytes.
No player slot contributed to this total.

Appending starts the countdown at 63. Replacing the newest pair leaves
its age and countdown unchanged. An oldest sample at zero still occupies
a slot until the next tick decrements its countdown below zero. A full
ring returns the channel number without storing the incoming pair.

## Boot MIDI running status and tempo

When the sequence reader sees a status byte, it saves the low nibble
before dispatch. This includes system events, so the nibble need not
identify a channel. The reader stores the event class for running
status, using `0xFF` for the `0xF0` class. A data byte reuses that
class and leaves the low nibble unchanged.

The reader advances the cursor before checking the boundary pointer at
track offset 0x10. With both flag bits in 0x401 set, consuming the byte at
that address passes the following byte to the end handler and returns -1.
A meta event of type 0x2F reaches the same handler and returns 1. Other
events return zero. Note-on consumes velocity and reads the delta before
calling the hook. Pitch bend consumes only the first data byte here,
leaving the cursor on the second byte for the callback.

The tempo routine computes the tick interval from the current tempo.
Stopping a track restores both the tempo and the tick interval from
separate initial values and clears both status bytes.

## Rotor projection and blade packets

The plain model's mesh level doubles as a shift count. The rotor setup
left-shifts the local hub coordinates and blade radius by that count.
It shifts the transformed hub depth back down before testing the depth
and dividing it by eight for the ordering table. Every blade in the
chain shares that table entry and the same projected hub point. The
other three corners of each quad come from a fresh triple projection.

## Secondary weapon timing

Both secondary weapons accept a target exactly at maximum range. They
fold relative pitch before testing both bounds. Relative yaw is masked
to 14 bits. Below the wrap threshold the game adds 0x4000 before testing
the upper bound, so a firing arc can cross zero.

The gun tests its firing interval before ending the burst. The launcher
uses the same phase threshold as a delay, adjusted for difficulty on
objects with flag 0x80. Both reset the counter on a phase change and
increment it on that same call. A launcher target already covered by a
projectile leaves the clock intact. Failing an angle check clears the
launcher clock but preserves the gun clock.

## Panel cue countdown

At 12 ticks remaining, an idle panel with a clear radio plays sample
`0x35`. The requested sample and portrait start at zero only if scene
state bit `0x04` is set. If that bit is clear, the countdown drops to
−1 and the cue expires. Radio activity during playback requests key-off
for the voice returned by the sample player and hides the portrait.

## Overlay 2 stat chart layout

The chart reads its five ratings in record order but draws the perimeter in order 1, 2, 5, 3, 4 from the top toward the upper left. A rating of 15 reaches the axis endpoint. Flag 2 fills the chart and flag 1 prints the five numeric rows. The first three rows split signed hundredths into two parts, reading offsets `+8`, `+6` and `+A` in that order.

## Movie input sprite reads

The optional input sprites use a separate stream read. The completion
callback clears the pending flag regardless of its result. The upload
poll skips disabled input or a null buffer before checking that flag.
With a buffer present and input enabled, it waits for completion,
relocates the outer and nested offset lists, uploads the TIMs and waits
for drawing to finish. The video decoder gets its frame data separately
from the sector ring.

## Stage resource views and lighting

Stage setup copies a 0x44-byte resource block from display scene offset `+0x18` to stage scene offset `+0x244`. The terrain view covers only the first three pointers, for the header, tile indices and cell table. Setup then replaces entry 3 in the table reached through block offset `+0xC`. The copied pointer still refers to the shared table.

Two pairs of header angles rotate the positive Z axis into rows 0 and 1 of the light matrix. The corresponding RGB triples occupy **columns** 0 and 1 of the color matrix. The remaining row and column start at zero. The RGB triple at header offset `+0x46` supplies the separate GTE back color.

## Overlay 2 animated picture panels

`definePicturePanelFrame` fills one of eight texture frames in a panel. It multiplies the low six bits of texture X and the width by four regardless of texture mode. It takes V from the low byte of texture Y. The texture page uses the low two mode bits and a blend value of 0 for −1 or 1 for any other input.

The animation starts at frame zero. Each draw checks the tick against the delay before selecting a frame, so a zero delay advances immediately and wraps at the frame count.

## HUD message pair release

The panel steps both messages before checking whether to release the choice.
When display bit 29 is clear, it decrements the signed countdown first.
Both calls must return zero and the countdown must equal zero on that
update. If either message remains live at zero, the next decrement takes
the count to −1, which fails the release test.

## Takeoff contact and heading

`placePlayerAtTakeoffSite` casts vertically from site Y minus `0x64000` to site Y plus `0x64000`. A hit supplies the contact point, normal and surface. On a miss the routine copies the site coordinates into the contact point and leaves the normal and surface unchanged.

The aircraft starts at contact Y minus `0x42000` with zero speed. Both the aircraft and its reference angles start with the site yaw and zero pitch and roll.

The roll clears the retained rates and relative aim, then starts both
throttles at −4096. The axis output stores X, Y, Z from offset 4. The
filter stores Z, X, Y from offset 0 and holds the throttle at offset 6.
The airborne path sets both throttles and control authority to 4096.
The roll leaves the pilot in takeoff mode at the exact boundaries of
the preferred rectangle and the height limit. The larger allowed
rectangle does not participate in that test.

## Movie line widths and color

Kind 3 stores the two endpoint widths in the low bytes of the first
point’s X and Y coordinates, respectively. The renderer subtracts the
camera position using the full coordinate words, then reads those bytes
again to scale each width by projection scale and endpoint depth.

Kind 3 passes the signed halfword at +0 directly to the GTE depth cue
for the stroke colors. Other kinds use its low 12 bits to index the
angle table and substitute −0x1000 for a zero result.

## Replay camera inputs

When the replay camera swaps subjects, the target pose and its motion delta
replace the player's pair. The player then supplies the other position for
the distance and aiming calculations. The camera offset stays the same.
Target mode 2 suppresses the swap even when presentation bit 0x100 is set.

## Scene draw list entries

The collectors end each list with model index 0xFF. The extended collector
replaces that marker, subtracting 32 from the skipped slot but comparing
the selected slot directly with its local index. Projectile entries leave
the Q12 frame untouched and clear the model flags, so frame processing
skips them. If both setup bits are set, 0x20 overrides 0x10.

## Oriented burst ring closure

Kind 1 projects 16 pairs of vertices. Each inner vertex uses three
quarters of the outer radius. A failed projection breaks the strip.
The closing quad needs valid projections at both ends, samples 15 and 0.
Ordinary quads end with `0xE6000000`. Only the closing quad uses the
mask command chosen from bit 2 of `effectFlags`.

Movie op 9 supplies pitch and yaw in the low and high halves of the
word at +4. Ops 0–5 use that same word for point age and lifetime.
Op 8 skips the angle write. Both burst ops OR the sign-extended
halfword at +2 with `0x10000000` to form the age and lifetime word.

## Mission link direction and object events

An active mission link copies range state from the source slot to the
destination. Source slot zero only sets the destination's player distance
to 1, leaving its other range fields intact. Type 4 starts disabled.
Type 5 disables itself when a source with no hit points left causes a
live destination to lose its remaining hit points.

Both object definitions have separate event codes for enabling the model
and activating the slot. Each can match the full scene event byte or its
high nibble with the low bits cleared. If both match, the game handles
the model first. Secondary model index 0xFF blocks model enabling
without blocking activation.

## Throttle trail sprite history

Display flag `0x20000000` freezes the shared history word. Existing
bits can still draw sprites. Otherwise the renderer shifts history left
by two, tests each active trail for a new bit and writes the result
back after both trails. Each trail reads up to 16 samples, newest first.
The interpolation distance advances even over clear bits. The step
changes by subtracting its arithmetic right shift by six each time.

The sprite pass uses the trail’s ordering table offset minus two,
with a lower limit of −19. If every sprite fails the screen bounds
test, the pass leaves the packet cursor unchanged.

## Target label placement

Target icons and both label sizes share the sprite list at packet offset 0x1008.
Each rectangle supplies four unsigned bytes in U, V, width, height order.
Icons and regular labels end two pixels left of the anchor. Small labels
start two pixels to its right. Both label routines skip zero-width entries
without advancing the sprite count. The icon routine tests the low byte
of the icon index instead.

## Scaled particle rotation

`buildScaledParticleRotation` (800867E4) writes all nine Y-X-Z rotation terms
and leaves translation untouched. Each product has its own Q12 shift.
At unit scale the 64 combinations of quarter turns agree with
`Ry × Rx × Rz` acting on column vectors.

The first GPF uses the signed low half of scale through IR0. The CPU
multiply at `80086884` uses all 32 bits with sin Y. Shift its low word
right arithmetically by 12 before taking the signed low half at
`800868C8`. The GPF at `800868DC` uses this value with the Z factors.
Read the MAC outputs before narrowing.

For a synthetic check set the angles to (0, 1, 0) in 4,096 steps per
turn and compare scales 0 and 65,536. The first GPF sees identical
operands, yet matrix element [2][0] changes from 0 to −96. Narrowing
scale on entry loses this difference. These values test the arithmetic
independently of the range reached in play.

## Particle projection scratch

The shard and dot cluster share a work area at 1F80001C. At offset
0x68 the shard saves the center depth and converts it to an ordering
table index after starting the triangle projection. The cluster saves
the index itself. Both shift the depth right by three and cap the index
at 4094. Each cluster iteration reuses three vector slots for two
projections and writes six dots in a 13-word packet.

## Cell sky midpoints

Subdivision averages the signed X, Y and Z coordinates before projection.
An odd negative sum rounds down. The color and texture coordinates use
separate byte averages, so the U and V endpoints 0x8000 and 0xBF3F
give a packed midpoint of 0x9F1F. Each new point gets its screen position,
depth and clip code from a fresh projection.

## Streak projection scratch

The first pass projects one point at a time. Between passes the renderer
reuses the first point slot for the previous camera angles and then the
position delta. It restores the base point and restarts the same seed
sequence for the second pass, projecting three points together into
the remaining endpoints of each 13-word packet.

## Reusing a missile slot while an approach warning is active

`allocateWeaponProjectile` takes the lowest free slot. For a missile
aimed at object 0 it increments `owners[0]` and overwrites `slots[0]`
with that slot index. If the newer of two such missiles expires first,
`finishWeaponProjectileFrame` frees its slot and leaves the target bit
set for the older missile. It leaves `slots[0]` pointing at the freed slot.

`updateApproachWarning` checks the target bit and reads the position at
`slots[0]` without checking which missile occupies it. Reusing the slot
for an untargeted missile can therefore change the warning position
while the older missile is still active.

## Small radar draw order and range limits

After the range update, `prepareSmallRadarOverlay` (8003D458) appends
two horizontal lines to the selected page’s `smallLines` list. They
use half the bright HUD color.
The two fixed overlay sprites use the dim color and half the dim color,
respectively. The second sprite’s U coordinate is 24 through range
0x4000, 12 through 0x8000 and zero above that.

`drawSmallRadarBlips` (8003DE5C) visits object slots 2 through 63 with
status bit 0x2000 twice, first for color zero and then for other colors.
At ranges through 0x8000 it next visits all 32 projectile records.
This is the order of calls to `emitRadarBlip`. Only records with flag
bit 0 set consume a sprite.

`projectWeaponRadarBlips` (8003DCF0) clears each projectile record’s
flags before testing occupancy. It takes the low 32 bits of each
rotated dot product, shifts right arithmetically by 12, multiplies by
32 and divides by the radar range with truncation toward zero. It
accepts offsets from −31 through 31 on both axes, adds (44, 46) and
selects a one-pixel gray marker. The width matters at the extremes.
For example, at heading zero and range 8192, whole X coordinates
−524288 and 522240 with equal Z produce (36, 46). Keeping the full
product would clip this synthetic example. Normal flight has not
been shown to reach those coordinates.

The special point uses separate packets. After the range and window
checks, `drawSpecialRadarPoint` writes two red wing lines and sets the list word at
+0x18 to 1. Camera distance 0x8000 or greater leaves the lines enabled.
At shorter distances a nonnegative projection flag also enables three
triangles, changing the word to 3. The linker tests the two bits
separately. Neither group consumes a blip sprite. The triangle size is
`(0x8000 - cameraDistance) >> 10` clamped to 2 through 8. The red byte
wraps before the green byte is computed as half its value.

## Overlay 2 bytes preserved before card writes

`packAccountRecord` (800E2AB4) leaves the checksum, name and slot mask
in place. It also preserves bytes +0x2BB through +0x2BF, +0x45F,
+0x465 through +0x467 and +0x47D through +0x47F. The backward clear
runs from +0x47C through +0x46C inclusive. The final three bytes
therefore still contribute to the account checksum.

`packSaveRecord` (800E2F44) replaces every byte after the checksum.
For each record the corresponding write step (800E5A28 or 800E5CA4)
starts with 0x41434533, XORs every 32-bit word after the first and
stores the result in the first word before opening the file. The
account calculation follows the slot and mask update.

## Object group release

At 8004BA7C the first active slot in definition order leads the group. Followers normally target that slot with action 3. The group breaks away if the low projectile target mask includes an active member or if the leader has tracking bit 0x20 set. Only the first tick requests steering 0x0C and action 0x17. A follower with flag 0x400000 releases the group and sets both requests to 0xFF.

With fewer than two active members, release clears the group active bit and all listed slots’ 0x100000 bits. Execution continues to the leader lookup. With no active members the previous leader slot remains in use. A missing leader state returns before the tick increment.

## Mission event interval timing

In scene state 4 with argument zero and display flag 0x20000000 clear, mission slots 0x0E and 0x35 use two signed halfwords at mission parameter offsets 0x20 and 0x22. At scene tick 60 the game clears event mask 0x02 and seeds the interval counter. The same update increments it to 150 frames before the first threshold on slot 0x0E and 120 before it on slot 0x35. Only the former lands on the script 0 equality that tick.

At the first threshold, script 1 runs before the counter resets and mask 0x02 is set. During countdown the timer shows the second threshold minus the counter. Slot 0x0E calls script 2 with 600 frames left. Slot 0x35 calls it at zero. On reaching the second threshold both reset the counter and clear the mask.

## Save details during a card write

`prepareSaveSlotWrite` reads the working account’s slot mask before packing the account. If the selected slot was empty, the menu keeps showing the no-data label during the write. An overwrite keeps the previous details visible. The same flag switches the occupancy check from the indexed account to the working copy.

## Menu choice pointer motion

All four pointers share the offsets of bank 0’s second motion record. The draw routine reads both offsets as signed halfwords. Each frame the selected pointer gains one unit of angular speed up to 128. The others slow by one. When a pointer slows from 6 to 5, the routine subtracts 32 from its angle before adding 5, for a net change of −27. On the next unselected frame the speed drops to zero.

## Player launch offsets

The player missile routines spend one round before building the launch pose.
An even remaining count selects the vector at effects offset 0x98 and an odd
count selects 0xA0. Gun particles use the single vector at 0x90. Both paths
rotate the local offset by the aircraft rotation, shift each result left by
four, then add the aircraft position. The pose keeps the aircraft rotation.

## Weapon selection during stage initialization

After resetting the effect pools, `initStageEffects` checks menu mode bit
`0x10`. If it is set, the first pad's held bits can override the weapon IDs.
Mission slots `0x0D`, `0x2A` and `0x38` skip the entire check.

The first eligible combination wins. Mask `0x1008` sets both IDs to 7, except
on slots `0x20`, `0x2F`, `0x35` and `0x37`, which continue to the next test.
Mask `0x4008` sets both to 10 and `0x8008` sets both to 5. The final mask
`0x2008` changes only the alternate ID to 9. These are bit tests, so holding
additional buttons does not prevent a match.

## Gradient sky edge selection

The fifth edge exists only when negated camera Y is strictly below the radius. At equality the builder returns four edges. The radius defaults to 0x6800. When effect bit 0 or environment flag 0x400 enables band 5, the builder normally uses the midpoint of the camera’s near and far depth cues.

Mission slot 6 keeps the fixed radius even with band 5 enabled. It raises both Y values of edge 4 by 0xC00 and draws visible band 4 with Gouraud shading after copying gradient color 5 into slot 4.

## Pause menu camera and HUD options

Counting from zero, row 1 toggles target tracking on destruction. Both primary and secondary objects check bit 0 of the display option at +0x39D before requesting the tracking camera. The object and hit source must also qualify.

Row 2 stores the opposite of HUD visibility at +0x39E. A nonzero value hides the HUD immediately. Both rows respond to left or right on the initial press and on directional repeats.

## Textured sky arc page selection

The arc reads two packed words from the record at scene +0x268. At record +4, the signed upper half gives the height before camera Y is subtracted. Bit 0 doubles the vertical half-span from 0xC00 to 0x1800 before scaling and changes the texture coordinates.

At +0x18 the low 24 bits supply the color. Any nonzero high byte selects texture page 0x59 instead of 0x39. Only the 0x59 path appends draw mode 0xE1000220 after the arc, and it skips that command when no quad was emitted.

## Throttle trail endpoint weights

When the byte at effect settings offset +0x0D is nonzero,
`drawThrottleTrails` uses the four corner vectors’ `pad` halfwords
as signed weights. Preserve them when copying the geometry.

Negative and positive filtered Z select corners 0 and 1 respectively.
Negative and positive filtered X select corners 3 and 2 respectively.
For each nonzero axis, the renderer multiplies its magnitude by the
selected weight, shifts the product right by 12 and adds it to the
second endpoint’s Y coordinate. It applies Z first, then X, before
interpolating between the endpoints with filtered throttle.

## Trail sprite noise selection

The sprite pass takes bits 3 through 10 of the control filter’s retail
address, subtracts twice the trail’s frame phase and wraps the index
modulo 256. The low seven bits of that noise sample reduce the initial
interpolation distance. Each history slot advances the index by two,
including slots with a clear bit. An active slot uses consecutive samples
for horizontal and vertical jitter. Substituting a host pointer can change
sprite placement even when the filter contents match.

## Movie input selection

Stage and menu playback check for input mode 1 when enabling the input display. The RGB24 sprite read checks the display mask and the input sprite stream ID independently of that mode. For example, menu stream record 8 has mode 2 and sprite stream ID 105. It fails the mode 1 check but can still request stream 105 when the mask allows it.

## Intro menu stream entry

The intro menu queues the address of its embedded track entry when resource 0x83D is available, group 2 is active and the stream queue is idle. The queue retains that address. Keep the entry alive through playback. The menu requests no fade or sector skip and supplies a null next link. The link occupies four bytes on the target.

## Scene draw scratch reuse

The two-axis part blend writes intermediate vertices starting at scratch offset 0x10. It passes the address of that slot and reads the vertices back for the blend against the base mesh. The final vertices go to the output cursor at offset 4.

Later, plain model projection writes screen coordinates starting at the same offset 0x10. The projected coordinates can overwrite the intermediate vertices once blending finishes. A host implementation that widens pointers needs to preserve the distinction between the output cursor and the inline temporary array.

## Picture layout and stream selection

Layout 11 enables stream requests while leaving text inactive. Layout 3 distinguishes two catalog variants. Variant 1 writes 0x4000 to menuGraphics[0x45] and leaves both gates off. Variant 2 initializes the text script and enables stream requests. Cancellation checks the stream gate and leaves it set.

## Reverb parameter cache

ACE3 stores the caller’s unscaled delay and feedback at offsets 8 and 12 of the reverb cache. In the full parameter record those words sit four bytes later because the record begins with a mask. The preset path clears both cached words before applying the selected updates. The short depth record ends before either parameter.

## Console ordering table and exit

The console links text and transition packets to slot 1 of the frame ordering table. The signed fade uses slot 0. Phase 11 returns the saved scene index with 0x60000000 set and skips the fade draw. The resident dispatcher selects the low byte and restarts that scene at step zero.

## Replay and menu transitions

At stream index zero, `beginMovieInputRead` increments the counter at
+0x3A4. A low pair of bits equal to 1 selects a movie. Otherwise it sets
`replayCycleMode` (+0x3A5) to 2 when both held bits in 0x300 are set
and to 1 otherwise. At scene exit, mode 1 or held bit 0x10 clears the
byte and requests the saved scene. Mode 2 without that bit returns
0x50000000 and leaves the cycle enabled. Mode 0 takes the ordinary
scene path.

`menuEntryMode` (+0x954) is a signed halfword shared across scenes.
The table shows the defaults before menu flags and record selection
override them. The viewer choice applies when menu bank 1 opens.

| Mode | Typical source | Debrief eligible | Menu bank | Initial viewer |
| --- | --- | --- | --- | --- |
| 0 | Startup or finished stage list | No | 0 | 1, map |
| 1 | Stage handoff | Yes | 1 | 5, picture list |
| 2 | Title exit or picture stream return | No | 1 | 7, stage pictures, or 5 for a resumed picture list |
| 3 | Mode 1 with flag `0x10` or save return case 3 | Yes | 0 | 8, records |

Before the general viewer overrides, mode 2 selects bank 5 only when
`0x40` is set and `0x80` is clear in `menuModeFlags`. Only mode 1 qualifies for the five-rank check. In `startMenuEntryTrail`,
modes 0 and 3 start the trail before a separate check for mode 2 or
flag 0x20. With that flag, modes 0 and 3 call the helper twice.
`advancePictureListAfterEffect` reads this halfword both as signed
for mode 1 and as unsigned for the range covering 2 and 3.

## Picture completion

The viewer and the resident movie player have separate decoder pointers.
`drawPagedTexture` reads the menu decoder at 80112E18 and adds 128 to
each texture V coordinate when its write page is zero. The calls to
`getMovieDisplayPage` at 800FD168 and 800FD360 discard their results.
Only 800FD2C4 uses the result to select a clear origin. It tests byte 2
through the resident pointer at 800BD048. Zero selects position 1 and
any other value selects position 0. That pointer can still point into
overlay instructions at 80104220.

The black clear at 800FD344 requires a latch already set at the step 2
check and an output completion byte of 1. Setting the latch after decode
jumps to the display update. If the request has already advanced to
step 3, the next poll advances to step 4. The following poll signals
success and arms the finish step. `beginPictureMovie` and
`finishPictureMovie` each clear both 192 × 128 rectangles at (832, 256)
and (832, 384).

`startPicturePresentation` clears the graphics word `pictureComplete`
(+0x128) on both request paths. The briefing page handlers check it
before restarting arrow ramps. Category 8 uses the last page and 11
the penultimate page. Reaching the limit with ramp 5 idle sets the
word to 1, as does `finishPictureMovie`. In `updatePictureDisplay`, text result
2 restores the arena cursor and sets the word to 1. An inactive script
or a completion value of 1 advances to step 12. The display context
uses the same offset for held buttons in a separate allocation.


## SDK command retries and callbacks

Both CD SYS objects attempt a command up to four times. Each attempt
temporarily clears the sync handler for the optional Nop and Setloc
commands. A failed Setloc consumes the attempt. The original handler is
back in place for the requested command and on final failure. CdControlF
uses mode 1 with a null result buffer. CdControlB also waits for CD_sync
and requires status 2.

The interrupt installer returns the previous handler. A stopped dispatcher
or an unchanged handler leaves the hardware mask alone. Otherwise it
temporarily clears the mask while updating the table, the software enable
bits and the relevant pad or counter settings, then restores the other bits.

The GPU rectangle diagnostic at 80125D2C and 800A81FC reads all four
coordinates after the first print callback. Level 1 reports a bad rectangle
only when its checks fail. Level 2 always prints the label and coordinates.

### SPU reverb mode and partial updates

`SpuSetReverbModeParam` takes a depth prefix. Delay and feedback updates
for modes 7 and 8 read the two extra words in `SpuReverbParam`. A zero
mask selects all fields. A mode write rejects an invalid index or an
allocated work area before mutating the SPU state. It mutes both depths,
applies the preset, optionally clears the work area for bit 8 of the
mode, writes the start register, then restores a previously enabled
reverb bit. Without a mode write, depth changes go directly to the SPU.
Delay and feedback select register masks `0x0c011c00` and `0x80`.

### LIBGTE packed scale

`ScaleMatrix` snapshots the three column factors and updates the nine
signed halfwords in place. The PSX discards HI before the arithmetic
12-bit shift. The final store covers all four bytes at offset 16,
including the matrix padding. The translation at offset 20 survives.

### ISO file lookup

Both copies of `CdSearchFile` refresh the path table when the lid count
changes. A leading backslash selects the root. The fixed component buffer
holds 32 bytes. Retail has no component length check and stops after
eight separators. The directory scan examines at most 64 cached names,
stopping at the first empty slot. On a match the caller gets a copy,
while the return value points into the cache. Later directory reads can
replace that record. Keep these lifetimes distinct in host code.

### Memory card formatting

The resident formatter at 800AD808 submits 15 directory frames (1–15),
20 replacement frames (16–35), then the MC header (0). It clears each
128-byte frame before filling it and stores the XOR of bytes 0–126 at
byte 127. Directory entries have status 0xA0, zero size and link 0xFFFF.
Replacement entries start with a word of all ones.

A submitted operation must return 1. The formatter then polls status bit
zero on the channel shifted right four. The header attempt test against
eight survives in the executable, but the first failure returns immediately.
The read of frame zero checks completion only. No header bytes are compared
before the final load request. Use simulated media for tests.

### Unsigned double-word division

The resident helper at 8009EA68 divides two unsigned 64-bit values.
It returns the quotient in v0/v1 and optionally stores the remainder
through the fifth argument word. The two division wrappers pass a null
pointer. A zero divisor takes the PSX divide check and breaks with code 7.

For a one-word divisor, each quotient word uses two base-65536 digits
with at most two downward corrections per digit. For a two-word divisor
the quotient fits one word. The normalized path compares the full product
of the estimate and the low divisor word against the residual numerator
before deciding whether to decrement the estimate. The multiply reads LO
before HI. GCC 2.6.3 and ASPSX 2.21 settings reproduce this object with
the documented register constraints. The match does not identify the
original compiler release.
