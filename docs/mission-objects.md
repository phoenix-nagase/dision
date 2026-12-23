# Primary mission objects in jpn1

Stage 3 slots 12–14 can enter the draw list and remain stationary. The
primary update loop decides whether to move them each frame. The secondary
pass at `800517F4` handles slots 32–63.

## Entry events

During stage setup, `80038B2C` calls `initMissionObjects`. For each primary
slot, `8004D4D0` binds the eight step IDs from record +0x24 and selects
the first. Through `80038A6C`, `8004D84C` initializes slots 2 through
`primaryCount - 1` with object bit `0x4000` (present), pose, HP, forward
speed and controller state. World velocity starts at zero.

On entry to mode 2, `80032080` calls `80031E64` with the new scene argument.
It runs the entry script before `80038C28` calls `80053DA0`, `8004DB40`
(primary events), `8004E620` (secondary events) and `80030464` in order.
For each present primary slot 2–31 with positive HP, `8004DB40` compares
two bytes independently. Each can equal `b = objectEventMasks[argument]`
or `b & 0xF0`.

1. A match at +0x1D calls `8004E0FC` to set object bit `0x10000`. The
   primary draw list at `80067144` requires both bits in `0x14000`.
2. A match at +0x1E calls `8004E124` to set bit 0 (active) in the separate
   status word `D_800C6FD0[i]` and apply record and kind flags. This includes
   status `0x10` when kind byte +0xA is zero.

Stage 3 argument 3 selects `0x31`. Both event bytes for slots 12–14 are
`0x30`. Their kind leaves status `0x10` clear. It sets object bit `0x200`
because the signed halfword at kind +0xC is not −1. Neither call sets
object bit `0x8000`.

## Frame order and movement

`80033EF0` runs `800339E0` with callback `80032F3C` before
`updateSceneTransition`. Entry events at the end of this frame can first
affect the next primary pass. When display bit `0x20000000` is clear,
the callback runs hit and link processing at `80045898` before
`updatePrimaryObjects` (`80038A3C`). The primary pass has three stages.

1. `updateLinkedObjectFlags` (`80038100`) clears object bit `0x8000` for
   slots 2–31. To regain it a slot must be present with status `0x400000`
   clear. If active, it needs at least one of the following.
   - Status `0x10` or range flag `D_800C6ED0[i]->f0 & 0x80`
   - HP at or below zero or controller byte +0x60 equal to zero
   - A nonempty child link (`objectLinks[i].c` or `.d` other than `0xFF`)
     to an object with bit `0x40`

   If inactive, status `0x2` enables the update instead.
2. `updatePrimaryObjectBehavior` (`8003809C`) clears bit 0 of
   `D_800C6EA0.f2C` and calls `handlePrimaryObjectHpDepletion` (`80046600`).
   This checks active slots with nonpositive HP even when object bit
   `0x8000` is clear. Status `0x80000` restores HP. Otherwise
   `markObjectDying` (`800382D4`) clears active and sets status `0x2`
   after the debrief event.

   Next come `updateObjectSteps`, `dispatchObjectTasks` (`800469EC`),
   `dispatchObjectActions` (`80046DFC`) and `updateObjectSteering`
   (`8004701C`), then `8004833C` and `80049438`. Step advancement and
   each dispatch require both object bits in `0xC000`. Group and link
   processing after advancement has separate tests. An enabled link
   sets destination status `0x400000` at `8004BE34` without clearing
   object bit `0x8000`. This can block the next pass while the current
   one continues.

   Action, steering, turn and speed each skip slots whose task is still
   6 at that point. Status `0x2` takes priority in task dispatch and
   changes task 6 to 0 before action 12 runs. A path terminator at
   `80051010` changes task 6 to `0xFF`. The turn and speed loops run
   separately after steering and recheck both object bits.
3. `applyPrimaryObjectMotion` (`800383AC`) rechecks `0xC000` regardless
   of task. Steering can clear eligibility through `80038320`. For an
   eligible slot, bit `0x800000` at object +0x54 applies the turn at
   +0x30 to the angles at +0x18. Bits `0x400000` and `0x200000` rotate
   local motion (+0x20) into velocity (+0x38) using +0x30 and +0x18
   respectively. If both are set, the second write wins. Bit `0x80000000`
   adds velocity to position at +8, including velocity supplied by a
   live task 6 path. The low 24 bits of +0x54 are then cleared.

After the secondary pass, `8004658C` calls `8004BED4` then `80045240`.
The latter starts with `updateTargetRanges`. For present primaries without
status `0x400000`, it clears the range flags and sets range bit `0x80`
only on a refreshed distance **below** `0x84D0`. A previous distance above
that threshold requires the slot and scene clock to agree modulo 16,
or modulo 64 for the sentinel `0x100000`. Equality gets a full check.
This result feeds the next update. Object bit `0x80` is a separate team bit.

## Action and steering transitions

The request fields in `Unk800BCEC0` retain their values between updates.
Several writers can replace a request before the slot runs. Action dispatch
comes first, so it can select steering for the same update.

