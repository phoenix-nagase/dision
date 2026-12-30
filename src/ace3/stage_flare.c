#include "ace3/effect_render.h"

/* Two words copied as one. */
typedef struct {
    s32 w[2];
} FlareDirectionWords;

/* What initStageFlareGeometry fills: a direction, the four corners and a short direction. */
typedef struct {
    s32 effectFlags;
    s32 f4;
    FlareDirectionWords flareDirection;
    SVECTOR flareCorners[4];
    FlareDirectionWords f30;
} FlareGeometry;

void initStageFlareGeometry(void *geometry)
{
    FlareGeometry *out = geometry;
    SVECTOR *sv = (SVECTOR *)0x1F80001C;
    MATRIX *m;
    SVECTOR *o;
    int i;
    int k;
    s32 v;

    v = *(s32 *)((char *)stageScene->terrain.environment + 0x3C);
    sv->vz = 0;
    *(s32 *)sv = v;
    RotMatrixYXZ((SVECTOR *)0x1F80001C, (MATRIX *)0x1F800024);
    m = (MATRIX *)0x1F800024;
    gte_SetRotMatrix(m);
    gte_mtc2z(0);
    gte_mtc2(0x4000, 1);
    out->effectFlags = 0;
    gte_rtv0_1();
    gte_stsv(sv);
    o = out->flareCorners;
    i = 0;
    k = 0x4000;
    out->flareDirection = *(FlareDirectionWords *)sv;
    for (; i < 4; i++) {
        sv->vx = ((i & 1) * 2 - 1) * 442;
        sv->vy = ((i & 2) - 1) * 442;
        sv->vz = k;
        gte_ldv0(sv);
        gte_rtv0();
        gte_stsv(o);
        o++;
    }
    gte_mtc2z(0);
    gte_mtc2(0x1000, 1);
    gte_rtv0();
    gte_stsv(sv);
    *(FlareDirectionWords *)o = *(FlareDirectionWords *)sv;
}

/* Two words copied as one. */
typedef struct {
    s32 f0;
    s32 f4;
} FlareFanDirection;

/* drawMirroredFlareFan's argument: a position at +8. */
typedef struct FlareFanSource {
    char pad0[8];
    FlareFanDirection flareDirection;
} FlareFanSource;

/* A vector read as unsigned halves. */
typedef struct {
    u16 vx;
    u16 vy;
    u16 vz;
    u16 pad;
} FlareFanVector;

/* A screen point, also copied as one word. */
typedef union {
    s32 w;
    DVECTOR v;
} FlareFanCenter;

/* drawMirroredFlareFan's work area on the scratchpad. */
typedef struct {
    FlareFanVector v;
    FlareFanCenter centerXY;
    VECTOR fanScale;
    MATRIX fanTransform;
    s32 rimXY[17];
} FlareFanWork;

/* The scratchpad as drawMirroredFlareFan uses it. */
typedef struct {
    u_long *orderingTable;
    u_long *packetCursor;
    s32 f8;
    s32 cameraY;
    s32 f10;
    char pad14[4];
    u16 cameraAngleZ;
    u16 projectionScale;
} FlareFanContext;

