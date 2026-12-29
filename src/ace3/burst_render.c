#include "ace3/effect_render.h"

int packDirectionPitchYaw(void *a0)
{
    int x, y, z, r, n;
    SVECTOR *a = a0;

    x = a->vx;
    y = a->vz;
    z = a->vy;
    if (x == 0 && y == 0) {
        r = 0;
        if (z > 0)
            n = -0x400;
        else
            n = 0x400;
    } else {
        gte_mtc2(x, 9);
        gte_mtc2(y, 10);
        r = ratan2(x, y);
        gte_sqr0_b();
        gte_mfc2(x, 25);
        gte_mfc2(y, 26);
        n = ratan2(-z, approximateSquareRoot(x + y));
    }
    return (r << 16) | (n & 0xFFFF);
}

void ageActiveBursts(int *flags) {
    struct S { unsigned short a; short b; char pad[0x14]; };
    unsigned m = *flags;
    struct S *p = (struct S *)(flags + 1);
    int i = 0;

    if (m == 0) return;
    do {
        if (m & 1) {
            int v = p->a + 1;
            p->a = v;
            if ((short)v >= p->b) {
                *flags &= ~(1 << i);
            }
        }
        i++;
        p++;
        m = m >> 1;
    } while (m != 0);
}

/* The scratchpad header as drawScreenBurstRing reads it. */
typedef struct {
    u_long *orderingTable;
    u_long *packetCursor;
    s32 cameraX;
    s32 cameraY;
    s32 cameraZ;
    char pad14[6];
    u16 projectionScale;
} ScreenBurstContext;

/* A halfword of a packet. */
#define PKT_H(p, n) (((s16 *)(p))[n])

