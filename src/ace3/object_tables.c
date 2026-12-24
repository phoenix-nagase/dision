#include "common.h"
#include "ace3/structs.h"

RadarBlip particleRadarBlips[32];
RadarBlip radarBlips[64];

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(particleRadarBlips) == 0x180, "32 records");
_Static_assert(sizeof(radarBlips) == 0x300, "64 records");
#endif