void drawMirroredFlareFan(FlareFanSource *a0, s32 a1)
{
    FlareFanContext *sp;
    FlareFanWork *work;
    MATRIX *m;
    u_long *p;
    u_long *q;
    u_long *next;
    u_long *ot;
    u_long *first;
    s16 *sn;
    u16 *tbl;
    u16 *tbl2;
    int d;
    int scale;
    int t;
    int i;
    int j;
    u_long tmp;
    int x;

    sp = (FlareFanContext *)0x1F800000;
    d = sp->cameraY;
    if (d < (s32)0xF8800000)
        return;
    work = (FlareFanWork *)((s32)sp | 0x1C);
    *(FlareFanDirection *)&work->v = a0->flareDirection;
    d = -(d >> 12) - (s16)work->v.vy;
    if (d > 0x7FFF) {
        work->v.vy = d >> 1;
        work->v.vx = (s16)work->v.vx >> 1;
        work->v.vz = (s16)work->v.vz >> 1;
    } else {
        work->v.vy = d;
    }
    gte_ldv0(work);
    gte_rtps();
    scale = ((s16)sp->projectionScale * 1200) / 4096;
    work->fanScale.vy = scale;
    if (d >= 0x2001) {
        work->fanScale.vx = scale;
        if (d >= 0x4001)
            d = 0x4000;
    } else {
        i = scale / 3;
        work->fanScale.vx = (scale - i) * d / 8192 + i;
    }
    gte_cfc2_n(i, 31);
    if (i < 0)
        return;
    gte_stsxy(&work->centerXY);
    scale = work->fanScale.vy;
    if (abs(work->centerXY.v.vx) > scale + 0xA0)
        return;
    if (abs(work->centerXY.v.vy) > scale + RENDER_CENTER_Y)
        return;
    gte_ldfc0();
    gte_ldrgbdir(a1);
    d >>= 3;
    gte_lddp(d);
    p = sp->packetCursor;
    q = p + 2;
    gte_dpcs_b();
    p[0] = ((u_long)q << 8 >> 8) | 0x01000000;
    p[1] = 0xE6000002;
    gte_mfc2(a1, 22);
    m = &work->fanTransform;
    *(s32 *)&work->v = 0;
    work->v.vz = -sp->cameraAngleZ;
    buildYxzRotationQ12((SVECTOR *)work, m);
    work->fanScale.vz = 0;
    ScaleMatrix(m, &work->fanScale);
    gte_SetRotMatrix(m);
    work->fanTransform.t[0] = work->centerXY.v.vx;
    work->fanTransform.t[1] = work->centerXY.v.vy;
    work->fanTransform.t[2] = 0;
    gte_SetTransMatrix(m);
    i = 0;
    sn = anglePairCos;
    tbl2 = (u16 *)(sn - 1);
    d = ((s32)gameDisplayState->presentationCount << 6) & 0xFFF;
    x = d << 1;
    work->centerXY.v.vx += (s16)sn[d * 2] >> 9;
    d = x & 0xFFF;
    work->v.vx = (s16)tbl2[d * 2] >> 4;
    work->v.vy = 0x1000;
    work->v.vz = 0;
    tbl = tbl2;
    while (i < 16) {
        gte_ldv0(work);
        gte_rtv0tr();
        d = (d + 0x555) & 0xFFF;
        j = i + 1;
        *(s32 *)&work->v = *(s32 *)((j << 10) + (s32)tbl);
        work->v.vx += (s16)tbl[d * 2] >> 3;
        gte_stsv(&work->rimXY[i]);
        i = j;
    }
    work->rimXY[16] = work->rimXY[0];
    for (i = 0; i < 16; i += 2) {
        next = q + 9;
        q[0] = ((u_long)next << 8 >> 8) | 0x08000000;
        q[1] = 0x3A030303;
        q[3] = a1;
        q[5] = 0x30303;
        q[7] = 0x30303;
        q[2] = work->rimXY[i];
        *(FlareFanCenter *)&q[4] = work->centerXY;
        q[6] = work->rimXY[i + 1];
        q[8] = work->rimXY[i + 2];
        q = next;
    }
    p = q;
    p[0] = 0x01000000;
    p[1] = 0xE6000000;
    ot = sp->orderingTable + 0x1E;
    first = sp->packetCursor;
    addPrims_l(ot, first, p, tmp);
    sp->packetCursor = p + 2;
    gte_SetRotMatrix(&stageScene->viewMatrix);
#ifdef REGION_INTERNATIONAL
    gte_ctc2z(5);
    gte_ctc2z(6);
    gte_ctc2z(7);
#else
    gte_SetTransMatrix(&stageScene->viewMatrix);
#endif
}

/* An 8-byte vector copied by words. */
typedef union {
    SVECTOR v;
    s32 w[2];
} FlareVector;

/* The record drawStageFlare draws: flags, a level, the centre and four corners. */
typedef struct StageFlareSource {
    s32 effectFlags;
    s32 gradientStrength;
    FlareVector flareDirection;
    SVECTOR flareCorner0;
    SVECTOR flareCorner1;
    SVECTOR flareCorner2;
    SVECTOR flareCorner3;
} StageFlareSource;

