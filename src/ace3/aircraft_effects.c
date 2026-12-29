#include "ace3/effect_render.h"

DisplayScene *displayScene;

/* The drawing context drawTrailSprites appends to. */
typedef struct {
    char pad0[4];
    u_long *packetCursor;
    char pad8[0x3F0];
    u_long *nearOt;
    s32 filterAddress;
} TrailSpriteContext;

/* The trail drawTrailSprites draws. */
typedef struct {
    char pad0[4];
    s32 framePhase;
    char pad8[8];
    u32 trailSpriteBits;
    s16 startX;
    s16 startY;
    s16 startZ;
    char pad1A[2];
    s16 endX;
    s16 endY;
    s16 endZ;
    char pad22[0x22];
    s32 otOffset;
    s16 spreadX;
    s16 spreadY;
    s16 interpolationStart;
    s16 interpolationStep;
    char pad50[4];
    s16 spriteX;
    s16 spriteY;
    char pad58[4];
    s16 screenX;
    s16 screenY;
} TrailSpriteWork;

void drawTrailSprites(TrailSpriteContext *a0, TrailSpriteWork *a1);

/* A vector copied as two words. */
typedef union {
    SVECTOR s;
    s32 w[2];
} TrailVector;

/* The trail emitter's settings: a count and flag word, a colour, a packed far
   colour, two records of four vectors, two pairs of vectors and a word. */
typedef struct {
    char pad0[0xC];
    s32 trailCountAndFlags;
    s32 trailColor;
    s32 trailFarColor;
    TrailVector trailCorners[2][4];
    TrailVector f58[2][2];
    s32 packedSpriteStartStep;
} ThrottleTrailParams;

/* What the context's last word points at here. */
typedef struct {
    s32 packedZX;
    s16 f4;
    s16 throttle;
    char pad8[4];
    s32 trailHistory;
} ThrottleTrailFilter;

/* The trail as drawThrottleTrails fills it (TrailSpriteWork for the drawing half). */
typedef struct {
    s32 trailCount;
    s32 framePhase;
    s32 packedYWeights;
    u32 spriteHistory;
    u32 trailSpriteBits;
    TrailVector trailEndpoints[2];
    SVECTOR throttlePoint;
    TrailVector rimVertices[2];
    char pad3C[8];
    s32 otOffset;
    s16 spreadX;
    s16 spreadY;
    s32 packedSpriteStartStep;
    s32 freezeHistory;
    char pad54[0xC];
} ThrottleTrailWork;

typedef struct {
    char pad0[4];
    u_long *packetCursor;
    char pad8[4];
    s32 depthShift;
    ThrottleTrailWork trailWork;
    char pad70[0x3F6 - 0x70];
    s16 depthBias;
    u_long *nearOt;
    ThrottleTrailFilter *filter;
} ThrottleTrailContext;

/* The settings behind displayScene, as this function reads them. */
#define TRAIL_SET ((ThrottleTrailParams *)displayScene->secondary.effects)

