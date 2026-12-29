#include "ace3/scene_render.h"

/* Whole world coordinates stored with 12 fractional bits. */
#define EFFECT_POS(x, y, z) { (x) * 4096, (y) * 4096, (z) * 4096 }

EffectPosition effectPositions0[] = {
    EFFECT_POS(-7416, -700, -3380),
    EFFECT_POS(-7490, -400, -7465),
    EFFECT_POS(-7477, -400, 7367),
    EFFECT_POS(3324, -700, -7472),
    EFFECT_POS(7478, -400, -7557),
    EFFECT_POS(-12000, -250, -2500),
    EFFECT_POS(0, -700, -10500),
};

EffectPosition effectPositions2[] = {
    EFFECT_POS(2636, -300, -200),
    EFFECT_POS(-2900, -200, -7350),
    EFFECT_POS(-5700, -300, 5240),
    EFFECT_POS(7700, -100, -3340),
    EFFECT_POS(7530, -130, 1374),
};

EffectPosition effectPositions3[] = {
    EFFECT_POS(88972, -400, 77371),
    EFFECT_POS(86666, -240, 87256),
    EFFECT_POS(74481, -350, 74900),
    EFFECT_POS(68000, -1200, 69500),
    EFFECT_POS(20510, -400, 36000),
    EFFECT_POS(20375, -500, 23886),
    EFFECT_POS(1000, -1150, -2650),
    EFFECT_POS(-8270, -540, 9600),
    EFFECT_POS(4664, -820, 4098),
    EFFECT_POS(9000, -360, -2610),
    EFFECT_POS(-7412, -400, -4950),
    EFFECT_POS(-1543, -500, -48052),
};

EffectPosition effectPositions4[] = {
    EFFECT_POS(53224, -200, -1000),
    EFFECT_POS(1000, -1150, -2650),
    EFFECT_POS(-8270, -540, 9600),
    EFFECT_POS(4664, -820, 4098),
    EFFECT_POS(9000, -360, -2610),
    EFFECT_POS(-7412, -400, -4950),
    EFFECT_POS(21503, -200, 47867),
    EFFECT_POS(951, -200, 36362),
    EFFECT_POS(-34927, -400, 2308),
    EFFECT_POS(-31475, -750, 27869),
};

#undef EFFECT_POS

void clearMovieFrameEffects(void)
{
    int i;

    for (i = 0; i < 3; i++)
    {
        stageEffects->pointPool.activeMasks[i] &= ~stageEffects->pointPool.movieFrameMasks[i];
        stageEffects->pointPool.movieFrameMasks[i] = 0;
    }
    stageEffects->burstMask = 0;
    stageEffects->lineMasks = 0;
    stageEffects->strike.active = 0;
}

Unk800BCF90_60C *reserveMovieFramePoint(void)
{
    int i;
    int bit;
    u32 m;
    Unk800BCF90_60C *e;
    Unk800BCF90_600 *q;

    q = &stageEffects->pointPool;
    for (i = 0; i < 3; i++)
    {
        m = q->activeMasks[i];
        if (m != -1)
        {
            bit = 1;
            e = q->slots[i];
            while (m & bit)
            {
                bit <<= 1;
                e++;
            }
            q->activeMasks[i] = m | bit;
            q->movieFrameMasks[i] |= bit;
            return e;
        }
    }
    return 0;
}

void emitShortMoviePoint(void *arg)
{
    MoviePointSource *p;
    Unk800BCF90_1098 *e;
    int s;
    int x;
    int y;
    int z;
    int vx;
    int vy;
    int vz;

    s = ((MoviePointSource *)arg)->sizeScale;
    x = ((MoviePointSource *)arg)->originX + ((s * ((rand() & 0xFF) - 0x80)) >> 3);
    y = ((MoviePointSource *)arg)->originY + ((s * ((rand() & 0xFF) - 0x80)) >> 3);
    z = ((MoviePointSource *)arg)->originZ + ((s * ((rand() & 0xFF) - 0x80)) >> 3);
    p = arg;
    /* FAKE(var): the parameter is reused for the slot, as retail's registers have it */
    arg = reserveEffectPoolSlot((s32 *)&stageEffects->pointPool, 3, 7);
    if (arg != 0)
    {
        ((Unk800BCF90_1098 *)arg)->lifetime = 10;
        ((Unk800BCF90_1098 *)arg)->age = 0;
        ((Unk800BCF90_1098 *)arg)->x = x;
        ((Unk800BCF90_1098 *)arg)->y = y;
        ((Unk800BCF90_1098 *)arg)->z = z;
        ((Unk800BCF90_1098 *)arg)->motionFlagsOrBurstSize = 0;
        ((Unk800BCF90_1098 *)arg)->drawParams = 0x100;
        ((Unk800BCF90_1098 *)arg)->baseSize = (s * ((rand() & 0x3F) + 0x4E)) >> 12;
    }
    if (((*(u32 *)p >> 13) & 1) && (rand() & 1))
    {
        e = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);
        if (e != 0)
        {
            vx = (u16)p->f4 << 16;
            vy = (u16)p->f6 << 16;
            vz = (u16)p->f8 << 16;
            e->age = 0;
            e->lifetime = (rand() & 7) + 0x14;
            e->drawParams = 0;
            e->baseSize = (rand() & 7) + 0xC;
            e->x = x + (vx >> 16);
            e->y = y + (vy >> 16);
            e->z = z + (vz >> 16);
            e->velocityXOrBurstPitch = (vx >> 17) + (rand() & 0xFF) - 0x80;
            e->velocityYOrBurstYaw = (vy >> 17) + (rand() & 0xFF) - 0x80;
            e->velocityZOrBurstKind = (vz >> 17) + (rand() & 0xFF) - 0x80;
            e->motionFlagsOrBurstSize = 0x188;
        }
    }
}

