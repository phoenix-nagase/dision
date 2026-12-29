#include "ace3/effect_render.h"

/* One point of drawActivePointEffects's input. */
typedef struct {
    s16 age;
    char pad2[2];
    s32 x;
    s32 y;
    s32 z;
    char pad10[8];
    u16 drawParams;
    u16 baseSize;
} PointDrawSlot;

/* drawActivePointEffects's input: a mask of live points for each group. */
typedef struct PointEffectPoolView {
    u32 activeMasks[3];
    PointDrawSlot slots[3][0x20];
} PointEffectPoolView;

/* A projected point kept for the second pass. */
typedef struct {
    s32 xy;
    s16 otz;
    s16 size;
} ProjectedEffectPoint;

/* drawActivePointEffects's work area on the scratchpad. */
typedef struct {
    u_long *orderingTable;
    u_long *packetCursor;
    s32 blendSelector;
    s32 drawVariant;
    s32 rotationAngle;
    char pad14[0x14];
    u32 projectedMasks[4];
    MATRIX savedRotation;
    s32 loadedRotationIndex;
    char pad5C[4];
    s32 colorCommand;
    ProjectedEffectPoint projectedPoints[1];
} PointProjectionWork;

/* The scratchpad as drawActivePointEffects uses it. */
typedef struct {
    u_long *orderingTable;
    u_long *packetCursor;
    s32 cameraX;
    s32 cameraY;
    s32 cameraZ;
    char pad14[4];
    u16 cameraAngleZ;
    u16 projectionScale;
} PointDrawContext;

void drawActivePointEffects(PointEffectPoolView *a0)
{
    PointDrawContext *sp;
    PointProjectionWork *work;
    PointDrawSlot *pt;
    ProjectedEffectPoint *out;
    u32 mask;
    int n;
    int j;
    int bit;
    int a; /* FAKE(var): retail keeps a2 for the x offset, the shift, the screen x and y, the context word and the point's flags in turn; apart they take other registers */
    int b; /* FAKE(var): likewise a0: the y offset, the packed xy, the projection distance, the depth and the handler index */
    int c; /* FAKE(var): likewise a3: the z offset and the screen point */
    int size;
    int u;

    sp = (PointDrawContext *)0x1F800000;
    work = (PointProjectionWork *)0x1F80001C;
    n = 0;
    for (j = 0; j < 3; j++) {
        mask = a0->activeMasks[j];
        work->projectedMasks[j] = 0;
        if (mask == 0)
            continue;
        pt = a0->slots[j];
        for (bit = 0; mask != 0; bit++, pt++, mask >>= 1) {
            if (!(mask & 1))
                continue;
            if (pt->age < 0)
                continue;
            a = (pt->x - sp->cameraX) >> 12;
            if ((u32)(a + 0x8000) > 0xFFFF)
                continue;
            b = (pt->y - sp->cameraY) >> 12;
            if ((u32)(b + 0x8000) > 0xFFFF)
                continue;
            c = (pt->z - sp->cameraZ) >> 12;
            if ((u32)(c + 0x8000) > 0xFFFF)
                continue;
            u = pt->baseSize;
            work->projectedPoints[n].size = u;
            size = (s16)u;
            if (size < 0x100 && abs(a) + abs(b) + abs(c) < 0x400) {
                b = ((u32)(a << 17) >> 16) | (b << 17);
                c <<= 1;
                a = 1;
            } else {
                b = (a & 0xFFFF) | (b << 16);
                a = 0;
            }
            gte_mtc2(b, 0);
            gte_mtc2(c, 1);
            b = (s16)sp->projectionScale;
            gte_rtps_b();
            size *= b;
            gte_mfc2(b, 27);
            if (b < (s16)sp->projectionScale)
                continue;
            b >>= a;
            size /= b;
            if (size == 0)
                continue;
            gte_mfc2_n(c, 14);
            a = (s16)c;
            work->projectedPoints[n].size = size;
            if (abs(a) > size + 0xA0)
                continue;
            a = c >> 16;
            if (abs(a) > size + RENDER_CENTER_Y)
                continue;
            b = (b >> 3) - 1;
            work->projectedPoints[n].xy = c;
            if (b >= 0xFFF)
                b = 0xFFE;
            else if (b < 0)
                b = 0;
            work->projectedPoints[n].otz = b;
            n++;
            work->projectedMasks[j] |= 1 << bit;
        }
    }
    if (n == 0)
        return;
    gte_ReadRotMatrix(&work->savedRotation);
    gte_mtc2z(1);
    n = 0;
    j = 0;
    work->loadedRotationIndex = -1;
    work->orderingTable = sp->orderingTable;
    work->packetCursor = sp->packetCursor;
    a = *(s32 *)((char *)stageScene->effectSettings + 0x10);
    work->colorCommand = ((u32)(a << 8) >> 8) | 0x2E000000;
    for (; j < 2; j++) {
        mask = work->projectedMasks[j];
        if (mask == 0)
            continue;
        pt = a0->slots[j];
        for (; mask != 0; mask >>= 1, pt++) {
            if (!(mask & 1))
                continue;
            work->rotationAngle = -(s16)sp->cameraAngleZ;
            a = (s16)pt->drawParams;
            b = ((u32)a >> 4) & 0xF;
            out = &work->projectedPoints[n];
            if (b >= 4)
                b = 3;
            n++;
            work->blendSelector = (a >> 8) & 3;
            work->drawVariant = a & 0xF;
            /* The quad writers see xy, otz and size as an SVECTOR and read the packed age and lifetime. */
            pointEffectDrawers[b]((PointEffectDrawState *)work, (SVECTOR *)out, (s32 *)pt);
        }
    }
    sp->packetCursor = work->packetCursor;
    gte_SetRotMatrix(&work->savedRotation);
}

