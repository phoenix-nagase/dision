#include "ace3/scene_render.h"

/* Sixteen four-bit colour indices per row, low nibble first. */
u32 cellColourRows[16][2] = {
    {0x482848FF, 0xFF884828},
    {0xD484D48F, 0xF884D484},
    {0x48284828, 0x88284828},
    {0x82028202, 0x82028202},
    {0x48284828, 0x48284848},
    {0xD484D484, 0xD484D488},
    {0xF8484828, 0x4828488F},
    {0xFF828202, 0x820288FF},
    {0xFF884828, 0x482848FF},
    {0xF884D484, 0xD484D48F},
    {0xD8284828, 0x48284848},
    {0x82028202, 0x82028202},
    {0x48284828, 0x48284828},
    {0xD484D488, 0x8484D484},
    {0x4828488F, 0xF8284828},
    {0x820288FF, 0xFF828202},
};

void prepareCellSkyBands(SkyEffectDrawHeader *a0, SkyEffectScratch *a1)
{
    int h;
    int w;
    int x1;
    int x2;
    int y;
    int i;

    a1->gradient[0] = stageScene->terrain.environment->skyColor0;
    a1->gradient[1] = a1->gradient[2] = stageScene->terrain.environment->farColor;
    a1->gradient[3] = a1->gradient[4] = stageScene->terrain.environment->outerSkyColor;
    if (!(stageScene->terrain.environment->skyFlags & 0x400) && !(a1->effectFlags & 1))
    {
        a1->gradient[4] |= 0x01000000;
    }
    h = stageScene->activeCamera->depthCueFar;
    if (h > 0x6800)
    {
        h = 0x6800;
    }
    w = stageScene->activeCamera->depthCueNear;
    if (w < 0x3E8)
    {
        w = 0x3E8;
    }
    h >>= 1;
    x1 = h * 200 / a0->projectionScale;
    w >>= 1;
    x2 = w * 200 / a0->projectionScale;
    y = (-a0->cameraY - 0xE00) >> 1;
    for (i = 0; i < 4; i++)
    {
        if (i == 1 || i == 2)
        {
            ((s16 *)a1->edgeXY[i])[0] = -x1;
            ((s16 *)a1->edgeXY[i])[2] = x1;
            a1->edgeDepthOrCornerCodes[i] = h;
        }
        else
        {
            a1->edgeDepthOrCornerCodes[i] = w;
            ((s16 *)a1->edgeXY[i])[0] = -x2;
            ((s16 *)a1->edgeXY[i])[2] = x2;
        }
        ((s16 *)a1->edgeXY[i])[3] = y;
        ((s16 *)a1->edgeXY[i])[1] = y;
        if (i == 1)
        {
            y = (-a0->cameraY + 0x200) >> 1;
        }
    }
}

void emitCellSkyBands(SkyEffectDrawHeader *a0, SkyEffectScratch *a1)
{
    int m;
    u_long *p;
    u_long *next;

    m = (s16)a1->projectedEdgeMask;
    if (m != 0)
    {
        if (((s8 *)&a1->gradient[4])[3] == 0)
        {
            if (m & 1)
            {
                drawFlatBand(a0, a1, 0);
            }
            if (m & 8)
            {
                drawFlatBand(a0, a1, 4);
            }
            if (m & 1)
            {
                drawGouraudBand(a0, a1, 1);
            }
            if ((m >> 2) & 1)
            {
                drawGouraudBand(a0, a1, 3);
            }
        }
        if (m & 6)
        {
            drawFlatBand(a0, a1, 2);
        }
    }
    else if (((s8 *)&a1->gradient[4])[3] != 0)
    {
        p = a0->packetCursor;
        next = p + 4;
        p[0] = ((u_long)next << 8 >> 8) | 0x03000000;
        p[1] = a1->gradient[1] | 0x60000000;
        p[2] = a1->screenCorners[0].w;
        p[3] = RENDER_SIZE_WH;
        a0->packetCursor = next;
    }
}

