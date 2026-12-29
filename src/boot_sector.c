#include "common.h"
#include "boot.h"

/* The loader reads the first sector separately from the executable body. */
u_long bootHeaderSector[2048 / sizeof(u_long)];

#ifdef REGION_INTERNATIONAL
#include "psyq/libgpu.h"

/* finishBootDisplay links the tile and sprite to a single OT entry. */
TILE bootEndTile;
SPRT bootEndSprite;
u_long bootEndOt[1];
#endif
