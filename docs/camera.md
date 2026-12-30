# Stage camera in Japanese Rev 1

[Frame update](#frame-update) · [Position limits](#position-limits) ·
[Flight](#flight-views) · [Replay](#replay-shots) ·
[Movie commands](#movie-commands) · [Projection and shake](#projection-and-shake)

## Frame update

[StageScene](../include/ace3/structs.h) and [Ovl2Cam](../include/ovl2/structs.h)
store `activeCamera` at +0x28. Both initially point to the embedded camera
at +0xB8. Rebind the pointer when moving a scene. The 0x18C-byte
[StageCamera](../include/stage_camera.h) stores Q12 position words at
+0x04 and angle halfwords at +0x14 with 0x4000 units per turn.

[renderStageFrame](../src/ace3/scene_dispatch.c) runs the scene callback,
updates the active camera and builds the view matrices.
[updateCameraPose](../src/ace3/replay_camera.c) saves the entry pose,
tests the previous look angles and dispatches on `mode` at +0x50.
It then applies any requested pose and position changes and records motion.
The first word, `flagsAndSlot`, holds the source slot and update flags.
[setCameraMode](../src/ace3/flight_camera.c) binds the source object
when `mode & 0xDFF` is nonzero and clears `CAMERA_USE_SOURCE_POSE`
otherwise. Each mode change requests a delta reset.

| Constant | Mask | Observed use |
| --- | --- | --- |
| `CAMERA_SLOT_MASK` | `0x3F` | Extracts the source object index for view changes and the [HUD](runtime.md#flight-hud-input). |
| `CAMERA_USE_SOURCE_POSE` | `0x100` | Copies `sourcePose`, adds position and angle offsets and normalizes the angles. |
| `CAMERA_LOOK_OFFSET` | `0x200` | Set if any incoming look angle has magnitude at least 0x31. Otherwise cleared. Suppresses [gun flashes](../src/ace3/gun_render.c) in mode 1. |
| `CAMERA_RESET_DELTA` | `0x400` | Clears itself and zeros all six motion components for this update. |
| `CAMERA_CORRECT_POSITION` | `0x800` | Requests terrain or bounds correction. Replay mode 0x200 sets it when `replayCycleMode` is zero. |
| `CAMERA_DEFER_CORRECTION` | `0x1000` | Skips correction and leaves the request pending. |

`delta` at +0x9C stores final minus entry position as signed words and
the low 16 bits of each rotation difference at +0xAC. A reset preserves
both vectors' padding. Use named fields on hosts with wider pointers.
[Stage streaks](../src/ace3/stage_streaks.c) use position change to decide
whether to draw effect 1. Effects 2 and 4 recover the previous angles by subtracting
rotation changes and shift position changes right by 8 and 9 respectively.
Effect 2 also subtracts 0x80 from Y.

## Position limits

[configureStageBounds](../src/ace3/scene_dispatch.c) writes the camera's
signed XYZ arrays `positionMin[3]` at +0x7C and `positionMax[3]` at +0x8C
separately from `StageScene.bounds`. Once correction can run,
[updateCameraPose](../src/ace3/replay_camera.c) clears the request.

- With stage flag 0x10 set, `clampCameraPosition` applies all three lower
  limits, then all three upper limits. Mission slots 6 and 55 restrict Y
  and leave X and Z at ±0x7FFFFFFF. Slots 32, 47 and 53 restrict all axes.
- With stage flag 0x10 clear, Y gains `min(0, groundHeight - 0x84000 - Y)`.
  `probeCameraGroundHeight` returns zero and normal (0, −0x1000, 0) on an
  empty cell or missed cast. An empty cell preserves the caller's surface
  value. A missed cast clears it.
- [Slots 42 and 58](special-stages.md#stage-42-terrain-and-ring-sky)
  set `CAMERA_DEFER_CORRECTION` and stage flags 0x300.

## Flight views

[initCamera and setPlayerCameraMode](../src/ace3/flight_camera.c) select
mode 1 for a zero `playerCameraChoice` and mode 2 otherwise. The setter
ignores requests while mode bit 0x800 is set. Holding 0x2000 starts the
look at the [camera target](combat.md#player-selection-camera-hold-and-lock-reporting)
if its slot is positive and its flags include 0x4000. The fallback is zero.
Target angles include roll. The caller clears the third result angle.
Analog pitch subtracts and yaw adds before digital offsets. Pressing or
releasing 0x100000 snaps the look and requests a delta reset.

For absolute angle error `d`, mode 1 steps by `(d >> 2) + 2` and mode 2
by `(d + 2) >> 2`. A one-unit error can persist in mode 2. Both store
rotation offsets relative to the subject. [Rotation composition](../src/ace3/fixed_geometry.c)
amplifies small pitch and yaw steps near vertical and supports in-place
output. Mode 2 also rotates the boom by the subject and look rotations
and shifts each result left six bits.

A 0x4000 press switches views after the handler runs. `setCameraMode`
keeps the updated look, clears both offsets and requests a delta reset.
The switch frame uses the subject pose. The next frame runs the new
handler. The [saved choice](runtime.md#sortie-entry-and-retry) survives retry.

[Target tracking](../src/ace3/replay_camera.c) uses mode 0x800. Slot 0
supplies the pose and `trackingSlot` selects the aim point. On an unpaused
update, a press under mask 0x60F800 or a count of 181 restores the saved
view and requests the HUD. See [pause options](runtime.md#pause-menu-camera-and-hud-options).

[Player flight](../src/ace3/player_flight.c) passes indices 0–2 to
`setCrashCameraPreset` (80079564). All use slot 0. The table at 8002474C
selects 0x10 for an orbit starting half a turn from current yaw, 0x20
for an orbit starting at current yaw with twice the full radial speed,
and 0x40 for a fixed-yaw pullback. Modes 0x20 and 0x40 reduce roll by
16 per step and leave exactly ±16 unchanged. Game flag 0x20000000 pauses
all three. After site deceleration, mode 0x100 sweeps from a half turn
toward player heading. Its sine inputs stop changing after 128 updates.
It continues to follow player yaw.

## Replay shots

In mode 0x200, [updateReplayCameraPose](../src/ace3/replay_camera.c)
pairs each pose with its motion delta. With a nonzero target mode,
`presentationCount` bit 0x100 selects the target as the subject unless
target mode is 2. On a swap, the player supplies the other position
for distance and aiming. The boom stays the same.

Each handler in the [shot tables](../src/ace3/replay_modes.c) receives a 44-byte
[ReplayCameraStepState](../include/ace3/structs.h) at camera +0x160.
XYZ occupy state +4, +8 and +12. Rotation starts at +0x14. The resulting `CamPose`
starts at camera +0x164. For kind 1, `smoothReplayPose` copies position
and eases rotation. Only Y and Z wrap by 0x4000. The final comparisons
store the step itself. `aimCameraAtTarget` accepts the position as output.
Its callers reuse the input buffer. It subtracts the camera position from
the subject position before writing pitch, yaw and zero roll at byte 16,
preserving the fourth position word.

| Shot | Timing and motion |
| --- | --- |
| `stepReplayFixedPose` | Predicts position once and keeps initial rotation. Counting starts on the next call. A limit of 90 finishes on call 79. |
| `stepReplayFixedPositionTracking` | Predicts position once, aims at the moving subject and counts setup. A limit of 150 finishes on call 120. |
| `stepReplaySweep` | Samples the low byte of `presentationCount` at display +0x24. Bits 7 and 5 enable the axes and 6 and 4 select signs. Limits are 270 or 450 subject to the caller's cap. Half the duration is the divisor, so positive durations need at least two frames. Zero repeats a 320-frame sweep. |
| `stepReplayFrontOrRearView` | Recomputes position along local Z each call. Zero duration allows the shot to continue past its stored 240-frame limit. |
| `stepReplayBankOffset` | Samples the low four count bits on entry. Roll and pitch drive the offset, then the shot can copy or negate roll. Zero duration keeps counting without signaling completion. |

### First replay camera delta

On automatic replay entry, [resetReplayPlayback](../src/ace3/replay_events.c) at 8007F298 rotates
(0, 0, 0x4800) by the rotation in `playback[0]` at ring +0x1038 and
multiplies each component by eight. It then restores `records` into
`playback` and the live slots. The camera receives the restored pose
with the earlier motion.

`initReplayRing` leaves playback storage untouched. On first use,
[viewer glyph uploads](../src/ovl2/menu_pages.c) can leave pixel and
cache-flush words from two 52-byte packets per glyph. Aircraft allocation
size changes the overlap. Preserve the [previous guest bytes](runtime.md#where-the-initial-rotation-comes-from)
on a host. Later resets use the rotation left by playback.

At playback frame zero, shot 5 uses [gteVectorLength](../src/ace3/effect_projection.c)
(80083F40) on the signed low halfwords of motion and multiplies by eight.
The minimum is 0x4000 on odd presentations and 0x31000 on even ones.
In a stage 3 trace, (19112, 11232, 29752) yielded 296704 after scaling.
An integer square root would give 296816. The distance stays fixed for
the shot even if the first marker yields zero motion.

## Movie commands

[readCameraCommand](../src/ace3/mission_scenes.c) consumes eight bytes.
Bits 8–9 of the first little-endian word select the command mode and
bits 10–15 select the slot. Mode 0 forces slot 0. Modes 1 and 2 select
their matching views. Modes 0 and 3 pass 0x2000 to `setCameraMode`.
The signed halfwords at +2, +4 and +6 update scale, near and far.
Zero leaves each setting unchanged. Range changes take priority over
a scale-only update.

The 24-byte object pose commands use bits 8–13 for the slot.
`readMovieCameraPose` writes directly to the active camera. Decode
bitfields explicitly on hosts and shift position words left 12 as
unsigned values to retain the low 32 bits.

## Projection and shake

The [stage](../src/ace3/scene_dispatch.c) builds a [YXZ rotation](flight.md#rotation-products-and-signed-target-distance)
in `cameraMatrix` at scene +0x2C and transposes it into `viewMatrix`
at +0x4C. [Overlay 2 setup](../src/ovl2/menu_loading.c) also halves rows
X and Z of the transpose. The [resident](../src/ace3/scene_models.c) and
[preview](../src/ovl2/model_preview.c) draw lists cull using half the
width and height at camera +0x20 and +0x22. The preview sets 320 × 480
and scale 250. [setCameraScale](../src/ace3/flight_camera.c) uses the
depth cue limits at +0x28 and +0x2A to update the fog ramp.

For [ground map projection](runtime.md#overlay-2-ground-camera-and-markers), overlay 2 uses a separate `GroundView`.

Before the scene callback, the renderer clears XY offsets for the draw
origin at scene +0x28C and clip center at +0x290. It adds them separately
to the original coordinates and stores the results at +0x294 through
+0x29B. Some effects move only the center.

[addCameraShake](../src/ace3/gun_shots.c) at 8006CB44 runs when
`activeCamera->mode & 3` is nonzero. The low three bits of `frameCounter`
select a row. Argument 0 uses `cameraZeroOffsets`. All other values use
`cameraNonzeroOffsets`, with argument 1 adding `cameraBonusOffsets` first.
Each addition keeps the low 16 bits for both signed XY pairs. After all
additions each component has an upper limit of six. Negative values
remain negative.
