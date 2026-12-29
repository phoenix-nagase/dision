#include "ace3/effect_render.h"

LineEffect *allocateEffectSlot(void) {
    s32 *base;
    LineEffect *ret;
    u32 bits;
    u32 mask;
    u32 tmp;

    base = &stageEffects->lineMasks;
    ret = stageEffects->lineEffects;
    bits = *base;
    if ((int)bits < 0)
        return 0;
    mask = 1;
    tmp = bits & (bits >> 16);
    if (tmp & mask) {
        do {
            mask <<= 1;
            ret++;
        } while (tmp & mask);
    }
    *base = (bits | mask) | (mask << 16);
    return ret;
}

void spawnLineEffect(void *a0, void *a1, int a2, int a3)
{
    LineEffect *p;
    int t0, t1, t2;

    p = allocateEffectSlot();
    if (p != 0) {
        p->colorAngleOrCue = a2;
        p->kind = a3;

        t0 = ((int *)a0)[0];
        t1 = ((int *)a0)[1];
        t2 = ((int *)a0)[2];
        p->startX = t0;
        p->startY = t1;
        p->startZ = t2;

        t0 = ((int *)a1)[0];
        t1 = ((int *)a1)[1];
        t2 = ((int *)a1)[2];
        p->endX = t0;
        p->endY = t1;
        p->endZ = t2;
    }
}

void recordLineEffect(int *a0, int *a1, int a2, int a3)
{
    struct { int x, y, z; } local;
    int d0, d1, d2, mode;
    int *r;

    d0 = a1[0] - a0[0];
    d1 = a1[1] - a0[1];
    d2 = a1[2] - a0[2];

    if ((unsigned)(d0 + 0x800000) > 0x1000000 || d1 > 0x800000 || d1 < -0x800000
        || d2 > 0x800000 || d2 < -0x800000) {
        d0 >>= 4;
        d1 >>= 4;
        d2 >>= 4;
        mode = 4;
    } else {
        mode = 0;
    }

    local.z = d2;
    local.y = d1;
    local.x = d0;

    r = queueExtendedEffect(1, a0, &local);

    *((char *)r + 2) = a3;
    r[4] = (((r[4] & ~0xFFF) | mode) & 0xFF000FFF) | ((a2 & 0xFFF) << 12);
}

void emitTerrainClippedForwardLine(VECTOR *a0, SVECTOR *a1, s32 a2, s32 a3)
{
    VECTOR va;
    VECTOR vb;
    VECTOR vc;
    VECTOR *r;
    int x, y, z;
    int mx, my, mz;
    int ny, nz;
    int oy, oz;

    buildYxzRotationQ12(a1, (MATRIX *)0x1F800000);
    gte_SetRotMatrix(0x1F800000);
    gte_mtc2(0xFFF80000, 0);
    gte_mtc2(0x37, 1);
    gte_rtv0();
    x = a0->vx;
    y = a0->vy;
    z = a0->vz;
    gte_mfc2(mx, 25);
    gte_mfc2(my, 26);
    gte_mfc2(mz, 27);
    gte_mtc2z(0);
    gte_mtc2(0x1AE0, 1);
    mx = (mx << 12) + x;
    gte_rtv0_b();
    va.vx = mx;
    va.vy = (my << 12) + y;
    va.vz = (mz << 12) + z;
    gte_mfc2(mx, 25);
    gte_mfc2(ny, 26);
    gte_mfc2(nz, 27);
    vb.vx = (mx << 12) + x;
    vb.vy = (ny << 12) + y;
    vb.vz = (nz << 12) + z;
    if (a3 == 1) {
        gte_mtc2(0x300000, 0);
        gte_mtc2(0x82, 1);
        gte_rtv0();
        gte_mfc2(mx, 25);
        gte_mfc2(oy, 26);
        gte_mfc2(oz, 27);
        x += mx << 12;
        y += oy << 12;
        z += oz << 12;
    }
    if (castTerrainAcrossCells(&va, &vb, &vc, 0x1F800000) > 0x7FFFFFFE)
        r = &vb;
    else
        r = &vc;
    if (stageScene->flags & 2)
        recordLineEffect((int *)&va, (int *)r, a2, a3);
    if (a3 == 1) {
        va.vx = x;
        va.vy = y;
        va.vz = z;
    }
    spawnLineEffect(&va, r, a2, a3);
}

