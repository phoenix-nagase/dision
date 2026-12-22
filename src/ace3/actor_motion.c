#include "common.h"
#include "psyq/libgte.h"

s32 actorPitchBase[4] = {512, 1024, 2048, 4096};
s32 actorPitchShift[4] = {6, 7, 8, 10};

/* Choose a group of three by side, then use one index for both axes. */
s32 actorSpawnX[6] = {0x11400000, 0x11C00000, 0x12400000, -0x2C00000, -0x2400000, -0x1C00000};
s32 actorSpawnZ[6] = {0xF000000, 0xF400000, 0xF800000, -0xC800000, -0xC400000, -0xC800000};

VECTOR actorFormationCenters[3] = {
    {0x9C00000, -0x500000, -0x1C00000, 0},
    {0xDC00000, -0x500000, -0x19C00000, 0},
    {-0x6400000, -0x500000, -0xDC00000, 0}
};

VECTOR particleZeroVelocity = {0, 0, 0, 0};
VECTOR effectZeroVelocity = {0, 0, 0, 0};
