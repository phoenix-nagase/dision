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
   status word `objectSlotFlags[i]` and apply record and kind flags. This includes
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
   - Status `0x10` or range flag `objectSlotState[i]->trackingFlags & 0x80`
   - HP at or below zero or controller byte +0x60 equal to zero
   - A nonempty child link (`objectLinks[i].c` or `.d` other than `0xFF`)
     to an object with bit `0x40`

   If inactive, status `0x2` enables the update instead.
2. `updatePrimaryObjectBehavior` (`8003809C`) clears bit 0 of
   `objectViewState.warningFlags` and calls `handlePrimaryObjectHpDepletion` (`80046600`).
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

The request fields in `ObjectController` retain their values between updates.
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
`MissionObjectStep` step into `ObjectController`. The table index stays in the step.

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

`applyMissionObjectLinks` at `8004BED4` runs before the range refresh. It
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

### Kind 5 link placement and missile target

At `8004BED4`, kind 5 ignores the link record’s local offset. It compares
destination yaw with source yaw before copying the rotation. The updated
link bit `0x10` selects the heading for this same pass. Start with source
yaw plus `0x1000`, add `0x2000` if the bit is set and wrap to 14 bits.
With that heading H and source pitch P, the signed sine table and its
quarter-turn cosine give these offsets in stored position units.

- X adds `(sin(H) * cos(P)) >> 9`.
- Y adds `sin(P) * 32`.
- Z adds `(cos(H) * cos(P)) >> 9`.

The right shifts are arithmetic. If bit `0x4000` at offset +0x10 in `playerFlightState` is set, `spawnPresetMissile` receives the source flags, the updated
destination position, the source velocity, a target argument and `0x102`.
A byte of `0xFF` at offset +0x12 in `sharedHudState` supplies target argument −1.
Otherwise the byte at +0x0E selects the object whose flags supply that
argument. Allocation can fail after the link writes have taken effect.

## Steering from sampled and live goals

`updateObjectSteering` (`8004701C`) selects a handler each tick. A new
action can change the handler while steering stays at 4. Only a change
of steering ID triggers the dispatcher's entry reset.
The object turn at +0x30 is cleared on entry and completion, but the
remaining turn at controller +0x80 can carry over. The later turn pass
at `80044A6C` can therefore supply a new turn in the same frame.

Actions 2 and 3 transform an offset into a fresh goal but select steering
using the previously sampled distance at +0x88. At `0x2000` both request
4. Below it, action 2 requests 0 and sets status `0x20` itself. Mode 0
runs `stepLevelAndHold` (`80049E28`), which requests roll correction before
pitch correction and then holds. Action 3 instead requests 7. After an
entry tick, `stepFormationAlignment` (`8004986C`) reads the target's live
angles and moves toward the goal position. It divides wrapped angle
differences by four, treating an exact half turn as positive. Position
differences use an arithmetic right shift by eight. A difference of −1
therefore moves position by −1 but leaves an angle unchanged.

Modes 4 through 7 set status `0x20`. After movement, `800455B8` consumes
that bit to refresh goal distance, local displacement and angular error
at +0x88, +0x8C and +0x9C. Mode 4 normally uses `steerToSampledGoal`
(`8004960C`) for action 3 or a nonzero rule byte at +0. It passes the
existing displacement and angle to `80044188` immediately. Mode 5 uses
`stepPointSteering` (`80049A1C`) for profile kinds other than 1 and 3.
It waits one tick before repeatedly using that sample.

Mode 4 selects `stepAimThenAdjustHeight` (`8004966C`) when the action
differs from 3 and the rule byte is zero. Missions `0x20`, `0x2F` and
`0x35` bypass that action and rule test. The handler compares the object’s Y position (+0x0C)
with the bearing of the goal X and Z shifted right by 12. An
absolute difference above `0x400` selects a horizontal aim at the
object's current Y. Both pitch and yaw magnitudes must be below 16
to advance. A signed angular error below `0x80` leaves the rotation
output unwritten, so this test can depend on earlier scratch values.
After leveling, a Y gap of at most `0x7FFFF` selects phase 4, which
requests `0xFF` on the next tick.

