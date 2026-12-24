#include "common.h"
#include "ace3/object_groups.h"

/* Progress flags checked against the frame thresholds. */
u8 missionBlendStarted;
u8 transitionBlendStep;

/* Number of groups and the event lists indexed through terrainTileChangeStarts. */
u8 objectGroupCount;
TerrainTileChange *terrainTileChanges;
