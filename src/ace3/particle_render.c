#include "ace3/effect_render.h"

/* One of the 32 records of a pool of drawActiveParticles. */
typedef struct {
    s16 f0;
    s16 f2;
    s32 f4;
    s32 f8;
    s32 fC;
    char pad10[6];
    u16 f16;
    s16 drawParams;
    s16 f1A;
} ParticleDrawSlot;

/* The scratchpad header as drawParticleDotCluster reads it. */
typedef struct {
    u_long *orderingTable;
    u_long *packetCursor;
    s32 cameraX;
    s32 cameraY;
    s32 cameraZ;
    char pad14[6];
    u16 projectionScale;
} ParticleDrawContext;

/* drawParticleDotCluster's work area. */
typedef struct {
    MATRIX f0;
    MATRIX scaledRotation;
    s32 packedAnglesXY;
    s16 angleZ;
    char pad46[0x12];
    s32 translationX;
    s32 translationY;
    s32 translationZ;
    char pad64[4];
    s32 depthOrOtIndex;
    s32 nearShift;
    s32 particleScale;
    s32 projectedSize;
    SVECTOR dotOffset0;
    SVECTOR dotOffset1;
    SVECTOR dotOffset2;
    s32 progressQ12;
    s32 f94;
    s32 f98;
    s32 f9C;
} ParticleDrawWork;

void buildScaledParticleRotation(SVECTOR *r, int scale, MATRIX *m);
void composeGteRotation(MATRIX *);

/* The three 11-bit fields of a packed word (the middle one shares bit 10). */
#define P_LO(a) (((a) << 21) >> 21)
#define P_MID(a) (((a) << 11) >> 21)
#define P_HI(a) ((a) >> 21)

void drawParticleShard(ParticleDrawSlot *e, void *context, MATRIX *drawWork)
{
    ParticleDrawContext *sp = (ParticleDrawContext *)context;
    ParticleDrawWork *w = (ParticleDrawWork *)drawWork;
    s32 a; /* FAKE(var): retail keeps s2 for the x offset, the packed xy, the table word, the size, the first translation word and the packet length in turn; apart they spread over other registers */
    s32 b; /* FAKE(var): likewise s1: the y offset, the depth, the second translation word and the winding */
    s32 c; /* FAKE(var): likewise s3: the z offset, the screen point, the third translation word and the colour word */
    s32 near;
    s32 v;
    s32 sh;

    a = (e->f4 - sp->cameraX) >> 12;
    if ((u32)(a + 0x8000) > 0xFFFF)
        return;
    b = (e->f8 - sp->cameraY) >> 12;
    if ((u32)(b + 0x8000) > 0xFFFF)
        return;
    c = (e->fC - sp->cameraZ) >> 12;
    if ((u32)(c + 0x8000) > 0xFFFF)
        return;
    gte_SetRotMatrix(w);
    gte_ctc2z(5);
    gte_ctc2z(6);
    gte_ctc2z(7);
    a = (u16)a | (b << 16);
    gte_mtc2(a, 0);
    gte_mtc2(c, 1);
    a = ((s32 *)stageEffects)[((u32)e >> 2) & 0x7F];
    gte_rtps_b();
    gte_nop();
    w->packedAnglesXY = a;
    if (e->f16 & 0x100)
        w->angleZ = (u16)e->f0 << 8;
    else
        w->angleZ = 0;
    v = e->f1A;
    w->particleScale = v;
    a = v * (s16)sp->projectionScale;
    gte_mfc2_n(b, 19);
    if (b <= 0)
        return;
    a = a / b;
    near = b - a;
    if (near < ((s16)sp->projectionScale >> 4))
        return;
    gte_mfc2_n(c, 14);
    if (abs(c >> 16) > a + RENDER_CENTER_Y)
        return;
    if (abs((s16)c) > a + 0xA0)
        return;
    if (a < 3) {
        u_long *p;

        b >>= 3;
        p = sp->packetCursor;
        if (b >= 0xFFF)
            b = 0xFFE;
        else if (b < 0)
            b = 0;
        p[0] = sp->orderingTable[b] | 0x02000000;
        sp->orderingTable[b] = (u_long)p << 8 >> 8;
        b = w->packedAnglesXY;
        if ((w->angleZ + (b >> 16) + b) & 0x800)
            p[1] = 0x68636363;
        else
            p[1] = 0x68181818;
        p[2] = c;
        sp->packetCursor = p + 3;
        return;
    }
    w->projectedSize = a;
    w->depthOrOtIndex = b;
    if (near < (s16)sp->projectionScale) {
        w->nearShift = 4;
        w->particleScale <<= w->nearShift;
    } else {
        w->nearShift = 0;
    }
    gte_mfc2(a, 25);
    gte_mfc2(b, 26);
    gte_mfc2(c, 27);
    sh = w->nearShift;
    if (sh != 0) {
        a <<= sh;
        b <<= sh;
        c <<= sh;
    }
    buildScaledParticleRotation((SVECTOR *)&w->packedAnglesXY, w->particleScale, &w->scaledRotation);
    composeGteRotation(&w->scaledRotation);
    gte_ctc2(a, 5);
    gte_ctc2(b, 6);
    gte_ctc2(c, 7);
    gte_mtc2z(0);
    gte_mtc2(-0x800, 1);
    gte_mtc2(0x04000000, 2);
    gte_mtc2(0x200, 3);
    gte_mtc2(0xFD000000, 4);
    a = (*(u16 *)&w->packedAnglesXY & 7) << 9;
    gte_mtc2(a, 5);
    a = w->projectedSize;
    b = w->depthOrOtIndex;
    gte_rtpt_b();
    gte_nop();
    b >>= 3;
    if (b >= 0xFFF)
        b = 0xFFE;
    else if (b < 0)
        b = 0;
    if (a >= 7) {
        u_long *p;
        u_long t;

        a = (s16)w->packedAnglesXY;
        t = sp->orderingTable[b] | 0x07000000;
        p = sp->packetCursor;
        p[0] = t;
        sp->orderingTable[b] = (u_long)p << 8 >> 8;
        if (a & 1)
            p[3] = 0x45D610E0;
        else
            p[3] = 0x45D61FEF;
        p[5] = 0x003810EF;
        a = 8;
        c = 0x24000000;
        *(s16 *)&p[7] = 0x1FE0;
        gte_swc2o(p, 12, 8);
        gte_swc2o(p, 13, 0x10);
        gte_swc2o(p, 14, 0x18);
    } else {
        u_long *p;
        u_long t;

        a = 5;
        c = 0x20000000;
        t = sp->orderingTable[b] | 0x04000000;
        p = sp->packetCursor;
        p[0] = t;
        sp->orderingTable[b] = (u_long)sp->packetCursor << 8 >> 8;
        gte_swc2o(p, 12, 8);
        gte_swc2o(p, 13, 0xC);
        gte_swc2o(p, 14, 0x10);
    }
    gte_nclip();
    gte_mfc2_n(b, 24);
    if (b < 0)
        c |= 0x636363;
    else
        c |= 0x181818;
    sp->packetCursor[1] = c;
    sp->packetCursor = sp->packetCursor + a;
}