| State | Action | Steering |
| --- | --- | --- |
| Current ID | +0x3C `currentActionId` | +0x62 `currentSteeringId` |
| Request | +0x3D `requestedActionId` | +0x63 `requestedSteeringId` |
| Handler phase | +0x3E `actionPhase` | +0x64 `steeringPhase` |
| Signed counter | +0x40 `actionCounter` | +0x66 `steeringTicks` |

On a change of ID, both dispatchers copy the request and clear the
corresponding phase. Action handlers manage their own counter and can
count up or down. Steering clears its counter, controller bit `0x400000`
and the object's turn vector before running the new handler. It then
increments the counter once per eligible dispatch, even for `0xFF`.

The timing of `0xFF` matters. If it arrives before dispatch and changes
the ID, the entry reset applies. If a handler writes it during dispatch,
the dispatcher sets the current ID to `0xFF` and marks completion without
resetting that phase. Steering also clears the turn vector on completion.

## Pursuit and action priority

For the ordinary task path, `dispatchObjectTasks` checks mission bounds
(action 11), vertical limits (10), a threat bit for the slot (7) and a
player range flag (5), in that order. At each check, an action already
running keeps its place ahead of lower priorities. Action 10 requests
steering 30 on entry and checks steering completion only on later calls.

Action 5 samples player Y on entry. It then updates X and Z from player
position and velocity and clamps the goal. Phase 1 advances when the
decremented counter equals zero. For example, halving an initial 1 at
difficulty 2 gives 0, then the first decrement gives −1 and the phase
continues. Action 7 tests for a nonpositive counter instead. It can still
write a steering request on the call that ends the action.

Pursuit uses three separate controller bytes.
The step supplies +0x1F and the action uses +0x3F. After movement,
`800455B8` samples distance at +0xA0 to the slot at +0x60 if set.

- The default task path can leave a fixed point to pursue a chosen
  parent. Task 2 first tries to link to the step slot. Tasks 2 and 4
  can fall back to action 2, which transforms an offset from that slot.
  Repeating the request updates +0x3F without drawing a new offset.
- Tasks 9 and 10 copy a live step target to both +0x3F and +0x60 without
  attaching a link. When the nonzero counter at +0x38 equals the signed
  limit at rule +0x14, they request action 0 with the player's position.

The task requests action 4 from action 1 below the threshold at weapon
record +8. It requests 1 from 4 above that threshold. Equality leaves
the pending request untouched. Before clamping, action 1 adds target
velocity to target position and action 4 uses position alone.

## Step parameters

`8004D84C` and `advanceObjectStep` copy these fields from the 32-byte
`Unk800BCF48` step into `Unk800BCEC0`. The table index stays in the step.

| Offset | Field | Controller offset and use |
| --- | --- | --- |
| +0 | `task` | +0x1C selects the task. `0xFF` requests advancement. |
| +1 | `targetSlot` | +0x1F selects a target object for tasks 2, 4, 9 and 10. |
| +2 | `tableIndex` | Task 5 indexes `objectSteps`, task 6 indexes `objectPaths`. |
| +8 | `targetPoint` | +0x20 supplies the fixed center for point tests. |
| +0x18 | `outerHalfWidth` | +0x30 bounds the first X/Z test in `8004781C`. |
| +0x1C | `innerHalfWidth` | +0x34 bounds the second X/Z test. |

Both tests include the boundary. For the four slot-based tasks the center
is the target position and the second test also requires a Y difference
within ±`0x800000`.

In archive entry 8, stage 3 slots 12–14 select step ID 5. That step
has task 5 and table index 0. The sampled slots stayed stationary.
The following path is predicted from the code for an eligible slot with
status `0x2` clear. Task 5 clears status `0x100000` and calls `80050DE8`.
On first dispatch it loads row zero through `80050FA8` and returns
before assigning action 13. For these slots the row selects steering 0
(`80049E28`, level roll then pitch) and speed mode 0 (cruise).
The row has no distance or timer condition. Later dispatches require
controller flag `0x400000` to advance to the terminator. This flag is
independent of the same bit in the slot status word.


## Object links after movement

The assembly routine at `8004BED4` runs before the range refresh. It
examines the byte count at `800BCEF1` and bit zero of each word in
the link state array at `800BCF18`. Each enabled link uses a 20-byte
record from the array at `800BCF0C`. The first halfword selects the
operation. The next two bytes index the source and destination through
the object pointer table at `800BCE5C`. A local offset follows.

| Kind | Writes to the destination |
| --- | --- |
| 3 | Copy X and Z, set Y to `-0x42000 - source Y`, negate pitch, copy yaw and set roll to `0x2000 - source roll`. Clear bit 0x10000 if clear on the source. Source index zero also clears byte +4 and sets bit zero at +5. |
| 4 | Transform the local offset. Copy pitch, yaw and the vector at +0x38, add 0x1FFF to the source roll and clear bit 31 at +0x54. |
| 5 | Position relative to the source angles, copy orientation and mirror bit 3 at +5. The yaw difference modulo 0x4000 toggles link state bit 0x10 when it falls in 0x1C01 through 0x23FF inclusive. |
| 6 | Transform the offset, copy orientation and replace roll with `(scene tick & 63) << 8`. |
| Other | Transform the offset and copy orientation. |

Kind 5 can additionally call `80068800` when bit 0x4000 at
`D_800BD094` +0x10 is set. Check the enabled link records before
attributing a position change to this pass.