void setPointQuadVertices(PointEffectDrawState *a0, POLY_FT4 *a1)
{
    int x;
    int y;
    int p;
    int q;
    int r;
    int s;
    int sn;

    x = a0->centerX;
    y = a0->centerY;
    p = (a0->rotationAngle >> 2) & 0xFFF;
    if (p != 0) {
        q = a0->loadedRotationIndex;
        r = *(s32 *)&a0->offsetX;
        if (p != q) {
            q = ((s32 *)anglePairs)[p];
            a0->loadedRotationIndex = p;
            sn = (u32)q >> 16;
            gte_ctc2(sn | (-q << 16), 0);
            gte_ctc2(sn, 2);
            gte_ctc2(q << 16, 1);
            gte_ctc2z(3);
            gte_ctc2(0x1000, 4);
        }
        if (r != 0) {
            gte_mtc2(r, 0);
            gte_rtv0();
            gte_mfc2(p, 25);
            gte_mfc2(q, 26);
            x += p;
            y += q;
        }
        r = (s16)a0->height;
        q = a0->width;
        q >>= 1;
        gte_mtc2(q | ((r >> 1) << 16), 0);
        s = (r + 1) >> 1;
        gte_rtv0_b();
        r = q | (-s << 16);
        gte_mfc2(p, 25);
        gte_mfc2(q, 26);
        gte_mtc2(r, 0);
        gte_rtv0();
        gte_mfc2(r, 25);
        gte_mfc2(s, 26);
    } else {
        x += a0->offsetX;
        y += a0->offsetY;
        p = (s16)a0->width >> 1;
        r = p;
        q = (s16)a0->height >> 1;
        s = (-(s16)a0->height + 1) >> 1;
    }
    a1->x0 = x - p;
    a1->y0 = y - q;
    a1->x1 = x + r;
    a1->y1 = y + s;
    a1->x2 = x - r;
    a1->y2 = y - s;
    a1->x3 = x + p;
    a1->y3 = y + q;
}

