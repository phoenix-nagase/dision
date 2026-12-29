#include "ace3/effect_render.h"

void emitDestructionSmoke(s32 *p, s32 *q)
{
    int a = q[0];
    int b = q[1];
    int c = q[2];
    int x, y, z, r;
    Unk800BCF90_60C *t;
    Unk800BCF90_60C *u;

    x = p[0] + ((rand() & 0x7F) << 11);
    y = p[1] + ((rand() & 0x7F) << 11);
    z = p[2] + ((rand() & 0x7F) << 11);
    r = rand();

    t = (Unk800BCF90_60C *)reserveEffectPoolSlot(stageEffects->pointPool.activeMasks, 3, 7);
    if (t) {
        t->packedAgeLifetime = 0x280000;
        t->drawParams = 0x210;
        t->x = x;
        t->y = y;
        t->z = z;
        t->motionFlags = 0;
        t->baseSize = (r & 0x3F) + 0x80;
    }
    if (r & 1) {
        t = (Unk800BCF90_60C *)reserveEffectPoolSlot(stageEffects->pointPool.activeMasks, 3, 7);
        if (t) {
            t->packedAgeLifetime = 0xCFFFF;
            t->x = x - a;
            t->y = y - b;
            t->z = z - c;
            t->drawParams = 0x100;
            t->motionFlags = 0;
            t->baseSize = ((r >> 3) & 0x3F) + 0x58;
        }
    }
    if (r & 3) {
        u = (Unk800BCF90_60C *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);
        if (u) {
            u->x = x;
            u->y = y;
            u->z = z;
            r = rand();
            u->velocityX = (a >> 8) + ((r & 0xFF) - 0x80);
            u->velocityY = (b >> 8) + (((r >> 3) & 0xFF) - 0x80);
            u->velocityZ = (c >> 8) + (((r >> 6) & 0xFF) - 0x80);
            if (r & 1) {
                u->packedAgeLifetime = 0x120000;
                u->motionFlags = 0x8B;
                u->drawParams = 0x1504;
                u->baseSize = (r & 0x1F) + 0x64;
            } else {
                u->packedAgeLifetime = 0x1E0000;
                u->motionFlags = 0x18C;
                u->drawParams = 0;
                u->baseSize = (r & 7) + 0x14;
            }
        }
    }
}

void emitVelocityTrailFlash(s32 *a, s32 *b)
{
    s32 bx = b[0], by = b[1], bz = b[2];
    s32 x = a[0] + bx;
    s32 y = a[1] + by;
    s32 z = a[2] + bz;
    int r;
    Unk800BCF90_1098 *p;
    Unk800BCF90_1098 *q;

    r = rand();
    p = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->pointPool.activeMasks, 3, 7);
    if (p != 0) {
        p->age = -1;
        p->lifetime = (r & 7) + 9;
        p->x = x + (((r & 0xFF) - 0x80) * 512);
        p->y = y + ((((r >> 3) & 0xFF) - 0x80) * 512);
        p->z = z + ((((r >> 6) & 0xFF) - 0x80) * 512);
        p->drawParams = 0x100;
        p->motionFlagsOrBurstSize = 0;
        p->baseSize = (r & 0x3F) + 0x5A;
    }
    if (r & 1) {
        q = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);
        if (q != 0) {
            q->age = 0;
            q->lifetime = (r & 7) + 0x10;
            q->x = x;
            q->y = y;
            q->z = z;
            r = rand();
            q->velocityXOrBurstPitch = (bx >> 8) + ((r & 0x7F) - 0x40);
            q->velocityYOrBurstYaw = (by >> 8) + (((r >> 3) & 0x7F) - 0x40);
            q->velocityZOrBurstKind = (bz >> 8) + (((r >> 6) & 0x7F) - 0x40);
            if (r & 1) {
                q->motionFlagsOrBurstSize = 0x8D;
                q->drawParams = 0x1504;
                q->baseSize = (r & 0x3F) + 0x96;
            } else {
                q->motionFlagsOrBurstSize = 0x18C;
                q->drawParams = 0;
                q->baseSize = (r & 7) + 0x14;
            }
        }
    }
}