void drawScreenBurstRing(BurstDrawRecord *e, BurstDrawWork *work)
{
    ScreenBurstRingWork *w = &work->first;
    ScreenBurstContext *sp;
    u_long *p;
    u_long *q;
    u_long *next; /* FAKE(var): retail keeps a2 for the header packet, the next packet and the closing packet in turn */
    u_long tmp;
    s32 n; /* FAKE(var): retail keeps s0 for the three offsets, the size, the slot index and the fade in turn; apart they take other registers */
    s32 d; /* FAKE(var): retail keeps t1 for the period and then the segment count */
    s32 m; /* FAKE(var): retail keeps t2 for the spin count and then the step shift */
    s32 flag;
    s32 sz;
    s32 u; /* FAKE(var): retail keeps v1 for the count seed and then the raw size */
    s32 i;
    s32 k; /* FAKE(var): retail keeps a0 for the size under test and then the table index */
    u_long *ot;
    u_long *first;

    sp = (ScreenBurstContext *)0x1F800000;
    n = (e->x - sp->cameraX) >> 12;
    w->cameraRelativePosition.vx = n;
    if (abs(n) > 0x7FFF)
        return;
    n = (e->y - sp->cameraY) >> 12;
    w->cameraRelativePosition.vy = n;
    if (abs(n) > 0x7FFF)
        return;
    n = (e->z - sp->cameraZ) >> 12;
    w->cameraRelativePosition.vz = n;
    if (abs(n) > 0x7FFF)
        return;
    gte_ldv0(&w->cameraRelativePosition);
    gte_rtps();
    d = e->lifetime;
    m = e->age;
    if (d <= 0)
        d = 1;
    if ((d >> 1) >= m)
        w->ringColor = 0x24;
    else
        w->ringColor = (d - m) * 72 / d;
    gte_cfc2_n(flag, 31);
    if (flag < 0)
        return;
    gte_mfc2(sz, 19);
    gte_swc2o(w, 14, 0x18);
    if (sz == 0)
        sz = 1;
    n = e->baseSize * (s16)sp->projectionScale / sz;
    n = rsin((m << 10) / d) * n / 4096;
    if (abs(w->center.xy.x) > n + 0xA0)
        return;
    if (abs(w->center.xy.y) > n + RENDER_CENTER_Y)
        return;
    w->outerRadius = n;
    n = (sz >> 3) - 0xC;
    if (n >= 0xFFF)
        n = 0xFFE;
    else if (n < 0)
        n = 0;
    w->otEntry = sp->orderingTable + n;
    n = w->ringColor;
    if (sz > 10000)
        n = (n * (0xB3B0 - sz) / 46000) & 0xFF;
    w->ringColor = n | (n << 8) | (n << 16);
    if (w->outerRadius < 2) {
        u_long *r;
        u_long t;

        t = *w->otEntry | 0x02000000;
        r = sp->packetCursor;
        r[0] = t;
        *w->otEntry = (u_long)r << 8 >> 8;
        r[1] = w->ringColor | 0x6A000000;
        r[2] = w->center.packed;
        r += 3;
        sp->packetCursor = r;
        return;
    }
    next = sp->packetCursor;
    next[0] = ((u_long)(next + 2) << 8 >> 8) | 0x01000000;
    next[1] = 0xE6000001;
    k = w->outerRadius;
    if (k < 5)
        m = 3;
    else if (k < 10)
        m = 2;
    else
        m = k < 0x2C;
    u = 0x20;
    d = u >> m;
    u = (u16)w->outerRadius;
    p = next + 2;
    if (w->outerRadius < 0x19) {
        u_long *last;

        last = (u_long *)(d * 0x1C + (s32)p - 0x1C);
        PKT_H(p, 8) = PKT_H(last, 12) = w->center.xy.x;
        PKT_H(p, 9) = PKT_H(last, 13) = w->center.xy.y + w->outerRadius;
        for (i = 1; i < d; i++) {
            next = p + 7;
            p[0] = ((u_long)next << 8 >> 8) | 0x06000000;
            p[1] = 0x32000000;
            p[3] = p[5] = w->ringColor;
            p[2] = w->center.packed;
            k = i << m;
            PKT_H(p, 12) = PKT_H(next, 8) = w->center.xy.x + w->ringSamples[k] * w->outerRadius / 4096;
            PKT_H(p, 13) = PKT_H(next, 9) = w->center.xy.y + w->ringSamples[k + 8] * w->outerRadius / 4096;
            p = next;
        }
        q = p + 7;
        p[0] = ((u_long)q << 8 >> 8) | 0x06000000;
        p[1] = 0x32000000;
        p[3] = p[5] = w->ringColor;
        next = q;
        p[2] = w->center.packed;
    } else {
        u_long *last;

        w->innerRadius = u - 0x18;
        last = (u_long *)(d * 0x24 + (s32)p - 0x24);
        PKT_H(p, 4) = PKT_H(p, 8) = PKT_H(last, 12) = PKT_H(last, 16) = w->center.xy.x;
        PKT_H(p, 5) = PKT_H(last, 13) = w->center.xy.y + w->innerRadius;
        PKT_H(p, 9) = PKT_H(last, 17) = w->center.xy.y + w->outerRadius;
        for (i = 1; i < d; i++) {
            next = p + 9;
            p[0] = ((u_long)next << 8 >> 8) | 0x08000000;
            p[1] = 0x3A000000;
            p[5] = 0;
            k = i << m;
            p[3] = p[7] = w->ringColor;
            PKT_H(p, 12) = PKT_H(next, 4) = w->center.xy.x + w->ringSamples[k] * w->innerRadius / 4096;
            PKT_H(p, 13) = PKT_H(next, 5) = w->center.xy.y + w->ringSamples[k + 8] * w->innerRadius / 4096;
            PKT_H(p, 16) = PKT_H(next, 8) = w->center.xy.x + w->ringSamples[k] * w->outerRadius / 4096;
            PKT_H(p, 17) = PKT_H(next, 9) = w->center.xy.y + w->ringSamples[k + 8] * w->outerRadius / 4096;
            p = next;
        }
        q = p + 9;
        p[0] = ((u_long)q << 8 >> 8) | 0x08000000;
        p[1] = 0x3A000000;
        p[5] = 0;
        next = q;
        p[3] = p[7] = w->ringColor;
    }
    next[0] = 0x01000000;
    next[1] = w->restoreMaskCommand;
    ot = w->otEntry;
    first = sp->packetCursor;
    addPrims_l(ot, first, next, tmp);
    sp->packetCursor = next + 2;
}

