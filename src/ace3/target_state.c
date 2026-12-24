#include "common.h"
#include "ace3/structs.h"

extern Unk800B3B94 targetSites[13];
extern Unk800B3E6C targetObjectOffsets[4];
extern Unk800B3EBC targetAircraftOffsets[31];

/* Rotate positive Z into the target frame before extracting pitch and yaw. */
SVECTOR targetForward[1] = {{0, 0, 16384, 0}};
s32 flightTargetMode = 0;
Unk800B3B94 *selectedTargetSite = targetSites;
Unk800B3E6C *selectedTargetObject = targetObjectOffsets;
Unk800B3EBC *selectedTargetAircraft = targetAircraftOffsets;