void startTerrainStrikeEffect(s32 *a0, s32 *a1)
{
    TerrainStrike *s;
    s32 x, z, y, hx, hz;
    VECTOR v;

    s = &stageEffects->strike;
    s->active = 1;
    s->age = 0;
    x = a1[0];
    y = a1[1];
    z = a1[2];
    x = a0[0] + x * 8;
    y = a0[1] + y * 8;
    hx = x >> 8;
    z = a0[2] + z * 8;
    s->center[0] = x;
    s->center[1] = y;
    s->upper[0] = x - hx;
    s->upper[1] = y - 0x2710000;
    hz = z >> 8;
    s->upper[2] = z - hz;
    s->lower[0] = x + hx;
    s->lower[1] = y + 0x2710000;
    s->center[2] = z;
    s->lower[2] = z + hz;
    if (castTerrainAcrossCells((VECTOR *)s->upper, (VECTOR *)s->lower, &v, 0x1F800000) <= 0x7FFFFFFE) {
        s->lower[0] = v.vx;
        s->lower[1] = v.vy;
        s->lower[2] = v.vz;
    }
    s->upper[0] = x - (hx << 3);
    s->upper[1] = y - 0x13880000;
    s->upper[2] = z - (hz << 3);
}

void recordAndStartTerrainStrikeEffect(void *a0, void *a1)
{
    queuePackedEffect(9, a0, a1);
    startTerrainStrikeEffect(a0, a1);
}

void emitSparkWithOptionalColumn(s32 *a0, int a1)
{
    Unk800BCF90_1098 *p;
    s32 x = a0[0];
    s32 y = a0[1];
    s32 z = a0[2];
    s32 base = y - 0x41A000;
    s32 height;
    s32 i;
    s32 velocity;
    s32 size;
    int nextVelocity;
    int nextSize;
    int r, speed, life;
    int first;

    p = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);
    if (p) {
        first = rand();
        p->age = 10;
        p->lifetime = (first & 0xF) + 0x28;
        p->velocityXOrBurstPitch = first & 0x3F;
        p->velocityYOrBurstYaw = -0x160;
        p->velocityZOrBurstKind = (first >> 6) & 0x3F;
        p->motionFlagsOrBurstSize = 0x85;
        p->x = x;
        p->y = base;
        p->z = z;
        p->drawParams = 0x1804;
        p->baseSize = (first & 0x7F) + 0xC8;
    }
    height = base;
    if (a1) {
        velocity = -0x140;
        size = 0xC8;
        i = 0;
        do {
            p = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->pointPool.activeMasks, 3, 7);
            if (!p)
                break;
            r = rand();
            p->age = -1;
            life = (r & 3) + 0x10;
            p->lifetime = i * 4 + life;
            p->x = x + (((r & 0xFF) - 0x80) * 256);
            p->y = height + ((((r >> 3) & 0xFF) - 0x80) * 256);
            p->z = z + ((((r >> 6) & 0xFF) - 0x80) * 256);
            r = (r >> 8) | (r << 7);
            p->velocityXOrBurstPitch = (r & 0xFF) - 0x80;
            speed = velocity - 0x80;
            p->velocityYOrBurstYaw = speed + ((r >> 3) & 0xFF);
            p->velocityZOrBurstKind = ((r >> 6) & 0xFF) - 0x80;
            p->motionFlagsOrBurstSize = 0x85;
            p->drawParams = 0x100;
            p->baseSize = size + (r & 0x3F);
            height -= 0x50000;
            nextVelocity = velocity - 0x60;
            velocity = nextVelocity - (r & 0xF);
            nextSize = size + 0x46;
            size = nextSize + (r & 7);
            i++;
        } while (i < 5);
    }
}

void emitStationaryParticlePair(int *a, int unused)
{
    int x = a[0];
    int y = a[1] + 0xFFF10000;
    int z = a[2];
    Unk800BCF90_1098 *p;
    int r;
    int h;
    int v = 0xDC;
    int i = 0;

    while (i < 2) {
        p = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);
        if (p == 0)
            break;
        r = rand();
        h = v + (r & 0x7F);
        v = v + 0x50;
        p->lifetime = i + (short)((r & 3) + 0x1E);
        i = i + 1;
        p->motionFlagsOrBurstSize = 0x18D;
        p->drawParams = 0x1E00;
        p->age = 0;
        p->x = x;
        p->y = y;
        p->z = z;
        p->velocityXOrBurstPitch = 0;
        p->velocityYOrBurstYaw = 0;
        p->velocityZOrBurstKind = 0;
        p->baseSize = h;
    }
}