void emitDelayedMoviePoint(MoviePointSource *a0)
{
    Unk800BCF90_1098 *e;
    Unk800BCF90_1098 *e2;
    int s;
    int x;
    int y;
    int z;
    int vx;
    int vy;
    int vz;

    if (((*(s32 *)&stageScene->sceneTicks + a0->f2) & 1) == 0)
    {
        s = a0->sizeScale;
        x = a0->originX + ((s * ((rand() & 0xFF) - 0x80)) >> 2);
        y = a0->originY + ((s * ((rand() & 0xFF) - 0x80)) >> 2);
        z = a0->originZ + ((s * ((rand() & 0xFF) - 0x80)) >> 2);
        if (((*(u32 *)a0 >> 14) & 1) && (rand() & 3))
        {
            e = (Unk800BCF90_1098 *)reserveEffectPoolSlot((s32 *)&stageEffects->pointPool, 3, 7);
            if (e != 0)
            {
                e->lifetime = 10;
                e->age = 0;
                e->x = x;
                e->y = y;
                e->z = z;
                e->motionFlagsOrBurstSize = 0;
                e->drawParams = 0x100;
                e->baseSize = (s * ((rand() & 0x3F) + 0x3A)) >> 12;
            }
        }
        e = (Unk800BCF90_1098 *)reserveEffectPoolSlot((s32 *)&stageEffects->pointPool, 3, 7);
        if (e != 0)
        {
            e->age = -3;
            e->lifetime = 0x28;
            e->x = x;
            e->y = y;
            e->z = z;
            e->motionFlagsOrBurstSize = 0;
            e->drawParams = 0x210;
            e->baseSize = (s * ((rand() & 0x7F) + 0x4C)) >> 12;
        }
        if (((*(u32 *)a0 >> 13) & 1) && (rand() & 1))
        {
            e2 = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);
            if (e2 != 0)
            {
                vx = (u16)a0->f4 << 16;
                vy = (u16)a0->f6 << 16;
                vz = (u16)a0->f8 << 16;
                e2->age = 0;
                e2->lifetime = (rand() & 7) + 0x14;
                e2->drawParams = 0;
                e2->baseSize = (rand() & 7) + 0xC;
                e2->x = x + (vx >> 16);
                e2->y = y + (vy >> 16);
                e2->z = z + (vz >> 16);
                e2->velocityXOrBurstPitch = (vx >> 17) + (rand() & 0xFF) - 0x80;
                e2->velocityYOrBurstYaw = (vy >> 17) + (rand() & 0xFF) - 0x80;
                e2->velocityZOrBurstKind = (vz >> 17) + (rand() & 0xFF) - 0x80;
                e2->motionFlagsOrBurstSize = 0x188;
            }
        }
    }
}

void emitRisingMoviePoint(Unk8009351C *a0)
{
    Unk800BCF90_60C *e;
    int s;

    if (((*(s32 *)&stageScene->sceneTicks + a0->ageOrPhase) & 3) == 0)
    {
        s = a0->sizeScale;
        e = (Unk800BCF90_60C *)reserveEffectPoolSlot((s32 *)&stageEffects->pointPool, 3, 7);
        if (e != 0)
        {
            e->packedAgeLifetime = 0x500000;
            e->x = a0->originX + ((s * ((rand() & 0x3F) - 0x20)) >> 1);
            e->y = a0->originY + ((s * ((rand() & 0x3F) - 0x20)) >> 1);
            e->z = a0->originZ + ((s * ((rand() & 0x3F) - 0x20)) >> 1);
            e->velocityX = (s * ((rand() & 0x3F) - 0x20)) >> 12;
            e->velocityY = -(s * 0x90) >> 12;
            e->velocityZ = (s * ((rand() & 0x3F) - 0x20)) >> 12;
            e->motionFlags = 0x80;
            e->drawParams = 0x210;
            e->baseSize = (s * ((rand() & 0x3F) + 0x58)) >> 12;
        }
    }
}