/* The scratchpad header as drawOrientedBurstRing reads it. */
typedef struct {
    u_long *orderingTable;
    u_long *packetCursor;
    s32 cameraX;
    s32 cameraY;
    s32 cameraZ;
} OrientedBurstContext;

/* The ordering-table slot for the last depth. */
#define A61C_SLOT() \
    gte_mfc2_n(sz, 19); \
    n = (sz >> 3) - 0xC; \
    if (n >= 0xFFF) \
        n = 0xFFE; \
    else if (n < 0) \
        n = 0; \
    w->otSlot = sp->orderingTable + n

void drawOrientedBurstRing(BurstDrawRecord *e, BurstDrawWork *work)
{
    OrientedBurstRingWork *w = &work->second;
    OrientedBurstContext *sp;
    u_long *p;
    MATRIX *m;
    s32 d;
    s32 n; /* FAKE(var): retail keeps s0 for the three offsets, the spin count and the slot index in turn; apart they take other registers */
    s32 t;
    s32 sz;
    s32 c;
    s32 i;
    s32 a;
    s32 ta;
    s32 g;
    s32 b;

    sp = (OrientedBurstContext *)0x1F800000;
    n = (e->x - sp->cameraX) >> 12;
    w->relativeCenter.vx = n;
    if (abs(n) > 0x7FFF)
        return;
    n = (e->y - sp->cameraY) >> 12;
    w->relativeCenter.vy = n;
    if (abs(n) > 0x7FFF)
        return;
    n = (e->z - sp->cameraZ) >> 12;
    w->relativeCenter.vz = n;
    if (abs(n) > 0x7FFF)
        return;
    gte_ldv0(&w->relativeCenter);
    gte_rtv0();
    d = e->lifetime;
    n = e->age;
    if (d <= 0)
        d = 1;
    gte_mvlvtr();
    m = &w->ringMatrix;
    w->ringAngles.vx = e->pitch;
    w->ringAngles.vy = e->yaw;
    w->ringAngles.vz = n << 7;
    RotMatrixYXZ(&w->ringAngles, m);
    t = rsin((n << 10) / d) * e->baseSize / 4096;
    w->ringScale.vx = w->ringScale.vy = w->ringScale.vz = t;
    ScaleMatrix(m, &w->ringScale);
    SetMulMatrix(&w->savedRotation, m);
    gte_mtc2z(0);
    gte_mtc2z(1);
    gte_mtc2(0x0C000000, 2);
    gte_mtc2z(3);
    gte_mtc2(0x10000000, 4);
    gte_mtc2z(5);
    p = sp->packetCursor;
    gte_rtpt_1();
    if ((d >> 1) >= n)
        w->outerColor = 0x24;
    else
        w->outerColor = (d - n) * 72 / d;
    gte_stflg(&w->projectionFlags);
    if (w->projectionFlags >= 0) {
        gte_stsxy12(&w->innerXY, &w->outerXY);
        w->firstInnerXY = w->innerXY;
        w->firstOuterXY = w->outerXY;
        A61C_SLOT();
        if (n > 10000)
            w->outerColor = ((u32)(w->outerColor * (0xB3B0 - sz)) / 46000) & 0xFF;
    }
    w->firstProjectionFlags = w->projectionFlags;
    c = w->outerColor;
    w->outerColor = c | (c << 8) | (c << 16);
    for (i = 1; i < 16; i++) {
        a = w->anglePairs[i][0];
        ta = a * 3 / 4;
        b = w->anglePairs[i + 4][0];
        gte_mtc2((ta & 0xFFFF) | ((b * 3 / 4) << 16), 2);
        gte_mtc2((a & 0xFFFF) | (b << 16), 4);
        gte_rtpt();
        if (w->projectionFlags < 0) {
            gte_stflg(&w->projectionFlags);
            if (w->projectionFlags < 0)
                continue;
            gte_stsxy12(&w->innerXY, &w->outerXY);
            A61C_SLOT();
        } else {
            p[2] = 0x3A000000;
            p[6] = 0;
            p[3] = w->innerXY;
            p[5] = w->outerXY;
            p[1] = 0xE6000001;
            p[10] = 0xE6000000;
            gte_stflg(&w->projectionFlags);
            if (w->projectionFlags < 0)
                continue;
            p[4] = w->outerColor;
            p[8] = w->outerColor;
            gte_stsxy12(&w->innerXY, &w->outerXY);
            p[7] = w->innerXY;
            p[9] = w->outerXY;
            p[0] = *w->otSlot | 0x0A000000;
            *w->otSlot = (u_long)p << 8 >> 8;
            p += 11;
            A61C_SLOT();
        }
    }
    if (w->projectionFlags >= 0) {
        if (w->firstProjectionFlags >= 0) {
            p[2] = 0x3A000000;
            p[6] = 0;
            g = w->outerColor;
            p[1] = 0xE6000001;
            p[8] = g;
            p[4] = g;
            p[10] = w->restoreMaskCommand;
            p[3] = w->innerXY;
            p[5] = w->outerXY;
            p[7] = w->firstInnerXY;
            p[9] = w->firstOuterXY;
            p[0] = *w->otSlot | 0x0A000000;
            *w->otSlot = (u_long)p << 8 >> 8;
            p += 11;
        }
    }
    gte_SetRotMatrix(&w->savedRotation);
    gte_ctc2z(5);
    gte_ctc2z(6);
    gte_ctc2z(7);
    sp->packetCursor = p;
}