void buildScaledParticleRotation(SVECTOR *r, int scale, MATRIX *m)
{
    s16 *cosTable;
    s16 *sinTable;
    int i0, i1, i2;
    int cosX, sinX, cosY, sinY, cosZ, sinZ;
    int scaledSinX, scaledCosX, scaledCosY, scaledSinY;
    int m02, m10, m11;
    int cycz, sysz, m22;
    /* FAKE(asm): keep the two GTE results in a1 and t0 through the next GPF. */
    register int product __asm__("$5");
    register int cysz __asm__("$8");
    int sxsycz, sxcysz, sxcycz, sxsysz;

    cosTable = (s16 *)(anglePairs + 1);
    sinTable = cosTable - 1;
    i0 = ((u16)r->vx & 0xFFF) * 2;
    cosX = cosTable[i0];
    sinX = sinTable[i0];
    i1 = ((u16)r->vy & 0xFFF) * 2;
    cosY = cosTable[i1];

    gte_mtc2(scale, 8);

    gte_mtc2(sinX, 9);
    gte_mtc2(cosX, 10);
    gte_mtc2(cosY, 11);
    sinY = sinTable[i1];
    gte_gpf12_b();
    i2 = ((u16)r->vz & 0xFFF) * 2;
    cosZ = cosTable[i2];
    sinZ = sinTable[i2];
    gte_mfc2(scaledSinX, 25);
    gte_mfc2(scaledCosX, 26);
    gte_mfc2(scaledCosY, 27);

    gte_mtc2(scaledCosX, 8);
    gte_mtc2(sinY, 9);
    gte_mtc2(sinZ, 10);
    gte_mtc2(cosZ, 11);
    m->m[1][2] = -scaledSinX;
    gte_gpf12_b();
    /* Keep the CPU multiply low word before the signed shift. */
    scaledSinY = (s32)((u32)scale * sinY) >> 12;
    gte_mfc2(m02, 25);
    gte_mfc2(m10, 26);
    gte_mfc2(m11, 27);

    gte_mtc2(scaledCosY, 8);
    gte_mtc2(sinZ, 9);
    gte_mtc2(cosZ, 10);
    gte_mtc2(cosX, 11);
    m->m[0][2] = m02;
    m->m[1][0] = m10;
    gte_gpf12_b();
    m->m[1][1] = m11;
    gte_mfc2(cysz, 25);
    gte_mfc2(cycz, 26);
    gte_mfc2(m22, 27);

    gte_mtc2(scaledSinY, 8);
    gte_mtc2(cosZ, 9);
    gte_mtc2(sinZ, 10);
    m->m[2][2] = m22;
    gte_nop();
    gte_gpf12_b();
    gte_mfc2(product, 25);
    gte_mfc2(sysz, 26);

    gte_mtc2(sinX, 8);
    gte_mtc2(product, 9);
    gte_mtc2(cysz, 10);
    gte_mtc2(cycz, 11);
    gte_gpf12();
    gte_mfc2(sxsycz, 25);
    gte_mfc2(sxcysz, 26);
    gte_mfc2(sxcycz, 27);

    gte_mtc2(sinX, 8);
    gte_mtc2(sysz, 9);
    m->m[0][1] = sxsycz - cysz;
    gte_gpf12_b();
    m->m[2][0] = sxcysz - product;
    m->m[2][1] = sysz + sxcycz;
    gte_mfc2_n(sxsysz, 25);
    m->m[0][0] = cycz + sxsysz;
}

