# Explosion effects in jpn1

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