void drawPointFlash(PointEffectDrawState *c, SVECTOR *a, int *frame)
{
    int v = *frame;
    POLY_FT4 *p = c->packetCursor;
    int d = v >> 16;
    int scale;
    int left, right, top, bottom;

    if (d == 0)
        d = 1;
    v = (short)v;
    v = v * 10 / d + 6;
    d = *(s32 *)a;
    scale = a->pad;
    *(s32 *)&c->offsetX = 0;
    *(s32 *)&c->centerX = d;
    c->height = scale;
    c->width = scale;
    if (scale < 8)
        c->rotationAngle = 0;
    setPointQuadVertices(c, p);
    scale = scale < 17;
    /* Four columns of 64-pixel cells, halved for small quads. */
    d = (v & 3) * 64;
    left = d >> scale;
    right = ((d + 64) >> scale) - 1;
    d = (v >> 2) * 64;
    top = d >> scale;
    bottom = ((d + 64) >> scale) - 1;
    p->u0 = p->u2 = left;
    p->u1 = p->u3 = right;
    p->v0 = p->v1 = top;
    p->v2 = p->v3 = bottom;
    v = c->blendSelector;
    *(u_long *)&p->r0 = 0x2E838383;
    if (v) {
        p->clut = 0x4016;
        p->tpage = ((v & 3) << 5) | 0x17;
    } else {
        p->clut = 0x4056;
        p->tpage = 0x17;
    }
    if (!(v & 1)) {
        *(u_long *)(p + 1) = 0xE1000220;
        *(unsigned *)p = c->orderingTable[a->vz] | 0x0A000000;
        c->orderingTable[a->vz] = (u_long)p << 8 >> 8;
        c->packetCursor = (POLY_FT4 *)((u_long *)p + 11);
    } else {
        *(unsigned *)p = c->orderingTable[a->vz] | 0x09000000;
        c->orderingTable[a->vz] = (u_long)p << 8 >> 8;
        c->packetCursor = p + 1;
    }
}

void drawExpandingPointQuad(PointEffectDrawState *a0, SVECTOR *a1, s32 *a2)
{
    POLY_FT4 *prim;
    int n;
    int hi;
    int lo;
    int a;
    int b;
    int t;

    n = *a2;
    prim = a0->packetCursor;
    hi = n >> 16;
    if (hi == 0)
        hi = 1;
    lo = (s16)n;
    n = (lo << 12) / hi;
    hi = a1->pad;
    gte_mtc2(6, 25);
    gte_mtc2(10, 9);
    gte_mtc2(n, 8);
    n = a0->drawVariant;
    gte_mtc2(hi, 26);
    if (n != 0)
        hi <<= 1;
    gte_mtc2(hi, 10);
    a0->rotationAngle += lo << (n + 5);
    gte_gpl12_b();
    lo = a0->blendSelector;
    gte_ldfc123(0x3C);
    gte_ldrgbdir(0x2E535353);
    gte_mfc2(n, 26);
    gte_mfc2(hi, 25);
    a0->height = n;
    a0->width = n;
    gte_dpcs_b();
    if (!(lo & 1)) {
        prim->tpage = ((lo & 3) << 5) | 0x17;
        *(u_long *)(prim + 1) = 0xE1000220;
        *(u_long *)prim = a0->orderingTable[a1->vz] | 0x0A000000;
        a0->orderingTable[a1->vz] = (u_long)prim << 8 >> 8;
        a0->packetCursor = (POLY_FT4 *)((u_long *)prim + 11);
    } else {
        prim->tpage = 0x37;
        *(u_long *)prim = a0->orderingTable[a1->vz] | 0x09000000;
        a0->orderingTable[a1->vz] = (u_long)prim << 8 >> 8;
        a0->packetCursor = prim + 1;
    }
    if (n < 8)
        a0->rotationAngle = 0;
    n = n < 17;
    lo = (hi & 3) << 6;
    a = lo >> n;
    t = lo + 0x40;
    lo = (hi >> 2) << 6;
    b = t >> n;
    b--;
    prim->v0 = prim->v1 = lo >> n;
    prim->v2 = prim->v3 = ((lo + 0x40) >> n) - 1;
    prim->u0 = prim->u2 = a;
    prim->u1 = prim->u3 = b;
    prim->clut = 0x40D6;
    gte_strgbo(prim, 4);
    n = *(s32 *)a1;
    *(s32 *)&a0->offsetX = 0;
    *(s32 *)&a0->centerX = n;
    setPointQuadVertices(a0, prim);
}

