# Flight controls, terrain and rotations in jpn1

## Player flight controls and turn rates

In modes 1 and 4, the ordinary input path through `80072938` calls
`updatePlayerFlightAxes` (`8006D0DC`). Analog slots select pitch, roll,
yaw and throttle independently. Pitch, yaw, roll and throttle accumulate
the requests shifted right by 3, 2, 5 and 5 bits respectively. A drop
in magnitude first decays the old value by 128/200 for rotation or
128/140 for throttle, with division toward zero. Analog rotation also
caps each axis at the requested magnitude, even on reversal.

`scaleFilteredAxesBySpeed` (`8006E874`) scales the separate filter in
roll, pitch, yaw order. Its Q12 multiplier is the previous speed divided
by 21 below `0x15000` and 4096 thereafter. Any previous contact flag in
the low nibble limits applied roll to ±256 in these modes while leaving
stick history intact.

`stepWingedFlight` (`8006EF30`) caps absolute forward speed at rate
index 15 before calling `computeAircraftSpeedLimits` (`8006EA88`).
`computeWingedThrust` (`8006E908`) maps middle speed to half scale and
subtracts the mapped speed from the biased, halved throttle. Preserve
the low 32 bits of the shifted numerator before signed division.
The separate `computeObjectSpeedLimits` (`8006EC70`) uses fixed
coefficients and clamps integer Y to −50000 through 0. Only its middle
speed feeds `updateObjectForwardSpeed`.

The clamped turn at player +0x30 applies this tick. Motion +0x30
retains the damped rates for the next tick, with a minimum height
multiplier of 128/4096. After velocity and orientation change,
`updateRelativeAimAngles` (`8006EE38`) expresses the reference forward
direction in the aircraft frame. Both angle calculations use Z as the
second argument. Relative roll becomes zero.

## Winged speed and thrust limits

At `8006EF30`, the absolute rotated forward component shifted left five
restores the velocity scale. Only above `rate[15]` does the step rescale
all three velocity components by a common factor in sixty-fourths and
set the speed sample to `rate[15]`. The sample stays in velocity units.

`computeAircraftSpeedLimits` clamps signed Q12 Y after shifting it right
by 12. At `rate[11]` the low and high endpoints come from `rate[12..13]`.
At zero they come from `rate[14..15]` before the sine correction. The final
high limit cannot exceed low + `rate[16]` − `rate[14]`. The middle limit
interpolates from `rate[17]` toward the average of `rate[12..13]`.
The return value falls from 4096 to zero over the last quarter of the
range toward `rate[11]`.

The speed sample has no effect on these results. In the reconstructed C,
two independent checks bound it to zero and `rate[16]`. Only the negative
test survives compilation. At `8006EB00` the first height quotient overwrites
the speed register before any read. The caller's `rate[15]` velocity limit
still affects flight.

Thrust uses middle and high. The first matching flight mode mask
overrides those two speeds and selects the power for both signs.

| Mask | Middle | High | Power |
|---|---|---|---|
| `0x8` | `0x10000` | `0x1A000` | `rate[18]` >> 1 |
| `0x100` | `0x19A00` | `0x37000` | `rate[18]` |
| `0xC000` | `0xF000` | `0x3C000` | `rate[18]` >> 1 |

Otherwise both speeds come from the height calculation and power is
`rate[18]`. At `8006E908` speed is bounded by zero and high before mapping
to Q12. The height adjustment independently floors integer Y at −54822
and admits positive Y. The caller clips the result to ±0x2000.
It then applies the pitch-dependent ceiling from rates 19 and 20,
scales by control authority and rotates the thrust vector. Only a
negative rotated Y component receives the extra height factor.

## Player terrain contact and ground height

`resolvePlayerTerrainContact` (`80070CF4`) checks the predicted position
against world bounds inset by `0x84` raw units. A correction stores the
entire clamped prediction. The last violated axis in X, Y, Z order
supplies the normal and the correction sets `0x2`. A resulting Y below
`-0xBB8000` skips terrain checks. Otherwise the terrain check projects
again and skips an empty starting cell even when the destination has a model.

`castTerrainAcrossCells` (`8009A800`) shifts each endpoint right 12 bits
before subtraction, including Y. The single-cell cast shifts the
difference. Both add the hit displacement to the original Q12 start.
`buildRayRotation` (`80099428`) skips its second rotation for vertical rays.

A forward hit sets `0x1`. When the starting cell's value at +0x16 is
below the predicted whole Y plus 99, a vertical probe spans predicted Y
±`0x44000` at the starting X and Z. A hit sets `0x2` and places Y at the hit minus
`0x42000` for positive Y velocity, plus that amount otherwise. A miss
can replace the forward hit point with the probe start while leaving
the earlier normal and surface intact. The final cell height correction
can add `0x4` and replace the contact again.