void emitVelocityTrailAhead(s32 *pos, s32 *vel)
{
    /* The 0x600 slot is written through the 0x1098 slot layout here. */
    Unk800BCF90_1098 *q;
    s32 vx, vy, vz;
    s32 px, py, pz;
    s32 r;

    vx = vel[0];
    vy = vel[1];
    vz = vel[2];
    px = pos[0] + vx;
    vx = -vx >> 11;
    py = pos[1] + vy;
    vy = -vy >> 11;
    pz = pos[2] + vz;
    vz = -vz >> 11;
    q = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->pointPool.activeMasks, 3, 7);
    if (q != 0) {
        r = rand();
        q->age = 0;
        q->lifetime = (r & 0x1F) + 0x1E;
        q->x = px + (((r & 0xFF) - 0x80) << 9);
        q->y = py + ((((r >> 3) & 0xFF) - 0x80) << 9);
        q->z = pz + ((((r >> 6) & 0xFF) - 0x80) << 9);
        r = (r >> 8) | (r << 7);
        {
            s32 t = vx - 0x80;

            q->velocityXOrBurstPitch = t + (r & 0xFF);
        }
        q->velocityYOrBurstYaw = vy - 0x100;
        {
            s32 t = vz - 0x80;

            q->velocityZOrBurstKind = t + ((r >> 7) & 0xFF);
        }
        q->motionFlagsOrBurstSize = 0x84;
        q->drawParams = 0x210;
        q->baseSize = (r & 0x7F) + 0x78;
    }
    q = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);
    if (q != 0) {
        r = rand();
        q->age = 0;
        q->lifetime = (r & 0xF) + 0x12;
        q->x = px + (((r & 0xFF) - 0x80) << 9);
        q->y = py + ((((r >> 3) & 0xFF) - 0x80) << 9);
        q->z = pz + ((((r >> 6) & 0xFF) - 0x80) << 9);
        r = (r >> 8) | (r << 7);
        {
            s32 t = vx - 0x40;

            q->velocityXOrBurstPitch = t + (r & 0x7F);
        }
        q->velocityYOrBurstYaw = vy - 0x100;
        {
            s32 t = vz - 0x40;

            q->velocityZOrBurstKind = t + ((r >> 7) & 0x7F);
        }
        q->motionFlagsOrBurstSize = 0x83;
        q->drawParams = 0x1604;
        q->baseSize = (r & 0x3F) + 0x64;
    }
}

void emitVelocityTrailBehind(s32 *pos, s32 *vel)
{
    s32 vx, vy, vz;
    s32 px, py, pz;
    s32 r;

    vx = vel[0];
    vy = vel[1];
    vz = vel[2];
    px = pos[0] - vx;
    vx = -vx >> 7;
    py = pos[1] - vy;
    vy = -vy >> 7;
    pz = pos[2] - vz;
    vz = -vz >> 7;
    r = rand();
    {
        Unk800BCF90_1098 *q = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);

        if (q != 0) {
            q->age = 0;
            q->lifetime = (r & 0xF) + 0x1E;
            q->x = px + (((r & 0xFF) - 0x80) << 8);
            q->y = py + ((((r >> 3) & 0xFF) - 0x80) << 8);
            q->z = pz + ((((r >> 6) & 0xFF) - 0x80) << 8);
            r = (r >> 8) | (r << 7);
            {
                s32 t = vx - 0x80;

                q->velocityXOrBurstPitch = t + (r & 0xFF);
            }
            q->velocityYOrBurstYaw = vy - 0xC0;
            {
                s32 t = vz - 0x80;

                q->velocityZOrBurstKind = t + ((r >> 7) & 0xFF);
            }
            q->motionFlagsOrBurstSize = 0x86;
            q->drawParams = 0x1804;
            q->baseSize = (r & 0xFF) + 0xC8;
        }
    }
    if (r & 1) {
        /* The 0x600 slot is written through the 0x1098 slot layout here. */
        Unk800BCF90_1098 *q = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->pointPool.activeMasks, 3, 7);

        if (q != 0) {
            r = rand();
            q->age = -1;
            q->lifetime = (r & 0x1F) + 0x32;
            q->x = px + (((r & 0xFF) - 0x80) << 8);
            q->y = py + ((((r >> 3) & 0xFF) - 0x80) << 8);
            q->z = pz + ((((r >> 6) & 0xFF) - 0x80) << 8);
            r = (r >> 8) | (r << 7);
            {
                s32 t = vx - 0x40;

                q->velocityXOrBurstPitch = t + (r & 0x7F);
            }
            q->velocityYOrBurstYaw = vy - 0xC0;
            {
                s32 t = vz - 0x40;

                q->velocityZOrBurstKind = t + ((r >> 7) & 0x7F);
            }
            q->motionFlagsOrBurstSize = 0x87;
            q->drawParams = 0x210;
            q->baseSize = (r & 0x7F) + 0xC8;
        }
    }
}