Profile kind 1 takes precedence over those choices in modes 4 and 5.
It uses `stepBankedGoalTracking` (`80049AF8`), as does mode 6. The cycle
levels, turns toward the goal in X/Z, levels again and adjusts pitch.
A Y gap of at most `0x3FFFF` restarts the cycle. Phase 4 can finish after
leveling, but the cycle never selects it. Likewise, modes 0 and 7 and
the ordinary mode 5 handler stay in phase 1 on their own.

## Maneuver requests and completion

Modes 10 through 17 request `0xFF` one tick after the last required
test passes. Modes 10 and 11 level first. `stepFullPitchTurn` (`8004A2D8`) requests
`0x4000` of pitch and `stepHalfPitchTurn` (`8004A394`) requests `0x2000`.
Both wait for the remaining pitch to reach zero. Only mode 11 requires
another leveling pass. Mode 12, `stepRollAndPitch` (`8004A678`), runs
roll before pitch when the rule byte is below 2 or on missions `0x20`,
`0x2F` and `0x35`. Otherwise it copies all three requested angles at
once. Only roll and pitch must reach zero.

Modes 13 and 14 use `stepPositionBasedRoll` (`8004A474`) and
`stepRollWithLocalYSpeed` (`8004A56C`). Positive Z selects `-0x4000`
minus current roll and negative Z selects `0x4000` minus current roll.
At Z zero, odd X selects `-0x4000` and even X selects `0x4000` without
subtracting roll. Mode 14 sets local Y speed to `-0x15000` while rolling
and clears it on the zero test. Both modes test the roll remainder
on the entry tick.

Modes 15 through 17 share `stepPitchAndSpeedRecovery` (`8004A7E8`).
Once level, it zeros local motion and selects speed mode 9, leaving
world velocity intact. After the roll, each pitch step halves only the
world X and Z components whose magnitudes exceed `0xA000`. Recovery
selects speed mode 10 and checks forward speed against profile +0xC.
A zero goal Y angle also requires level roll and pitch after that tick's
pitch adjustment. Mode 50, `stepMotionReset` (`8004A018`), clears both
motion vectors and the remaining turn once, then holds in phase 1.

Mode 30, `stepVerticalLimitRecovery` (`8004AFAC`), levels roll and pitch
directly before checking Y against the inclusive rule bounds at +4 and
+8. Outside the interval it aims toward the opposite bound. Reaching
either boundary suffices. Mode 31, `stepMissionBoundaryTurn`
(`8004B108`), uses position X and Z shifted right by 12. Missions
`0x20`, `0x2F` and `0x35` add `0xE000` to X and `0x2000` to Z before
computing the bearing. Subtract yaw and half a turn, then wrap to
−`0x2000` through `0x1FFF`. The signed turn selects the bank, then becomes
the pitch request once roll reaches zero. Speed mode returns from 2 to
0 when the pitch remainder clears. Both handlers request `0xFF` on the
tick after reaching their final phase.

## Initial range and steering samples

On the setup path through `80032754`, `initPrimaryObjectSlots` (`8004D84C`)
measures each configured primary object from slot 2 onward against the
still zeroed position of slot 0. The caller assigns slot 0 a position
after this loop. A far object can retain this initial range until its
scheduled check in `updateTargetRanges`. Presence, draw membership and
controller activation have separate gates.

The initial step point goes to controller +0x20. Setup clears the
remaining turn at +0x80 but leaves the steering goal at +0x68 and its
distance, local displacement and angle at +0x88, +0x8C and +0x9C
untouched. When a refresh runs, `getLocalPositionDelta` (`80044F94`)
subtracts the origin from the target **before** shifting each difference
right by 12. It rotates the result into the origin's frame using the
angles stored 16 bytes after the origin.