u_long *drawCellSkyBands(u_long *ot, u_long *prim)
{
    SkyEffectDrawHeader *sp;
    u_long *q;
    u_long *p;
    int f;
    u_long tag;

    sp = (SkyEffectDrawHeader *)0x1F800000;
    q = prim + 2;
    sp->orderingTable = ot;
    sp->packetCursor = q;
    initSkyBandView((SkyEffectDrawHeader *)0x1F800000, (SkyEffectScratch *)0x1F80001C);
    prepareCellSkyBands((SkyEffectDrawHeader *)0x1F800000, (SkyEffectScratch *)0x1F80001C);
    projectAndClipSkyEdges((SkyEffectScratch *)0x1F80001C, 4);
    classifySkyBandCorners((SkyEffectScratch *)0x1F80001C);
    emitCellSkyBands((SkyEffectDrawHeader *)0x1F800000, (SkyEffectScratch *)0x1F80001C);
    f = 0;
    if (((SkyEffectScratch *)0x1F80001C)->effectFlags & 4)
    {
        f = 1;
    }
    p = prim;
    if (sp->packetCursor == q)
    {
        p[0] = 0x01000000;
        p[1] = f | 0xE6000000;
        addPrims_l(ot, p, p, tag);
    }
    else
    {
        p[0] = ((u_long)q << 8 >> 8) | 0x01000000;
        p[1] = 0xE6000001;
        p = sp->packetCursor;
        p[0] = 0x01000000;
        p[1] = f | 0xE6000000;
        addPrims_l(ot, prim, p, tag);
    }
    sp->packetCursor = p + 2;
    stageEffects->effectFlags = 0;
    return sp->packetCursor;
}

#define MAX2(a, b) ((a) > (b) ? (a) : (b))
#define MIN2(a, b) ((a) < (b) ? (a) : (b))

int exceedsQuadSpanLimit(int p0, int p1, int p2, int p3)
{
    int a;
    int b;
    int c;
    int d;

    a = p0 >> 16;
    b = p1 >> 16;
    c = p2 >> 16;
    d = p3 >> 16;
    if (MAX2(MAX2(a, b), MAX2(c, d)) - MIN2(MIN2(a, b), MIN2(c, d)) >= 0x200)
    {
        return 1;
    }
    a = (s16)p0;
    b = (s16)p1;
    c = (s16)p2;
    d = (s16)p3;
    return MAX2(MAX2(a, b), MAX2(c, d)) - MIN2(MIN2(a, b), MIN2(c, d)) >= 0x400;
}

#define AVG_BYTES(a, b) \
    (((((a) & 0xFF00FF) + ((b) & 0xFF00FF)) >> 1 & 0xFF00FF) | \
     ((((a) & ~0xFF00FF) + ((b) & ~0xFF00FF)) >> 1 & ~0xFF00FF))

void interpolateCellMidpoint(Unk80096518 *a0, Unk80096518 *a1, Unk80096518 *a2)
{
    a0->x = (a1->x + a2->x) >> 1;
    a0->y = (a1->y + a2->y) >> 1;
    a0->z = (a1->z + a2->z) >> 1;
    a0->color = AVG_BYTES(a1->color, a2->color);
    a0->uv = AVG_BYTES(a1->uv, a2->uv);
}

int getCenteredScreenOutcode(short *a0)
{
    int r;
    int x;
    int y;

    x = a0[0];
    r = 0;
    if (x < -160)
    {
        r = 1;
    }
    else if (x > 160)
    {
        r = 2;
    }
    y = a0[1];
    if (y < -RENDER_CENTER_Y)
    {
        r |= 4;
    }
    else if (y > RENDER_CENTER_Y)
    {
        r |= 8;
    }
    return r;
}

/* What subdivideAndDrawCellQuad draws into: the next free packet, and the texture
   page and palette words. */
typedef struct {
    u_long *packetCursor;
    char pad4[0x24];
    u16 clut;
    u16 tpage;
} Unk80096630_c;