void dispatchVelocityEffect(s32 *a0, s32 *a1, unsigned int a2)
{
    Fns_80081BC8 fns;

    fns = velocityEffects;

    if (a2 < 4)
        fns.f[a2](a0, a1);
}

void emitTimedVelocityEffect(void *a0, void *a1, u32 a2, u32 a3)
{
    u8 *p;

    if (a3 < 2) {
        if (stageScene->flags & 0x100) {
            a3 = 1;
            a2 = 0;
        }
    }

    switch (a3) {
    case 0:
        if (a2 & 3) return;
        break;
    case 1:
        if (a2 & 1) return;
        break;
    case 2:
        if (a2 & 3) return;
        if (rand() & 1) return;
        break;
    case 3:
        if (a2 & 1) return;
        if ((rand() & 3) == 0) return;
        break;
    }

    p = queuePackedEffect(2, a0, a1);
    p[2] = a3;
    dispatchVelocityEffect(a0, a1, a3);
}

void emitPlayerCrashExplosion(void *arg0, void *arg1)
{
    extern void emitMovingFlashExplosion(s32, s32, s32);
    Unk800BCF90_60C *e;
    Unk800BCF90_33C0 *p;
    Unk800BCF90_1098 *q;
    s32 x, y, z;
    s32 vx, vy, vz;
    s32 life;
    s32 i;

    x = ((s32 *)arg0)[0];
    y = ((s32 *)arg0)[1];
    z = ((s32 *)arg0)[2];
    if (stageScene->flags & 0x100) {
        emitMovingFlashExplosion(x, y, z);
        return;
    }
    e = (Unk800BCF90_60C *)reserveEffectPoolSlot(stageEffects->pointPool.activeMasks, 3, 7);
    if (e != 0) {
        e->packedAgeLifetime = 0xFFFFF;
        e->x = x;
        e->y = y;
        e->z = z;
        e->motionFlags = 0;
        *(s32 *)&e->drawParams = 0x1900100;
    }
    p = reserveEffectPoolSlot(&stageEffects->burstMask, 1, 6);
    if (p != 0) {
        p->packedAgeLifetime = 0xC0000;
        p->x = x;
        p->y = y;
        p->z = z;
        *(s32 *)&p->drawKind = 0x2BC0000;
    }
    vy = -((s32 *)arg1)[1] >> 12;
    vz = -((s32 *)arg1)[2] >> 12;
    vx = -((s32 *)arg1)[0] >> 12;
    life = (vx & 0x3F) + 0x258;
    for (i = 0; i < 20; i++) {
        s32 r;
        s32 t;

        q = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);
        if (q == 0) {
            break;
        }
        q->age = 0;
        q->lifetime = i + 0x14;
        r = rand();
        q->x = x + (((r & 0xFF) - 0x80) << 8);
        q->y = y + ((((r >> 3) & 0xFF) - 0x80) << 8);
        q->z = z + ((((r >> 6) & 0xFF) - 0x80) << 8);
        r = (r >> 8) | (r << 7);
        q->velocityXOrBurstPitch = vx + (((r & 0xFF) - 0x80) << 1);
        t = ((r >> 2) & 0x1FE) - 0x120;
        q->velocityYOrBurstYaw = vy + t;
        q->velocityZOrBurstKind = vz + ((((r >> 6) & 0xFF) - 0x80) << 1);
        if (i < 6) {
            q->motionFlagsOrBurstSize = 0x8A;
            q->drawParams = 0x1804;
            q->baseSize = life;
        } else {
            q->motionFlagsOrBurstSize = 0x188;
            q->drawParams = 0;
            q->baseSize = (i >> 1) + 0x12;
        }
    }
}

