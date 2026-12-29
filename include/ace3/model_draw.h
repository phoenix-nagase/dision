#ifndef ACE3_MODEL_DRAW_H
#define ACE3_MODEL_DRAW_H

#include "common.h"
#include "psyq/string.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"
#include "ace3/terrain_draw.h"

int printf(const char *fmt, ...);

extern void (*plainDrawSetup[6])(void *);
extern void (*partDrawSetup[3])(void *);

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u16 uv;
    s32 rgb;
} TerrainVertex;

extern AxisFilter *flightAxisFilter;
extern ParticlePools *particlePools;

void emitTerrainFlatTexturedQuads(TerrainDraw *s);
void emitTerrainGouraudTexturedQuads(TerrainDraw *s);
u_long *drawNearTerrainQuad(s32 *face, TerrainDraw *draw);

#endif
