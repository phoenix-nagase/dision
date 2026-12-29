# Scene loading and the account menu in jpn1

## Scene changes and two independent reads

The account menu is scene **4** in overlay 1. Scene **3** uses overlay 2.
Both images occupy the same slot at `0x800CBFE8`. In the resident frame
loop, `dispatchSceneStep` (0x80026350) runs before `pumpStreamQueue`
(0x8002C4DC). A completion during that pump can first affect the next
scene dispatch.

| Wait word | Set to 1 | Cleared | Tested |
| --- | --- | --- | --- |
| `overlayReadPending` at 0x800BD0C8 | `beginOverlayLoad` (0x8009B6B8) before queuing the overlay ID | `clearOverlayReadPending` (0x8009B6AC) | `pollOverlayLoad` (0x8009B7CC) waits for zero |
| `assetReadPending` at game state +0x44 | The account menu and overlay 2 resource loaders before submitting a file list | Display initialization (0x800257E8) and `clearAssetReadPending` (0x8009B904) | Overlay 1 waits for zero. Some overlay 2 steps wait only while the value is 1. |

Both are 32-bit signed words. In the normal display allocation the second
is at 0x800BF314. The value at 0x800BCE60 is a pointer to the game state.
The two reads share the stream queue, but clearing either word leaves the
other unchanged. Neither callback checks the result.

An overlay request returns `0x04000000` to advance to polling. The
poll can update the progress display while the active stream ID matches
the requested overlay. A matching ID or a full progress bar cannot release
the wait. Once the word clears, the poll returns `0x02000000` and the
dispatcher records the loaded overlay and resets the step to zero.

For an opcode 2 read, `recordStreamReadResult` records the result and
sets the completion indicator. On `-2`, `stepStreamRead` returns the
command to submission without invoking the final callback. For any
other completed result it clears the active ID to `-1`. Then
`dispatchStreamCommand` calls the completion function before the
queue advances. A cleared word alone proves no particular result code.

## Finding the Japanese panel code

Both Japanese builds use these [overlay 2 sources](../src/ovl2). The table
follows the linked order from `handlePanelMenuInput` to the end of the save
menu. These boundaries group related behavior for maintenance. The original
object boundaries are uncertain because the game code has no padding.

| Files | Responsibility |
| --- | --- |
| `panel_choices.c` | Panel navigation and three-way prompts |
| `control_pages.c`, `control_bindings.c`, `control_calibration.c` | Controller pages, button and axis assignment, calibration |
| `panel_options.c`, `audio_meter.c`, `panel_flow.c` | Settings, results, sound meter, panel entry and reload |
| `draw_scripts.c`, `menu_grid.c` | Draw slots, ramps, command handlers, grid and dispatch table |
| `account_records.c`, `card_io.c` | Card events, packed records, port polling, directory scans and transfers |
| `menu_viewer.c` | TIM capture, stage handoff and picture viewer |
| `save_menu.c` | Save prompts, card and account selection, read and write screens |

The [shared panel header](../include/ovl2/panel.h) checks the grid layout.
The two pressings have different code addresses and read-only data sizes.
Use each release's own overlay map when looking up a function or caption.

## Account resources and logout

Overlay 1 starts with the four handlers at 0x800DCB00.
`beginAccountMenuLoad` (0x800CCE98) requests file 0x70. The slot at
`displayScene` +0x60 changes from file ID to destination address as
`enqueueStreamReadList` queues the read. The menu countdown at +0x48
starts at 120.

`pollAccountMenuLoad` (0x800CD07C) decrements this signed countdown on
every call, even while the read is pending. Once the read has completed,
the normal path immediately calls `installAccountMenuAssets` (0x800CCFA4).
When mask 2 at game state +0x96C is set, the logout screen also requires
input mask 0x10 at +0x12C or a **negative** countdown. Without input, the
first eligible call is 121 if the read is already complete. A long read
can exhaust the countdown before the data arrives. The installer clears
mask 2 and advances to the next scene step.

## Overlay 1 account selection and drawing

The menu pointer at `titleMenuState` selects two pairs of signed 16-bit
indices. `group` and `groupStep` are at +0x0C and +0x0E.
`page` and `pageStep` are at +0x4C and +0x4E. Some increments
use an unsigned halfword view of the same step. The draw context has
a different layout.

Scene 4 calls `updateMenuScene` at 800CC764. Each update polls the cards when menu +0x18 is set, submits the current scripts, then calls one handler if the group has a table. Group 3 step 1 at 800D181C calls one page handler. A change to `page`, `pageStep`, `group` or `groupStep` takes effect on the next dispatch.