void recordAndEmitPlayerCrashExplosion(void *a0, void *a1)
{
    void *s0 = a0;
    void *s1 = a1;

    queuePackedEffect(3, s0, s1);
    emitPlayerCrashExplosion(s0, s1);
}

void emitPlayerCrashTrail(s32 *a, s32 *b, int c)
{
    s32 x = b[0], y = b[1], z = b[2];
    s32 px, py, pz;
    s32 r;
    Unk800BCF90_60C *p;

    px = a[0] + x + ((rand() & 0x3F) << 11);
    py = a[1] + y + ((rand() & 0x3F) << 11);
    pz = a[2] + z + ((rand() & 0x3F) << 11);
    r = rand();
    r |= rand() << 15;
    if ((c & 7) == 0) {
        p = (Unk800BCF90_60C *)reserveEffectPoolSlot(stageEffects->pointPool.activeMasks, 3, 7);
        if (p) {
            p->packedAgeLifetime = 0xE0000;
            p->drawParams = 0x100;
            p->x = px;
            p->y = py;
            p->z = pz;
            p->motionFlags = 0;
            p->baseSize = (r & 0x3F) + 0x3A;
        }
    }
    p = (Unk800BCF90_60C *)reserveEffectPoolSlot(stageEffects->pointPool.activeMasks, 3, 7);
    if (p) {
        p->packedAgeLifetime = 0x100000;
        p->drawParams = 0x210;
        p->x = px;
        p->y = py;
        p->z = pz;
        p->motionFlags = 0;
        p->baseSize = (r & 0x3F) + 0x44;
    }
    if (r & 3) {
        Unk800BCF90_60C *t = (Unk800BCF90_60C *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);
        if (t) {
            t->packedAgeLifetime = 0x180000;
            t->velocityX = (x >> 9) + ((r & 0x7F) - 0x40);
            t->velocityY = (y >> 9) - 0x60 + ((r >> 3) & 0x7F);
            t->x = px;
            t->y = py;
            t->z = pz;
            t->velocityZ = (z >> 9) + (((r >> 6) & 0x7F) - 0x40);
            if (r & 1) {
                t->motionFlags = 0x188;
                *(s32 *)&t->drawParams = 0xE0000;
            } else {
                t->motionFlags = 0x8B;
                t->drawParams = 0x1704;
                t->baseSize = (r & 0x1F) + 0x3C;
            }
        }
    }
}

extern void recordAndEmitPresetTrailParticle(void *, void *, int);

void recordAndEmitPlayerCrashTrail(void *a0, void *a1, int a2)
{
    int *p;
    int t;

    if (stageScene->flags & 0x100) {
        recordAndEmitPresetTrailParticle(a0, a1, 9);
        emitTimedVelocityEffect(a0, a1, 0, 1);
        return;
    }
    if (a2 & 1)
        return;
    p = queuePackedEffect(4, a0, a1);
    t = (*p & 0xFFFF01FF) | ((a2 & 0x7F) << 9);
    *p = t;
    emitPlayerCrashTrail(a0, a1, a2);
}