/* The scratchpad work area of drawStageFlare at 0x1F80001C. */
typedef struct {
    FlareVector flareDirection;
    s16 centerX;
    s16 centerY;
    s32 flareStrengthQ12;
    s32 colorCommandOrLayerLevel;
    char pad14[8];
    s16 x, y;
    s32 pad20;
    u32 uv0, uv1;
    u16 uv2, uv3;
    SVECTOR rotationAnglesOrCorner;
    SVECTOR topMidpoint;
    SVECTOR leftMidpoint;
    MATRIX f48;
    MATRIX quarterTurnMatrix;
} FlareLayerWork;

/* The scratchpad header as drawStageFlare reads it. */
typedef struct {
    u_long *orderingTable;
    u_long *packetCursor;
    s32 f8;
    s32 cameraY;
    char pad10[0xA];
    u16 projectionScale;
} FlareDrawContext;

void emitFlareLayers(FlareLayerWork *P, FlareDrawContext *b)
{
    FlareLayer *t = flareLayers;
    POLY_FT4 *p = (POLY_FT4 *)b->packetCursor;
    int n = 0;
    int d, i, w, k, a3;
    POLY_FT4 *q;
    int x, y;

    for (; n < 10; n++, t++) {
        d = P->colorCommandOrLayerLevel - t->threshold;
        if (d <= 0) {
            continue;
        } else {
            d = d | (((u32)d << 16) | ((u32)d << 8));
            w = t->scale;
            P->x = (P->centerX * w) / 4096;
            P->y = (P->centerY * w) / 4096;
            w = t->kind;
            /* FAKE(asm): retain the layer cursor in t5 and packet color in t6. */
            __asm__ volatile("" : : "r"(t));
            if (w < 2) {
                u32 clut;
                a3 = w * 32 + 0xC0;
                clut = ((u32)t->clut << 16) | (u16)(a3 | 0x2000);
                P->uv1 = (a3 + 31) | 0x382000;
                P->uv2 = a3 | 0x3F00;
                P->uv3 = (a3 + 31) | 0x3F00;
                P->uv0 = clut;
                w = t->radius;
                for (i = 0; i < 4; i++) {
                    p->tag = (((unsigned)(p + 1) << 8) >> 8) | 0x09000000;
                    *(u32 *)&p->r0 = d | 0x2E000000;
                    *(u32 *)&p->u0 = P->uv0;
                    *(u32 *)&p->u1 = P->uv1;
                    *(u16 *)&p->u2 = P->uv2;
                    *(u16 *)&p->u3 = P->uv3;
                    *(int *)&p->x3 = *(int *)&P->x;
                    x = P->x;
                    if (i & 1)
                        p->x2 = x + w;
                    else
                        p->x2 = x - w;
                    p->x0 = p->x2;
                    p->x1 = P->x;
                    y = P->y;
                    if (i >> 1)
                        p->y1 = y + w;
                    else
                        p->y1 = y - w;
                    p->y0 = p->y1;
                    p->y2 = P->y;
                    p++;
                }
            } else {
                u32 clut;
                k = (w & 1) << 4;
                a3 = k + 0xE0;
                q = p + 1;
                p->tag = (((unsigned)q << 8) >> 8) | 0x09000000;
                *(u32 *)&p->r0 = d | 0x2E000000;
                clut = ((u32)t->clut << 16) | a3;
                *(u32 *)&p->u1 = (k + 0xEF) | 0x380000;
                *(u16 *)&p->u2 = a3 | 0xF00;
                *(u16 *)&p->u3 = (k + 0xEF) | 0xF00;
                *(u32 *)&p->u0 = clut;
                w = t->radius;
                p->x0 = P->x - w;
                p->y0 = P->y - w;
                p->x1 = P->x + w;
                p->y1 = P->y - w;
                p->x2 = P->x - w;
                p->y2 = P->y + w;
                p->x3 = P->x + w;
                p->y3 = P->y + w;
                p = q;
            }
        }
    }

    {
        u_long *last = (u_long *)(p - 1);
        u_long *ot = b->orderingTable;
        u_long *first = b->packetCursor;
        u_long tag;
        addPrims_l(ot, first, last, tag);
        b->packetCursor = (u_long *)p;
    }
}

