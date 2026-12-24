# Mission results and account records in jpn1

## Overlay 2 result routing and option flags

At 800F60F0 the menu remaps replay mission IDs 54 and 58 to 34 and 39, and route IDs 56 and 57 to 42 and 37. `tallyMissionResults` at 800F5CA4 indexes the records by replay mission. It passes the stage at context +0x38C to `markStageEntries` and `markStageOptions`. On the usual mode 1 path the menu first copies the route to +0x38C. Mode 3 uses stage 59. Flag 0x10 at +0x96C changes mode 1 to mode 3.

Mode 1 has an earlier path for missions 18, 34, 39, 48 and 53. It sets flag 8, tallies with the existing stage and returns before copying the route. Before the tally, 800F5B04 checks that each of those five IDs either matches the current replay mission or has a nonzero best rank in any of the four rows. Passing toggles flag 0x20 and selects menu state 3 instead of 2 when the flag was already set. The tally runs even if the check fails.

`markStageOptions` at 800FEC84 uses row zero for unsigned stage indices of 60 or more. For each counted entry from 1 through 36 it marks list A options at +0x9B4 and list B options at +0x9BA. Stage 13 also marks +0x9C2. Stages 14, 28, 29, 43 and 44 also mark +0x9C1. Existing marks persist. Across all 60 rows these writes reach 12 of the 16 bytes. The results list counts bytes equal to one and displays a fixed denominator of 13.

`initResultsList` takes nonzero last ranks from missions 0 through 58, then appends and selects the current stage even if it already appears. Both results navigation and record page rows call `uploadMenuTimAt` at 800ED000. It reserves 0x9000 bytes even for a raw TIM, expands a ULZ source into that space when the signature matches, and waits for drawing to finish before rewinding the arena. The last two arguments position the palette.

## Overlay 2 account and game saves

`packAccountRecord` at 800E2AB4 updates the 0x480-byte working account while preserving the name and occupied-slot mask. `unpackAccountRecord` at 800E30F4 restores the name, settings and shared progress. The two cumulative counters at account offsets 0x2C0 and 0x2C2 reload as signed halfwords. The selected slot at +0x14 supplies a byte to both the caller and the game state.

On save page 15, `stepAccountWrite` at 800E5A28 writes the account first. Slots 0 through 5 extend the stored mask with the chosen bit. Slot 6 clears both selection and mask. Page 12 passes −1 to keep both fields. A pending event leaves the handle open. Failed opens and error events share a retry count. Three retries are allowed from a fresh count.

Only after account success does page 15 call `packSaveRecord` at 800E2F44. It keeps the low byte of each per-mission counter and clears the last 100 bytes of the 0x180-byte record. The next step writes that record separately. `unpackSaveRecord` at 800E36E0 widens those counters as unsigned bytes and takes the slot from its argument. Check the slot against the six available records before indexing.

## Overlay 2 menu texture uploads

`uploadMenuTimAt` (800ED000) reserves 0x9000 bytes even for an
uncompressed TIM. The first word 0x1A7A6C55 selects decompression into
that temporary buffer. Otherwise the upload reads the original address.
Both paths wait for `DrawSync(0)` before releasing the buffer. Preserve
the source lifetime across an asynchronous upload.