void emitMovingMoviePoint(MoviePointSource *a0)
{
    Unk800BCF90_1098 *e;
    int t;
    int s;
    int x;
    int y;
    int z;

    if ((*(s32 *)&stageScene->sceneTicks & 1) == 0)
    {
        e = (Unk800BCF90_1098 *)reserveEffectPoolSlot((s32 *)&stageEffects->pointPool, 3, 7);
        if (e != 0)
        {
            t = a0->f2;
            s = a0->sizeScale;
            e->age = t / 1024;
            e->lifetime = ((rand() & 0xF) + 0x40) * t / 4096;
            x = a0->f4;
            y = a0->f6;
            z = a0->f8;
            e->motionFlagsOrBurstSize = 6;
            e->velocityXOrBurstPitch = x;
            e->velocityYOrBurstYaw = y;
            e->velocityZOrBurstKind = z;
            x = a0->originX + (x << 9);
            y = a0->originY + (y << 9);
            z = a0->originZ + (z << 9);
            e->x = x + ((((rand() & 0xFF) - 0x80) * s) >> 3);
            e->y = y + ((((rand() & 0xFF) - 0x80) * s) >> 3);
            e->z = z + ((((rand() & 0xFF) - 0x80) * s) >> 3);
            e->drawParams = 0x111;
            e->baseSize = (((rand() & 0xF) + 0xF0) * s) >> 12;
        }
    }
}

void emitTrailingMovieParticle(MoviePointSource *a0, int a1)
{
    Unk800BCF90_1098 *e;
    int x;
    int y;
    int z;

    e = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);
    if (e != 0)
    {
        e->age = 0;
        x = a0->f4;
        y = a0->f6;
        z = a0->f8;
        e->velocityXOrBurstPitch = x;
        e->velocityYOrBurstYaw = y;
        e->velocityZOrBurstKind = z;
        e->x = a0->originX - (x << 8) - (x << 6);
        e->y = a0->originY - (y << 8) - (y << 6);
        e->z = a0->originZ - (z << 8) - (z << 6);
        e->baseSize = ((rand() & 0x7F) + 0xA0) * a0->sizeScale / 4096;
        if (a1 == 2)
        {
            e->lifetime = a0->f2 / 256;
            e->motionFlagsOrBurstSize = 0x8C;
            e->drawParams = 0xA04;
        }
        else
        {
            e->lifetime = a0->f2 * 80 / 4096;
            e->motionFlagsOrBurstSize = 0x18D;
            if (a1 == 0)
            {
                e->drawParams = 0x1600;
            }
            else
            {
                e->drawParams = 0x1603;
            }
        }
    }
}

void emitMovieBurst(Unk8009351C *a0, int a1)
{
    Unk800BCF90_33C0 *e;
    Unk8009351C *s;
    int x;
    int y;
    int z;

    e = reserveEffectPoolSlot(&stageEffects->burstMask, 1, 6);
    if (e != 0)
    {
        s = a0; /* FAKE(var): retail copies the saved argument to a0 after the call and reads through the copy */
        x = s->originX;
        y = s->originY;
        z = s->originZ;
        e->x = x;
        e->y = y;
        e->z = z;
        if (a1 != 0)
        {
            x = s->packedAgeLifetimeOrAngles;
            e->drawKind = 1;
            e->packedPitchYawOrCallback = x;
        }
        else
        {
            e->drawKind = 0;
        }
        x = s->ageOrPhase;
        y = s->sizeScale;
        e->packedAgeLifetime = x | 0x10000000;
        e->baseSize = y;
    }
}

void emitMovieFramePoint(Unk8009351C *a0, int a1)
{
    Unk800BCF90_60C *e;
    int x;
    int y;

    e = reserveMovieFramePoint();
    if (e != 0)
    {
        x = a0->originX;
        y = a0->originY;
        e->x = x;
        e->y = y;
        x = a0->originZ;
        y = a0->packedAgeLifetimeOrAngles;
        e->z = x;
        e->packedAgeLifetime = y;
        x = a0->sizeScale;
        e->motionFlags = 0;
        e->baseSize = x;
        if (a1 < 4)
        {
            e->drawParams = (a1 & 3) << 8;
        }
        else
        {
            e->drawParams = (((a1 & 1) + 1) << 8) | 0x10;
        }
    }
}

