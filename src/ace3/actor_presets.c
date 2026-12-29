#include "common.h"
#include "ace3/structs.h"

#ifdef REGION_INTERNATIONAL
/* Map International mission slots to the IDs used by the mission scripts. */
u8 missionIdsBySlot[41] = {
    0, 1, 2, 3, 4, 20, 22, 8, 21, 23,
    6, 9, 25, 28, 11, 41, 56, 42, 12, 13,
    10, 29, 51, 14, 30, 15, 18, 43, 44, 45,
    50, 46, 55, 47, 32, 33, 39, 58, 59, 34,
    54,
};
#endif

/* Explicit overrides for script command 0x21. */
PrimaryFlightProfile scriptActorPreset1 = {
    0, 0x18000, 0x29000, 0xE000, 32, 0, 0, 0x1D9, 32, 0xFFEB, 15, {0}
};

PrimaryFlightProfile scriptActorPreset2 = {
    0, 0x20000, 0x5D000, 0x11000, 32, 0, 0, 0x2CD, 45, 0xFFE2, 11, {0}
};
