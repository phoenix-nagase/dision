# Mission events, scene timing and replay in jpn1

## Mission goal checks and clock branches

`resolveMissionScripts` (80053E08) resolves two goal scripts per phase.
After the timed slots, `updateMissionEvents` (800540E0) compares the byte
at mission +0x1E with +0x20, then +0x1F with +0x21. Each requirement
must be nonzero and exactly equal to its count. The second check sees
changes made by the first script. A match can fire again on the next
tick. Passing the required count skips the match.

In `runMissionScript` (80054EBC), opcodes 0x0B and 0x3C pass the phase
and cumulative clocks respectively to `runMissionClockBranch` (80055C4C).
A clock at or below the signed 32-bit threshold takes the first branch.
Of the two bytes following the threshold, the first locates the outer
continuation and the second locates the alternate script. Each displacement
starts at its own byte. The nested script returns at its zero terminator,
but the outer interpreter resumes at the saved continuation.

## Mission scene requests and interlude timing

`requestSceneChange` (80032F18) stores one mode and argument pair. A later
request replaces both. In mode 4, `updateMissionScene` (800371C4) checks
player flags 0x7000 before testing the incremented phase clock for exact
equality with the time limit. Either can replace a scripted interlude
on the same tick, with argument 1 or 4 respectively.

For mode 8 with argument zero and route zero at tick zero, the earliest
call to `dispatchNextMissionScene` (80037E50) is tick 90. Radio must be
idle and mission +0x30 clear. With a nonzero argument, the usual fade
can start at tick 180 once radio is idle. Dispatch requires tick 210 or
later, an idle radio and a completed fade. Stage 6 uses ticks 60 and 90
for that branch. A late fade start can delay dispatch past either minimum.

On mode 2 entry the script can still read the preceding phase clock.
`initMissionPhaseState` (80038C28) then calls `resetMissionPhaseClock`
(80053DA0). This copies the new timer mode and reloads the timer value
only for timer mode 1. Both goal counts survive unless a script changes them.
On movie exit, mode 0x40 calls `runMovieExitScript` (80031FD8) with the
previous scene argument. Opcode 0x01 there only stores the route.
Dispatch follows during movie restoration.

## Radio panel reversal

`updateRadioCueQueue` (8005628C) scans due cues before releasing the
active one. Another due cue must wait until the next scan. If it needs
the panel, it can reverse a close in progress. `updatePanelTransition`
(80041698) resumes opening from the remaining timer value. The opening
sound plays only when starting from zero.

## Stage 3 flight across the phase change

In jpn1, scene mode and player motion mode change at different points in
the frame. `stepMissionFlightScene` (`80033EF0`) runs the world update at
`80032F3C` before it calls `updateSceneTransition` (`80033DC0`). In the
phase 0 to 3 transition, the player keeps motion mode 1 throughout scene
mode 8 and through the movement on tick 0 of scene mode 2.

The leader in slot 2 also keeps moving during the interlude. In the
observed flight, its path counter reaches 3000 at the start of interlude
tick 54. The terminal key leaves the previous requests in place.
Action 13 has no handler in `80046DFC`. Steering 8 (`stepSteeringHold`, `80049EC4`) advances
its phase without requesting a turn. The path sets mask `0x08` in
object byte +5, then `80044A6C` clears it because the player range is at
least `0x4000`. Speed mode 9 leaves the velocity available for one last
integration at `800383AC`.

On tick 55, `advanceObjectStep` (`80046928`) selects the next step.
Task 4 targets slot 0. The new action 2 request at `80050AC0` consumes one
random draw for the vertical offset. The previous signed distance at
controller +0x88 selects steering 0. After movement, `800455B8` refreshes
the distance and steering 4 follows on tick 56. All three updates precede
the call to `dispatchNextMissionScene` (`80037E50`) on tick 90 of this run.

