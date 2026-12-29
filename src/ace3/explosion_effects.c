#include "ace3/effect_render.h"

typedef struct {
    s16 age, lifetime;
    s32 x, y, z, packedPitchYaw;
    s16 drawKind, baseSize;
} EffectBurst;

void emitGroundRing(int x, int y, int z, int arg)
{
    EffectBurst *p;
    int r;

    p = (EffectBurst *)reserveEffectPoolSlot(&stageEffects->burstMask, 1, 6);
    if (p != 0) {
        r = rand();
        p->age = 1;
        p->lifetime = (arg & 255) + (r & 3);
        p->x = x;
        p->y = y;
        p->z = z;
        p->drawKind = 1;
        p->baseSize = (arg >> 16) + (r & 255);
        p->packedPitchYaw = 0x400;
    }
}

void emitGroundExplosionFlashes(s32 x, s32 y, s32 z)
{
    Unk800BCF90_1098 *e;
    s32 r;
    s32 i;
    s32 k, life;

    e = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->pointPool.activeMasks, 3, 7);
    if (e != 0) {
        r = rand();
        *(s32 *)e = 0x28FFFF;
        e->motionFlagsOrBurstSize = 0x86;
        e->velocityXOrBurstPitch = ((r >> 2) & 0x7F) - 0x40;
        e->velocityYOrBurstYaw = -0xF0;
        e->velocityZOrBurstKind = ((r >> 5) & 0x7F) - 0x40;
        e->drawParams = 0x210;
        e->x = x;
        e->y = y;
        e->z = z;
        e->baseSize = (r & 0x7F) + 0x1B4;
    }
    k = -0x64;
    for (i = 0; i < 5;) {
        e = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->pointPool.activeMasks, 3, 7);
        if (e == 0)
            break;
        r = rand();
        e->age = -1;
        life = (r & 1) + 0x12;
        e->lifetime = i + life;
        e->x = x + (((r & 0xFF) - 0x80) * 2048);
        e->y = y + ((((r >> 3) & 0xFF) - 0x80) * 2048);
        e->z = z + ((((r >> 6) & 0xFF) - 0x80) * 2048);
        r = rand();
        e->velocityYOrBurstYaw = k;
        k -= 0x50;
        e->velocityXOrBurstPitch = (r & 0xFF) - 0x80;
        e->velocityZOrBurstKind = ((r >> 7) & 0xFF) - 0x80;
        e->motionFlagsOrBurstSize = 0x85;
        e->drawParams = 0x100;
        e->baseSize = ((unsigned)i << 6) + (((r >> 4) & 0x7F) + 0x74);
        i++;
    }
}

void emitGroundExplosionFragments(s32 x, s32 y, s32 z)
{
    Unk800BCF90_1098 *e;
    s32 r;
    s32 i;
    s32 c, d;

    for (i = 0; i < 16; i++) {
        e = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);
        if (e == 0)
            break;
        r = rand();
        c = (r & 0xFF) - 0x80;
        e->y = y + (c << 8);
        e->velocityXOrBurstPitch = c << 2;
        c = ((r >> 6) & 0xFF) - 0x80;
        e->x = x + (c << 8);
        e->velocityZOrBurstKind = c << 2;
        d = (r >> 3) & 0xFF;
        c = d - 0x80;
        e->z = z + (c << 8);
        c = (d - 0xE0) << 2;
        if (i < 8) {
            c -= 0x180;
            e->lifetime = (r & 0xF) + 0x18;
            e->drawParams = 0x1604;
            e->age = 0;
            e->baseSize = (r & 0xF) * 4 + 0x258;
            e->motionFlagsOrBurstSize = 0x8B;
        } else {
            e->age = 0;
            e->lifetime = (r & 0xF) + 0x1E;
            e->baseSize = (r & 0xF) + 0x19;
            e->drawParams = 0;
            e->motionFlagsOrBurstSize = 0x195;
        }
        e->velocityYOrBurstYaw = c;
    }
}

void emitGroundRingExplosion(int a, int b, int c)
{
    emitGroundExplosionFlashes(a, b, c);
    emitGroundExplosionFragments((s32)a, (s32)b, (s32)c);
    emitGroundRing(a, b, c, 0x5140010);
}

void emitScreenRingExplosion(int x, int y, int z)
{
    EffectBurst *p;
    int r;

    emitGroundExplosionFlashes(x, y, z);
    emitGroundExplosionFragments(x, y, z);
    p = (EffectBurst *)reserveEffectPoolSlot(&stageEffects->burstMask, 1, 6);
    if (p != 0) {
        r = rand();
        p->age = 0;
        p->lifetime = (r & 3) + 12;
        p->x = x;
        p->y = y;
        p->z = z;
        p->drawKind = 0;
        p->baseSize = (r & 255) + 1200;
    }
}

void emitSmallExplosionFragments(s32 x, s32 y, s32 z)
{
    Unk800BCF90_1098 *e;
    s32 r;
    s32 i;
    s32 c, d;

    for (i = 0; i < 8; i++) {
        e = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);
        if (e == 0)
            break;
        r = rand();
        c = (r & 0xFF) - 0x80;
        e->velocityXOrBurstPitch = c;
        e->y = y + (c << 8);
        c = ((r >> 6) & 0xFF) - 0x80;
        e->velocityZOrBurstKind = c;
        e->x = x + (c << 8);
        d = (r >> 3) & 0xFF;
        c = d - 0x80;
        e->z = z + (c << 8);
        c = d - 0x110;
        if (i < 4) {
            e->lifetime = (r & 0xF) + 0x1A;
            e->drawParams = 0x1804;
            e->baseSize = (r & 0x7F) + 0x118;
            e->age = 0;
            e->motionFlagsOrBurstSize = 0x8D;
        } else {
            e->age = 0;
            e->lifetime = (r & 0xF) + 0x1E;
            e->baseSize = (r & 0xF) + 0x19;
            e->drawParams = 0;
            e->motionFlagsOrBurstSize = 0x190;
        }
        e->velocityYOrBurstYaw = c;
    }
}