/* Split a quad in four around its edge and centre points, and draw or split
   again each quarter. q holds the four corners and receives the quarter's
   own four after them. */
void subdivideAndDrawCellQuad(Unk80096518 **q, Unk80096518 *buf, Unk80096630_c *ctx, int depth)
{
    Unk80096518 *v;
    u_long *p;
    u_long *n;
    s32 i;
    s32 k;
    s32 c; /* FAKE(var): retail keeps v0 for the depth read back and the clip code */
    s32 z;
    s32 any;
    s32 zmax;
    s32 zmin;
    s32 a; /* FAKE(var): retail keeps a1 for the projection flags, the corner index, the two areas and the packet words in turn */
    s32 b; /* FAKE(var): retail keeps a2 for the shared clip bits, the second area and the packet words in turn */

    interpolateCellMidpoint(buf, q[0], q[1]);
    gte_ldv0(buf);
    interpolateCellMidpoint(buf + 1, q[0], q[2]);
    gte_rtps_b();
    interpolateCellMidpoint(buf + 2, q[1], q[3]);
    interpolateCellMidpoint(buf + 3, q[2], q[3]);
    interpolateCellMidpoint(buf + 4, q[1], q[2]);
    for (i = 0, v = buf; i < 4; i++, v++)
    {
        gte_swc2o(v, 14, 8);
        gte_mfc2_n(c, 19);
        v->depth = c;
        gte_cfc2(a, 31);
        gte_ldv0(v + 1);
        a &= 0x7E01E000;
        gte_rtps_1();
        if (a != 0)
        {
            v->clipCode = -1;
        }
        else
        {
            v->clipCode = getCenteredScreenOutcode((short *)&v->screenXY);
        }
    }
    gte_swc2o(v, 14, 8);
    gte_mfc2_n(c, 19);
    v->depth = c;
    gte_cfc2(a, 31);
    if (a & 0x7E01E000)
    {
        c = -1;
    }
    else
    {
        c = getCenteredScreenOutcode((short *)&v->screenXY);
    }
    v->clipCode = c;
    depth--;
    for (i = 0; i < 4; i++)
    {
        b = -1;
        any = 0;
        zmax = 0;
        zmin = 0x7FFF;
        for (a = 0; a < 4; a++)
        {
            if (i == a)
            {
                q[i + 4] = q[i];
            }
            else
            {
                k = a + i;
                if (k == 3)
                {
                    q[a + 4] = buf + 4;
                }
                else if (k < 3)
                {
                    q[a + 4] = (Unk80096518 *)((char *)buf + (k * 0x14 - 0x14));
                }
                else
                {
                    q[a + 4] = (Unk80096518 *)((char *)buf + (k * 0x14 - 0x28));
                }
            }
            v = q[a + 4];
            c = v->clipCode;
            z = v->depth;
            b &= c;
            any |= c;
            if (zmax < z)
            {
                zmax = z;
            }
            else if (z < zmin)
            {
                zmin = z;
            }
        }
        if ((u32)(zmax - 0x79) >= 0x777F || b != 0)
        {
            continue;
        }
        if (any >= 0)
        {
            gte_lwc2o(q[7], 12, 8);
            gte_lwc2o(q[5], 13, 8);
            gte_lwc2o(q[6], 14, 8);
            zmax -= zmin;
            gte_nop();
            gte_nclip_b();
            gte_mfc2_n(a, 24);
            if (a >= 0)
            {
                continue;
            }
            gte_lwc2o(q[4], 12, 8);
            a = -a;
            gte_nop();
            gte_nclip_b();
            gte_mfc2_n(b, 24);
            if (b <= 0)
            {
                continue;
            }
            a += b;
            if (a > 0x400)
            {
                zmax = (a * zmax) >> 16;
                if (zmax > 0x200)
                {
                    any = -1;
                }
                else if (any > 0 && exceedsQuadSpanLimit(q[4]->screenXY, q[5]->screenXY, q[6]->screenXY, q[7]->screenXY) != 0)
                {
                    any = -1;
                }
            }
        }
        if (any < 0 && depth >= 0)
        {
            subdivideAndDrawCellQuad(q + 4, buf + 5, ctx, depth);
            continue;
        }
        p = ctx->packetCursor;
        n = p + 13;
        p[0] = ((u_long)n << 8 >> 8) | 0x0C000000;
        ctx->packetCursor = n;
        a = q[4]->color;
        b = q[4]->screenXY;
        p[1] = a;
        p[2] = b;
        a = q[5]->color;
        b = q[5]->screenXY;
        p[4] = a;
        p[5] = b;
        a = q[6]->color;
        b = q[6]->screenXY;
        p[7] = a;
        p[8] = b;
        a = q[7]->color;
        b = q[7]->screenXY;
        p[10] = a;
        p[11] = b;
        ((u16 *)p)[7] = ctx->clut;
        ((u16 *)p)[13] = ctx->tpage;
        a = q[4]->uv;
        b = q[5]->uv;
        ((u16 *)p)[6] = a;
        ((u16 *)p)[12] = b;
        a = q[6]->uv;
        b = q[7]->uv;
        ((u16 *)p)[18] = a;
        ((u16 *)p)[24] = b;
    }
}