void emitSeededMoviePoints(MoviePointSource *a0, int n, int kind)
{
    Unk800BCF90_60C *e;
    int i;
    int px;
    int py;
    int pz;
    int seed;
    int t;
    int sp;
    int r;
    int rnd;
    int age;
    int a;
    int b;
    int c;

    if (n > 0)
    {
        seed = rand();
        srand(a0->f2);
        px = a0->originX;
        py = a0->originY;
        pz = a0->originZ;
        t = a0->f4;
        sp = a0->f6;
        r = a0->sizeScale;
        for (i = 0; i < n; i++)
        {
            rnd = rand();
            if (kind != 0)
            {
                age = t - (i + (rnd & 3));
                rnd = ((rnd >> 2) & 7) + 0x14;
            }
            else
            {
                age = t - (i + (rnd & 1));
                rnd = (rnd & 7) + 8;
            }
            if (age < 0 || age >= rnd)
            {
                rand();
                rand();
                continue;
            }
            e = reserveMovieFramePoint();
            if (e != 0)
            {
                e->packedAgeLifetime = age | (rnd << 16);
                rnd = rand();
                a = ((rnd & 0x1FF) - 0x100) * sp;
                b = (((rnd >> 2) & 0x1FF) - 0x100) * sp;
                c = (((rnd >> 4) & 0x1FF) - 0x100) * sp;
                e->motionFlags = 0;
                e->x = px + (a << 4);
                e->y = py + (b << 4);
                e->z = pz + (c << 4);
                rnd = rand();
                e->baseSize = (r * (((rnd >> 3) & 0x7FF) + 0xC00)) >> 12;
                if (kind != 0)
                {
                    if (kind == 1)
                    {
                        e->drawParams = 0x110;
                    }
                    else
                    {
                        e->drawParams = 0x210;
                    }
                }
                else if (rnd & 3)
                {
                    e->drawParams = 0x100;
                }
                else
                {
                    e->drawParams = 0;
                }
            }
        }
        srand(seed);
    }
}

void emitScatteredMovieParticles(MoviePointSource *a0, int n)
{
    Unk800BCF90_1098 *e;
    int i;
    int px;
    int py;
    int pz;
    int t;
    int s;
    int r;
    int rnd;
    int a;
    int b;
    int c;

    if (n > 0)
    {
        px = a0->originX;
        py = a0->originY;
        pz = a0->originZ;
        t = a0->f4;
        s = a0->f6;
        r = a0->sizeScale;
        for (i = 0; i < n; i++)
        {
            e = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);
            if (e == 0)
            {
                break;
            }
            *(s32 *)&e->age = (t + i * 2) << 16;
            rnd = rand();
            a = ((((rnd >> 2) & 0xFF) - 0x80) * s) >> 8;
            b = ((((rnd >> 4) & 0xFF) - 0x80) * s) >> 8;
            c = (((rnd & 0xFF) - 0x80) * s) >> 8;
            e->motionFlagsOrBurstSize = 0x188;
            e->x = px + (a << 9);
            e->y = py + (b << 9);
            e->z = pz + (c << 9);
            e->velocityXOrBurstPitch = c;
            e->velocityYOrBurstYaw = a - (a >> 2);
            e->velocityZOrBurstKind = b;
            e->baseSize = r * ((rand() & 0xFFF) + 0x800) / 4096;
        }
    }
}

/* Kind 3 stores the two widths in the low bytes of the first point. */
void emitMovieLineEffect(void *arg)
{
    Unk80093944 *a0 = arg;
    LineEffect *e;
    int x;
    int y;
    int z;
    int b;
    int c;

    e = allocateEffectSlot();
    if (e != 0)
    {
        x = a0->colorCue;
        e->kind = 3;
        e->colorAngleOrCue = x;
        x = a0->startX;
        y = a0->startY;
        z = a0->startZ;
        b = a0->startWidth;
        c = a0->endWidth;
        e->startX = ((u32)(x >> 8) << 8) | b;
        e->startY = ((u32)(y >> 8) << 8) | (c & 0xFF);
        e->startZ = z;
        x = a0->endX;
        y = a0->endY;
        z = a0->endZ;
        e->endX = x;
        e->endY = y;
        e->endZ = z;
    }
}

/* FAKE(expr): keep the signed threshold first in the PSX address addition. */
#define RANGE_SLOT(ot, depth) ((u_long *)((depth) * sizeof(*(ot)) + (u_long)(ot)))

