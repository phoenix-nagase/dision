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

With game state byte `+0x3A5` clear, exhaustion restarts playback without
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