After contact, `advancePlayerPosition` (`80070A34`) adds velocity only
when the sign bit at player +0x54 is set. `probeGroundHeight`
(`800711FC`) then casts from the greater of current Y and `-0xBB8000` to
zero. Empty cells and misses both return zero with a negative Y normal.
Their surface values are 1 and 0 respectively. The caller sets `0x8` for
signed clearance below 66 whole units even on these fallback paths.

## Terrain footprint and tile coordinates

At 0x8003346C the stage draw shifts camera angles right by two for
`RotMatrixYXZ`. The optional second pass adds 0x40000000 to X and subtracts
0xC00000 from Y before projection. `projectTerrainFootprint` (0x8005F90C)
shifts position right by 12 and constructs four rays at depth 32767
from the viewport half sizes and projection distance. It applies pitch
and roll first and restores yaw after selecting the footprint.

`intersectTerrainRayWithPlane` (0x8005F510) tests Y = 0 and Y = -3000.
The output is a displacement. A ray pointing away leaves the output
untouched. An exact endpoint or a coplanar horizontal ray writes the
endpoint and returns zero. The range test compares the truncated X and Z
displacements with their respective extents. A displacement beyond the
endpoint in Y can still pass if neither lateral component exceeds its limit.

`clipCenteredScreenSegment` (0x8005F2B4) clips the projected far edges
in place, including both limits on each axis. `unprojectTerrainEndpoint`
(0x8005F734) scales each surviving endpoint back to depth and rotates it.
`findMinXIndex` (0x8005F174) and `findMaxXIndex` (0x8005F124) keep the
first tie. For a complete plane, `testTerrainOriginSides` (0x8005F1C4)
halves the X and Z components of the four original rays and tests each
edge against the origin, including the closing edge. It accepts all
positive results or no positive results. Zero belongs with the negatives.

After yaw, each selected X and Z becomes its displacement from the
corresponding minimum minus 32768, clamped to a signed halfword.
0x80061614 saves these coordinates in `vertices` before
`placeTerrainGrid` (0x80061534) changes `points`. For each axis let
`s = position + minimum + 32768`. The tile is `(s >> 11) + 128` and
the offset is `(s & 2047) - 1024`. Add the uncentered remainder
`s & 2047` to each point and clamp to [-32768, 30719]. This bounds
the rounded grid edges to -16 through 15. A zero-point return leaves
the previous minima in place, even though 0x80061614 still calls placement.

`rasterizeTerrainGrid` at 0x80060CB8 writes signed local tile coordinates.
The starts at +0x48 and +0x4C are inclusive. The ends at +0x50 and
+0x54 are exclusive. For each axis, round the minimum down and the
maximum up to multiples of 2048, then shift right by 11. The dimensions
at +0x58 and +0x5C are the differences. Both draw paths use the
dimensions to limit the row and column loops. A two-column row can
have a mask of 0xFFFFFFFF. Bits beyond the width do not imply more
visible tiles. A zero-sized grid can still contain stale mask words.

## Rotation products and signed target distance

For column vectors, `buildYxzRotationQ12` (0x80030778) forms
`Ry × Rx × Rz` with 4096 representing one. `buildTransposedYxzRotationQ12`
(0x800308F0) transposes the same rounded coefficients.
`buildYxzRotationQ14` (0x80030A68) retains two more fractional bits.
`buildZxyRotationQ14` (0x80030BDC) forms `Rz × Rx × Ry`. All four
leave translation untouched. `rotateVectorByAngles` (0x80030EF8)
applies the Q14 YXZ matrix with `ApplyMatrixLV`, then shifts each result
right by two. Reducing the coefficients first loses precision.

`getTargetAnglesIgnoringRoll` (0x800319C8) subtracts target from pose,
shifts each difference right by 12 and rotates by the Q12 transpose
with roll set to zero. For local components x, y, z and horizontal
length h, the outputs are `angleAtan2(y, h)`, `-angleAtan2(x, -z)`
and `-angleAtan2(x, y)`. Only an absolute second angle above 0x1000
negates the returned distance, including the sentinel.

The distance uses the shifted differences before rotation. An absolute
component sum of 0xB000 or more gives 0x100000. The local horizontal
length has its own limits. For `|x| + |z|` from 0xB000 through 0x57FFF, shift each
component right by three before the length lookup and shift the result
left by three. At 0x58000 or above use 0x100000. Smaller inputs to
either lookup still pass through signed halfword registers.