void emitStationaryExplosionFlash(int x, int y, int z)
{
    Unk800BCF90_1098 *p;
    int r;

    p = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->pointPool.activeMasks, 3, 7);
    if (p != 0) {
        r = rand();
        p->age = -1;
        p->lifetime = (r & 7) + 20;
        p->x = x;
        p->y = y;
        p->z = z;
        p->motionFlagsOrBurstSize = 0;
        p->drawParams = 256;
        p->baseSize = (r & 127) + 220;
    }
}

void emitRandomlyOrientedRingExplosion(int a0, int a1, int a2)
{
    Unk800BCF90_33C0 *p;
    int r;
    int t;

    emitStationaryExplosionFlash(a0, a1, a2);
    emitSmallExplosionFragments(a0, a1, a2);
    p = reserveEffectPoolSlot(&stageEffects->burstMask, 1, 6);
    if (p != 0) {
        r = rand();
        ((s16 *)p)[1] = (r & 3) + 10;
        p->drawKind = 1;
        t = (r & 0x7F) + 0x258;
        ((s16 *)p)[0] = 0;
        p->x = (int)a0;
        p->y = (int)a1;
        p->z = (int)a2;
        p->baseSize = t;
        ((s16 *)p)[8] = r;
        ((s16 *)p)[9] = rand();
    }
}

void emitExplosionFlashColumn(s32 a0, s32 a1, s32 a2)
{
    Unk800BCF90_1098 *p;
    int i;
    int velocityY;
    int height;
    int duration, r, life, baseY;

    velocityY = 0;
    i = 0;
    height = a1;
    for (; i < 3; i++) {
        p = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->pointPool.activeMasks, 3, 7);
        if (p == 0)
            return;
        r = rand();
        p->velocityYOrBurstYaw = velocityY;
        velocityY -= 0xDC;
        p->y = height;
        height -= 0x100000;
        p->age = -1;
        life = (r & 7) + 0x28;
        p->lifetime = ((unsigned)i << 1) + life;
        p->velocityXOrBurstPitch = (r & 0xFF) - 0x80;
        p->velocityZOrBurstKind = ((r >> 7) & 0xFF) - 0x80;
        p->motionFlagsOrBurstSize = 0x87;
        p->drawParams = 0x210;
        p->x = a0;
        p->z = a2;
        p->baseSize = ((unsigned)i << 8) + ((r & 0xFF) + 0x1F4);
    }
    velocityY = -140;
    for (i = 0; i < 8; i++) {
        p = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->pointPool.activeMasks, 3, 7);
        if (p == 0)
            return;
        r = rand();
        p->age = -1;
        duration = (r & 3) + 0x16;
        p->lifetime = i + duration;
        p->x = a0 + (((r & 0xFF) - 0x80) * 8192);
        p->y = a1 + ((((r >> 3) & 0xFF) - 0x80) * 8192);
        p->z = a2 + ((((r >> 6) & 0xFF) - 0x80) * 8192);
        r = (r >> 8) | ((u32)r << 7);
        baseY = velocityY - 0x80;
        velocityY -= 0x6E;
        a1 -= 0x50000;
        p->velocityXOrBurstPitch = (r & 0xFF) - 0x80;
        p->velocityYOrBurstYaw = baseY + ((r >> 3) & 0xFF);
        p->velocityZOrBurstKind = ((r >> 6) & 0xFF) - 0x80;
        p->motionFlagsOrBurstSize = 0x85;
        p->drawParams = 0x100;
        p->baseSize = ((unsigned)i << 7) + (((r >> 4) & 0x7F) + 0x104);
    }
}

void emitColumnExplosionFragments(s32 x, s32 y, s32 z)
{
    Unk800BCF90_1098 *e;
    s32 r;
    s32 i;
    s32 c, a, t, u, w;

    for (i = 0; i < 20; i++) {
        e = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);
        if (e == 0)
            break;
        r = rand();
        a = r & 0xFF;
        c = a - 0x80;
        e->y = y + (c << 8);
        e->velocityXOrBurstPitch = c << 2;
        c = ((r >> 6) & 0xFF) - 0x80;
        e->x = x + (c << 8);
        e->velocityZOrBurstKind = c << 2;
        c = ((r >> 3) & 0xFF) - 0x80;
        e->z = z + (c << 8);
        c = (c << 2) - 0x180;
        if (i >= 15) {
            e->age = 0;
            e->lifetime = (r & 0xF) + 0x1E;
            e->baseSize = (r & 0xF) + 0x19;
            e->drawParams = 0;
            e->motionFlagsOrBurstSize = 0x195;
        } else {
            t = (i << 6) + 0x190;
            c -= t;
            e->age = 0;
            w = r & 0xF;
            u = i + 0x18;
            e->lifetime = w + u;
            e->drawParams = 0x1804;
            e->baseSize = a + 0x2BC;
            e->motionFlagsOrBurstSize = 0x8D;
        }
        e->velocityYOrBurstYaw = c;
    }
}

void emitColumnExplosion(int a0, int a1, int a2)
{
    emitExplosionFlashColumn(a0, a1, a2);
    emitColumnExplosionFragments(a0, a1, a2);
    emitGroundRing(a0, a1, a2, 0x7080018);
}