void drawThrottleTrails(void *work)
{
    ThrottleTrailWork *t;
    ThrottleTrailFilter *src;
    TrailVector *r;
    u_long *p;
    u_long *q;
    u_long *ot;
    u_long *first;
    u_long tmp;
    s32 n;
    s32 dp;
    s32 w;
    s32 v;
    s32 a;
    s32 col;
    s32 i;

    w = TRAIL_SET->trailCountAndFlags;
    n = w & 0xFF;
    if (n <= 0)
        return;
    if (n >= 3)
        n = 2;
    src = ((ThrottleTrailContext *)work)->filter;
    ((ThrottleTrailContext *)work)->trailWork.trailCount = n;
    dp = src->throttle;
    t = &((ThrottleTrailContext *)work)->trailWork;
    if (dp <= 0)
        return;
    if (dp > 0x1000)
        dp = 0x1000;
    if ((w >> 8) & 0xFF)
        w = src->packedZX;
    else
        w = 0;
    *(s32 *)((char *)t + 8) = w;
    t->framePhase = gameDisplayState->frameCounter;
    if (t->framePhase & 1) {
        col = 0x333333;
    } else {
        gte_lddp(dp);
        gte_ldrgbdir(TRAIL_SET->trailColor);
        w = TRAIL_SET->trailFarColor;
        gte_ctc2((w & 0xFF) << 4, 21);
        w >>= 8;
        gte_ctc2((w & 0xFF) << 4, 22);
        gte_ctc2((w >> 4) & 0xFF0, 23);
        gte_dpcs();
        gte_mfc2_n(col, 22);
        col = (u32)(col << 8) >> 8;
    }
    t->freezeHistory = gameDisplayState->flags & 0x20000000;
    v = ((ThrottleTrailContext *)work)->filter->trailHistory;
    t->spriteHistory = v;
    if (t->freezeHistory == 0)
        t->spriteHistory = v << 2;
    t->packedSpriteStartStep = TRAIL_SET->packedSpriteStartStep;
    for (i = 0; i < n; i++) {
        r = (TrailVector *)((char *)TRAIL_SET + (i * 16 + 0x58));
        t->trailEndpoints[0] = r[0];
        t->trailEndpoints[1] = r[1];
        w = t->packedYWeights;
        if (w != 0) {
            a = (s16)w;
            if (a != 0) {
                if (a < 0)
                    a = TRAIL_SET->trailCorners[i][0].s.pad * -a;
                else
                    a = a * TRAIL_SET->trailCorners[i][1].s.pad;
                t->trailEndpoints[1].s.vy += a >> 12;
            }
            a = w >> 16;
            if (a != 0) {
                if (a < 0)
                    a = TRAIL_SET->trailCorners[i][3].s.pad * -a;
                else
                    a = a * TRAIL_SET->trailCorners[i][2].s.pad;
                t->trailEndpoints[1].s.vy += a >> 12;
            }
        }
        gte_mtc2((s32)t->trailEndpoints[0].s.vx, 9);
        gte_mtc2((s32)t->trailEndpoints[0].s.vy, 10);
        gte_mtc2((s32)t->trailEndpoints[0].s.vz, 11);
        gte_ctc2((s32)t->trailEndpoints[1].s.vx, 21);
        gte_ctc2((s32)t->trailEndpoints[1].s.vy, 22);
        gte_ctc2((s32)t->trailEndpoints[1].s.vz, 23);
        gte_lddp(dp);
        r = TRAIL_SET->trailCorners[i];
        gte_intpl_b();
        t->rimVertices[0] = r[0];
        t->rimVertices[1] = r[1];
        {
            s32 x, y, z;

            gte_mfc2_n(x, 25);
            t->throttlePoint.vx = x;
            gte_mfc2_n(y, 26);
            t->throttlePoint.vy = y;
            gte_mfc2_n(z, 27);
            t->throttlePoint.vz = z;
        }
        gte_ldv0(&t->rimVertices[0].s);
        gte_ldv1(&t->rimVertices[1].s);
        gte_ldv2(&r[2]);
        p = ((ThrottleTrailContext *)work)->packetCursor;
        p[5] = col;
        gte_rtpt_b();
        p[0] = ((u_long)(p + 9) << 8 >> 8) | 0x08000000;
        p[14] = col;
        p[1] = 0x3A030303;
        p[9] = ((u_long)(p + 18) << 8 >> 8) | 0x08000000;
        p[10] = 0x3A030303;
        if (t->freezeHistory == 0) {
            w = rand() & 0xFFF;
            if (w >= (0xF7E - dp) * 2)
                t->spriteHistory |= 1 << i;
        }
        t->trailSpriteBits = (t->spriteHistory >> i) & 0x55555555;
        gte_swc2o(p + 9, 12, 8);
        gte_swc2o(p + 9, 13, 0x20);
        gte_swc2o(p, 14, 8);
        p[3] = 0x10101;
        p[12] = 0x10101;
        gte_avsz3_b();
        t->spreadX = t->trailEndpoints[0].s.vx - t->rimVertices[1].s.vx;
        t->spreadY = t->trailEndpoints[0].s.vy - t->rimVertices[0].s.vy;
        gte_mfc2(w, 24);
        gte_ldv0(&t->trailEndpoints[0].s);
        gte_ldv1(&t->throttlePoint);
        gte_ldv2(&r[3]);
        p[7] = 0x30303;
        p[16] = 0x30303;
        gte_rtpt_b();
        w >>= ((ThrottleTrailContext *)work)->depthShift + 10;
        w = w + (4 - ((ThrottleTrailContext *)work)->depthBias);
        if (w < -0x4B)
            w = -0x4B;
        else if (w > 0x4C)
            w = 0x4C;
        w >>= 2;
        t->otOffset = w;
        gte_swc2o(p, 12, 0x18);
        q = p + 9;
        gte_swc2o(q, 12, 0x18);
        gte_swc2o(p, 13, 0x10);
        gte_swc2o(q, 13, 0x10);
        gte_swc2o(p, 14, 0x20);
        ot = (u_long *)(w * 4 + (s32)((ThrottleTrailContext *)work)->nearOt);
        first = ((ThrottleTrailContext *)work)->packetCursor;
        addPrims_l(ot, first, q, tmp);
        ((ThrottleTrailContext *)work)->packetCursor = p + 18;
        if (t->trailSpriteBits != 0)
            drawTrailSprites((TrailSpriteContext *)work, (TrailSpriteWork *)t);
        t->framePhase += 0x20;
    }
    if (t->freezeHistory == 0)
        ((ThrottleTrailContext *)work)->filter->trailHistory = t->spriteHistory;
}

