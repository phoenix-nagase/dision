#include "common.h"
#include "ace3/structs.h"

RadarBlip D_800C68E0[32];
RadarBlip radarBlips[64];

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(D_800C68E0) == 0x180, "32 records");
_Static_assert(sizeof(radarBlips) == 0x300, "64 records");
#endif