void emitLargeExplosionFlashes(s32 x, s32 y, s32 z)
{
    /* The 0x600 pool written through the 0x1098 slot layout. */
    Unk800BCF90_1098 *q;
    s32 vy;
    s32 yy;
    s32 r;
    s32 i;

    vy = -0x180;
    for (i = 0, yy = y; i < 3; i++) {
        q = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->pointPool.activeMasks, 3, 7);
        if (q == 0) {
            return;
        }
        r = rand();
        q->age = -1;
        q->lifetime = i + 0x2A;
        q->x = x + (((r & 0xFF) - 0x80) << 13);
        q->y = yy + ((((r >> 3) & 0xFF) - 0x80) << 13);
        q->z = z + ((((r >> 6) & 0xFF) - 0x80) << 13);
        r = rand();
        q->velocityXOrBurstPitch = (r & 0xFF) - 0x80;
        {
            s32 t = vy - 0x80;

            q->velocityYOrBurstYaw = t + ((r >> 3) & 0xFF);
        }
        q->velocityZOrBurstKind = ((r >> 6) & 0xFF) - 0x80;
        q->motionFlagsOrBurstSize = 0x86;
        q->drawParams = 0x210;
        q->baseSize = (r & 0xFF) + 0x384;
        vy -= 0x64;
        yy -= 0x100000;
    }
    vy = -0x154;
    y += 0x1F4000;
    for (i = 0; i < 9; i++) {
        /* FAKE(var): the size is built in two variables; written as one
         * expression the multiply is folded into a second counter. */
        s32 t;
        s32 u;

        q = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->pointPool.activeMasks, 3, 7);
        if (q == 0) {
            return;
        }
        r = rand();
        q->age = -1;
        t = i * 2;
        u = (r & 7) + 0x18;
        t += u;
        q->lifetime = t;
        q->x = x + (((r & 0xFF) - 0x80) << 14);
        q->y = y + ((((r >> 3) & 0xFF) - 0x80) << 14);
        q->z = z + ((((r >> 6) & 0xFF) - 0x80) << 14);
        r = rand();
        q->velocityYOrBurstYaw = vy;
        {
            s32 t = vy - 0x62;

            vy = t - (r & 7);
        }
        y -= 0x50000;
        q->velocityXOrBurstPitch = ((r & 0xFF) - 0x80) << 1;
        q->velocityZOrBurstKind = (((r >> 7) & 0xFF) - 0x80) << 1;
        q->motionFlagsOrBurstSize = 0x85;
        q->drawParams = 0x100;
        {
            s32 t = ((r >> 2) & 0x7F) + 0x1F0;

            q->baseSize = i * 128 + t;
        }
    }
}

void emitLargeExplosionFragments(s32 x, s32 y, s32 z)
{
    Unk800BCF90_1098 *q;
    s32 vy;
    s32 r;
    s32 i;

    vy = -300;
    for (i = 0; i < 16; i++) {
        q = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);
        if (q == 0) {
            break;
        }
        r = rand();
        q->age = 10;
        q->lifetime = i + 0x4A;
        q->x = x + (((r & 0xFF) - 0x80) << 12);
        q->y = y + ((((r >> 3) & 0xFF) - 0x80) << 12);
        q->z = z + ((((r >> 6) & 0xFF) - 0x80) << 12);
        r = (r >> 8) | (r << 7);
        q->velocityXOrBurstPitch = ((r & 0xFF) - 0x80) << 2;
        q->velocityYOrBurstYaw = vy + ((((r >> 3) & 0xFF) - 0x80) << 2);
        q->velocityZOrBurstKind = (((r >> 6) & 0xFF) - 0x80) << 2;
        q->motionFlagsOrBurstSize = 0x96;
        q->drawParams = 0x1C04;
        {
            s32 t = ((r >> 1) & 0xFF) + 0x4B0;

            q->baseSize = i * 32 + t;
        }
        vy -= 100;
    }
    for (i = 0; i < 8; i++) {
        q = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);
        if (q == 0) {
            break;
        }
        r = rand();
        q->age = 0;
        q->lifetime = i + 0x32;
        q->x = x + (((r & 0xFF) - 0x80) << 12);
        q->y = y + ((((r >> 3) & 0xFF) - 0x80) << 12);
        q->z = z + ((((r >> 6) & 0xFF) - 0x80) << 12);
        r = (r >> 8) | (r << 7);
        q->velocityXOrBurstPitch = ((r & 0xFF) - 0x80) << 1;
        q->velocityYOrBurstYaw = ((((r >> 3) & 0xFF) - 0x80) << 1) - 0x100;
        q->velocityZOrBurstKind = (((r >> 6) & 0xFF) - 0x80) << 1;
        q->motionFlagsOrBurstSize = 0x95;
        q->drawParams = 0;
        {
            s32 t = (r & 0x1F) + 0x28;

            q->baseSize = i * 2 + t;
        }
    }
}

void updateExplosionScreenFlash(int a0, Unk800BCF90_36C4 *a1)
{
    int t;

    t = ((0x18 - a0) * 0xA00) / 24;
    if (t < 0x100) {
        a1->age = a1->lifetime;
    } else {
        stageScene->packetCursor = drawRedScreenFlash(stageScene->activeOrderingTable + 2, stageScene->packetCursor, t);
        stageEffects->effectFlags = 1;
    }
}