void drawTrailSprites(TrailSpriteContext *a0, TrailSpriteWork *a1)
{
    u_long *buf;
    u_long *p;
    u_long *next;
    s16 *tbl;
    int k;
    int i;
    int sz;
    u32 bits;
    int t;
    int d;
    int v;
    int w;
    int idx;
    u_long *ot;
    u_long *first;
    u_long tmp;

    buf = a0->packetCursor;
    tbl = (s16 *)stageEffects;
    p = buf + 3;
    buf[0] = ((u_long)p << 8 >> 8) | 0x02000000;
    buf[1] = 0xE6000001;
    buf[2] = 0xE1000217;
    k = ((a0->filterAddress >> 3) - (a1->framePhase << 1)) & 0xFF;
    gte_ctc2((s32)a1->endX, 21);
    gte_ctc2((s32)a1->endY, 22);
    gte_ctc2((s32)a1->endZ, 23);
    i = 0;
    sz = a1->interpolationStep;
    bits = a1->trailSpriteBits;
    d = a1->interpolationStart - (tbl[k] & 0x7F);
    t = (gameDisplayState->displayBufferIndex != 0) << 8;
    for (; i < 16; i++, bits >>= 2) {
        if (bits == 0)
            break;
        d += sz;
        sz -= sz >> 6;
        k += 2;
        if (bits & 1) {
            gte_lddp(d);
            gte_mtc2((s32)a1->startX, 9);
            gte_mtc2((s32)a1->startY, 10);
            gte_mtc2((s32)a1->startZ, 11);
            gte_intpl();
            w = a1->spreadX;
            if (w != 0)
                a1->spriteX = ((tbl[k & 0xFF] % w) * (d + 0x200)) >> 11;
            else
                a1->spriteX = 0;
            w = a1->spreadY;
            if (w != 0) {
                w = tbl[(k + 1) & 0xFF] % w;
                a1->spriteY = w + ((w * d) >> 12);
            } else {
                a1->spriteY = 0;
            }
            gte_mfc2(w, 25);
            a1->spriteX += w;
            gte_mfc2(w, 26);
            a1->spriteY += w;
            gte_lwc2o(a1, 0, 0x54);
            gte_mfc2_n(v, 27);
            gte_mtc2(v, 1);
            next = p + 10;
            p[0] = ((u_long)next << 8 >> 8) | 0x09000000;
            p[1] = 0x01000000;
            p[2] = 0x80000000;
            gte_rtps_b();
            p[4] = 0x12B0160;
            p[5] = 0x10010;
            p[6] = 0x67000000;
            *(s16 *)((char *)p + 0x22) = 0x4AD6;
            p[9] = 0x50010;
            gte_swc2o(a1, 14, 0x5C);
            v = a1->screenX;
            w = (u16)a1->screenX;
            if (abs(v) < 0x99 && abs(a1->screenY) < RENDER_CENTER_Y - 1) {
                a1->screenX = w - 8;
                *(u16 *)&p[3] = (w + 0x98) & 0x3FF;
                w = t + RENDER_CENTER_Y;
                *(u16 *)((char *)p + 0xE) = (a1->screenY + w) & 0x1FF;
                a1->screenY -= 2;
                w = *(s32 *)&a1->screenX;
                *((u8 *)p + 0x20) = 0;
                *((u8 *)p + 0x21) = (k >> 1) & 0xF;
                p[7] = w;
                p = next;
            }
        }
    }
    if (p == buf + 3)
        return;
    buf = p;
    buf[0] = 0x02000000;
    buf[1] = 0xE6000000;
    buf[2] = 0xE1000220;
    idx = a1->otOffset - 2;
    if (idx < -0x13)
        idx = -0x13;
    ot = (u_long *)(idx * 4 + (s32)a0->nearOt);
    first = a0->packetCursor;
    addPrims_l(ot, first, buf, tmp);
    a0->packetCursor = buf + 3;
}

