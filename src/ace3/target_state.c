#include "common.h"
#include "ace3/structs.h"

extern Unk800B3B94 targetSites[13];
extern Unk800B3E6C targetObjectOffsets[4];
extern Unk800B3EBC targetAircraftOffsets[31];

/* Rotate positive Z into the target frame before extracting pitch and yaw. */
SVECTOR targetForward[1] = {{0, 0, 16384, 0}};
s32 D_800BCE14 = 0;
Unk800B3B94 *D_800BCE18 = targetSites;
Unk800B3E6C *D_800BCE1C = targetObjectOffsets;
Unk800B3EBC *D_800BCE20 = targetAircraftOffsets;