/* Rotate each column of m by the current GTE rotation, then load
 * the product back into the five rotation control registers. */
void composeGteRotation(MATRIX *m)
{
    int x, y, z, u, v, w;
    u32 r00, r10, r20, r01, r11, r21, r02, r12, r22;

    x = m->m[0][0];
    y = m->m[1][0];
    z = m->m[2][0];
    gte_mtc2(x, 9);
    gte_mtc2(y, 10);
    gte_mtc2(z, 11);

    u = m->m[0][1];
    v = m->m[1][1];
    gte_rtir_b();
    w = m->m[2][1];
    gte_mfc2(r00, 9);
    gte_mfc2(r10, 10);
    gte_mfc2(r20, 11);
    gte_mtc2_2(u, v, 9, 10);
    gte_mtc2(w, 11);
    r00 &= 0xFFFF;
    r20 &= 0xFFFF;
    gte_rtir_b();
    r10 <<= 16;

    x = m->m[0][2];
    y = m->m[1][2];
    z = m->m[2][2];
    gte_mfc2(r01, 9);
    gte_mfc2(r11, 10);
    gte_mfc2(r21, 11);
    gte_mtc2(x, 9);
    gte_mtc2(y, 10);
    gte_mtc2(z, 11);

    /* FAKE(var): reuse the second column's X and Z inputs for the
     * high halves of the first and fourth rotation words. */
    u = r01 << 16;
    w = r21 << 16;
    gte_rtir_b();
    r11 &= 0xFFFF;
    r00 |= u;
    r20 |= w;
    gte_mfc2(r02, 9);
    gte_mfc2(r12, 10);
    gte_mfc2(r22, 11);
    r10 |= r02 & 0xFFFF;
    r11 |= r12 << 16;

    gte_ctc2(r00, 0);
    gte_ctc2(r10, 1);
    gte_ctc2(r11, 2);
    gte_ctc2(r20, 3);
    gte_ctc2(r22, 4);
}

