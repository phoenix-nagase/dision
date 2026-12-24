#ifndef ACE3_TERRAIN_DRAW_H
#define ACE3_TERRAIN_DRAW_H

#include "ace3/structs.h"

/* A vertex as drawFarModels projects it: screen position, depth and depth cue. */
typedef struct {
    s32 sxy;
    s32 sz;
    s32 dp;
    s32 pad;
} TerrainPoint;

/* The draw state of the terrain writers (the scratchpad block): the ordering
   table, the packet cursor, the face list, the projected points, the quad
   handed to the subdivider and the current depth slot and texture. */
typedef struct {
    u_long *ot;
    POLY_GT3 *prim;
    s32 *list;
    s32 *rowA;
    s32 *rowB;
    s32 trans[3];
    TerrainPoint points[33];
    s32 *verts;
    s32 quad[12];
    s32 otz;
    s16 tpage;
    s16 clut;
} TerrainDraw;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(TerrainPoint) == 16, "projected point stride");
_Static_assert(__builtin_offsetof(TerrainDraw, points) == 32, "projection buffer");
_Static_assert(__builtin_offsetof(TerrainDraw, verts) == 0x230, "end of projection buffer");
#endif

/* The GTE loops pre-increment by one triple. Keep the initial bias in
   address arithmetic since it can precede the scratchpad itself. */
#define TERRAIN_TRIPLE_BYTES (3 * sizeof(TerrainPoint))

typedef struct {
    SVECTOR pos;
    u32 flags;
} TerrainEntry;

void drawTerrainCellList(TerrainEntry *cell, TerrainCell **models, TerrainDraw *s);

#endif