void drawStageFlare(StageFlareSource *e, s32 mode, s32 depth)
{
    FlareLayerWork *w = (FlareLayerWork *)0x1F80001C;
    FlareDrawContext *sp = (FlareDrawContext *)0x1F800000;
    u_long *p;
    u_long *q;
    u_long *next;
    u_long *last;
    u_long *ot;
    u_long *first;
    u_long tmp;
    s32 x;
    s32 y;
    s32 s;
    s32 i;
    s32 v;
    s32 k;
    s32 lim;
    s32 h;
    s32 tx;
    s32 ty;
    s32 neg;
    enum { FLARE_LIMIT = 0xB0 + RENDER_CENTER_Y + 16 };

#ifdef REGION_INTERNATIONAL
    /* The two scratchpad stores fill the delay before projection. */
    x = e->flareDirection.w[0];
    y = e->flareDirection.w[1];
    gte_mtc2(x, 0);
    gte_mtc2(y, 1);
    w->flareDirection.w[0] = x;
    w->flareDirection.w[1] = y;
    gte_rtps_b();
#else
    w->flareDirection = e->flareDirection;
    gte_ldv0(w);
    gte_rtps();
#endif
    p = sp->packetCursor;
    p[1] = 0x2E808080;
    p[3] = 0x4F162080;
    p[5] = 0x0039209F;
    ((s16 *)p)[14] = 0x3F80;
    ((s16 *)p)[18] = 0x3F9F;
#ifdef REGION_INTERNATIONAL
    gte_cfc2(x, 31);
    gte_swc2o(w, 14, 8);
    if (x < 0)
        return;
    x = abs(w->centerX);
    y = abs(w->centerY);
    if (x > 0xB0)
        return;
#else
    gte_cfc2_n(i, 31);
    if (i < 0)
        return;
    gte_stsxy((s32 *)0x1F800024);
    x = abs(w->centerX);
    if (x > 0xB0)
        return;
    y = abs(w->centerY);
#endif
    if (y > RENDER_CENTER_Y + 16)
        return;
    if (mode & 0xFF00) {
#ifdef REGION_INTERNATIONAL
        gte_lwc2o(e, 0, 0x10);
        gte_lwc2o(e, 1, 0x14);
        gte_lwc2o(e, 2, 0x18);
        gte_lwc2o(e, 3, 0x1C);
        gte_lwc2o(e, 4, 0x20);
        gte_lwc2o(e, 5, 0x24);
        s = x + y;
        gte_rtpt_1();
#else
        s32 x2, y2;

        gte_ldv0(&e->flareCorner0);
        gte_ldv1(&e->flareCorner1);
        gte_ldv2(&e->flareCorner2);
        gte_rtpt();
        s = x + y;
#endif
        w->flareStrengthQ12 = ((FLARE_LIMIT - s) << 12) / FLARE_LIMIT;
#ifdef REGION_INTERNATIONAL
        gte_swc2o(p, 12, 8);
        gte_swc2o(p, 13, 0x10);
        gte_swc2o(p, 14, 0x18);
        gte_lwc2o(e, 0, 0x28);
        gte_lwc2o(e, 1, 0x2C);
        s = 0xD0 - s;
        gte_rtps_b();
        next = p + 10;
        p[0] = ((u_long)next << 8 >> 8) | 0x09000000;
        gte_swc2o(p, 14, 0x20);
#else
        gte_stsxy3(&p[2], &p[4], &p[6]);
        gte_ldv0(&e->flareCorner3);
        gte_rtps();
        next = p + 10;
        x2 = w->centerX;
        y2 = w->centerY;
        p[0] = ((u_long)next << 8 >> 8) | 0x09000000;
        s = 0xD0 - (abs(x2) + abs(y2));
        gte_stsxy(&p[8]);
#endif
        p = next;
        if (s > 0) {
            *(s32 *)&w->rotationAnglesOrCorner = 0;
            w->rotationAnglesOrCorner.vz = ((u16)w->centerX << 2) + ((u16)w->centerY << 3);
            RotMatrix((SVECTOR *)0x1F80004C, (MATRIX *)0x1F800064);
            gte_SetRotMatrix((MATRIX *)0x1F800064);
            h = s >> 2;
            i = h + 0x17;
            s = h + 0xE;
            w->colorCommandOrLayerLevel = (i << 16) | (i << 8) | i | 0x2E000000;
            w->rotationAnglesOrCorner.vz = 0x400;
            RotMatrix((SVECTOR *)0x1F80004C, (MATRIX *)0x1F800084);
            tx = w->centerX;
            gte_ctc2(tx, 5);
            ty = w->centerY;
            gte_ctc2(ty, 6);
            gte_ctc2(sp->projectionScale, 7);
            neg = -s;
#ifdef REGION_INTERNATIONAL
            /* Pack the corner and two edge midpoints directly into V0, V1 and V2. */
            x = (u16)neg;
            neg = (u32)neg << 16;
            gte_mtc2(x | neg, 0);
            gte_mtc2z(1);
            gte_mtc2(neg, 2);
            gte_mtc2z(3);
            gte_mtc2(x, 4);
            gte_mtc2z(5);
#else
            w->rotationAnglesOrCorner.vx = neg;
            w->rotationAnglesOrCorner.vy = neg;
            w->rotationAnglesOrCorner.vz = 0;
            w->topMidpoint.vx = 0;
            w->topMidpoint.vy = neg;
            w->topMidpoint.vz = 0;
            w->leftMidpoint.vx = neg;
            w->leftMidpoint.vy = 0;
            w->leftMidpoint.vz = 0;
            gte_ldv0((SVECTOR *)0x1F80004C);
            gte_ldv1((SVECTOR *)0x1F800054);
            gte_ldv2((SVECTOR *)0x1F80005C);
#endif
            for (i = 0; i < 4; i++) {
                if (i != 0)
                    composeGteRotation(&w->quarterTurnMatrix);
                q = p + 1;
                q[7] = *(s32 *)&w->centerX;
                gte_rtpt_b();
                p[0] = ((u_long)(p + 10) << 8 >> 8) | 0x09000000;
                ((s16 *)q)[12] = 0x3FA0;
                q[2] = 0x4F5620A0;
                q[4] = 0x003920BF;
                ((s16 *)q)[16] = 0x3FBF;
                q[0] = w->colorCommandOrLayerLevel;
                gte_swc2o(p, 12, 8);
                if (i & 1) {
                    gte_swc2o(p, 14, 0x10);
                    gte_swc2o(p, 13, 0x18);
                } else {
                    gte_swc2o(p, 13, 0x10);
                    gte_swc2o(p, 14, 0x18);
                }
                p += 10;
            }
            gte_SetRotMatrix(&stageScene->viewMatrix);
#ifdef REGION_INTERNATIONAL
            gte_ctc2z(5);
            gte_ctc2z(6);
            gte_ctc2z(7);
#else
            gte_SetTransMatrix(&stageScene->viewMatrix);
#endif
        }
        last = p - 10;
        ot = sp->orderingTable;
        first = sp->packetCursor;
        addPrims_l(ot + 0xFFE, first, last, tmp);
        sp->packetCursor = p;
    } else {
        if (!(mode & 0xFF))
            return;
        s = x + y;
        w->flareStrengthQ12 = ((FLARE_LIMIT - s) << 12) / FLARE_LIMIT;
    }
    k = mode & 0xFF;
    if (k == 0)
        return;
    if (w->flareStrengthQ12 > 0x800) {
        if (k == 1) {
            u_long *t;
            u_long tag;
            s32 wh;
            s32 c;

            e->effectFlags |= 1;
            c = (w->flareStrengthQ12 - 0x800) * 80 / 2048;
            c |= (c << 16) | (c << 8);
            wh = RENDER_SIZE_WH;
            tag = *sp->orderingTable | 0x03000000;
            t = sp->packetCursor;
            t[0] = tag;
            *sp->orderingTable = (u_long)t << 8 >> 8;
            t[1] = c | 0x62000000;
            ((s16 *)t)[4] = -0xA0;
            ((s16 *)t)[5] = -RENDER_CENTER_Y;
            t[3] = wh;
            sp->packetCursor = t + 4;
        } else {
            e->effectFlags |= 2;
            e->gradientStrength = (w->flareStrengthQ12 - 0x800) << 1;
        }
        v = w->flareStrengthQ12;
        if (v > 0xC00)
            w->flareStrengthQ12 = 0x3000 - v * 3;
    }
    s = ((w->flareStrengthQ12 - 0x200) >> 5) + 0x18;
    if (s > 0xF0)
        s = 0xF0;
    else
        s += rand() & 7;
    depth -= 0x380000;
    lim = sp->cameraY;
    if (depth < lim)
        s -= (lim - depth) >> 14;
    if (s > 0) {
        w->colorCommandOrLayerLevel = s;
        emitFlareLayers(w, sp);
    }
}