`requestLocalGoalTurn` (`80044188`) leaves both the output and pending
turn alone for signed angular errors below `0x80`. Through `0x2FF` it
requests the opposite of the current roll. From `0x300` through
`0x1FFE` it derives roll from local X and negated Y. At `0x1FFF`
and above it requests zero roll. Each accepted sample writes all three
output angles. The pending turn always receives roll. Pitch follows
when the roll magnitude is below 128, and yaw follows when the pitch
magnitude is also below 128. Skipped components keep their previous values.

## Turn requests and forward speed

`requestObjectLeveling` (`80044034`) leaves pending pitch alone while
roll is nonzero. `stepDirectLeveling` (`8004409C`) clears all three
requests and adjusts the orientation itself. `requestPitchForHeight`
(`80044360`) first requests level roll. Once level, it limits the goal
pitch, raises a nonzero magnitude below eight to eight, then subtracts
current pitch. `stepBankedHeading` (`80044474`) changes yaw immediately.
Its minimum step takes the sign of the step derived from current roll.
A zero step takes the positive minimum even for a negative bearing error.
Only a strictly larger step magnitude causes replacement by the limited
error.

`applyPendingObjectTurn` (`80044A6C`) subtracts each nonzero step from
the remaining turn. It writes the results of `updateObjectPitchRate`
(`80044884`) and `updateObjectYawRate` (`800449DC`) to the corresponding
turn components at object +0x30 only for nonzero steps. Either write
sets motion bit `0x800000`, so an older value on the other axis can
still be applied. `updateObjectRollRate` (`8004470C`) supplies a step
added directly to roll. `foldObjectAngles` (`8004463C`) then reflects
pitch beyond ±`0x1000` and adds a half turn to yaw and roll on reflection.
It corrects each of yaw and roll by at most one full turn.

`updateObjectForwardSpeed` (`80044C28`) uses the speed mode at
controller +0x61. Modes 5 and 7 use the target's current forward speed,
or the middle speed from `8006EC70` at the object's Y for target slot
zero. They add the sampled goal distance for nonnegative local Z and
subtract it otherwise. The adjustment scales by eight only above
`0x4000`. Mode 6 uses the target's speed even for slot zero when local
Z is nonnegative and returns to cruise for negative Z.

The controller moves its signed acceleration toward the speed error in
fixed steps. It clamps acceleration and then the resulting forward
speed, so it can pass the requested speed. Mode 9 preserves both values
and skips setting motion bit `0x200000`. Mode 10 targets the profile
minimum while allowing speed as low as zero.

## Pursuit links and target loss

After hit processing, `reconcileObjectLinks` (`80046030`) marks active
slots 2–63 with `0xFF`. When a marked slot loses status bit 0,
`clearObjectSlotLinks` (`8004651C`) clears its marker, disconnects both
children and detaches it from its parent. If the player and another
slot target each other, reconciliation drops the other slot's link
to the player and keeps the player's choice.

`detachObjectLink` (`800464B0`) clears the slot's parent and the first
matching child entry on that parent. It always returns `0xFF`. After
ordinary pursuit selection, `dispatchObjectTasks` detaches when signed
controller +0xB6 exceeds rule +0x14. An inactive nonzero target or
missing parent clears only +0x60. These checks preserve the pending
action and action target. They are skipped if the task ID is still
9 or 10 after the handler returns.

## Task and mission limits

Before checking for an ongoing action 11, `updateTaskBoundsFlags`
(`8004781C`) sets controller bits `0x1000000` and `0x2000000` and
clears each independently inside the outer and inner step bounds,
respectively. Default pursuit uses the inner test to start a search
and the outer test to retain pursuit in actions 1 and 4.