On tick 0 of scene mode 2, `updateMissionScene` (`800371C4`) calls
`enterWeaponInhibitedFlight` (`800762D0`) to write flags `0x800`, motion mode 4 and substep 0 through
`800BD094`. This write can replace a crash flag set earlier in the tick
by `800763CC`. The scene handler then restores the camera and tests
flags `0x7000` through `8006CB30`.

Motion modes 1 and 4 run the same winged flight update. Mode 4 passes
−9 to `80072178`, leaving weapon timers running with the firing branch
disabled. Movement still uses mode 4 on the release tick. After the
queue update, `enterArmedFlight` (`80076274`) writes flags 1, motion mode 1 and substep 0. The next movement uses
mode 1 and passes −1.

## Radio sprite timing in stage 3

The cue directory starts at the mission block plus the byte offset at
+0x14. `initRadioCueQueue` (`80056198`) reads a 32-bit count followed by that many four-byte
definitions. A zero first byte selects a stream by the second byte.
Otherwise the signed halfword at +2 indexes the following array of
four-byte steps. Each step has a signed frame, an opcode and a byte
operand. `updateRadioScript` (`80056778`) processes equal frames together.

In the observed stage 3 entry with the panel enabled, cue 5 starts at
step index 16. The entry script queues it after `updateRadioCueQueue`
(`8005628C`) has run for the frame. The table uses scene mode 2 ticks from one flight. Voice release can vary.

| Scene tick | Script frame | Change |
| --- | --- | --- |
| 0 | — | The queue requests the panel. |
| 13 | 0 | Opcode 0 requests sample 124 and saves the returned voice slot. |
| 31 | 18 | Opcode 1 writes sprite code 8. Opcode 4 sets label 7 separately. |
| 32 | 19 | The first held byte becomes 8. |
| 90 | 77 | Opcode 2 writes sprite code 9. The following frame is −1. |
| 91 | — | The low 24 held bits become `0x000908`. |
| 131 | — | Both held codes clear and the scene requests mode 4. |

The one-tick delay comes from `8002D3F4`. It handles changed stream
metadata and calls `8002CD24` before checking whether to draw. The script
writes the next codes at `800BCE94` later in the frame. A changed byte
updates both the held and previous values and resets its age, even during
pause. A change in byte 0 clears the other held bytes unless a later byte
also changes in that pass. The timeout clears all three together on a
pass that finds all ages already at the limit. Layout 0 uses 240 updates.
The previous values survive timeout, so identical codes stay clear.

Cue 5 clears 99 ticks after the first sprite latches. With a null step
pointer, `80056778` checks the saved voice on every call. A valid slot with
state zero causes `8002CC44` to disable the layout and clear the codes,
ages and history before `8002D544` tests the held bytes. Allocation failure
leaves slot `0xFF` and skips this cleanup. The script checks only the
slot number, so reuse can postpone cleanup.

## Voice status and stream completion

The frame loop at `800261A8` runs `8002E1F4` before the flight handler.
A script voice receives key-on during the next pass. The voice timer
starts at 16. Key-on with a nonzero envelope reloads it to 8. With the
key still on and the envelope zero, expiration requests key-off at the
end of the pass. Key-off with a nonzero envelope leaves the slot live.
With both clear, `8002E5B4` releases the slot before mission processing.
The observed release tick alone cannot establish each envelope reading.

A script that leaves no held bytes can go idle with a live voice.
Starting a stream at `800565E8` resets the layout and retains the prior
script's voice slot. The stream check at `80056634` runs first. The script
check can then clear the new sprites when the old slot becomes free,
even while the stream remains busy.

Stream cancellation at `8002C71C` schedules priority command 5 and replaces
queued opcodes 3 and 4 with 0. It preserves their completion pointers.
After the scene handler returns, `8002C4DC` services the priority command
first. When the replaced command reaches `8002C45C`, its handler at
`8002BDC4` reports completion. The callback `onRadioStreamComplete` (`80056A44`) ignores the
result. Stream cleanup can therefore still run after cancellation.
Only scene mode exactly 4 requests restoration of the mission track.

