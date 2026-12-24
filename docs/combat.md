# Object attacks, guidance and target selection in jpn1

## Secondary activation and contact styles

For a present secondary object with positive HP, `8004E620` tests record
bytes +0x1D and +0x1E independently against the event code and the
code masked with `0xF0`. The first can enable the model.
The second calls `activateSecondaryObject` (`8004E94C`) even with model index
`0xFF`. Activation adds status bits at slot 32 plus the record index.
A signed −1 at kind +0xC or +0xE zeroes object +0x4A or +0x4C respectively
without clearing a previously set object bit `0x200` or `0x400`.

Primary and secondary activation both call `configureTargetMarker`
(`8004EBA4`) and `configureRadarBlip` (`8004ECC4`). Status `0x100` takes
priority and gives both records code 1. Otherwise object bit `0x40`
selects marker icon 3 and radar color 2, then bit `0x100` selects icon 2
and color 3. The default is zero. Kind byte +5 equal to 1 adds marker
style bit `0x80` and radar flag `0x10`. The radar flag survives a later
setup with that byte clear.

## Scripted flight and escort scoring

Task 6 calls `updateScriptedPathTask` (`80051010`). Each pair of 20-byte
keys gives eight samples. The game divides the scaled position difference
by eight toward zero, adds the first position and subtracts the live
position to obtain velocity. If the next key starts with −1, the task
ends without applying the last key. Stage 3 sets bit 3 at object +5
even on this call.

For a yaw difference modulo `0x4000` in `0x1C01` through `0x23FF`, move
the signed difference by `0x2000`, subtracting for positive values and
adding for negative values. The pitch difference becomes `0x2000` minus
the sum of both pitches. The roll difference becomes the sum of both
rolls minus `0x2000`. Wrap the differences before interpolation.

`getRadioCueState` (`8005650C`) returns the full cue state. Any nonzero
value holds both normal entry and the blend counter in `updateFrameBlend`.
Stage 3 proximity scoring runs in mode 4, phase zero. On unfrozen ticks
`updateMissionEvents` awards 3, 2 or 1 points for slot 2's sampled distance
below `0x100`, `0x400` or `0x1000` respectively, taking the first match.

## Nonplayer attack order and timers

After integrating primary positions in mode 4, `processPrimaryAttackRequests`
(`80047A54`) consumes status `0x10000` in slot order from 2 through 31.
Target `0xFF` stops the pass after clearing that request. Later requests
remain pending. Inside gun range the missile timer stays unchanged even
on ticks without a gunshot. The range and angle come from the earlier
sample, while a launch uses the new pose.

`updateSecondaryObjectBehavior` (`80051414`) visits slots 32 through 63
with both object bits in `0xC000` before secondary motion is applied.
Preserve this order because destruction effects and gun spread share
the random sequence. In mode 4, `updateSecondaryAttack` (`80052FA8`)
uses the stored player distance for target zero. For other targets it
sums the absolute coordinate differences after shifting each signed
difference right by 12. Equality with weapon range passes.

`updateSecondaryGun` (`80053214`) leads by distance divided by 144.
Nonzero spread consumes two draws before checking the firing arc, even
during cooldown. A rejected angle preserves the gun clock.
`updateSecondaryLauncher` (`800535D4`) preserves its clock when the
target already has a projectile assigned. Angle rejection clears the
clock. At half the adjusted delay the launcher sets the warning bit.
At the full delay it enters cooldown even when allocation fails.
Both handlers test the current count before incrementing it, so a phase
change leaves the new count at one.

## Projectile launch and guidance handoff

`spawnPresetMissile` (`80068800`) reserves a slot before decoding the
preset. A low byte outside 0 through 2 still returns that slot with its
previous launch selector and lifetime. Mode 2 uses the far preset at a distance of 5000 or more.
A target of −1 makes both target pointers refer to the projectile
position, so mode 2 starts near.

`updateNearMissileLaunch` (`8006903C`) adds forward speed even on the
update that exceeds the launch delay. `updateFarMissileLaunch` (`80069158`)
adds `0x29D` to local Y velocity while the counter is below seven, then
checks speed before accelerating. On a guided handoff it clears local Y
and sets the counter to −1 **before** testing for seven. Local Y therefore
ends at `0x29D` and guidance starts on the next dispatch. With no target,
the launch advances to substate 2 instead. Roll correction can continue
there after acceleration stops.

Both presets use `updateMissileLeadSlot0` (`800694CC`) for guidance.
`updateMissileLeadSlot1` (`800692C4`) is a separate table entry with the
same behavior. `spawnTerrainGuidedMissile` (`80068C80`) pairs the far launch
with `updateTerrainMissileGuidance` (`800696D4`). This runs slot 0 first.
The returned distance is signed, so even a large negative value preserves
the initial pitch.

`spawnBallisticAreaProjectile` (`800689E8`) instead increases world Y
velocity each launch update. Expiration queues effect `0x2000` for eligible
objects within 400, with delay equal to integer distance divided by 192.

## Player selection, camera hold and lock reporting

`cyclePlayerTargetOnInput` (`8003ABEC`) gives a new press of `0x200000`
priority over `0x400000`. `autoSelectPlayerTarget` (`8003AC8C`) then checks
the resulting selection. Range flag 2 or an on-screen projection resets
the switch delay. Replacing another selection requires both the incremented
delay and the candidate's close-range counter to reach 31. An empty
selection skips both thresholds.

`updateCameraTargetSlot` (`8003A444`) follows selection while `0x2000` is
released and retains a populated slot while held. A new press with neither
slot populated calls `findNearestCameraTarget` (`8003A4E8`). It scans slots
2 through 31 with both object bits `0xC000`, status bit `0x800000` and a
range record. The lowest cached distance below `0x1000000` wins, with ties
going to the lower slot.

`targetMarkerSizeFromDepth` (`8003B758`) uses projected depth. For depths
through `0x1000`, square the difference from `0x1000`, shift right 12,
multiply by three, then shift right nine and clamp to 2 through 24.
Greater depths give 2.

The HUD scans slots in increasing order before moving the reticle.
`cancelLockReticle` (`80040A18`) clears only its state and returns `0xFF`
for the old marker. A later slot can acquire the freed reticle in the
same scan. An earlier slot that already tried must wait. A lock reached
during movement becomes reportable on the next eligible scan.