void emitSurfaceOrFlashTrail(void *arg0, void *arg1, int arg2, unsigned int arg3)
{
    s32 *p = (s32 *)arg0;
    s32 *v = (s32 *)arg1;
    Unk800BCF90_60C *e;
    Unk800BCF90_1098 *q;
    s32 vx, vy, vz;
    s32 px, py, pz;
    s32 r;

    vx = v[0];
    vy = v[1];
    vz = v[2];
    px = p[0] + vx + (((rand() & 0x3F) - 0x20) << 12);
    vx >>= 9;
    py = p[1] + vy + (((rand() & 0x3F) - 0x20) << 12);
    vy >>= 9;
    pz = p[2] + vz + (((rand() & 0x3F) - 0x20) << 12);
    vz >>= 9;
    r = rand();
    if (arg2 == 1) {
        emitSurfaceParticle((VECTOR *)p, 0x200);
    } else {
        e = (Unk800BCF90_60C *)reserveEffectPoolSlot(stageEffects->pointPool.activeMasks, 3, 7);
        if (e != 0) {
            e->packedAgeLifetime = 0x100000;
            e->x = px;
            e->y = py;
            e->z = pz;
            e->motionFlags = 0;
            e->drawParams = 0x100;
            e->baseSize = (r & 0xF) + 0x5A;
        }
        e = (Unk800BCF90_60C *)reserveEffectPoolSlot(stageEffects->pointPool.activeMasks, 3, 7);
        if (e != 0) {
            e->packedAgeLifetime = 0x640000;
            e->x = px;
            e->y = py;
            e->z = pz;
            {
                s32 t = -vx - 0x40;

                e->velocityX = t + (r & 0x7F);
            }
            e->velocityY = ((r >> 3) & 0x7F) - 0xB0;
            {
                s32 t = -vz - 0x40;

                e->velocityZ = t + ((r >> 6) & 0x7F);
            }
            e->motionFlags = 0x80;
            e->drawParams = 0x210;
            e->baseSize = (r & 0x3F) + 0x44;
        }
    }
    if (r & 1) {
        q = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);
        if (q != 0) {
            *(s32 *)&q->age = 0x180000;
            q->x = px;
            q->y = py;
            q->z = pz;
            r = rand();
            {
                s32 t = -vx - 0x80;

                q->velocityXOrBurstPitch = t + (r & 0xFF);
            }
            {
                s32 t = -vy - 0x80;

                q->velocityYOrBurstYaw = t + ((r >> 3) & 0xFF);
            }
            {
                s32 t = -vz - 0x80;

                q->velocityZOrBurstKind = t + ((r >> 6) & 0xFF);
            }
            q->motionFlagsOrBurstSize = 0x188;
            q->drawParams = 0;
            q->baseSize = (r & 7) + 0x10;
        }
    }
}

void recordAndEmitSurfaceOrFlashTrail(void *a0, void *a1, int mode, int a3)
{
    if (!(mode & 1)) {
        u32 *p = queuePackedEffect(5, a0, a1);
        u32 w;

        *(u8 *)((char *)p + 2) = mode;
        w = (*p & 0xFFFF01FF) | (((u32)a3 & 0x7F) << 9);
        *p = w;
        emitSurfaceOrFlashTrail(a0, a1, a3, w);
    }
}

void emitAlternatingParticles(s32 *a0, int a1)
{
    int x, y, z, r;
    Unk800BCF90_60C *p;
    Unk800BCF90_1098 *q;

    x = a0[0] + (((rand() & 0x3F) - 0x20) * 4096);
    y = a0[1] + (((rand() & 0x3F) - 0x20) * 4096);
    z = a0[2] + (((rand() & 0x3F) - 0x20) * 4096);
    r = rand();
    if (a1 & 1) {
        p = (Unk800BCF90_60C *)reserveEffectPoolSlot(stageEffects->pointPool.activeMasks, 3, 7);
        if (p) {
            p->packedAgeLifetime = 0x820000;
            p->velocityX = r & 0x3F;
            p->velocityY = -0x70;
            p->velocityZ = (r >> 6) & 0x3F;
            p->motionFlags = 0x80;
            p->drawParams = 0x210;
            p->x = x;
            p->y = y;
            p->z = z;
            p->baseSize = ((r >> 3) & 0x3F) + 0x4E;
        }
    } else {
        p = (Unk800BCF90_60C *)reserveEffectPoolSlot(stageEffects->pointPool.activeMasks, 3, 7);
        if (p) {
            p->packedAgeLifetime = 0xAFFFC;
            p->drawParams = 0x100;
            p->x = x;
            p->y = y;
            p->z = z;
            p->motionFlags = 0;
            p->baseSize = (r & 0x3F) + 0x30;
        }
    }
    if ((a1 & 1) && (r & 1)) {
        q = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);
        if (q) {
            q->age = 10;
            q->lifetime = (r & 0x1F) + 0x28;
            q->velocityXOrBurstPitch = r & 0x3F;
            q->velocityYOrBurstYaw = -0x70;
            q->velocityZOrBurstKind = (r >> 6) & 0x3F;
            q->motionFlagsOrBurstSize = 0x80;
            q->drawParams = 0x1604;
            q->x = x;
            q->y = y;
            q->z = z;
            q->baseSize = ((r >> 3) & 0x3F) + 0x64;
        }
    }
}