void drawParticleDotCluster(ParticleDrawSlot *e, void *context, MATRIX *drawWork)
{
    ParticleDrawContext *sp = (ParticleDrawContext *)context;
    ParticleDrawWork *w = (ParticleDrawWork *)drawWork;
    s32 *tbl;
    s32 *q;
    u_long *p;
    u_long *next;
    u_long *last;
    u_long *ot;
    u_long *first;
    u_long tmp;
    s32 a; /* FAKE(var): retail keeps a1 for the x offset, the packed xy, the table word, the size and the first translation word in turn; apart they spread over other registers */
    s32 b; /* FAKE(var): likewise t0: the y offset, the record's first word, the depth and the cue */
    s32 c; /* FAKE(var): likewise a3: the z offset, the divisor, the screen point, the cue, the colour index and the base */
    s32 near;
    s32 t;
    s32 k;
    s32 cnt;
    s32 sh;
    u32 *col;

    a = (e->f4 - sp->cameraX) >> 12;
    if ((u32)(a + 0x8000) > 0xFFFF)
        return;
    b = (e->f8 - sp->cameraY) >> 12;
    if ((u32)(b + 0x8000) > 0xFFFF)
        return;
    c = (e->fC - sp->cameraZ) >> 12;
    if ((u32)(c + 0x8000) > 0xFFFF)
        return;
    gte_SetRotMatrix(w);
    gte_ctc2z(5);
    gte_ctc2z(6);
    gte_ctc2z(7);
    a = (u16)a | (b << 16);
    gte_mtc2(a, 0);
    gte_mtc2(c, 1);
    tbl = (s32 *)stageEffects;
    q = tbl + 0x108;
    gte_rtps_b();
    a = tbl[((u32)e >> 2) & 0x7F];
    w->packedAnglesXY = a;
    b = e->f0;
    if (e->f16 & 0x100)
        w->angleZ = b << 6;
    else
        w->angleZ = 0;
    q = (s32 *)((char *)q + ((a >> 4) & 0x1C));
    tbl += a & 0x3F;
    c = e->f2;
    a = e->f1A;
    if (c == 0)
        c = 1;
    c = (b << 12) / c;
    w->progressQ12 = c;
    if (c >= 0xAAB)
        tbl = (s32 *)((char *)tbl + ((b << 1) & 0xC));
    a = a * *(s16 *)&((s32 *)anglePairs)[c >> 2] / 4096;
    gte_mfc2_n(b, 19);
    w->particleScale = a;
    if (b <= 0)
        return;
    a = a * (s16)sp->projectionScale / b;
    near = b - a;
    if (near < ((s16)sp->projectionScale >> 4))
        return;
    gte_mfc2_n(c, 14);
    if (abs(c >> 16) > a + RENDER_CENTER_Y)
        return;
    if (abs((s16)c) > a + 0xA0)
        return;
    c = (b - 0x400) >> 2;
    if (c >= 0x1000)
        return;
    if (c < 0)
        c = 0;
    gte_lddp(c);
    gte_swc2o(w, 25, 0x58);
    gte_swc2o(w, 26, 0x5C);
    gte_swc2o(w, 27, 0x60);
    gte_ldfc123(0x30);
    gte_ldrgbdir(0x6A000000);
    t = (u16)e->drawParams;
    c = t & 0xFF;
    k = t << 16;
    if (c >= 7)
        c = 6;
    col = particleColorTriples[c];
    gte_lwc2o(col, 20, 0);
    gte_lwc2o(col, 21, 4);
    gte_lwc2o(col, 22, 8);
    cnt = (k >> 24) & 0x1F;
    gte_dpct_b();
    if (near < (s16)sp->projectionScale) {
        w->nearShift = 4;
        w->particleScale <<= w->nearShift;
    } else {
        w->nearShift = 0;
    }
    if (cnt & 0x10) {
        c = (a - 4) >> 1;
        cnt &= 0xF;
        if (c <= 0)
            c = 1;
        if (c < cnt)
            cnt = c;
    }
    c = b >> 3;
    if (c >= 0xFFF)
        c = 0xFFE;
    else if (c < 0)
        c = 0;
    w->depthOrOtIndex = c;
    gte_swc2o(w, 20, 0x94);
    gte_swc2o(w, 21, 0x98);
    gte_swc2o(w, 22, 0x9C);
    buildScaledParticleRotation((SVECTOR *)&w->packedAnglesXY, w->particleScale << 2, &w->scaledRotation);
    composeGteRotation(&w->scaledRotation);
    a = w->translationX;
    b = w->translationY;
    sh = w->nearShift;
    c = w->translationZ;
    if (sh != 0) {
        a <<= sh;
        b <<= sh;
        c <<= sh;
    }
    gte_ctc2(a, 5);
    gte_ctc2(b, 6);
    gte_ctc2(c, 7);
    tbl++;
    c = w->progressQ12 - 0x200;
    p = sp->packetCursor;
    b = c + (a & 0x3FF);
    for (; cnt > 0; cnt--) {
        gte_lddp(b);
        gte_lwc2o(w, 20, 0x94);
        gte_lwc2o(w, 21, 0x98);
        gte_lwc2o(w, 22, 0x9C);
        a = *q++;
        gte_dpct_b();
        w->dotOffset0.vx = P_MID(a);
        w->dotOffset0.vy = P_LO(a);
        w->dotOffset0.vz = P_HI(a);
        a = *q++;
        w->dotOffset1.vx = P_LO(a);
        w->dotOffset1.vy = P_HI(a);
        w->dotOffset1.vz = P_MID(a);
        a = *q++;
        w->dotOffset2.vx = P_HI(a);
        w->dotOffset2.vy = P_MID(a);
        w->dotOffset2.vz = P_LO(a);
        gte_swc2o(p, 20, 4);
        gte_swc2o(p, 20, 0xC);
        gte_swc2o(p, 21, 0x14);
        gte_swc2o(p, 21, 0x1C);
        gte_swc2o(p, 22, 0x24);
        gte_swc2o(p, 22, 0x2C);
        gte_lwc2o(w, 0, 0x78);
        gte_lwc2o(w, 1, 0x7C);
        gte_lwc2o(w, 2, 0x80);
        gte_lwc2o(w, 3, 0x84);
        gte_lwc2o(w, 4, 0x88);
        gte_lwc2o(w, 5, 0x8C);
        a = *q++;
        gte_rtpt_b();
        w->dotOffset0.vx = P_HI(a);
        w->dotOffset0.vy = P_MID(a);
        w->dotOffset0.vz = P_LO(a);
        a = *q++;
        w->dotOffset1.vx = P_MID(a);
        w->dotOffset1.vy = P_LO(a);
        w->dotOffset1.vz = P_HI(a);
        a = *q++;
        w->dotOffset2.vx = P_LO(a);
        w->dotOffset2.vy = P_HI(a);
        w->dotOffset2.vz = P_MID(a);
        gte_swc2o(p, 12, 8);
        gte_swc2o(p, 13, 0x10);
        gte_swc2o(p, 14, 0x18);
        gte_lwc2o(w, 0, 0x78);
        gte_lwc2o(w, 1, 0x7C);
        gte_lwc2o(w, 2, 0x80);
        gte_lwc2o(w, 3, 0x84);
        gte_lwc2o(w, 4, 0x88);
        gte_lwc2o(w, 5, 0x8C);
        next = p + 13;
        p[0] = ((u_long)next << 8 >> 8) | 0x0C000000;
        gte_rtpt_b();
        b = *tbl++;
        b = c + (b & 0x3FF);
        gte_swc2o(p, 12, 0x20);
        gte_swc2o(p, 13, 0x28);
        gte_swc2o(p, 14, 0x30);
        p = next;
    }
    last = p - 13;
    ot = (u_long *)(w->depthOrOtIndex * 4 + (s32)sp->orderingTable);
    first = sp->packetCursor;
    addPrims_l(ot, first, last, tmp);
    sp->packetCursor = p;
}