typedef union {
    s32 w;
    s16 h[2];
} CellEdge;

typedef struct {
    u_long *packetCursor;
    s32 gridX;
    s32 gridY;
    s32 gridZ;
    u32 mask;
    s32 width;
    s32 height;
    s32 rowIndex;
    s32 columnIndex;
    u16 firstTileX;
    u16 firstTileZ;
    u16 clut;
    u16 tpage;
    s16 edgeX0;
    s16 edgeY0;
    s16 edgeZ0;
    s16 f32;
    s16 edgeX1;
    s16 edgeY1;
    s16 edgeZ1;
    s16 f3A;
    s32 packedColourRows[2][2];
    s32 colours[16];
    CellEdge rowHeightIndices;
    CellEdge columnHeightIndices;
    s16 relativeHeights[4];
    Unk80096518 *corners[24]; /* root and five subdivision levels */
    Unk80096518 edge[4];
    Unk80096518 subdivision[25];
} CellScratch;

#define XY_96A48(p) (*(s32 *)&(p))
#define COL_96A48(row, t) \
    col = ((t) & 7) << 2; \
    col = ((u32)sp->packedColourRows[row][((t) >> 3) & 1] >> col) & 0xF; \
    col = sp->colours[col]
#define CLIP_96A48() \
    gte_mtc2(col, 6); \
    if (a & 0x7E01E000) \
    { \
        v->clipCode = -1; \
        v->color = col; \
    } \
    else \
    { \
        gte_dpcs_b(); \
        v->clipCode = getCenteredScreenOutcode((short *)&v->screenXY); \
        gte_swc2o(v, 22, 12); \
    }