u_long *drawLetterbox(u_long *ot, u_long *prim, int amount)
{
    u_long *p;
    u_long *p2;
    int h1;
    int h2;
    int y;
    int pageY;
    int b;
    u_long *o;
    u_long tag;
#ifndef REGION_INTERNATIONAL
    u_long link;
#endif

    if (amount <= 0)
        return prim;
    if (amount >= 0x1000)
        amount = 0x1000;
    else
        amount = ((const s16 (*)[2])anglePairs)[amount >> 2][0];
    p = prim;
    h1 = (amount << 5) >> 12;
#ifdef REGION_EUR
    h2 = h1;
#else
    h2 = (amount * 48) >> 12;
#endif
    b = RENDER_HEIGHT - h2;
    pageY = (gameDisplayState->displayBufferIndex != 0) << 8;
    p[0] = 0x02000000;
    y = pageY + h1;
    p[1] = ((y & 0x3FF) << 10) | 0xE3000000;
    p[2] = (((y + (b - h1) - 1) & 0x3FF) << 10) | 0xE400013F;
    p[0] = ot[0xFFF] | 0x02000000;
    /* FAKE(expr): the cast keeps the scene load after the OT store. */
    *(u32 *)&ot[0xFFF] = (u_long)p << 8 >> 8;
#ifdef REGION_INTERNATIONAL
    /* queueRangeCopies uses ot + 1. Reapply the clip one slot lower
       at each of the fifteen interior thresholds. */
    if (~stageScene->flags & 0x200) {
        s16 *depth = stageScene->rangeThresholds + 1;
        int i;

        i = 0;
        while (i < 15) {
            int x;
            u_long *slot;

            p += 3;
            i++;
            x = *depth++;
            p[0] = 0x02000000;
            p[1] = ((y & 0x3FF) << 10) | 0xE3000000;
            p[2] = (((y + (b - h1) - 1) & 0x3FF) << 10) | 0xE400013F;
            slot = RANGE_SLOT(ot, x);
            p[0] = *slot | 0x02000000;
            *slot = (u_long)p << 8 >> 8;
        }
    }
#endif
    p += 3;
    p2 = p + 3;
    p[0] = ((u_long)p2 << 8 >> 8) | 0x02000000;
    p[1] = (pageY << 10) | 0xE3000000;
    p[2] = ((pageY + (RENDER_HEIGHT - 1)) << 10) | 0xE400013F;
    p2[0] = 0x06000000;
    p2[1] = 0x60000000;
    p2[4] = 0x60000000;
    ((s16 *)p2)[10] = 0;
    ((s16 *)p2)[4] = 0;
    ((s16 *)p2)[5] = 0;
    ((s16 *)p2)[11] = RENDER_HEIGHT - h2;
    p2[3] = (h1 << 16) | 0x140;
    p2[6] = (h2 << 16) | 0x140;
    o = ot + 1;
#ifdef REGION_INTERNATIONAL
    linkPacketChainBlock_l(o, p, p2, tag);
#else
    getaddr_l(o, tag);
    link = (u_long)p << 8;
    setaddr_l(p2, tag);
    linkOrderingEntry(o, link);
#endif
    return p + 10;
}

u_long *drawSignedFadeRect(u_long *ot, u_long *prim, u_long *a2, int a3)
{
    int mode;
    u_long y;

    if (a3 == 0)
    {
        return prim;
    }
    mode = 1;
    if (a3 < 0)
    {
        a3 = -a3;
        mode = 2;
    }
    gte_ldfc0();
    gte_ldrgbdir(0x62FFFFFF);
    gte_lddp(0x1000 - a3);
    prim[0] = *ot | 0x04000000;
    *ot = (u_long)prim << 8 >> 8;
    gte_dpcs_b();
    prim[1] = ((mode & 3) << 5) | 0xE1000200;
    mode = a2[0]; /* FAKE(var): mode reused for the first word; with a variable of its own the compiler knows mode is 1 or 2 and drops the & 3 above */
    y = a2[1];
    prim[3] = mode;
    prim[4] = y;
    gte_strgbo(prim, 8);
    return prim + 5;
}

u_long *drawMovieFade(u_long *ot, u_long *prim, int a2, int a3)
{
    u_long *p;
    s32 *r;

    if (a3 >= 0x1000)
    {
        return prim;
    }
    r = (s32 *)0x1F800000;
    r[0] = 0;
    r[1] = RENDER_SIZE_WH;
    a3 = 0x1000 - a3;
    if (a2 == 0)
    {
        a3 = -a3;
    }
    stageEffects->effectFlags = 1;
    prim = drawSignedFadeRect(ot, prim, (u_long *)0x1F800000, a3);
    p = prim;
    prim += 2;
    p[0] = 0x01000000;
    p[1] = 0xE6000001;
    addPrim(ot, p);
    return prim;
}

u_long *drawRedScreenFlash(u_long *ot, u_long *prim, int a2)
{
    u_long *p;

    if (a2 == 0)
    {
        return prim;
    }
    gte_ldrfc(0x30);
    gte_ldgfc(0);
    gte_ldbfc(0);
    gte_ldrgbdir(0x6203135F);
    gte_lddp(0x1000 - a2);
    p = prim;
    prim += 4;
    gte_dpcs_b();
    p[0] = *ot | 0x03000000;
    *ot = (u_long)p << 8 >> 8;
    p[2] = RENDER_ORIGIN_XY;
    p[3] = RENDER_SIZE_WH;
    gte_strgbo(p, 4);
    return prim;
}