void recordAndEmitAlternatingParticles(void *arg0, int arg1)
{
    int *p;

    if (stageScene->flags & 0x100)
        return;

    p = queuePositionEffect(2, arg0);
    p[1] = (p[1] & ~0xF00) | ((arg1 & 0xF) << 8);
    emitAlternatingParticles(arg0, arg1);
}

void emitPresetTrailParticle(void *pos, void *velocity, int c)
{
    EffectPresetSet tab = effectPresets;
    Unk800BCF90_1098 *p;
    s32 *a = pos;
    s32 *b = velocity;
    int first, x, y, z;
    int second;

    if ((u32)c < 11) {
        p = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);
        if (p != 0) {
            first = b[0];
            second = b[1];
            z = b[2];
            p->x = a[0] - first - (first >> 2);
            p->y = a[1] - second - (second >> 2);
            p->z = a[2] - z - (z >> 2);
            p->velocityXOrBurstPitch = first >> 8;
            p->velocityYOrBurstYaw = second >> 8;
            p->velocityZOrBurstKind = z >> 8;
            first = ((int *)tab.items)[c * 2];
            second = ((unsigned *)tab.items)[c * 2 + 1];
            x = rand();
            *(u32 *)p = (u32)(first >> 24) << 16;
            p->motionFlagsOrBurstSize = (u32)second >> 16;
            y = ((u32)first << 8) >> 24;
            p->drawParams = second;
            p->baseSize = first + (x & y);
        }
    }
}

void recordAndEmitPresetTrailParticle(void *a0, void *a1, int a2)
{
    void *p;

    if (a2 == 1) {
        if (gameDisplayState->missionSlot != 0x2A) {
            a2 = 10;
        }
    }

    p = queuePackedEffect(6, a0, a1);
    *(char *)((char *)p + 2) = a2;
    emitPresetTrailParticle(a0, a1, a2);
}

void emitScrapeSpark(s32 *a, s32 *b)
{
    Unk800BCF90_1098 *p;
    int r;
    int b0, b1, b2, c;

    p = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);
    if (p != 0) {
        r = rand();
        *(s32 *)p = ((r & 3) + 9) << 16;
        p->drawParams = 0x1C04;
        p->baseSize = (r & 0x3F) + 0x32;
        r = rand();
        b0 = b[0];
        b1 = b[1];
        b2 = b[2];
        p->x = a[0] + b0 + (((r & 0xFF) - 0x80) << 8);
        p->y = a[1] + b1 + ((((r >> 3) & 0xFF) - 0x80) << 8);
        c = a[2];
        p->velocityXOrBurstPitch = b0 >> 10;
        p->velocityYOrBurstYaw = (b1 >> 10) - 0x90;
        p->velocityZOrBurstKind = b2 >> 10;
        p->motionFlagsOrBurstSize = 0x8A;
        p->z = c + b2 + ((((r >> 6) & 0xFF) - 0x80) << 8);
    }
}

void recordAndEmitScrapeSpark(int *a0, int *a1, int a2)
{
    char *p;

    p = queuePackedEffect(7, a0, a1);
    p[2] = a2;
    emitScrapeSpark(a0, a1);
}