void startScreenFlashExplosion(int a0, int a1, int a2)
{
    Unk800BCF90_36C4 *p;

    emitLargeExplosionFlashes(a0, a1, a2);
    emitLargeExplosionFragments(a0, a1, a2);
    emitGroundRing(a0, a1, a2, 0xBB8001E);
    p = (Unk800BCF90_36C4 *)reserveEffectPoolSlot(&stageEffects->callbackMask, 1, 5);
    if (p != 0) {
        *(s32 *)p = 0x18FFFF;
        p->callback = updateExplosionScreenFlash;
    }
}

void emitFlashAndSparkCluster(s32 x, s32 y, s32 z)
{
    Unk800BCF90_1098 *e;
    s32 r;
    s32 i;
    s32 life, px, py, pz;

    e = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->pointPool.activeMasks, 3, 7);
    if (e != 0) {
        r = rand();
        e->age = ~(r & 3);
        e->lifetime = (r & 0x1F) + 0x20;
        e->x = x + (((r & 0xFF) - 0x80) * 4096);
        e->y = y + ((((r >> 3) & 0xFF) - 0x80) * 4096);
        e->z = z + ((((r >> 6) & 0xFF) - 0x80) * 4096);
        r = rand();
        e->velocityXOrBurstPitch = (r & 0x7F) - 0x40;
        e->velocityYOrBurstYaw = ((r >> 3) & 0x7F) - 0x140;
        e->velocityZOrBurstKind = ((r >> 6) & 0x7F) - 0x40;
        e->motionFlagsOrBurstSize = 0x84;
        e->drawParams = 0x210;
        e->baseSize = (r & 0xFF) + 0x258;
    }
    i = 0;
    do {
        e = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);
        if (e == 0)
            break;
        r = rand();
        i++;
        life = (r & 0x1F) + 0x30;
        px = x + (((r & 0xFF) - 0x80) * 4096);
        py = y + ((((r >> 3) & 0xFF) - 0x80) * 4096);
        pz = z + ((((r >> 6) & 0xFF) - 0x80) * 4096);
        r = (r >> 8) | (r << 7);
        e->age = 8;
        e->lifetime = life;
        e->x = px;
        e->y = py;
        e->z = pz;
        e->velocityXOrBurstPitch = (r & 0x7F) - 0x40;
        e->velocityYOrBurstYaw = ((r >> 3) & 0x7F) - 0x230;
        e->velocityZOrBurstKind = ((r >> 6) & 0x7F) - 0x40;
        e->motionFlagsOrBurstSize = 0x8D;
        e->drawParams = 0x1804;
        e->baseSize = (r & 0xFF) + 0x2BC;
    } while (i < 3);
}

void updateStagedGroundExplosion(s32 c, Unk800BCF90_36C4 *r)
{
    Unk800BCF90_1098 *e;
    s32 v;
    s32 i;
    s32 x, y, z, w;

    if (c < 0x26 && (c & 3) == 0) {
        v = rand();
        e = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);
        if (e != 0) {
            e->age = 0;
            e->lifetime = (v & 0x1F) + 0x1E;
            e->x = r->x - 0x800000;
            e->y = r->y;
            w = r->z;
            e->velocityXOrBurstPitch = (v & 0xFF) - 0x80;
            e->velocityYOrBurstYaw = ((v >> 3) & 0xFF) - 0x90;
            e->velocityZOrBurstKind = ((v >> 6) & 0xFF) - 0x80;
            e->motionFlagsOrBurstSize = 0x88;
            e->drawParams = 0x1704;
            e->baseSize = (v & 0xFF) + 0xC8;
            e->z = w;
        }
    }
    if (c == 0x5A) {
        z = r->z;
        x = r->x - 0x200000;
        y = r->y + 0x5E6000;
        for (i = 0; i < 5; i++) {
            emitFlashAndSparkCluster(x, y, z);
            x -= 0x140000;
            y -= 0x78000;
        }
        if (stageScene->flags & 2)
            retriggerGameSampleAtPosition(0x18, &r->x, 1);
    }
}

void startStagedGroundExplosion(s32 x, s32 y, s32 z)
{
    Unk800BCF90_1098 *e;
    Unk800BCF90_36C4 *g;
    s32 r;
    s32 i;

    emitScreenRingExplosion(x + 0x1E000, y + 0x17C000, z);
    for (i = 0; i < 8;) {
        r = rand();
        e = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);
        if (e == 0)
            break;
        e->lifetime = (r & 0xF) + 0x28;
        e->age = 0;
        if (i & 1)
            e->x = x + 0x400000;
        else
            e->x = x - 0x800000;
        i++;
        e->velocityXOrBurstPitch = (r & 0xFF) - 0x80;
        e->velocityYOrBurstYaw = ((r >> 3) & 0xFF) - 0xB0;
        e->velocityZOrBurstKind = ((r >> 6) & 0xFF) - 0x80;
        e->motionFlagsOrBurstSize = 0x88;
        e->drawParams = 0x1804;
        e->y = y;
        e->z = z;
        e->baseSize = (r & 0xFF) + 0x12C;
    }
    g = (Unk800BCF90_36C4 *)reserveEffectPoolSlot(&stageEffects->callbackMask, 1, 5);
    if (g != 0) {
        *(s32 *)g = 0x5BFFFF;
        g->x = x;
        g->y = y;
        g->z = z;
        g->callback = updateStagedGroundExplosion;
    }
}