void emitMoviePulseParticles(int x, int y, int z, int flag)
{
#ifdef REGION_INTERNATIONAL
    enum { PULSE_SHORT_LIFE = 9, PULSE_LONG_LIFE = 20, PULSE_BASE_SIZE = 1200 };
#else
    enum { PULSE_SHORT_LIFE = 12, PULSE_LONG_LIFE = 30, PULSE_BASE_SIZE = 1600 };
#endif
    Unk800BCF90_1098 *e;

    if ((flag & 1) && (e = (Unk800BCF90_1098 *)reserveEffectPoolSlot((s32 *)&stageEffects->pointPool, 3, 7)) != 0)
    {
        if (rand() & 1)
        {
            e->age = -1;
            e->lifetime = (rand() & 7) + PULSE_SHORT_LIFE;
            e->x = x + ((rand() - 0x4000) << 9);
            e->y = y;
            e->z = z + ((rand() - 0x4000) << 9);
            e->motionFlagsOrBurstSize = 0;
            e->drawParams = 0x100;
            e->baseSize = (rand() & 0x1FF) + 0x3E8;
        }
        else
        {
            e->age = -1;
            e->lifetime = (rand() & 7) + PULSE_LONG_LIFE;
            e->x = x + ((rand() - 0x4000) << 9);
            e->y = y;
            e->z = z + ((rand() - 0x4000) << 9);
            e->motionFlagsOrBurstSize = 0;
            e->drawParams = 0x210;
            e->baseSize = (rand() & 0xFF) + PULSE_BASE_SIZE;
        }
    }
    if ((rand() & 1) && (e = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7)) != 0)
    {
        e->age = 0;
        e->lifetime = (rand() & 0xF) + 0x3C;
        e->x = x + ((rand() - 0x4000) << 9);
        e->y = y - 0x320000;
        e->z = z + ((rand() - 0x4000) << 9);
        e->motionFlagsOrBurstSize = 0x98;
        e->velocityXOrBurstPitch = (rand() & 0xFF) - 0x80;
        e->velocityZOrBurstKind = (rand() & 0xFF) - 0x80;
        e->velocityYOrBurstYaw = 0;
        e->drawParams = 0;
        e->baseSize = (rand() & 0xFF) + 0xF0;
    }
    e = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);
    if (e != 0)
    {
        e->age = 0x1E;
        e->lifetime = (rand() & 7) + 0x50;
        e->x = x + (((rand() - 0x4000) << 9) >> 1);
        e->y = y - 0xC8000;
        e->z = z + (((rand() - 0x4000) << 9) >> 1);
        e->motionFlagsOrBurstSize = 0x98;
        e->velocityXOrBurstPitch = (rand() & 0x7F) - 0x40;
        e->velocityZOrBurstKind = (rand() & 0x7F) - 0x40;
        e->velocityYOrBurstYaw = 0;
        e->drawParams = 0x1E04;
        e->baseSize = (rand() & 0x3FF) + 0x7D0;
    }
}

void stepRedMoviePulse(int t)
{
    int a;
    int k;
    int x;
    int y;
    int z;

    if (t < 0xB)
    {
        return;
    }
    if (t < 0x2E0)
    {
        a = rsin(t << 6);
        if (a < 0)
        {
            a = -a;
        }
        if (t >= 0x186)
        {
            a = (a >> 1) + 0x800;
        }
        stageScene->packetCursor = drawRedScreenFlash(stageScene->activeOrderingTable + 2, stageScene->packetCursor, 0x1000 - a);
        stageEffects->effectFlags = 1;
        if (t < 0x187)
        {
            a = rand();
            if (a & 1)
            {
                stageScene->centerOffsetX += (a >> 1) & 1;
                stageScene->centerOffsetY += (a >> 3) & 7;
            }
            if (t & 1)
            {
                if (t < 0x6F)
                {
                    x = -9500 << 12;
                    y = -2400 << 12;
                    z = 0xFEC78000;
                }
                else if (t < 0xC9)
                {
                    x = 0xFE4A8000;
                    y = 0xFF63C000;
                    z = 0xFF254000;
                }
                else if (t < 0x119)
                {
                    k = ((t - 0xDC) << 12) / 50;
                    x = (-(k * 1000) / 4096 - 16000) << 12;
                    y = (k * 500 / 4096 - 2500) << 12;
                    z = (k * 12000 / 4096 + 55000) << 12;
                }
                else
                {
                    k = ((t - 0x140) << 12) / 40;
                    x = (k * 1000 / 4096 - 18000) << 12;
                    y = (k * 800 / 4096 - 2500) << 12;
                    z = (k * 7000 / 4096 + 63000) << 12;
                }
                emitMoviePulseParticles(x, y, z, t >> 1);
            }
        }
    }
}

