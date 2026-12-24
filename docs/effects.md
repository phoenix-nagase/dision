# Effects and particles in jpn1

## Ground explosion selection and random draws

The secondary object destruction path at 0x80052000 skips a zero effect
byte. Otherwise it subtracts one from the low seven bits and passes the
index to 0x8008130C. That routine records selector 4 and immediately
calls `dispatchCoordinateEffect`. An effect byte of 0x80 produces index
-1, which the dispatcher rejects.

Effects 1 and 20 select `emitGroundRingExplosion` (0x80087520).
`emitGroundExplosionFlashes` (0x8008721C) requests a central flash and
up to five scattered flashes, using one draw for the center and two per
scattered flash. `emitGroundExplosionFragments` (0x800873E0) follows
with eight particles of style 0x1604 and eight of style zero, one draw
each. The last draw goes to `emitGroundRing` (0x80087168). It starts
a kind 1 ring at age 1 with lifetime 16–19 and size 1300–1555. Effect 21
uses `emitScreenRingExplosion` (0x80087584) with the same first two
stages and a kind 0 burst at age 0. Both paths use 28 draws with space
in all three pools. A full pool leaves the later stages active.

Effects 3 and 8 both call `emitColumnExplosion` (0x80087C18).
After `emitExplosionFlashColumn` (0x800878B4), the next stage
`emitColumnExplosionFragments` (0x80087AD0) requests 15 particles of
style 0x1804 and five of style zero. The final ground ring has lifetime
24–27 and size 1800–2055. The three stages use up to 11, 20 and one
draw respectively. Of these two, effect 8 adds the callback at
0x80089CD8 when flag 2 is set and a callback slot is free. Its count
starts at zero and expires at 5400. Every eighth tick from age 8 through 5392,
the live path accepts distances through 0x7FFF.
`emitSparkWithOptionalFlash` (0x80083844) uses one draw for a spark
and two for the additional flash requested when bit 3 of age is set.
Each request depends only on space in its own pool.

Effect 9 calls `startStagedGroundExplosion` (0x800885DC) at the
original position. It offsets the screen ring explosion by
(+0x1E000, +0x17C000, 0), then alternates eight spark requests between
X offsets -0x800000 and +0x400000. Each attempt draws before allocation,
including the first failure, which ends the loop. The initial maximum
is 36 draws. Even after failure it tries to schedule
`updateStagedGroundExplosion` (0x80088454) at the original position
regardless of flag 2.

The callback counter starts at -1. The update at 0x80089D70 increments
before dispatch, so ages 0 through 36 in steps of four each spend one
draw even if the spark pool is full. At age 90 five calls to
`emitFlashAndSparkCluster` (0x80088254) step along negative X and Y.
Each successful flash costs two draws and up to three sparks cost one
each, for at most 25 draws across the five calls. Flag 2 then requests
sound 24 at the original position. Only a successful voice selection
adds the pitch draw. Age 91 releases the slot before dispatch.

## Effect slots and impact particles

`reserveEffectPoolSlot` (0x8007FDB4) sets the lowest free bit in the
first available mask word. Slots follow the entire mask array. The
stride counts 32-bit words, seven for flashes and particles, six for
bursts and five for callbacks. Reservation leaves old slot contents
intact. All 96 flash slots can consume random draws and age, although
the second pass at 0x800854B8 can submit only slots 0–63.

`emitShotImpact` (0x8007FE28) accepts types 0–5. Each successful flash
or regular particle costs one draw. Type 2 requests five particles,
the others two. Style 0x1604 goes to the final regular particle only
if the whole group fits. Types 3–5 also try to start a particle at
age 1, spending two draws if it fits.

`emitProjectileImpact` (0x80080534) and `emitOrientedProjectileImpact`
(0x800807A4) each request a fixed flash, a burst and eight particles.
Only the burst and particles cost a draw apiece. The first path shifts
velocity right by nine. The oriented path stores two angles in the
kind 1 burst and negates velocity before shifting right by eleven.
`emitScrapeSpark` (0x80082A3C) adds the full velocity to the supplied
position before jitter and subtracts 0x90 from the shifted Y velocity.

## Aircraft explosion selection and trail timing

`recordAndEmitAircraftExplosion` (0x80081298) writes the low byte of the
flag to header byte 2 of packed selector 1. The live call tests the
full flag. Immediate destruction of kind 0x2C requests flag 1. Stage
flag 0x100 forces it for all four destruction modes. Only flag 1 sends
`emitAircraftExplosion` (0x80080F70) to `emitMovingFlashExplosion`
(0x80089504), also coordinate index 18. This replaces five stationary
flashes, one burst and 16 particles with six moving flashes, one burst
and 24 particles. Each successful allocation costs one draw, up to
22 and 31 respectively. A full pool leaves the later pools active.

`emitTimedVelocityEffect` (0x80081C30) tests the tick before recording
packed selector 2. Modes 0 and 2 require a multiple of four, modes 1
and 3 an even tick. Mode 2 then rejects odd draws and mode 3 rejects
draws divisible by four. Playback dispatches the recorded mode directly.

For modes 0 and 1, stage flag 0x100 substitutes mode 1 and tick zero
on every call, bypassing the interval check.
Mode 0 calls `emitDestructionSmoke` (0x8008136C), which spends four
draws before allocation. Mode 1 calls `emitVelocityTrailFlash`
(0x8008158C), which spends one. Both spend one more draw only if
the optional particle gets a slot. The trail can run on the same
tick as the explosion and takes its slots first.