/* A screen point of drawMaskedPartFan's fan and its clip code. */
typedef struct {
    s32 xy;
    s32 code;
} PartFanPoint;

/* drawMaskedPartFan's work area. */
typedef struct {
    MATRIX f0;
    MATRIX fanTransform;
    s32 fanScaleWords[12];
    PartFanPoint fanPoints[18];
} PartFanWork;

/* The drawing context as drawMaskedPartFan uses it. */
typedef struct {
    char pad0[4];
    u_long *packetCursor;
    char pad8[8];
    MATRIX savedTransform;
    MATRIX fanTransform;
    MATRIX fanScaleMatrix;
    char pad70[0x10];
    SVECTOR fanCenter;
    SVECTOR rimVertices[16];
    char pad108[0x2F0];
    u_long *nearOt;
} PartFanContext;

void drawMaskedPartFan(void *work)
{
    PartFanContext *a0 = work;
    PartFanWork *w;
    SVECTOR *v;
    s16 *z;
    SVECTOR *u;
    s16 *tbl;
    s16 *a;
    s16 *b;
    MATRIX *m;
    PartFanPoint *e;
    PartFanPoint *n;
    u_long *p;
    u_long *q;
    u_long *next;
    int flags;
    int k1;
    int k2;
    int k3;
    int col;
    int i;
    int t;
    int c0;
    int code;
    int prevcode;
    int xy;
    int prevxy;
    u_long *ot;

    flags = stageEffects->effectFlags;
    col = *(s32 *)((char *)stageScene->terrain.environment + 0x70);
    if (!(flags & 4) || col == 0)
        return;
    w = (PartFanWork *)&a0->savedTransform;
    gte_ReadRotMatrix(w);
    gte_ReadRotMatrix_tr(w);
    gte_cfc2(flags, 8);
    gte_cfc2(prevxy, 9);
    v = &a0->fanCenter;
    w->fanPoints[0].xy = flags;
    w->fanPoints[0].code = prevxy;
    w->fanPoints[0].xy = packDirectionPitchYaw(v);
    m = &a0->fanTransform;
    ((SVECTOR *)&w->fanPoints[0])->vz = 0;
    RotMatrixYXZ(v, m);
    w->fanScaleWords[0] = 0x1000;
    w->fanScaleWords[2] = 0x999;
    w->fanScaleWords[1] = 0;
    w->fanScaleWords[3] = 0;
    w->fanScaleWords[4] = 0xC00;
    MulMatrix2(&a0->fanScaleMatrix, m);
    ((SVECTOR *)&w->fanPoints[0])->vx = 0;
    ((SVECTOR *)&w->fanPoints[0])->vy = 0;
    ((SVECTOR *)&w->fanPoints[0])->vz = 0xF0;
    ApplyMatrixSV(m, v, v);
    u = a0->rimVertices;
    i = 0;
    tbl = (s16 *)anglePairs;
    b = tbl + 1;
    a = tbl;
    z = &a0->rimVertices[0].vz;
    for (; i < 16; i++, z += 4, u++, b += 0x200, a += 0x200) {
        u->vx = *a / 64;
        z[-1] = (*b * 96) / 4096;
        z[0] = 0xDC;
        ApplyMatrixSV(&w->fanTransform, u, u);
    }
    gte_SetRotMatrix(w);
    gte_ldv0(&w->fanPoints[0]);
    p = a0->packetCursor;
    p[1] = 0xE6000000;
    gte_rtps_b();
    p[0] = a0->nearOt[0x13] | 0x01000000;
    a0->nearOt[0x13] = (u_long)p << 8 >> 8;
    p += 2;
    q = p + 2;
    p[0] = ((u_long)q << 8 >> 8) | 0x01000000;
    p[1] = 0xE6000002;
    gte_mfc2(flags, 14);
    n = &w->fanPoints[1];
    i = 0;
    e = &w->fanPoints[0];
    w->fanPoints[0].xy = flags;
    for (; i < 16; i++, e++, n++) {
        gte_ldv0(n);
        gte_rtps();
        e->code = getCenteredScreenOutcode((short *)e);
        gte_stsxy(n);
    }
    n[-1].code = getCenteredScreenOutcode((short *)(n - 1));
    xy = w->fanPoints[1].xy;
    code = w->fanPoints[1].code;
    c0 = w->fanPoints[0].code;
    n = &w->fanPoints[1];
    w->fanPoints[17].xy = xy;
    w->fanPoints[17].code = code;
    gte_mtc2(flags, 12);
    prevcode = n->code;
    n = &w->fanPoints[2];
    i = 0;
    k1 = 0x30303;
    k2 = 0x06000000;
    k3 = 0x32030303;
    prevxy = xy;
    for (; i < 16; i++, n++) {
        code = n->code;
        t = c0 & prevcode & code;
        prevcode = code;
        if (t != 0) {
            prevxy = n->xy;
        } else {
            xy = n->xy;
            gte_mtc2(prevxy, 13);
            gte_mtc2(xy, 14);
            q[2] = prevxy;
            prevxy = xy;
            gte_nclip_b();
            q[4] = prevxy;
            q[6] = flags;
            q[3] = k1;
            q[5] = col;
            gte_mfc2_n(t, 24);
            if (t > 0) {
                next = q + 7;
                q[0] = ((u_long)next << 8 >> 8) | k2;
                q[1] = k3;
                q = next;
            }
        }
    }
    q[0] = 0x01000000;
    q[1] = 0xE6000000;
    ot = a0->nearOt - 0x13;
    addPrims_lu(ot, p, q);
    a0->packetCursor = q + 2;
}