## Pause and fade checks around a cue

In jpn1 flight, `80033EF0` checks display bit `0x10000000` before scanning
the queue. A panel wait alone leaves this bit clear in ordinary combat.
On the frame the cue starts, the pause check can already have issued
stream command 6. The cue then sets the bit. After presentation,
`800261A8` clears the pause and resume requests and the paused bit.
On the release frame the earlier input check still sees the inhibit bit.

The fade at `8003A2B8` also sees the earlier radio state. Script opcode
`0x48` supplies the kind and duration. Opcode `0x49` sets mission byte
+0x30 and resets the elapsed halfword at +0x1A. While radio is idle the
fade advances and clears +0x30 when elapsed reaches the duration. If a
cue releases later in the frame, a pending fade must wait for another
blend pass. The observed phase 0 to 3 interlude has +0x30 clear throughout.

## Player target overrides

`updatePlayerTargetSelection` (8003AA60) removes invalid links before
applying scene rules. With mode bit 4 set, stage 3 and scene argument
zero force slot 2 even if the same call just removed it. Other combat
updates run manual selection followed by automatic selection. Only when
bit 4 is clear can bit 0x800 select a slot from `targetSlotByIndex`.
With neither bit set the player link clears.

## Replay entry, restart and restoration

Two paths reach scene mode `0x80`. `dispatchNextMissionScene` consumes pending
bit 0 for the live recording. The stage entry loader at `8003623C` instead
passes the relocated state and buffer to `bindReplayRing` (`8007DBC4`),
preserving the recorded frame count. Both paths reach `beginReplayScene`
(`8007F448`). It queues the track and saves the live object records before
replacing them with the starting records. Playback starts at the oldest
retained message and the scene request for `0x100` carries the existing argument.

On entry, `8007EC54` scans group 4 terrain edits using their previous values.
On restoration it scans their new values. Both scans run **forward** with a
local cursor. If a cell changes twice, entry applies the second edit's
previous value last. A zero value only reads the cell at `8005E460`.

With `replayCycleMode` (+0x3A5) clear, exhaustion restarts playback without
saving the objects again. Input bit `0x40` at `+0x12C` takes priority and
requests restoration in mode `0x200`. With the byte set, either exhaustion
or bit `0x10` requests restoration. This replay ring is separate from the
sampled path and events used by the debrief map.

## Replay updates and effect limits

`recordReplayTarget` (`8007E890`) keeps the full target for recording. The
message encodes negative targets as zero, which playback reads as no target.
A nonnegative target lets the matching low six bits select a slot for
comparison even if neither copy has both flags in `0x14000`. Skipping
comparison still calls `updateReplayObjectBaseline` (`8007E6D8`). After
comparison, an unchanged flag pair and a clear live bit `0x2000` skip both
emission and refresh. The refresh leaves angles untouched, so an unchanged
pose can trigger `queueReplayObjectPose` (`8007E1CC`) on successive frames
while its shifted angles differ from the baseline.

`queueReplayParticleMessage` (`8007E2B0`) and `applyReplayParticleMessage`
(`8007E998`) share a seven-bit slot field across two pools. Commands 0 and
1 address 128 slots. Command 1 sets lifetime to zero and the next particle
step clears the live bit. Commands 2 and 3 address only 32 slots. Command
3 clears the bit immediately. Check the pool limit for the command before
indexing a host array.

`queuePackedEffect` (`8007ED9C`) and `queueExtendedEffect` (`8007EEAC`)
share signed 12-bit motion components. The extended endpoint writer at
`800830DC` shifts all three differences right by four only when one lies
outside the inclusive range from `-0x800000` to `+0x800000`. At exactly
`+0x800000` with the other axes in range, the unscaled component decodes
as `-0x800000`. Clamping it would change the replayed endpoint.