void drawBurstFan(BurstDrawRecord *e, BurstDrawWork *work)
{
    ScreenBurstContext *sp;
    u_long *p;
    DR_TPAGE *cmd;
    u_long mask, mode;
    u_long *g;
    u_long *next;
    u_long *last;
    u_long *ot;
    u_long *first;
    int x;
    int y;
    int q;
    int sz;
    int flag;
    u_long color;
    int i;
    int k;
    u_long tmp;

    sp = (ScreenBurstContext *)0x1F800000;
    x = (s32)((u32)e->x - sp->cameraX) >> 12;
    if ((u32)(x + 0x8000) > 0xFFFF)
        return;
    y = (s32)((u32)e->y - sp->cameraY) >> 12;
    if ((u32)(y + 0x8000) > 0xFFFF)
        return;
    q = (s32)((u32)e->z - sp->cameraZ) >> 12;
    if ((u32)(q + 0x8000) > 0xFFFF)
        return;
    gte_mtc2((u16)x | ((u32)y << 16), 0);
    gte_mtc2(q, 1);
    x = e->age;
    y = e->lifetime;
    gte_rtps_b();
    gte_nop();
    if (y <= 0)
        y = 1;
    q = (x * 4096) / y;
    y = e->baseSize * (s16)sp->projectionScale;
    y = (s32)((u32)y * rsin(q / 4)) / 4096;
    gte_cfc2_n(flag, 31);
    if (flag < 0)
        return;
    gte_mfc2(sz, 19);
    gte_mfc2(x, 14);
    if (sz == 0)
        sz = 1;
    y = y / sz;
    if (y <= 0)
        return;
    if (y >= 0xB5)
        y = 0xB4;
    if (abs(x >> 16) - y >= RENDER_CENTER_Y + 1)
        return;
    if (abs((s16)x) - y >= 0xA1)
        return;
    gte_ldrfc(0x30);
    gte_ldgfc(0x30);
    gte_ldbfc(0x30);
    gte_ldrgbdir(0x326F2FAF);
    sz = (sz >> 3) - 0xC;
    gte_dpcs_b();
    sz = (sz >> 3) - 0xC;
    if (sz >= 0xFFF)
        sz = 0xFFE;
    else if (sz < 0)
        sz = 0;
    work->first.otEntry = &sp->orderingTable[sz];
    gte_mfc2(sz, 22);
    gte_lddp(q);
    gte_ldrgbdir(sz);
    work->first.center.packed = x;
    work->first.outerRadius = y;
    gte_dpcs_b();
    if (y < 5)
        y = 3;
    else if (y < 0xA)
        y = 2;
    else
        y = y < 0x2C;
    sz = 0x20 >> y;
    gte_mfc2(q, 22);

    /* Enable mask writes and select the fan draw mode. */
    mask = 0xE6000001;
    mode = 0xE1000240;
    p = sp->packetCursor;
    g = p + 4;
    cmd = (DR_TPAGE *)(p + 2);
    p[0] = ((u_long)cmd << 8 >> 8) | 0x01000000;
    p[1] = mask;
    cmd->tag = ((u_long)g << 8 >> 8) | 0x01000000;
    last = (u_long *)(sz * 0x1C + (u_long)g - 0x1C);
    cmd->code[0] = mode;
    PKT_H(g, 8) = PKT_H(last, 12) = work->first.center.xy.x;
    PKT_H(g, 9) = PKT_H(last, 13) = work->first.center.xy.y + (u16)work->first.outerRadius;

    for (i = 1; i < sz; i++) {
        next = g + 7;
        g[0] = ((u_long)next << 8 >> 8) | 0x06000000;
        k = i << y;
        g[1] = q;
        g[5] = 0x30303;
        g[3] = 0x30303;
        g[2] = x;
        PKT_H(g, 12) = PKT_H(next, 8) = work->first.center.xy.x + (work->first.ringSamples[k] * work->first.outerRadius) / 4096;
        PKT_H(g, 13) = PKT_H(next, 9) = work->first.center.xy.y + (work->first.ringSamples[k + 8] * work->first.outerRadius) / 4096;
        g = next;
    }

    /* Link the last triangle to the draw mode and mask restores. */
    color = 0x30303;
    p = g + 9;
    g[0] = ((u_long)(g + 7) << 8 >> 8) | 0x06000000;
    g[1] = q;
    g[5] = color;
    g[3] = color;
    g[2] = x;
    cmd = (DR_TPAGE *)(g + 7);
    cmd->tag = ((u_long)p << 8 >> 8) | 0x01000000;
    cmd->code[0] = 0xE1000220;
    p[0] = 0x01000000;
    p[1] = work->first.restoreMaskCommand;
    ot = work->first.otEntry;
    first = sp->packetCursor;
    addPrims_l(ot, first, p, tmp);
    sp->packetCursor = p + 2;
}

void drawActiveBursts(u32 *a0)
{
    u32 m;
    BurstDrawWork *sp;
    BurstDrawRecord *e;
    int i;
    u16 v;
    u32 idx;

    m = a0[0];
    if (m == 0)
        return;
    sp = (BurstDrawWork *)0x1F80001C;
    for (i = 0; i < 32; i++) {
        sp->setup.ringSamples[i] = v = anglePairs[i * 0x100];
        if (i < 9)
            sp->setup.ringSamples[i + 0x20] = v;
    }
    if (stageEffects->effectFlags & 4)
        sp->setup.restoreMaskCommand = 0xE6000001;
    else
        sp->setup.restoreMaskCommand = 0xE6000000;
    gte_ReadRotMatrix(&sp->setup.savedRotation);
    for (e = (BurstDrawRecord *)(a0 + 1); m != 0; m >>= 1, e++) {
        if (m & 1) {
            idx = e->drawKind;
            if (idx < 3)
                burstDrawers[idx](e, sp);
        }
    }
}