/* What drawThreeBladeRotor and its siblings fill for prepareRotorTransform and emitRotorBlades: the
   saved rotation and translation, then the draw parameters. */
typedef struct {
    MATRIX m;
    s16 hubX;
    s16 hubY;
    s16 hubZ;
    s16 f26;
    s32 bladeRadius;
    s32 rotorAngle;
    MATRIX scaledRotation;
    s32 otIndex;
    s32 hubXY;
    SVECTOR bladeVertices[3];
} RotorTransform;

typedef struct {
    u_long *orderingTable;
    POLY_FT4 *packetCursor;
    char pad8[4];
    s32 lodShift;
    RotorTransform scratch;
} RotorDrawContext;

int prepareRotorTransform(RotorTransform *, s32, int);
void emitRotorBlades(RotorDrawContext *, RotorTransform *, int, int);

int prepareRotorTransform(RotorTransform *p, s32 sh, int h)
{
    int a, b, c;
    int ta, tb;

    a = p->hubX << sh;
    b = p->hubY << sh;
    c = p->hubZ << sh;
    gte_mtc2((a & 0xFFFF) | (b << 16), 0);
    gte_mtc2(c, 1);
    a = p->rotorAngle;
    c = p->bladeRadius;
    gte_rtps_b();
    a = ((s32 *)anglePairs)[a & 0xFFF];
    c <<= sh;
    b = a >> 16;
    a = (short)a;
    ta = a * c;
    tb = b * c;
    h = h * c;
    p->scaledRotation.m[1][1] = c;
    a = ta >> 12;
    b = tb >> 12;
    gte_mfc2_n(c, 27);
    sh = c >> sh;
    if ((u32)(sh - 0x1F) >= 0x77D9)
        return 0;
    h = h / c;
    if (h < 3)
        return 0;
            gte_swc2o(p, 14, 0x54);
            p->otIndex = sh >> 3;
            p->scaledRotation.m[0][2] = a;
            p->scaledRotation.m[2][0] = -a;
            p->scaledRotation.m[2][2] = b;
            p->scaledRotation.m[0][0] = b;
            p->scaledRotation.m[2][1] = 0;
            p->scaledRotation.m[1][2] = 0;
            p->scaledRotation.m[1][0] = 0;
            p->scaledRotation.m[0][1] = 0;
            gte_mfc2(a, 25);
            gte_mfc2(b, 26);
            composeGteRotation(&p->scaledRotation);
            gte_ldtr(a, b, c);
    return h;
}