void drawPointStripFrame(PointEffectDrawState *s, SVECTOR *t, int *a2)
{
    int v, mode, h;
    int scaled;
    POLY_FT4 *p;

    v = *a2;
    mode = s->drawVariant;
    p = s->packetCursor;
    h = v >> 16;
    v = (s16)v;
    if (h == 0)
        h = 1;
    p->clut = ((mode + 0x104) << 6) | 0x16;
    scaled = mode != 3 ? v * 6 : v << 3;
    v = (scaled / h) << 5;
    h = 0;
    if (mode >= 2) {
        if (mode == 3)
            h = 0x40;
        else
            h = 0x20;
    }
    *(u_short *)&p->u0 = (h << 8) | v;
    *(u_short *)&p->u1 = (h << 8) | (v + 0x1F);
    *(u_short *)&p->u2 = ((h + 0x1F) << 8) | v;
    *(u_short *)&p->u3 = ((h + 0x1F) << 8) | (v + 0x1F);
    mode = s->blendSelector;
    v = s->colorCommand;
    *(u_long *)&p->r0 = v;
    if (!(mode & 1)) {
        p->tpage = ((mode & 3) << 5) | 0x18;
        *(u_long *)(p + 1) = 0xE1000220;
        *(u_long *)p = s->orderingTable[t->vz] | 0x0A000000;
        s->orderingTable[t->vz] = (u_long)p << 8 >> 8;
        s->packetCursor = (POLY_FT4 *)((u_long *)p + 11);
    } else {
        p->tpage = 0x38;
        *(u_long *)p = s->orderingTable[t->vz] | 0x09000000;
        s->orderingTable[t->vz] = (u_long)p << 8 >> 8;
        s->packetCursor = p + 1;
    }
    v = (s16)t->pad;
    s->width = v;
    if (h < 0x40)
        v += (v >> 1);
    s->height = v;
    s->offsetX = 0;
    s->offsetY = (((v >> 3) - v) >> 1);
    *(int *)&s->centerX = *(int *)t;
    setPointQuadVertices(s, p);
}

void drawPulsingPointQuad(PointEffectDrawState *a0, SVECTOR *a1, s32 *a2)
{
    POLY_FT4 *prim;
    int n;
    int hi;
    int c;
    int v;
    int x;

    n = *a2;
    prim = a0->packetCursor;
    hi = n >> 16;
    n = (s16)n;
    a0->ascendingU = (n + hi) & 2;
    a0->baseU = ((hi & 1) << 6) + 0x80;
    if (hi == 0)
        hi = 1;
    n = (n << 12) / hi;
    if (n < 0x800) {
        int i = (n >> 1) & 0xFFF;

        hi = 0x1000 - anglePairCos[i * 2];
    } else {
        int i = ((n - 0x800) >> 1) & 0xFFF;

        hi = anglePairCos[i * 2];
    }
    c = a0->colorCommand;
    gte_lddp(0x1200 - (hi >> 1));
    gte_ldrgbdir(c);
    gte_ctc2((c & 0xFF) << 2, 21);
    c >>= 8;
    gte_ctc2((c & 0xFF) << 2, 22);
    gte_ctc2(((c >> 8) & 0xFF) << 2, 23);
    c = a1->pad;
    if (n < 0x800)
        n = c * (n + 0x2AA) / 0xAAA;
    else
        n = c;
    gte_dpcs_b();
    v = c * (hi + 0x2AA);
    if (v < 0)
        v += 0xFFF;
    hi = v >> 12;
    a0->width = n;
    n = hi < 0x11;
    a0->height = hi;
    c = *(s32 *)a1;
    a0->offsetY = ((v >> 15) - hi) >> 1;
    a0->offsetX = 0;
    *(s32 *)&a0->centerX = c;
    prim->clut = 0x40D6;
    prim->tpage = 0x37;
    prim->v1 = 0;
    prim->v0 = 0;
    prim->v2 = prim->v3 = (0x40 >> n) - 1;
    hi = a0->ascendingU;
    c = a0->baseU;
    if (hi != 0) {
        x = c >> n;
        prim->u0 = prim->u2 = x;
        x = ((c + 0x40) >> n) - 1;
    } else {
        x = ((c + 0x40) >> n) - 1;
        prim->u0 = prim->u2 = x;
        x = c >> n;
    }
    prim->u1 = prim->u3 = x;
    gte_strgbo(prim, 4);
    setPointQuadVertices(a0, prim);
    *(u_long *)prim = a0->orderingTable[a1->vz] | 0x09000000;
    a0->orderingTable[a1->vz] = (u_long)prim << 8 >> 8;
    a0->packetCursor = prim + 1;
}