void schedulePositionEffectGroup(int a0)
{
    Unk800BCF90_36C4 *e;
    EffectPosition *tbl;
    int n;
    int i;

    switch (a0)
    {
    case 0:
        tbl = effectPositions0;
        n = 7;
        break;
    case 1:
        tbl = effectPositions0;
        n = 5;
        break;
    case 2:
        tbl = effectPositions2;
        n = 5;
        break;
    case 3:
        tbl = effectPositions3;
        n = 12;
        break;
    case 4:
        tbl = effectPositions4;
        n = 10;
        break;
    default:
        return;
    }
    for (i = 0; i < n; i++, tbl++)
    {
        e = (Unk800BCF90_36C4 *)reserveEffectPoolSlot(&stageEffects->callbackMask, 1, 5);
        if (e == 0)
        {
            break;
        }
        e->age = i * 2 + (rand() & 1);
        e->lifetime = 0x7FFF;
        e->x = tbl->x;
        e->y = tbl->y;
        e->z = tbl->z;
        e->callback = emitPeriodicSpark;
    }
}

void triggerMovieSparkGroup(int a0)
{
    if (a0 == 500)
    {
        schedulePositionEffectGroup(0);
    }
}

u_long *queueRangeCopies(u_long *ot, u_long *p, DRAWENV *env, s16 *offset)
{
#ifdef REGION_INTERNATIONAL
    StageScene *scene = stageScene;
    u_long mask = stageEffects->effectFlags & 4 ? 0xE6000001 : 0xE6000000;
    s16 *depth = scene->rangeThresholds;
#else
    s16 *depth = stageScene->rangeThresholds;
    u_long mask = stageEffects->effectFlags & 4 ? 0xE6000001 : 0xE6000000;
#endif
    int i, x, y;
    int word;
    u32 hi;
    typedef struct { u_long tag, areaStart, areaEnd, drawOffset, pad; } Area;
    typedef struct { u_long tag, maskOn, color, pos, size, maskOff; } Fill;
    typedef struct { u_long tag, code[7]; } SingleMove;
    Area *area, *restore;

#ifdef REGION_EUR
    typedef struct { u_long tag, code[8]; } Sprite;
    /* FAKE(asm): a3 holds the clip start command through the range loop. */
    register u_long start __asm__("$7");
    /* FAKE(asm): t7 holds the clip end command across both packet paths. */
    register u_long end __asm__("$15");
    u_long drawOffset;

    /* Each PAL range sets its own drawing area, then restores the caller's. */
    drawOffset = *(s32 *)offset;
    x = env->clip.x;
    y = env->clip.y;
    word = x & 0x3FF;
    hi = ((y & 0x3FF) << 10) | 0xE3000000;
    start = word | hi;
    /* FAKE(asm): finish the a3 clip command before loading clip.w and clip.h. */
    __asm__("" : "=r"(start) : "0"(start));
    x = x + env->clip.w - 1;
    y = y + env->clip.h - 1;
    word = x & 0x3FF;
    hi = ((y & 0x3FF) << 10) | 0xE4000000;
    end = word | hi;
    word = drawOffset & 0x7FF;
    hi = ((((s32)drawOffset >> 16) & 0x7FF) << 11) | 0xE5000000;
    drawOffset = word | hi;

    for (i = 0; i < 17; i++) {
        u_long *slot;
        u_long old;

        area = (Area *)p;
        area->tag = ((u_long)(p + 5) << 8 >> 8) | 0x04000000;
        area->areaStart = 0xE3040140;
        area->areaEnd = 0xE404FD4F;
        area->drawOffset = 0xE5080140;
        area->pad = 0;

        /* Alternate a VRAM move and a textured sprite, then fill at the last threshold. */
        if (i == 16) {
            Fill *fill = (Fill *)(p + 5);

            restore = (Area *)(p + 11);
            x = stageScene->terrain.environment->farColor;
            fill->tag = ((u_long)restore << 8 >> 8) | 0x05000000;
            fill->maskOn = 0xE6000001;
            fill->color = ((u32)x << 8 >> 8) | 0x60000000;
            fill->pos = 0;
            fill->size = 0x400010;
            fill->maskOff = mask;
        } else {
            int sourceY;

            x = (i & 6) << 3;
            sourceY = (i & 8) << 3;
            y = sourceY + 128;
            if (i & 1) {
                Sprite *sprite = (Sprite *)(p + 5);

                restore = (Area *)(p + 14);
                sprite->tag = ((u_long)restore << 8 >> 8) | 0x08000000;
                sprite->code[0] = 0xE6000000;
                sprite->code[1] = 0xE1000315;
                sprite->code[2] = 0x66838383;
                sprite->code[3] = 0;
                sprite->code[4] = x | (y << 8);
                sprite->code[5] = 0x400010;
                sprite->code[6] = 0xE1000335;
                sprite->code[7] = mask;
            } else {
                SingleMove *move = (SingleMove *)(p + 5);

                restore = (Area *)(p + 13);
                move->tag = ((u_long)restore << 8 >> 8) | 0x07000000;
                move->code[0] = 0xE6000000;
                move->code[6] = mask;
                move->code[1] = 0x01000000;
                move->code[2] = 0x80000000;
                move->code[3] = (x + 320) | ((sourceY + 384) << 16);
                move->code[4] = 0x01000140;
                move->code[5] = 0x400010;
            }
        }
        x = *depth;
        restore->tag = 0x04000000;
        restore->areaStart = start;
        restore->areaEnd = end;
        restore->drawOffset = drawOffset;
        restore->pad = 0;
        slot = RANGE_SLOT(ot, x);
        linkPacketChainBlock_l(slot, p, restore, old);
        p = (u_long *)(restore + 1);
        depth++;
    }
#else
    typedef struct { u_long tag, code[12]; } DoubleMove;
    Fill *fill;

    /* Alternate one tall VRAM copy with two packets of two square copies each. */
    for (i = 0; i < 16; i++) {
        x = *depth;
        if (i & 1) {
            DoubleMove *first, *last;
            u_long tag, old;
            u_long *slot;

            first = (DoubleMove *)p;
            last = first + 1;
            tag = ((u_long)last << 8 >> 8) | 0x0C000000;
            /* FAKE(expr): byte arithmetic keeps the depth first in both additions. */
            slot = (u_long *)(x * sizeof(*ot) + (u_long)ot);
            first->tag = tag;
            last->tag = 0x0C000000;
            linkPacketChainBlock_l(slot, first, last, old);
            p = (u_long *)(last + 1);

            x = (i & 6) << 5;
            y = (((i & 8) << 5) + 240) << 16;
            first->code[0] = last->code[0] = 0xE6000000;
            first->code[11] = last->code[11] = mask;
            first->code[1] = first->code[6] = last->code[1] = last->code[6] = 0x01000000;
            first->code[2] = first->code[7] = last->code[2] = last->code[7] = 0x80000000;
            first->code[3] = x | y;
            first->code[8] = (x + 16) | y;
            last->code[3] = (x + 32) | y;
            last->code[8] = (x + 48) | y;
            first->code[4] = 0x01000140;
            first->code[9] = 0x01100140;
            last->code[4] = 0x01200140;
            last->code[9] = 0x01300140;
            first->code[5] = first->code[10] = last->code[5] = last->code[10] = 0x100010;
        } else {
            int sourceY;
            u_long *slot = (u_long *)(x * sizeof(*ot) + (u_long)ot);
            SingleMove *move = (SingleMove *)p;

            move->tag = *slot | 0x07000000;
            *slot = (u_long)move << 8 >> 8;
            p = (u_long *)(move + 1);

            x = (i & 6) << 3;
            sourceY = (i & 8) << 3;
            move->code[0] = 0xE6000000;
            move->code[6] = mask;
            move->code[1] = 0x01000000;
            move->code[2] = 0x80000000;
            move->code[3] = (x + 320) | ((sourceY + 384) << 16);
            move->code[4] = 0x01000140;
            move->code[5] = 0x400010;
        }
        depth++;
    }

    /* Set the drawing area for the fill, then restore the caller's clip and offset. */
    area = (Area *)p;
    fill = (Fill *)(p + 5);
    restore = (Area *)(p + 11);
    area->tag = ((u_long)fill << 8 >> 8) | 0x04000000;
    area->areaStart = 0xE3040140;
    area->areaEnd = 0xE404FD4F;
    area->drawOffset = 0xE5080140;
    area->pad = 0;

#ifdef REGION_USA
    /* The US build retains the original scene pointer through the copy loop. */
    x = scene->terrain.environment->farColor;
#else
    /* FAKE(var): x holds the fill color in a3 before the clip coordinates. */
    x = stageScene->terrain.environment->farColor;
#endif
    fill->tag = ((u_long)restore << 8 >> 8) | 0x05000000;
    fill->maskOn = 0xE6000001;
    fill->color = ((u32)x << 8 >> 8) | 0x60000000;
    fill->pos = 0;
    fill->size = 0x400010;
    fill->maskOff = mask;

    /* FAKE(var): the counter and packed coordinates share t0 (US) or t1 (Japan). */
    i = *(s32 *)&env->clip.x;
    restore->tag = 0x04000000;
    x = ((s32)((u32)i << 16) >> 16);
    y = i >> 16;
    i = *(s32 *)&env->clip.w;
    word = x & 0x3FF;
    hi = ((y & 0x3FF) << 10) | 0xE3000000;
    word |= hi;
    restore->areaStart = word;
    x = x + ((s32)((u32)i << 16) >> 16) - 1;
    y = y + (i >> 16) - 1;
    word = x & 0x3FF;
    hi = ((y & 0x3FF) << 10) | 0xE4000000;
    word |= hi;
    i = *(s32 *)offset;
    restore->areaEnd = word;
    word = i & 0x7FF;
    hi = ((i >> 5) & 0x3FF800) | 0xE5000000;
    word |= hi;
    x = *depth;
    restore->drawOffset = word;
    restore->pad = 0;
    addPrims(ot + x, area, restore);
    p = (u_long *)(restore + 1);
#endif
    return p;
}

#undef RANGE_SLOT