void emitRotorBlades(RotorDrawContext *a0, RotorTransform *a1, int n, int ang)
{
    u_long *q;
    u_long *p;
    SVECTOR *v;
    u_long w;
    int e;
    int step;
    int a;
    int i;
    u_long t;
    int one;
    u_long *next;
    u_long *ot;
    u_long *first;

    if (n <= 0)
        return;
    q = (u_long *)a0->packetCursor;
    v = a1->bladeVertices;
    p = q + 2;
    q[0] = ((u_long)p << 8 >> 8) | 0x01000000;
    q[1] = 0xE1000240;
    w = a1->hubXY;
    *(s32 *)&v[0] = 0;
    one = 0x1000;
    v[0].vz = one;
    e = ((s32 *)anglePairs)[(ang >> 1) & 0xFFF];
    v[1].vy = 0x40;
    v[1].vz = e >> 16;
    v[1].vx = e;
    e = ((s32 *)anglePairs)[ang & 0xFFF];
    v[2].vy = 0x96;
    v[2].vz = e >> 16;
    step = one / n;
    v[2].vx = e;
    for (a = 0, i = 0; i < n; i++) {
        gte_ldv3(&v[0], &v[1], &v[2]);
        a += step;
        p[6] = w;
        gte_rtpt_b();
        e = ((s32 *)anglePairs)[a & 0xFFF];
        v[0].vz = e >> 16;
        v[0].vx = e;
        e = ((s32 *)anglePairs)[(a + (ang >> 1)) & 0xFFF];
        v[1].vz = e >> 16;
        v[1].vx = e;
        e = ((s32 *)anglePairs)[(a + ang) & 0xFFF];
        v[2].vz = e >> 16;
        v[2].vx = e;
        next = p + 9;
        p[0] = ((u_long)next << 8 >> 8) | 0x08000000;
        p[1] = 0x3A242828;
        p[3] = 0x1C1F1F;
        p[5] = 0x50707;
        p[7] = 0x10303;
        gte_swc2o(p, 12, 8);
        gte_swc2o(p, 13, 16);
        gte_swc2o(p, 14, 32);
        p = next;
    }
    q = p;
    q[0] = 0x01000000;
    q[1] = 0xE1000220;
    ot = (u_long *)(a1->otIndex * 4 + (s32)a0->orderingTable);
    first = (u_long *)a0->packetCursor;
    addPrims_l(ot, first, q, t);
    a0->packetCursor = (POLY_FT4 *)(q + 2);
}

void drawThreeBladeRotor(void *work)
{
    RotorDrawContext *a0 = work;
    RotorTransform *m = &a0->scratch;
    int c = gameDisplayState->frameCounter;
    int h;
    s32 k;

    gte_ReadRotMatrix(m);
    gte_ReadRotMatrix_tr(m);
    m->hubY = -1;
    m->hubZ = 4;
    m->hubX = 0;
    m->bladeRadius = 0x28;
    m->rotorAngle = c * 513;
    k = a0->lodShift;
    gte_cfc2(h, 26);
    if (prepareRotorTransform(m, k, h)) {
        emitRotorBlades(a0, m, 3, 0x155);
        gte_SetRotMatrix(m);
        gte_SetTransMatrix(m);
    }
}