/* The scratchpad stack saves the caller stack pointer above the new stack. */
#define SetSpadStack(addr) \
    __asm__ volatile("move $8, %0\n\tsw $29, 0($8)\n\taddiu $8, $8, -4\n\tmove $29, $8" \
                     : : "r"(addr) : "$8", "memory")
#define ResetSpadStack() \
    __asm__ volatile("addiu $29, $29, 4\n\tlw $29, 0($29)" : : : "$29", "memory")

/* Ten masks of the records in use, then the ten pools. */
typedef struct ParticleDrawPool {
    u32 particleMasks[10];
    ParticleDrawSlot particles[10][32];
} ParticleDrawPool;

void drawParticleShard(ParticleDrawSlot *, void *, MATRIX *);
void drawParticleDotCluster(ParticleDrawSlot *, void *, MATRIX *);

void drawActiveParticles(ParticleDrawPool *a0)
{
    MATRIX *m = (MATRIX *)0x1F80001C;
    void *sp = (void *)0x1F800000;
    int i;
    u32 mask;
    ParticleDrawSlot *e;

    gte_ReadRotMatrix(m);
    SetSpadStack(0x1F8003FC);
    for (i = 0; i < 10; i++) {
        mask = a0->particleMasks[i];
        if (mask != 0) {
            e = a0->particles[i];
            do {
                if (mask & 1) {
                    if (e->drawParams == 0)
                        drawParticleShard(e, sp, m);
                    else
                        drawParticleDotCluster(e, sp, m);
                }
                e++;
                mask >>= 1;
            } while (mask != 0);
        }
    }
    ResetSpadStack();
    gte_SetRotMatrix(m);
    gte_ctc2z(5);
    gte_ctc2z(6);
    gte_ctc2z(7);
}