void emitScrapeSparkTowardContact(int *a, int *velocity, int *b, int arg)
{
    int v[3];
    int x0, y0, x1, x2;

    x0 = a[0];
    y0 = b[0];
    x1 = a[1];
    x2 = a[2];
    v[0] = x0 + ((y0 - x0) >> 2);
    v[1] = x1 + ((b[1] - x1) >> 2);
    v[2] = x2 + ((b[2] - x2) >> 2);

    recordAndEmitScrapeSpark(v, velocity, arg);
}

void emitReverseTrailParticle(void *arg0, void *arg1)
{
    s32 x, y, z;
    Unk800BCF90_60C *p;
    s32 r;

    p = (Unk800BCF90_60C *)reserveEffectPoolSlot(stageEffects->pointPool.activeMasks, 3, 7);
    if (p == 0)
        return;

    x = ((s32 *)arg1)[0];
    y = ((s32 *)arg1)[1];
    z = ((s32 *)arg1)[2];
    p->x = ((s32 *)arg0)[0] - x;
    p->y = ((s32 *)arg0)[1] - y;
    p->z = ((s32 *)arg0)[2] - z;
    p->motionFlags = 0x87;

    r = rand();

    ((s16 *)p)[0] = (r & 1) + 4;
    ((s16 *)p)[1] = (r & 3) + 0x28;
    p->velocityX = (s16)((-x >> 6) - 0x40) + (r & 0x7F);
    p->velocityY = (s16)((-y >> 6) - 0x40) + ((r >> 3) & 0x7F);
    p->velocityZ = (s16)((-z >> 6) - 0x40) + ((r >> 6) & 0x7F);
    p->drawParams = 0x111;
    p->baseSize = (r & 0x3F) + 0xF0;
}

void recordAndEmitReverseTrailParticle(void *a0, void *a1)
{
    queuePackedEffect(8, a0, a1);
    emitReverseTrailParticle(a0, a1);
}

void emitSurfaceParticle(VECTOR *a0, s32 a1)
{
    Unk800BCF90_60C *e;
    int z;
    int mask;
    int half;
    int t;

    t = a1 + (rand() & 0x3F);
    a1 = t - 0x20;
    if (a1 <= 0)
        return;
    e = (Unk800BCF90_60C *)reserveEffectPoolSlot(stageEffects->pointPool.activeMasks, 3, 7);
    if (e == 0)
        return;
    gte_mtc2(a1, 30);
    e->packedAgeLifetime = (((a1 >> 4) + 4) << 16) | 1;
    *(s32 *)&e->drawParams = (a1 << 16) | 0x130;
    e->motionFlags = 0;
    gte_mfc2(z, 31);
    mask = (1 << (31 - z)) - 1;
    half = 1 << (30 - z);
    e->x = a0->vx + (((rand() & mask) - half) << 10);
    e->z = a0->vz + (((rand() & mask) - half) << 10);
    e->y = a0->vy;
}

void emitSpeedBasedSurfaceTrail(VECTOR *a, VECTOR *b, s32 c)
{
    s32 h;
    s32 d;
    s32 w;
    VECTOR v;
    int *r;

    if (stageScene->flags & 0x100)
        return;
    h = ((a->vy - c) >> 12) + 0x400;
    if (h < 0)
        return;
    if ((playerFlightOutput->groundSurface & 0xF) != 1)
        return;
    d = gteVectorLength(b->vx >> 4, b->vy >> 4, b->vz >> 4) << 4;
    if (d > 0x88BF) {
        h = (h - (h >> 2)) + ((d - 0x2ABC2) >> 9);
        if (h < 0)
            return;
        if (h < 0x400) {
            h = (0x1000 - rcos(h)) >> 4;
        }
        if (h < 0x50)
            return;
        if (h >= 0x100)
            h = 0xFF;
        v.vx = a->vx - (b->vx << 1);
        v.vy = c;
        v.vz = a->vz - (b->vz << 1);
        r = queuePositionEffect(3, &v);
        w = (r[2] & 0xFFFFF00F) | ((h & 0xFF) << 4);
        r[2] = w;
        emitSurfaceParticle(&v, h);
    }
}