void updateTwoRowExplosion(int age, Unk800BCF90_36C4 *p)
{
    int i, offset, x, y, z, r, py, px, pz, k;
    Unk800BCF90_1098 *q;

    if (age == 0x50 && (stageScene->flags & 2)) {
        retriggerGameSampleAtPosition(0x18, &p->x, 1);
    }
    if ((unsigned)(age - 0x50) < 0x10) {
        k = age - 0x50;
        offset = k * 225 << 11;
        z = p->z;
        x = p->x - offset;
        y = p->y + 0x3E8000;
        for (i = 0; i < 4; i++) {
            q = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->pointPool.activeMasks, 3, 7);
            if (q == 0)
                break;
            r = rand();
            q->age = -1;
            q->lifetime = (r & 0xF) + 0x14;
            q->x = x + (((r & 0xFF) - 0x80) * 2048);
            q->z = z + ((((r >> 6) & 0xFF) - 0x80) * 2048);
            q->drawParams = 0x130;
            q->y = y;
            q->motionFlagsOrBurstSize = 0;
            q->baseSize = (r & 0xFF) + 0x140;
            if (i == 1)
                x += offset << i;
            if (i & 1)
                z += 0x5DC000;
            else
                z -= 0x5DC000;
        }
    }
    if (age < 0x50) {
        int seed = rand();
        py = p->y + age * 3 * 0x4000;
        px = p->x;
        pz = p->z;
        if (seed & 1)
            pz -= 0x5DC000;
        px += ((seed & 0xFFF) - 0x800) * 2048;
        if (seed & 2) {
            emitStationaryExplosionFlash(px, py, pz);
        } else if (age & 3) {
            emitSmallExplosionFragments(px, py, pz);
        } else {
            emitGroundExplosionFragments(px, py + 0x50000, pz);
        }
    }
}

void startTwoRowExplosion(int a0, int a1, int a2)
{
    int i;
    int rowY = a1 + 0xC8000;
    int rowZ = a2;
    Unk800BCF90_36C4 *p;

    for (i = 0; i < 2; i++, rowZ -= 0x5DC000) {
        emitScreenRingExplosion(a0, rowY + 0xC8000, rowZ);
        emitGroundExplosionFlashes(a0 + 0xFF8F8000, rowY, rowZ);
        emitGroundExplosionFlashes(a0 + 0x708000, rowY, rowZ);
    }
    p = (Unk800BCF90_36C4 *)reserveEffectPoolSlot(&stageEffects->callbackMask, 1, 5);
    if (p != 0) {
        *(s32 *)p = 0x61FFFF;
        p->x = a0;
        p->y = a1;
        p->z = a2;
        p->callback = updateTwoRowExplosion;
    }
}

void emitFinalFlashAndSparkRow(int age, Unk800BCF90_36C4 *slot)
{
    int i;
    int x, y, z;

    if (age == slot->lifetime - 1) {
        x = slot->x - 0x1F4000;
        y = slot->y;
        z = slot->z;
        for (i = 0; i < 4; i++) {
            emitFlashAndSparkCluster(x, y, z);
            x += 0xFA000;
        }
        if (stageScene->flags & 2)
            retriggerGameSampleAtPosition(0x18, &slot->x, 1);
    }
}

void emitShortFlashColumn(s32 a0, s32 a1, s32 a2)
{
    Unk800BCF90_1098 *p;
    int i;
    int velocityY;
    int height;
    int duration, r, life, nextY;

    velocityY = -100;
    i = 0;
    height = a1;
    for (; i < 2; i++) {
        p = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->pointPool.activeMasks, 3, 7);
        if (p == 0)
            return;
        r = rand();
        p->velocityYOrBurstYaw = velocityY;
        velocityY -= 0xDC;
        p->y = height;
        height -= 0x100000;
        p->age = -1;
        life = (r & 7) + 0x28;
        p->lifetime = ((unsigned)i << 1) + life;
        p->velocityXOrBurstPitch = (r & 0xFF) - 0x80;
        p->velocityZOrBurstKind = ((r >> 7) & 0xFF) - 0x80;
        p->motionFlagsOrBurstSize = 0x87;
        p->drawParams = 0x210;
        p->x = a0;
        p->z = a2;
        p->baseSize = ((unsigned)i << 8) + ((r & 0xFF) + 0x1F4);
    }
    velocityY = -100;
    for (i = 0; i < 5; i++) {
        p = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->pointPool.activeMasks, 3, 7);
        if (p == 0)
            return;
        r = rand();
        p->velocityYOrBurstYaw = velocityY;
        p->age = -1;
        duration = (r & 3) + 0x18;
        p->lifetime = i + duration;
        p->x = a0 + (((r & 0xFF) - 0x80) * 4096);
        p->y = a1 + ((((r >> 3) & 0xFF) - 0x80) * 4096);
        p->z = a2 + ((((r >> 6) & 0xFF) - 0x80) * 4096);
        r = (r >> 8) | (r << 7);
        nextY = velocityY - 0x6E;
        velocityY = nextY - (r & 7);
        a1 -= 0x5A000;
        p->velocityXOrBurstPitch = (r & 0xFF) - 0x80;
        p->velocityZOrBurstKind = ((r >> 7) & 0xFF) - 0x80;
        p->motionFlagsOrBurstSize = 0x85;
        p->drawParams = 0x100;
        p->baseSize = ((unsigned)i << 7) + (((r >> 4) & 0x7F) + 0xF0);
    }
}

