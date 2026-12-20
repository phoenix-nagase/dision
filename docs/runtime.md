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
