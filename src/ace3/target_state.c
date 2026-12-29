#include "common.h"
#include "ace3/structs.h"

extern TargetSite targetSites[13];
extern TargetObjectOffset targetObjectOffsets[4];
extern TargetAircraftOffset targetAircraftOffsets[31];

/* Rotate positive Z into the target frame before extracting pitch and yaw. */
SVECTOR targetForward[1] = {{0, 0, 16384, 0}};
s32 flightTargetMode = 0;
TargetSite *selectedTargetSite = targetSites;
TargetObjectOffset *selectedTargetObject = targetObjectOffsets;
TargetAircraftOffset *selectedTargetAircraft = targetAircraftOffsets;