void emitShortColumnFragments(s32 x, s32 y, s32 z)
{
    Unk800BCF90_1098 *e;
    s32 r;
    s32 i;
    s32 c, a, t, u, w;

    for (i = 0; i < 18; i++) {
        e = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);
        if (e == 0)
            break;
        r = rand();
        a = r & 0xFF;
        c = a - 0x80;
        e->y = y + (c << 8);
        e->velocityXOrBurstPitch = c << 2;
        c = ((r >> 6) & 0xFF) - 0x80;
        e->x = x + (c << 8);
        e->velocityZOrBurstKind = c << 2;
        c = ((r >> 3) & 0xFF) - 0x80;
        e->z = z + (c << 8);
        c = (c << 2) - 0x180;
        if (i >= 12) {
            e->age = 0;
            e->lifetime = (r & 0xF) + 0x24;
            e->baseSize = (r & 0xF) + 0x19;
            e->drawParams = 0;
            e->motionFlagsOrBurstSize = 0x195;
        } else {
            t = i << 5;
            c -= t;
            e->age = 8;
            w = r & 0xF;
            u = i + 0x2C;
            e->lifetime = w + u;
            e->drawParams = 0x1804;
            e->baseSize = a + 0x258;
            e->motionFlagsOrBurstSize = 0x8D;
        }
        e->velocityYOrBurstYaw = c;
    }
}

void startShortColumnExplosion(int a0, int a1, int a2)
{
    Unk800BCF90_36C4 *p;

    emitShortFlashColumn(a0, a1, a2);
    emitShortColumnFragments(a0, a1, a2);
    emitGroundRing(a0, a1, a2, 0x7080018);

    p = (Unk800BCF90_36C4 *)reserveEffectPoolSlot(&stageEffects->callbackMask, 1, 5);
    if (p != 0) {
        *(s32 *)p = 0x79FFFF;
        p->x = a0 + 0x384000;
        p->y = a1 + 0x3E8000;
        p->z = a2;
        p->callback = emitFinalFlashAndSparkRow;
    }

    if (stageScene->flags & 2) {
        Unk800BCF90_36C4 *r = (Unk800BCF90_36C4 *)reserveEffectPoolSlot(&stageEffects->callbackMask, 1, 5);
        if (r != 0) {
            *(s32 *)r = 0x3840001;
            r->x = a0;
            r->y = a1;
            r->z = a2;
            r->callback = emitPeriodicSmallSpark;
        }
    }
}

void startGroundExplosionWithRowAtAge140(int a0, int a1, int a2)
{
    Unk800BCF90_36C4 *p;

    emitGroundExplosionFlashes(a0, a1, a2);
    emitGroundExplosionFragments(a0, a1, a2);
    emitGroundRing(a0, a1, a2, 0x7080018);

    p = (Unk800BCF90_36C4 *)reserveEffectPoolSlot(&stageEffects->callbackMask, 1, 5);
    if (p != 0) {
        *(s32 *)p = 0x8DFFFF;
        p->x = a0 + 0xFFDA8000;
        p->y = a1 + 0x3E8000;
        p->z = a2 + 0x190000;
        p->callback = emitFinalFlashAndSparkRow;
    }

    if (stageScene->flags & 2) {
        p = (Unk800BCF90_36C4 *)reserveEffectPoolSlot(&stageEffects->callbackMask, 1, 5);
        if (p != 0) {
            p->lifetime = 0xE10;
            p->age = 0;
            p->x = a0;
            p->y = a1;
            p->z = a2;
            p->callback = emitPeriodicSmallSpark;
        }
    }
}

void startGroundExplosionWithRowAtAge150(int a0, int a1, int a2)
{
    Unk800BCF90_36C4 *p;

    emitGroundExplosionFlashes(a0, a1, a2);
    emitGroundExplosionFragments(a0, a1, a2);
    emitGroundRing(a0, a1, a2, 0x7080018);

    p = (Unk800BCF90_36C4 *)reserveEffectPoolSlot(&stageEffects->callbackMask, 1, 5);
    if (p != 0) {
        *(s32 *)p = 0x97FFFF;
        p->x = a0;
        p->y = a1 + 0x1EA000;
        p->z = a2 + 0xFFDA8000;
        p->callback = emitFinalFlashAndSparkRow;
    }

    if (stageScene->flags & 2) {
        p = (Unk800BCF90_36C4 *)reserveEffectPoolSlot(&stageEffects->callbackMask, 1, 5);
        if (p != 0) {
            p->lifetime = 0xE10;
            p->age = 0;
            p->x = a0;
            p->y = a1;
            p->z = a2;
            p->callback = emitPeriodicSmallSpark;
        }
    }
}

void updateExplosionAlongZ(int a0, Unk800BCF90_36C4 *a1)
{
    int v0;
    int r;
    int t;
    int p;
    int q;
    int x;
    int y;
    int z;

    if (a0 < 0x28) {
        if ((a0 & 3) == 0) {
            r = rand();
            t = r & 0xFF;
            if (a0 < 0x14 || (r & 1)) {
                p = (t - 0x80) << 11;
                emitSmallExplosionFragments(a1->x + p, a1->y, a1->z + ((r & 1) << 22));
            } else {
                v0 = 0x52;
                goto L; /* FAKE(goto): the three 0x52 tails share one store */
            }
        } else {
            v0 = 0x52;
            goto L;
        }
    }
    v0 = 0x52;
L:
    if (a0 == v0) {
        if (stageScene->flags & 2) {
            retriggerGameSampleAtPosition(0x18, &a1->x, 1);
        }
    }
    x = a0 - 0x52;
    if ((unsigned)x < 0xB && (a0 & 1)) {
        q = (x << 22) / 10;
        y = a1->y + 0x2D0000;
        z = a1->x;
        emitFlashAndSparkCluster(z, y, a1->z + q);
    }
}

void startExplosionAlongZ(int a0, int a1, int a2)
{
    Unk800BCF90_36C4 *p;
    emitGroundRingExplosion(a0, a1, a2);
    p = (Unk800BCF90_36C4 *)reserveEffectPoolSlot(&stageEffects->callbackMask, 1, 5);
    if (p != 0) {
        *(s32 *)p = 0x5DFFFF;
        p->x = a0;
        p->y = a1;
        p->z = a2;
        p->callback = updateExplosionAlongZ;
    }
}