void emitSparkWithOptionalFlash(int *p, int flag)
{
    int x = p[0];
    int y = p[1];
    int z = p[2];
    Unk800BCF90_1098 *e;
    int r;

    e = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);
    if (e != 0) {
        r = rand();
        e->age = 10;
        e->lifetime = (r & 0xF) + 0x28;
        e->x = x + (((r & 0xFF) - 0x80) * 1024);
        e->y = y + ((((r >> 3) & 0xFF) - 0x80) * 1024);
        e->z = z + ((((r >> 6) & 0xFF) - 0x80) * 1024);
        r = (r >> 8) | (r << 7);
        e->velocityXOrBurstPitch = (r + 0x14) & 0x7F;
        e->velocityZOrBurstKind = ((r >> 6) + 0x32) & 0x7F;
        e->velocityYOrBurstYaw = -0x190;
        e->motionFlagsOrBurstSize = 0x87;
        e->drawParams = 0x1A04;
        e->baseSize = (r & 0x7F) + 0x1F4;
    }
    if (flag) {
        e = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->pointPool.activeMasks, 3, 7);
        if (e != 0) {
            r = rand();
            e->age = 10;
            e->lifetime = (r & 0xF) + 0x64;
            e->x = x + (((r & 0xFF) - 0x80) * 2048);
            e->y = y + ((((r >> 3) & 0xFF) - 0x80) * 2048);
            e->z = z + ((((r >> 6) & 0xFF) - 0x80) * 2048);
            r = rand();
            e->velocityXOrBurstPitch = (r & 0x7F) + 0x14;
            e->velocityZOrBurstKind = ((r >> 7) & 0x7F) + 0x32;
            e->velocityYOrBurstYaw = -0x190 - (r & 0xF);
            e->motionFlagsOrBurstSize = 0x80;
            e->drawParams = 0x210;
            e->baseSize = ((r >> 4) & 0x7F) + 0x1F4;
        }
    }
}

void emitSmallSparkWithOptionalFlash(int *p, int flag)
{
    int x = p[0];
    int y = p[1];
    int z = p[2];
    Unk800BCF90_1098 *e;
    int r;

    e = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);
    if (e != 0) {
        r = rand();
        e->age = 10;
        e->lifetime = (r & 7) + 0x1E;
        e->x = x + (((r & 0xFF) - 0x80) * 1024);
        e->y = y + ((((r >> 3) & 0xFF) - 0x80) * 1024);
        e->z = z + ((((r >> 6) & 0xFF) - 0x80) * 1024);
        r = (r >> 8) | (r << 7);
        e->velocityXOrBurstPitch = (r + 0x14) & 0x7F;
        e->velocityZOrBurstKind = ((r >> 6) + 0x32) & 0x7F;
        e->velocityYOrBurstYaw = -0x190;
        e->motionFlagsOrBurstSize = 0x87;
        e->drawParams = 0x1904;
        e->baseSize = (r & 0x7F) + 0x190;
    }
    if (flag) {
        e = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->pointPool.activeMasks, 3, 7);
        if (e != 0) {
            r = rand();
            e->age = 8;
            e->lifetime = (r & 7) + 0x44;
            e->x = x + (((r & 0xFF) - 0x80) * 1024);
            e->y = y + ((((r >> 3) & 0xFF) - 0x80) * 1024);
            e->z = z + ((((r >> 6) & 0xFF) - 0x80) * 1024);
            r = rand();
            e->velocityXOrBurstPitch = (r & 0x7F) + 0x14;
            e->velocityZOrBurstKind = ((r >> 7) & 0x7F) + 0x32;
            e->velocityYOrBurstYaw = -0x190 - (r & 0x1F);
            e->motionFlagsOrBurstSize = 0x80;
            e->drawParams = 0x210;
            e->baseSize = ((r >> 4) & 0x7F) + 0x190;
        }
    }
}

void dispatchPositionEffect(int *a0, int a1, unsigned int a2)
{
    Unk80083C3C t;

    t = positionEffects;
    if (a2 < 4) {
        t.f[a2](a0, a1);
    }
}

void emitPositionEffect(VECTOR *pos, s32 phase, s32 type)
{
    struct PositionPacket {
        int headerAndX;
        unsigned id : 8, type : 4;
        int y : 20;
        unsigned reserved : 4, phase : 8;
        int z : 20;
    } *p;

    switch (type) {
    case 0:
        if (phase & 15)
            return;
        if (((phase >> 4) & 7) || !(rand() & 7))
            phase = 0;
        else
            phase = 1;
        break;
    case 1:
        if (phase & 3)
            return;
        break;
    }
    p = (struct PositionPacket *)queuePositionEffect(6, pos);
    p->phase = phase;
    p->type = type;
    dispatchPositionEffect((int *)pos, phase, type);
}
