# Runtime notes for Japanese Rev 1

Addresses are scoped to a program. Overlays reuse the same RAM, so include the overlay number when looking up a symbol.

## Controller timeout

LIBPAD stores a counter sample and a timeout in two words. The serial I/O routines also write these words directly. Keep each program's pair independent.

| Program | setRC2wait | chkRC2wait | padRC2Start | padRC2Timeout |
| --- | --- | --- | --- | --- |
| Boot | 80136558 | 80136578 | 801CEDF8 | 801CEDFC |
| ACE3 | 8009E8F0 | 8009E910 | 800C7E98 | 800C7E9C |

The start value comes from the low 16 bits of root counter 2 at 1F801120. If a later sample is smaller, the check adds the target at 1F801128, substituting 65536 for zero. The function accounts for one wrap. With bit 9 clear in the mode register at 1F801124, it divides elapsed ticks by eight, rounding down. With the bit set, the counter already runs at the divided rate.

A port can test the boundary with a timeout of two. In full-rate mode, 15 elapsed ticks must return false and 16 true. With the divider enabled, a start of 65535 and a sample of 1 reach the same timeout when the target is zero. For a nonzero target of 100, a start of 99 and a sample of 1 also reach it. Preserve the comparison at equality.

## Overlay 3 image transfers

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
| anglePairs | 800B7104 | 4096 steps per turn | Signed sine and cosine scaled by 4096 |

The [generator](../scripts/angle_tables.py) computes the tables without reading a disc. For the first three, the last halfword repeats the endpoint. The positive peak of the large sine table reaches 16384 only within three samples of a quarter turn. Ordinary rounding would produce 51 additional full-scale entries across the table. The negative peak uses ordinary rounding. This reproduces the observed values. The original table generation method is unknown.

At 80030D54, `angleAtan2(y, x)` folds the input into an octant, uses integer division for the ratio, then restores the quadrant. It returns zero at the origin and wraps the negative x axis to -8192. At 80030EB8, `angleAsin` clamps the magnitude to 16384 and restores the sign.

For the packed table, the low halfword is sine and the high halfword is cosine. The symbol `anglePairCos` at 800B7106 points into the first pair. A host implementation should preserve the signed interpretation of each halfword and the low/high order of packed reads. At index 0 the packed value is 0x10000000 and at index 1024 it is 0x00001000.

## Resident display and text state

The display setup at 800257E8 uses the storage at 800BD0D0. Its three draw environments start at offsets 0, 5C and B8. The display environments start at 114, 128 and 13C. The final environment ends at 150. The region between control state and the frame pair includes fields whose meanings are still open.

The pointer at 800BCE58 selects the frame pair at offset 1D8. Each frame spans 1014 hex bytes. It has two environment pointers, three ordering table words and 1024 packet words. The second frame ends at offset 2200 where the shared game state begins. The scene pointer is set to offset 32CC.

- At 80026050, `beginGameFrame` toggles the frame index, resets three links with ClearOTagR and points the packet cursor just past them.
- At 800260C0, `presentGameFrame` installs both environments. Flag 4 suppresses DrawOTag. Counter updates still run.
- A host port needs to separate native pointer sizes from these PS1 offsets. Check alternating frame indices, the ordering table head at word 4 and the initial packet cursor at word 5.

The text queue at 800C04E8 holds up to 450 glyphs. Each queued character advances x by six. The next glyph after capacity is reached leaves x unchanged. Three palette choices supply the upper half of the packed UV and CLUT word. Emitting the sprites writes five words per glyph, appends a two-word draw mode command and clears the count. Check empty, full and one-over-capacity strings.

## Paired CD reads

At 8002AE0C, the loader divides the arena at 800C1408 into halves at 800C1408 and 800C3408. It calls the blocking read helper at 8002AD90 for four 2048-byte sectors per half. Check that the second read preserves the first half and ends immediately before 800C5408.

## Overlay 2 draw scripts

The resident function `relocateOffsetList` at 80027338 reads a halfword count, skips the first word and visits that many 32-bit entries. It adds the list base to entries whose high bit is clear. Already relocated PS1 RAM addresses have the high bit set. It returns the address of the first entry.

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

For each embedded list the script lengths in commands are 215, 27, 6, 18, 12, 61, 43 and 43. The eighth terminator ends 10596 bytes from the list base. The next 12 bytes are zero. Their ownership is uncertain. Check the final terminator and each offset before decoding a list from an external disc.

## Boot sound banks

The boot program tracks 16 VAB slots. The byte states at `0x801CEBF8` are
free (0), ready (1) and pending (2). The body sizes at `0x801CEC10` and SPU
addresses at `0x801CEC58` are parallel arrays of 32-bit words. The count at
`0x801CEC50` is a halfword. Keep the gaps between these objects independent.

The normal opener supplies an allocation callback. The sticky opener uses
a caller-supplied SPU address. For a pending slot, `SsVabTransBody` selects
the transfer address, calls `SpuWrite` and marks the bank ready. A ready
slot alone does not prove the hardware transfer has completed. Test the
transfer status separately. A host implementation should reject indices
outside 0–15 before indexing. Retail rejects 16 in `SsVabClose` but allows
it through the initial check in `SsVabTransBody`.

The SPU register code uses a biased base at `0x801CEC20`. Halfword indices
`0xCA` through `0xCD` address `0x801CEDB4` through `0x801CEDBA`. Host code
should use the effective register addresses without indexing past the
bank size array.