void updateExplosionAlongX(int a0, Unk800BCF90_36C4 *a1)
{
    int r;
    int x;

    if (a0 < 0x28 && (a0 & 3) == 0) {
        r = rand();
        if (a0 < 0x14 || (r & 1)) {
            emitSmallExplosionFragments(a1->x + ((r & 1) << 22),
                          a1->y,
                          a1->z + (((r & 0xFF) - 0x80) << 11));
        }
    }
    if (a0 == 0x52) {
        if (stageScene->flags & 2) {
            retriggerGameSampleAtPosition(0x18, &a1->x, 1);
        }
    }
    x = a0 - 0x52;
    if ((unsigned)x < 0xB && (a0 & 1)) {
        emitFlashAndSparkCluster(a1->x + (x << 22) / 10,
                      a1->y + 0x2D0000,
                      a1->z);
    }
}

void startExplosionAlongX(int a0, int a1, int a2)
{
    Unk800BCF90_36C4 *p;
    emitGroundRingExplosion(a0, a1, a2);
    p = (Unk800BCF90_36C4 *)reserveEffectPoolSlot(&stageEffects->callbackMask, 1, 5);
    if (p != 0) {
        *(s32 *)p = 0x5DFFFF;
        p->x = a0;
        p->y = a1;
        p->z = a2;
        p->callback = updateExplosionAlongX;
    }
}

void emitMovingFlashExplosion(s32 x, s32 y, s32 z)
{
    /* All three pools are written through the 0x1098 slot layout here. */
    Unk800BCF90_1098 *q;
    s32 i;

    for (i = 0; i < 6; i++) {
        s32 r;

        q = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->pointPool.activeMasks, 3, 7);
        if (q == 0) {
            break;
        }
        r = rand();
        q->age = ~i;
        q->lifetime = (r & 7) + 0x18;
        q->x = x + (((r & 0xFF) - 0x80) << 11);
        q->y = y + ((((r >> 3) & 0xFF) - 0x80) << 11);
        q->z = z + ((((r >> 6) & 0xFF) - 0x80) << 11);
        r = (r << 8) | (r >> 7);
        q->velocityXOrBurstPitch = ((r & 0xFF) - 0x80) << 1;
        q->velocityYOrBurstYaw = (((r >> 3) & 0xFF) - 0x80) << 1;
        q->velocityZOrBurstKind = (((r >> 6) & 0xFF) - 0x80) << 1;
        q->motionFlagsOrBurstSize = 0x85;
        q->drawParams = 0x100;
        q->baseSize = (r & 0xFF) + 0x12C;
    }
    q = (Unk800BCF90_1098 *)reserveEffectPoolSlot(&stageEffects->burstMask, 1, 6);
    if (q != 0) {
        s32 n = rand();

        q->age = 0;
        q->lifetime = (n & 3) + 0x14;
        q->x = x;
        q->y = y;
        q->z = z;
        q->velocityZOrBurstKind = 0;
        q->motionFlagsOrBurstSize = (n & 0xFF) + 0x640;
    }
    for (i = 0; i < 24; i++) {
        s32 r;

        q = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);
        if (q == 0) {
            break;
        }
        q->age = 0;
        q->lifetime = i + 0x32;
        r = rand();
        q->x = x + (((r & 0xFF) - 0x80) << 11);
        q->y = y + ((((r >> 3) & 0xFF) - 0x80) << 11);
        q->z = z + ((((r >> 6) & 0xFF) - 0x80) << 11);
        r = (r >> 8) | (r << 7);
        q->velocityXOrBurstPitch = (r & 0xFF) - 0x80;
        q->velocityYOrBurstYaw = ((r >> 3) & 0xFF) - 0x80;
        q->velocityZOrBurstKind = ((r >> 6) & 0xFF) - 0x80;
        if (i & 1) {
            q->motionFlagsOrBurstSize = 0x87;
            q->drawParams = 0x1804;
            q->baseSize = i * 32 + 0x244;
        } else {
            q->motionFlagsOrBurstSize = 0x180;
            q->drawParams = 0;
            q->baseSize = i + 0x1E;
        }
    }
}

void startGroundExplosionWithRowAtAge90(int a0, int a1, int a2)
{
    Unk800BCF90_36C4 *p;
    Unk800BCF90_36C4 *q;

    emitGroundRingExplosion(a0, a1, a2);
    p = (Unk800BCF90_36C4 *)reserveEffectPoolSlot(&stageEffects->callbackMask, 1, 5);
    if (p != 0) {
        *(s32 *)p = 0x5BFFFF;
        p->x = a0 + 0xC8000;
        p->y = a1 + 0xB4000;
        p->z = a2 - 0x190000;
        p->callback = emitFinalFlashAndSparkRow;
    }
    if (stageScene->flags & 2) {
        q = (Unk800BCF90_36C4 *)reserveEffectPoolSlot(&stageEffects->callbackMask, 1, 5);
        if (q != 0) {
            *(s32 *)q = 0x12C0001;
            q->x = a0;
            q->y = a1;
            q->z = a2;
            q->callback = emitPeriodicSmallSpark;
        }
    }
}