`checkMissionBoundary` (`800476F0`) returns 2 outside the current X/Z
rectangle. Otherwise it adds 256 times velocity to position and returns
1 if projected X/Z leaves the rectangle. Projected Y also gives 1
outside `-0xEA60000` through `0x3A98000` in mission `0x2A`, or above
`-0x300000` in mission `0x3A`. Equality is inside. Either nonzero result
requests action 11. The player's panel check accepts only 1 and excludes
missions `0x20`, `0x2F` and `0x35`.

`checkObjectCeilingApproach` (`800475B0`) returns 2 for Y below rule +4,
and `checkObjectFloorApproach` (`80047470`) returns 2 for Y above rule +8.
Inside, only motion toward the limit can give 1. Divide remaining
displacement by Y velocity, truncating toward zero. Action 10 triggers
when that time is at most two plus the absolute roll quotient and the
positive part of the pitch quotient. Divide roll by the signed rate at
profile +0x18 and negated pitch by +0x1C for ceiling or +0x1A for floor.
Shift each rate right by one before division.

## Range sampling and group orders

`angleFromForward` (`80045090`) measures the absolute angle from local +Z
using the X/Y length. For `abs(X) + abs(Y)` above `0xAFFF`, shift each
component right three before squaring and shift the root back left three.
Above `0x57FFF` substitute `0x100000` for the length.

Before `updateTargetRangeCounters` (`80045768`), enabled mission links at
`8004C5B8` copy the entire range record from a nonzero source. An eligible
destination advances the copied counters using its own threshold. Source
zero sets only distance to 1 in the record. The signed counter at +0x1A
can wrap from 32767 to −32768 before the comparison.

When scene +4 has any bit in `0xE`, `updateActiveObjectGroups`
(`8004BA0C`) runs after step advancement. `updateObjectGroup`
(`8004BA7C`) collects active members in record order. The first leads.
Followers get status `0x100000`, bypassing ordinary task selection.
Normally they receive action 3 and the leader slot. `getGroupMemberOffset`
(`8004BD18`) uses the active count and the follower's index in the
compacted list, starting at 1.

A threat bit for any active member or leader range bit `0x20` starts
a split. On its first tick followers receive action 23, steering 12
and speed mode 0. Action 23 has no handler. The group supplies pitch
`0x1000` and roll from the previous X offset shifted right seven.
Fewer than two active members or a follower's steering completion
during the split triggers `releaseObjectGroup` (`8004BDA8`). It clears
the group enable bit and follower status on every listed member.
The loop continues. Only the completing follower gets both requests
reset to `0xFF` at that check.

## Destruction and slot retirement

Action 12 selects steering once. Profile kinds 1 and 3 select mode 43.
Otherwise object kind `0x1A` selects 42 and `0x2C` selects 40. Other
kinds use one random draw to choose 40–42.

Mode 40, `stepImmediateDestruction` (`8004B308`), requests the effect on
entry and advances to phase 2 on the next dispatch. Mode 41,
`stepDelayedDestruction` (`8004B3C8`), compares steering ticks against
`16 + (X & 31)` throughout phase 1. Equality triggers the effect.
Movement can change the deadline.

Mode 42, `stepSpinningDestruction` (`8004B4D8`), draws once on entry
even when the scene tick selects fixed pitch `-16`. Phase 1 adds
`0x400` to Y velocity. Mode 43, `stepBankingDestruction` (`8004B6E4`),
adds `0x29D`. It moves roll away from zero by four inside ±`0x400`,
taking zero positive. Otherwise it subtracts four from pitch inside
±`0x800`.

Both falling modes test Y before integration and enter phase 2 only
above `-0x800000`. Mode 42 uses zero instead in missions `0x20`, `0x2F`
and `0x35`. All four modes call `80038320` on the next eligible dispatch
in phase 2. This clears draw and update eligibility and starts a
150-count delay with status bit `0x4`. Presence bit `0x4000` survives
until expiry at `800458D0` or earlier cleanup.
