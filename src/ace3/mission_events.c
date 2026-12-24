#include "common.h"
#include "ace3/object_groups.h"

/* Progress flags checked against the frame thresholds. */
u8 D_800BCEDC;
u8 D_800BCEDD;

/* Number of groups and the event lists indexed through terrainTileChangeStarts. */
u8 objectGroupCount;
TerrainTileChange *terrainTileChanges;