void startGroundExplosionWithRowAtAge88(int a, int b, int c)
{
    Unk800BCF90_36C4 *r;
    Unk800BCF90_36C4 *r2;

    emitGroundRingExplosion(a, b, c);

    r = (Unk800BCF90_36C4 *)reserveEffectPoolSlot(&stageEffects->callbackMask, 1, 5);
    if (r != 0) {
        *(s32 *)r = 0x59FFFF;
        r->x = a + 0xFA000;
        r->y = b + 0x226000;
        r->z = c + (s32)0xFFE70000;
        r->callback = emitFinalFlashAndSparkRow;
    }

    if (stageScene->flags & 2) {
        r2 = (Unk800BCF90_36C4 *)reserveEffectPoolSlot(&stageEffects->callbackMask, 1, 5);
        if (r2 != 0) {
            *(s32 *)r2 = 0x3840001;
            r2->x = a;
            r2->y = b;
            r2->z = c;
            r2->callback = emitPeriodicSmallSpark;
        }
    }
}

void startRandomRingExplosionWithSmallSparks(int a0, int a1, int a2)
{
    int *p;

    emitRandomlyOrientedRingExplosion(a0, a1, a2);
    if (stageScene->flags & 2) {
        p = (int *)reserveEffectPoolSlot(&stageEffects->callbackMask, 1, 5);
        if (p != 0) {
            p[0] = 0x03840000;
            p[1] = a0;
            p[2] = a1;
            p[3] = a2;
            p[4] = (int)emitPeriodicSmallSpark;
        }
    }
}

void startGroundRingExplosionWithSparks(s32 a0, s32 a1, s32 a2)
{
    Unk800BCF90_33C0 *p;

    emitGroundRingExplosion(a0, a1, a2);
    if (stageScene->flags & 2) {
        p = reserveEffectPoolSlot(&stageEffects->callbackMask, 1, 5);
        if (p != 0) {
            p->packedAgeLifetime = 0x3840000;
            p->x = a0;
            p->y = a1;
            p->z = a2;
            p->packedPitchYawOrCallback = (s32)emitPeriodicSpark;
        }
    }
}

void startGroundRingExplosionWithSmallSparks(int a0, int a1, int a2)
{
    Unk800BCF90_33C0 *p;

    emitGroundRingExplosion(a0, a1, a2);
    if (stageScene->flags & 2) {
        p = reserveEffectPoolSlot(&stageEffects->callbackMask, 1, 5);
        if (p != 0) {
            p->packedAgeLifetime = 0x23280000;
            p->x = a0;
            p->y = a1;
            p->z = a2;
            p->packedPitchYawOrCallback = (s32)emitPeriodicSmallSpark;
        }
    }
}

void startColumnExplosionWithSparks(s32 a0, s32 a1, s32 a2)
{
    Unk800BCF90_33C0 *p;

    emitColumnExplosion(a0, a1, a2);
    if (stageScene->flags & 2) {
        p = reserveEffectPoolSlot(&stageEffects->callbackMask, 1, 5);
        if (p != 0) {
            p->packedAgeLifetime = 0x15180000;
            p->x = a0;
            p->y = a1;
            p->z = a2;
            p->packedPitchYawOrCallback = (s32)emitPeriodicSpark;
        }
    }
}

const Tbl80089BB4 coordinateEffects = {{
    emitGroundRingExplosion, emitRandomlyOrientedRingExplosion, emitColumnExplosion,
    startScreenFlashExplosion, startRandomRingExplosionWithSmallSparks, startGroundRingExplosionWithSparks,
    startGroundRingExplosionWithSmallSparks, startColumnExplosionWithSparks, startStagedGroundExplosion,
    startGroundExplosionWithRowAtAge90, startGroundExplosionWithRowAtAge90, startGroundExplosionWithRowAtAge88,
    startShortColumnExplosion, startTwoRowExplosion, startGroundExplosionWithRowAtAge140,
    startGroundExplosionWithRowAtAge150, startExplosionAlongZ, startExplosionAlongX,
    emitMovingFlashExplosion, emitGroundRingExplosion, emitScreenRingExplosion,
}};

void dispatchCoordinateEffect(void *p, int idx)
{
    Tbl80089BB4 t;

    t = coordinateEffects;
    if ((unsigned int)idx < 0x15) {
        t.w[idx](((int *)p)[0], ((int *)p)[1], ((int *)p)[2]);
    }
}

void emitPeriodicSmallSpark(int a0, Unk800BCF90_36C4 *a1)
{
    int x;
    s32 *p;

    x = a0;
    if (x & 7)
        return;
    x = (x >> 3) & 1;
    if (stageScene->flags & 2) {
        p = &a1->x;
        if (worldDistance((void *)p, (u8 *)*sceneObjectSlots + 8) > 0x7FFF)
            return;
        emitPositionEffect((VECTOR *)p, x, 3);
    } else {
        dispatchPositionEffect(&a1->x, x, 3);
    }
}

void emitPeriodicSpark(int a0, Unk800BCF90_36C4 *a1)
{
    int x;
    s32 *p;

    x = a0;
    if (x & 7)
        return;
    x = (x >> 3) & 1;
    if (stageScene->flags & 2) {
        p = &a1->x;
        if (worldDistance((void *)p, (u8 *)*sceneObjectSlots + 8) > 0x7FFF)
            return;
        emitPositionEffect((VECTOR *)p, x, 2);
    } else {
        dispatchPositionEffect(&a1->x, x, 2);
    }
}

void updateEffectCallbacks(int *base)
{
    Unk80089D70 *r;
    unsigned int flags;
    int i;
    short c;

    flags = *(unsigned int *)base;
    if (flags == 0)
        return;

    r = (Unk80089D70 *)(base + 1);
    i = 0;
    while (flags != 0) {
        if (flags & 1) {
            c = r->count + 1;
            r->count = c;
            if (c >= r->limit) {
                *base &= ~(1 << i);
            } else if (r->cb) {
                (*r->cb)(c, r);
            }
        }
        flags >>= 1;
        i++;
        r++;
    }
}