void drawFiveBladeRotor(void *work)
{
    RotorDrawContext *a0 = work;
    RotorTransform *m = &a0->scratch;
    int c = gameDisplayState->frameCounter;
    int h;
    s32 k;

    gte_ReadRotMatrix(m);
    gte_ReadRotMatrix_tr(m);
    m->hubY = -1;
    m->hubZ = 2;
    m->hubX = 0;
    m->bladeRadius = 0x24;
    m->rotorAngle = c * 513;
    k = a0->lodShift;
    gte_cfc2(h, 26);
    if (prepareRotorTransform(m, k, h)) {
        emitRotorBlades(a0, m, 5, 0x13E);
        gte_SetRotMatrix(m);
        gte_SetTransMatrix(m);
    }
}

void drawTwinRotors(void *work)
{
    RotorDrawContext *a0 = work;
    RotorTransform *m = &a0->scratch;
    int c = gameDisplayState->frameCounter;
    int h;
    s32 k;

    gte_cfc2(h, 26);
    k = a0->lodShift;
    gte_ReadRotMatrix(m);
    gte_ReadRotMatrix_tr(m);
    m->hubX = 0x28;
    m->hubY = -0xF;
    m->hubZ = 0;
    m->bladeRadius = 0x25;
    m->rotorAngle = c * 511;
    if (prepareRotorTransform(m, k, h)) {
        emitRotorBlades(a0, m, 3, -0x13E);
        gte_SetRotMatrix(m);
        gte_SetTransMatrix(m);
        m->hubX = -m->hubX;
        m->rotorAngle = -m->rotorAngle + 1000;
        if (prepareRotorTransform(m, k, h)) {
            emitRotorBlades(a0, m, 3, 0x13E);
            gte_SetRotMatrix(m);
            gte_SetTransMatrix(m);
        }
    }
}

void drawMissileGlowQuad(void *work)
{
    s16 *xy;
    POLY_FT4 *p;
    int sz;
    int h;
    int w;
    int half;

    gte_mtc2z(0);
    gte_mtc2(-0x1E, 1);
    xy = (s16 *)&((RotorDrawContext *)work)->scratch;
    p = ((RotorDrawContext *)work)->packetCursor;
    gte_rtps_b();
    *(u32 *)&p->r0 = 0x2E838383;
    *(u32 *)&p->u0 = 0x46562020;
    *(u32 *)&p->u1 = 0x37203F;
    *(u16 *)&p->u2 = 0x3F20;
    *(u16 *)&p->u3 = 0x3F3F;
    gte_stsxy(xy);
    gte_mfc2(sz, 19);
    gte_cfc2(h, 26);
    sz >>= ((RotorDrawContext *)work)->lodShift;
    if ((u32)(sz - 0x1F) < 0x77D9) {
        w = (h << 3) / sz;
        if (w < 3)
            w = 3;
        sz >>= 3;
        p->tag = ((RotorDrawContext *)work)->orderingTable[sz] | 0x09000000;
        ((RotorDrawContext *)work)->orderingTable[sz] = (u_long)p << 8 >> 8;
        ((RotorDrawContext *)work)->packetCursor = p + 1;
        half = w >> 1;
        *(s16 *)&((RotorDrawContext *)work)->scratch -= half;
        xy[1] -= half;
        p->x0 = *(s16 *)&((RotorDrawContext *)work)->scratch;
        p->y0 = xy[1];
        p->x1 = *(s16 *)&((RotorDrawContext *)work)->scratch + w;
        p->y1 = xy[1];
        p->x2 = *(s16 *)&((RotorDrawContext *)work)->scratch;
        p->y2 = xy[1] + w;
        p->x3 = *(s16 *)&((RotorDrawContext *)work)->scratch + w;
        p->y3 = xy[1] + w;
    }
}

/* One packet of drawMissileStarburst: two gouraud quads behind one tag. */
typedef struct {
    u_long rgb;
    s16 x;
    s16 y;
} StarburstVertex;

typedef struct {
    u_long tag;
    StarburstVertex v[8];
} StarburstPacket;

/* How drawMissileStarburst uses the work area: the screen point, the size and two colours. */
typedef struct {
    char pad0[8];
    DVECTOR centerXY;
    char padC[0xC];
    s32 burstSize;
    s32 baseColor;
    s32 depthCuedColor;
} StarburstWork;