u_long *drawCellSkyGrid(TerrainGrid *grid, u_long *ot, u_long *prim)
{
    CellScratch *sp;
    Unk80096518 *v;
    Unk80096518 *q;
    MATRIX *m;
    s32 a;
    s32 b;
    s32 col;
    u32 *e;
    u32 (*tab)[2];
    s32 k;
    s32 hi;
    s32 lo;
    s32 row;
    s32 cx;
    u_long *last;
    u_long word; /* FAKE(var): fourth screen position and packed texture word share a3 */
    s32 c2, c3; /* FAKE(var): reuse the last two clip temporaries for the old OT link and first screen position */

    sp = (CellScratch *)0x1F800000;
    sp->packetCursor = prim;
    sp->clut = 0x4ED6;
    sp->tpage = 0x39;
    m = &stageScene->viewMatrix;
    gte_SetRotMatrix(m);
    gte_SetTransMatrix(m);
    a = grid->startX;
    b = grid->tileX;
    col = grid->startZ;
    a += b;
    b = grid->tileZ;
    sp->firstTileX = a;
    sp->firstTileZ = col + b;
    a = grid->width;
    b = grid->height;
    sp->width = a;
    sp->height = b;
    a = grid->position.vx;
    b = grid->position.vy;
    col = grid->position.vz;
    sp->colours[15] = 0x3CA6C8C5;
    sp->gridX = a;
    sp->gridY = b;
    sp->gridZ = col;
    sp->relativeHeights[0] = -0xC00 - b;
    sp->relativeHeights[1] = -0xB00 - b;
    sp->relativeHeights[2] = -0x800 - b;
    b = 0x3C729081;
    gte_ctc2(0xC50, 21);
    gte_ctc2(0xC80, 22);
    gte_ctc2(0xA60, 23);
    gte_mtc2(b, 6);
    for (a = b = 0; b < 15; b++)
    {
        gte_mtc2(a, 8);
        gte_dpcs();
        a += 0x111;
        gte_swc2o(&sp->colours[b], 22, 0);
    }
    gte_ctc2(0x1D0, 21);
    gte_ctc2(0x390, 22);
    gte_ctc2(0x210, 23);
    row = (s16)sp->firstTileZ;
    tab = cellColourRows;
    for (sp->rowIndex = 0; sp->rowIndex < sp->height; sp->rowIndex++, row++)
    {
        if (row < 0x57 || row > 0xA0)
        {
            if (row < 0x55 || row > 0xA2)
            {
                continue;
            }
            if (row == 0x55)
            {
                sp->rowHeightIndices.w = 0x10002;
            }
            else if (row == 0x56)
            {
                sp->rowHeightIndices.w = 1;
            }
            else if (row == 0xA1)
            {
                sp->rowHeightIndices.w = 0x10000;
            }
            else
            {
                sp->rowHeightIndices.w = 0x20001;
            }
        }
        else
        {
            sp->rowHeightIndices.w = 0;
        }
        sp->edgeZ0 = (row << 11) - sp->gridZ;
        if (sp->edgeZ0 >= 0x7800)
        {
            continue;
        }
        sp->edgeZ1 = sp->edgeZ0 + 0x800;
        sp->edgeY0 = sp->relativeHeights[sp->rowHeightIndices.h[0]];
        sp->edgeY1 = sp->relativeHeights[sp->rowHeightIndices.h[1]];
        for (col = 0; col < 2; col++)
        {
            if (sp->rowHeightIndices.h[col] == 2)
            {
                b = -1;
                a = b;
            }
            else
            {
                e = tab[(row + col - 6) & 0xF];
                a = e[0];
                b = e[1];
            }
            sp->packedColourRows[col][0] = a;
            sp->packedColourRows[col][1] = b;
        }
        sp->mask = grid->masks[sp->rowIndex];
        cx = (s16)sp->firstTileX;
        k = 0;
        for (sp->columnIndex = 0; sp->mask != 0; cx++, sp->columnIndex++, sp->mask >>= 1)
        {
            if (sp->columnIndex >= sp->width)
            {
                break;
            }
            if ((sp->mask & 1) == 0)
            {
                k = 0;
                continue;
            }
            if (cx < 0x3F || cx > 0x88)
            {
                if (cx < 0x3D || cx > 0x8A)
                {
                    k = 0;
                    continue;
                }
                if (sp->rowHeightIndices.w != 0)
                {
                    k = 0;
                    continue;
                }
                if (cx == 0x3D)
                {
                    sp->columnHeightIndices.w = 0x10002;
                }
                else if (cx == 0x3E)
                {
                    sp->columnHeightIndices.w = 1;
                }
                else if (cx == 0x89)
                {
                    sp->columnHeightIndices.w = 0x10000;
                }
                else
                {
                    sp->columnHeightIndices.w = 0x20001;
                }
            }
            else
            {
                sp->columnHeightIndices.w = 0;
            }
            sp->edgeX0 = (cx << 11) - sp->gridX;
            if (sp->edgeX0 >= 0x7800)
            {
                k = 0;
                continue;
            }
            sp->edgeX1 = sp->edgeX0;
            /* Adjacent occupied cells share the projected edge. */
            if (k == 0)
            {
                if (sp->columnHeightIndices.w != 0)
                {
                    sp->edgeY0 = sp->edgeY1 = sp->relativeHeights[sp->columnHeightIndices.h[0]];
                }
                else if (sp->rowHeightIndices.w == 0)
                {
                    sp->edgeY0 = sp->edgeY1 = sp->relativeHeights[0];
                }
                a = XY_96A48(sp->edgeX0);
                b = XY_96A48(sp->edgeZ0);
                gte_mtc2(a, 0);
                gte_mtc2(b, 1);
                v = &sp->edge[0];
                v->z = b;
                gte_rtps_b();
                XY_96A48(v->x) = a;
                if (sp->columnHeightIndices.h[0] == 2)
                {
                    col = sp->colours[15];
                }
                else
                {
                    COL_96A48(0, cx - 4);
                }
                b = XY_96A48(sp->edgeX1);
                XY_96A48(v[2].x) = b;
                gte_cfc2(a, 31);
                gte_swc2o(v, 14, 8);
                gte_mfc2(hi, 19);
                CLIP_96A48();
                v += 2;
                a = XY_96A48(sp->edgeZ1);
                gte_mtc2(b, 0);
                gte_mtc2(a, 1);
                lo = hi;
                v->z = a;
                gte_rtps_b();
                v[-2].depth = lo;
                if (sp->columnHeightIndices.h[0] == 2)
                {
                    col = sp->colours[15];
                }
                else
                {
                    COL_96A48(1, cx - 4);
                }
                gte_cfc2(a, 31);
                gte_mfc2(b, 19);
                gte_swc2o(v, 14, 8);
                v->depth = b;
                if (hi < b)
                {
                    hi = b;
                }
                else
                {
                    lo = b;
                }
                CLIP_96A48();
            }
            else
            {
                v = &sp->edge[k & 1];
                a = v->depth;
                b = v[2].depth;
                if (a < b)
                {
                    hi = b;
                    lo = a;
                }
                else
                {
                    hi = a;
                    lo = b;
                }
            }
            if (sp->columnHeightIndices.w != 0)
            {
                sp->edgeY0 = sp->edgeY1 = sp->relativeHeights[sp->columnHeightIndices.h[1]];
            }
            sp->edgeX0 += 0x800;
            b = XY_96A48(sp->edgeZ0);
            a = XY_96A48(sp->edgeX0);
            sp->edgeX1 = sp->edgeX0;
            gte_mtc2(a, 0);
            gte_mtc2(b, 1);
            v = &sp->edge[(k + 1) & 1];
            gte_rtps_b();
            XY_96A48(v->x) = a;
            v->z = b;
            if (sp->columnHeightIndices.h[1] == 2)
            {
                col = sp->colours[15];
            }
            else
            {
                COL_96A48(0, cx - 3);
            }
            gte_cfc2(a, 31);
            gte_mfc2(b, 19);
            gte_swc2o(v, 14, 8);
            v->depth = b;
            if (hi < b)
            {
                hi = b;
            }
            else if (b < lo)
            {
                lo = b;
            }
            CLIP_96A48();
            a = XY_96A48(sp->edgeX1);
            b = XY_96A48(sp->edgeZ1);
            gte_mtc2(a, 0);
            gte_mtc2(b, 1);
            v += 2;
            XY_96A48(v->x) = a;
            gte_rtps_b();
            v->z = b;
            if (sp->columnHeightIndices.h[1] == 2)
            {
                col = sp->colours[15];
            }
            else
            {
                COL_96A48(1, cx - 3);
            }
            k++;
            gte_cfc2(a, 31);
            gte_mfc2(b, 19);
            gte_swc2o(v, 14, 8);
            v->depth = b;
            if (hi < b)
            {
                hi = b;
            }
            else if (b < lo)
            {
                lo = b;
            }
            CLIP_96A48();
            if (hi < 0x79 || hi > 0x77F7)
            {
                continue;
            }
            {
                a = (u16)sp->edge[0].clipCode;
                col = (u16)sp->edge[1].clipCode;
                c2 = (u16)sp->edge[2].clipCode;
                c3 = (u16)sp->edge[3].clipCode;
                if (c3 & (c2 & (a & col)))
                {
                    continue;
                }
                lo = (s16)(c3 | (c2 | (a | col)));
            }
            v -= 2;
            if (lo >= 0)
            {
                gte_lwc2o(v, 15, 8);
                q = &sp->edge[(k + 1) & 1];
                v = q + 2;
                gte_lwc2o(v, 15, 8);
                v = q;
                hi -= lo;
                gte_nclip_b();
                gte_mfc2_n(a, 24);
                if (a >= 0)
                {
                    continue;
                }
                gte_lwc2o(v, 12, 8);
                a = -a;
                gte_nop();
                gte_nclip_b();
                gte_mfc2_n(b, 24);
                if (b <= 0)
                {
                    continue;
                }
                a += b;
                if (a > 0x400)
                {
                    hi = (a * hi) >> 16;
                    if (hi > 0x200)
                    {
                        lo = -1;
                    }
                    else if (lo > 0)
                    {
                        c3 = sp->edge[0].screenXY;
                        col = sp->edge[1].screenXY;
                        a = sp->edge[2].screenXY;
                        word = sp->edge[3].screenXY;
                        if (exceedsQuadSpanLimit(c3, col, a, word) != 0)
                        {
                            lo = -1;
                        }
                    }
                }
            }
            if (lo < 0)
            {
                v = &sp->edge[(k + 1) & 1];
                sp->corners[0] = v;
                sp->corners[2] = v + 2;
                v = &sp->edge[k & 1];
                sp->corners[1] = v;
                sp->corners[3] = v + 2;
                sp->corners[0]->uv = 0x8000;
                sp->corners[1]->uv = 0x803F;
                sp->corners[2]->uv = 0xBF00;
                sp->corners[3]->uv = 0xBF3F;
                subdivideAndDrawCellQuad(sp->corners, sp->subdivision, (Unk80096630_c *)sp, 4);
                continue;
            }
            {
                u_long *p;
                u_long *n;

                word = 0x4ED68000;
                a = 0x39803F;
                v = &sp->edge[(k + 1) & 1];
                p = sp->packetCursor;
                n = p + 13;
                p[0] = ((u_long)n << 8 >> 8) | 0x0C000000;
                ((u16 *)p)[18] = 0xBF00;
                p[3] = word;
                p[6] = a;
                ((u16 *)p)[24] = 0xBF3F;
                a = v->color;
                b = v->screenXY;
                v += 2;
                p[1] = a;
                p[2] = b;
                a = v->color;
                b = v->screenXY;
                v = &sp->edge[k & 1];
                p[7] = a;
                p[8] = b;
                a = v->color;
                b = v->screenXY;
                v += 2;
                p[4] = a;
                p[5] = b;
                a = v->color;
                b = v->screenXY;
                p[10] = a;
                p[11] = b;
                sp->packetCursor = n;
            }
        }
    }
    last = sp->packetCursor;
    if (prim != last)
    {
        last -= 13;
        linkPacketChain_l(ot, prim, last, c2);
        prim = sp->packetCursor;
    }
    return prim;
}
#undef XY_96A48
#undef COL_96A48
#undef CLIP_96A48

u_long *drawCellSky(TerrainGrid *grid, u_long *ot, u_long *prim)
{
    u_long *t;
    t = drawCellSkyGrid(grid, ot, prim);
    return drawCellSkyBands(ot, t);
}