The unsigned bytes `cardPort` at menu +0x5A and `accountSlot` at +0x5D range from 0 to 1 and 0 to 2 respectively. On group 3 page 0x10, 800D0E54 tests the port first. Status 2 or 6 returns to page 9 before any input. Otherwise the handler applies repeat input 0x02 then 0x01 to move forward then back. A new press of 0x40 accepts the resulting row and takes priority over cancel (0x20).

A vacant slot goes to page 0x12. An occupied slot goes to page 0x11, where 0x40 confirms the overwrite and 0x20 returns to selection. Cancel from selection returns to page 0x0B. Each change here resets `pageStep` to zero. Group 4 page 7 instead uses 0x10 and requires an occupied account.

The draw context at `menuDrawContext` has its own page mask at +0x1C. `drawActiveMenuPages` (800DC7AC) snapshots the mask and visits set bits from low to high. A callback that changes the live mask cannot alter the remaining pages in that pass. Selection sets mask 0x100056 and the overwrite prompt sets 0x200056. The write begins with the previous mask. The pointer at draw +0x4C supplies condition bytes. A command with condition index zero bypasses the comparison. Selection sets condition 6, 7 or 8 to zero for the chosen row and the other two to one.

After page dispatch, 800DC098 can replace conditions 2 and 4 according to the first and third rows. Group 3 then writes difficulty to condition 3. On the vacant path, menu +0xD2 becomes 1 so the list clears the selected bit in its local copy of the occupancy mask. This keeps the row visually empty even after the index changes in memory. The next script submission sees these final conditions.

## Overlay 1 account writes

Group 3 page 0x12 uses `cardWriteSteps` at 800DD574.

| Step | Handler | Result |
| --- | --- | --- |
| 0 | 800D12A4 | Take the save ID from context +0x20, copy the working name and enter step 1. |
| 1 | 800D1300 | Write the index at file offset 0x280. Success copies the name again, packs the working account and enters step 2. Failure sets mask 0x20016 and enters step 3. |
| 2 | 800D13B8 | Write the working account at 0x300 + 0x480 × `accountSlot`. Success resets menu records and enters step 4 with 120 in the signed counter at +0x88. Failure sets mask 0x20056 and enters step 3. |
| 3 | 800D1488 | Port status 2 or 6 returns to page 9. Otherwise 0x10 resets menu records and proceeds to page 0x13 without another write. If 0x10 is clear, 0x20 returns to page 0x0B. |
| 4 | 800D1554 | Proceed to page 0x13 on a negative counter or either bit in 0x30. The test precedes the decrement, so without input the change takes 122 calls. |

The writers at 800D6F04 and 800D713C return 0 while waiting or retrying, 1 on success and −1 on exhaustion. Both wait for the two port polling steps to stop. While the event poll at 800D3EA8 returns −1, the writer keeps the descriptor open. Any event closes it. Event 0 means success. Events 1 through 3 and failed opens count as failures. The writers ignore the immediate write result.

A fresh count allows three retries. A successful index write and the port reset both preserve the retry count. A previous account read can also leave failures outstanding. On page 0x12 each new index attempt sets the occupied bit and increments the word at index +0x0C before opening the file. A pending poll does neither. The account writer receives 6 as its third argument, clearing the working record's selected game and game mask at +0x14 and +0x16. There is no rollback of the index if the account write fails.

## Overlay 1 disc check and scene exit

Page 0x13 sets context +0x38C to 1. At 800D1618, resident disc status 0 waits, 1 or 3 selects group 6 step 0, and 2, 4 or −1 requests a disc check. The prompt at 800D16D4 sets mask 0x400036 and waits for a separate phase query at 8002B528 to return 3. Then 800D1738 waits for phase 1 before returning to the status check. These phases do not report card completion.

Group 6 step 0 at 800D75E4 clears menu +0x48 and +0x10, then advances to step 1. At 800D7600 the menu requests a stop and waits for both port steps to reach zero. It closes the card events, clears menu +0x18 and sets +0x58.

In the same update, 800CC764 sets `menuEntryMode` (+0x954) to zero if the word at context +0x96C has mask 0x10 set, otherwise to 2. It sets mask 0x04 in the display flags and returns 0x60000003 for scene 3. The earlier test for menu +0x78 above 600 takes priority and returns 0x60000005 for scene 5. With neither exit the result is zero.
