#include "common.h"
#include "ace3/structs.h"

/* HUD packet buffers, current packet base and radar transform. */
int *radarPacketLists;
int radarPacketBase;
RadarTransform *radarTransform;