void drawMissileStarburst(void *work)
{
    RotorDrawContext *a0 = work;
    StarburstWork *w;
    StarburstPacket *p;
    StarburstPacket *q;
    StarburstPacket *r;
    int c;
    int i;
    int size;
    int xy;
    StarburstPacket *last;
    u_long *ot;

    c = 0xC04343;
    gte_ldfc0();
    gte_ldrgbdir(c);
    gte_lddp(0x45E);
    w = (StarburstWork *)&a0->scratch;
    p = (StarburstPacket *)a0->packetCursor;
    gte_dpcs_b();
    p[0].tag = ((u_long)(p + 1) << 8 >> 8) | 0x10000000;
    p[0].v[0].rgb = 0x3A010101;
    p[1].tag = ((u_long)(p + 2) << 8 >> 8) | 0x10000000;
    p[1].v[0].rgb = 0x3A010101;
    p[2].tag = ((u_long)(p + 3) << 8 >> 8) | 0x10000000;
    p[2].v[0].rgb = 0x3A010101;
    w->baseColor = c;
    gte_mfc2_n(w->depthCuedColor, 22);
    gte_mtc2z(0);
    gte_mtc2(-0x20, 1);
    gte_rtps();
    for (i = 0; i < 3; i++) {
        q = p + i;
        q->v[7].rgb = 0x3A010101;
        q->v[6].rgb = 0x3A010101;
        q->v[4].rgb = 0x3A010101;
        q->v[3].rgb = 0x3A010101;
        q->v[2].rgb = 0x3A010101;
    }
    gte_swc2o(w, 14, 8);
    gte_mfc2(i, 19);
    gte_cfc2(c, 26);
    i >>= a0->lodShift;
    if ((u32)(i - 0x1F) >= 0x77D9)
        return;
    w->burstSize = c * 30 / i;
    i >>= 3;
    ot = (u_long *)(i * 4 + (s32)a0->orderingTable);
    last = p + 2;
    addPrims_lu(ot, p, last);
    a0->packetCursor = (POLY_FT4 *)(p + 3);
    if (w->burstSize < 8)
        w->burstSize = 8;
    xy = *(s32 *)&w->centerXY;
    c = w->depthCuedColor;
    for (i = 0; i < 3; i++) {
        r = p + i;
        *(s32 *)&r->v[5].x = xy;
        *(s32 *)&r->v[1].x = xy;
        r->v[5].rgb = c;
        r->v[1].rgb = c;
        if (i == 1)
            c = w->baseColor;
    }
    size = w->burstSize;
    c = size >> 4;
    if (c == 0)
        c = 1;
    i = size;
    p->v[0].x = p->v[4].x = w->centerXY.vx - i;
    p->v[0].y = p->v[4].y = w->centerXY.vy - i;
    p->v[3].x = p->v[7].x = w->centerXY.vx + i;
    p->v[3].y = p->v[7].y = w->centerXY.vy + i;
    p->v[2].x = w->centerXY.vx + c;
    p->v[2].y = w->centerXY.vy - c;
    p->v[6].x = w->centerXY.vx - c;
    p->v[6].y = w->centerXY.vy + c;
    p++;
    size = w->burstSize;
    i = size >> 1;
    p->v[0].x = p->v[4].x = w->centerXY.vx + i;
    p->v[0].y = p->v[4].y = w->centerXY.vy - i;
    p->v[3].x = p->v[7].x = w->centerXY.vx - i;
    p->v[3].y = p->v[7].y = w->centerXY.vy + i;
    p->v[2].x = w->centerXY.vx - c;
    p->v[2].y = w->centerXY.vy - c;
    p->v[6].x = w->centerXY.vx + c;
    p->v[6].y = w->centerXY.vy + c;
    p++;
    size = w->burstSize;
    i = size >> 2;
    p->v[2].x = p->v[6].x = w->centerXY.vx;
    p->v[0].x = p->v[4].x = w->centerXY.vx - i;
    p->v[3].x = p->v[7].x = w->centerXY.vx + i;
    p->v[0].y = p->v[3].y = p->v[4].y = p->v[7].y = w->centerXY.vy;
    p->v[2].y = w->centerXY.vy - i;
    p->v[6].y = w->centerXY.vy + i;
}
