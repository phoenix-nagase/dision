#include "ace3/effect_render.h"

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(GunEffect) == 0x1C, "gun effect stride");
_Static_assert(__builtin_offsetof(GunEffect, command.parts.kind) == 4, "gun kind");
_Static_assert(__builtin_offsetof(GunEffect, command.parts.duration) == 6, "gun duration");
_Static_assert(__builtin_offsetof(GunEffect, params.draw.flashCenterXY) == 0x18, "last drawing parameter");
_Static_assert(__builtin_offsetof(StageEffects, gun.params) == 0x3950, "effect settings");
_Static_assert(__builtin_offsetof(StageEffects, lineEffects) == 0x3968, "effect pool");
_Static_assert(__builtin_offsetof(StageEffects, strike) == 0x3B28, "terrain strike");
_Static_assert(__builtin_offsetof(TerrainStrike, age) == 6, "strike timer");
_Static_assert(__builtin_offsetof(TerrainStrike, center) == 8, "strike origin");
_Static_assert(__builtin_offsetof(TerrainStrike, upper) == 0x14, "strike start");
_Static_assert(__builtin_offsetof(TerrainStrike, lower) == 0x20, "strike end");
_Static_assert(sizeof(TerrainStrike) == 0x2C, "packed strike");
_Static_assert(sizeof(StageEffects) == 0x3B54, "effect pool allocation");
_Static_assert(sizeof(LineEffect) == 0x1C, "effect line stride");
_Static_assert(__builtin_offsetof(StageEffects, packedNoise) == 0x420, "packed noise");
_Static_assert(__builtin_offsetof(StageEffects, effectFlags) == 0x5C8, "effect pool +0x5C8");
_Static_assert(__builtin_offsetof(StageEffects, gradientStrength) == 0x5CC, "gradient strength");
_Static_assert(__builtin_offsetof(StageEffects, flareDirection) == 0x5D0, "flare direction");
_Static_assert(__builtin_offsetof(StageEffects, flareCorners) == 0x5D8, "flare quad");
_Static_assert(__builtin_offsetof(StageEffects, flareDirectionQ12) == 0x5F8, "short flare direction");
_Static_assert(__builtin_offsetof(StageEffects, pointPool) == 0x600, "effect pool +0x600");
_Static_assert(__builtin_offsetof(StageEffects, particleMasks) == 0x1098, "effect pool +0x1098");
_Static_assert(__builtin_offsetof(StageEffects, burstMask) == 0x33C0, "effect pool +0x33C0");
_Static_assert(__builtin_offsetof(StageEffects, gun) == 0x3948, "effect pool +0x3948");
_Static_assert(__builtin_offsetof(StageEffects, lineMasks) == 0x3964, "effect pool +0x3964");
_Static_assert(__builtin_offsetof(StageEffects, particles) == 0x10C0, "particles");
_Static_assert(__builtin_offsetof(StageEffects, bursts) == 0x33C4, "bursts");
_Static_assert(__builtin_offsetof(StageEffects, callbacks) == 0x36C8, "callbacks");
#endif

void emitDestructionSmoke(s32 *, s32 *);
void emitVelocityTrailFlash(s32 *, s32 *);
void emitVelocityTrailAhead(s32 *, s32 *);
void emitVelocityTrailBehind(s32 *, s32 *);

const Fns_80081BC8 velocityEffects = {{
    emitDestructionSmoke, emitVelocityTrailFlash, emitVelocityTrailAhead, emitVelocityTrailBehind,
}};

const EffectPresetSet effectPresets = {{
    {20, 0x0F, 30, 0x1403, 0x0183},
    {40, 0x1F, 60, 0x1303, 0x0185},
    {150, 0x7F, 72, 0x1400, 0x018C},
    {50, 0x78, 63, 0x1300, 0x018C},
    {180, 0x7F, 90, 0x1606, 0x018C},
    {180, 0x7F, 90, 0x1605, 0x018C},
    {140, 0x3F, 72, 0x1400, 0x018D},
    {140, 0x3F, 72, 0x1400, 0x018D},
    {500, 0xFF, 40, 0x1C04, 0x0083},
    {200, 0x3F, 30, 0x1A04, 0x0084},
    {30, 0x0F, 30, 0x1403, 0x0185},
}};

void (*stageEffectDrawers[5])(void) = {
    drawCameraMotionStreaks, drawFallingStageStreaks, drawFallingStageQuads, drawTintedStageStreaks, drawHorizontalStageQuads,
};

void (*pointEffectDrawers[4])(PointEffectDrawState *, SVECTOR *, s32 *) = {
    drawPointFlash, drawExpandingPointQuad, drawPointStripFrame, drawPulsingPointQuad,
};

/* Packed RGB0, RGB1 and RGB2 inputs to DPCT. */
u32 particleColorTriples[7][3] = {
    {0x00209060, 0x00708070, 0x0040A010},
    {0x00A05080, 0x00808080, 0x009020A0},
    {0x00707070, 0x00805010, 0x00901040},
    {0x00908080, 0x00905020, 0x00A04010},
    {0x00051360, 0x00030290, 0x00038090},
    {0x00904030, 0x00A08090, 0x00B02060},
    {0x00194850, 0x00182870, 0x002010C0},
};

void (*burstDrawers[3])(BurstDrawRecord *, BurstDrawWork *) = {
    drawScreenBurstRing, drawOrientedBurstRing, drawBurstFan,
};

FlareLayer flareLayers[] = {
    {0, 48, 0x4356, 46, -4500},
    {1, 16, 0x42D6, 22, -3600},
    {3, 48, 0x4256, 8, -2700},
    {1, 32, 0x4296, 16, -2100},
    {2, 52, 0x4296, 6, -1700},
    {2, 40, 0x4296, 9, -1400},
    {3, 48, 0x4256, 3, -900},
    {3, 28, 0x4256, 2, 400},
    {1, 56, 0x4296, 9, 2000},
    {1, 0, 0x4316, 14, 2800},
};

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(effectPresets) == 0x58, "preset copy");
_Static_assert(sizeof(stageEffectDrawers) == 0x14, "stage effect drawers");
_Static_assert(sizeof(pointEffectDrawers) == 0x10, "point effect drawers");
_Static_assert(sizeof(particleColorTriples) == 0x54, "particle colors");
_Static_assert(__builtin_offsetof(ScreenBurstRingWork, center) == 0x18, "projected position");
_Static_assert(__builtin_offsetof(ScreenBurstRingWork, ringSamples) == 0x24, "fan ring");
_Static_assert(__builtin_offsetof(ScreenBurstRingWork, restoreMaskCommand) == 0x78, "mask restore");
_Static_assert(sizeof(BurstDrawRecord) == 0x18, "burst stride");
_Static_assert(__builtin_offsetof(BurstSetup, ringSamples) == 0x24, "burst angle samples");
_Static_assert(__builtin_offsetof(ScreenBurstRingWork, restoreMaskCommand) == 0x78, "first burst mask");
_Static_assert(__builtin_offsetof(OrientedBurstRingWork, restoreMaskCommand) == 0x78, "second burst mask");
_Static_assert(__builtin_offsetof(OrientedBurstRingWork, savedRotation) == 0x88, "burst rotation");
_Static_assert(sizeof(burstDrawers) == 0xC, "burst drawers");
_Static_assert(sizeof(flareLayers) == 0x50, "flare layers");
#endif

void emitStationaryParticlePair(int *, int);
void emitSparkWithOptionalColumn(int *, int);
void emitSparkWithOptionalFlash(int *, int);
void emitSmallSparkWithOptionalFlash(int *, int);

const PositionEffectDispatch positionEffects = {{
    emitSparkWithOptionalColumn, emitStationaryParticlePair, emitSparkWithOptionalFlash,
    emitSmallSparkWithOptionalFlash,
}};

void dispatchRecordedPositionEffect(u32 sel, s32 *s)
{
    extern void dispatchProjectileExplosion(int *arg, int sel);
    s32 v[3];
    /* FAKE(var): x and y hold the coordinates, then the shifted record
     * words the cases mask into arguments. */
    s32 x, y, z;

    x = s[0] >> 12;
    y = s[1] >> 12;
    z = s[2] >> 12;
    v[0] = (u32)x << 12;
    v[1] = (u32)y << 12;
    v[2] = (u32)z << 12;
    switch (sel) {
    case 0:
        x = (u32)s[2] >> 4;
        emitShotImpact(v, x & 0xFF);
        break;
    case 1:
        x = (u32)s[2] >> 4;
        emitSurfaceShotImpact(v, (u32)s[2] & 0xF, x & 0xFF);
        break;
    case 2:
        x = (u32)s[1] >> 8;
        emitAlternatingParticles(v, x & 0xF);
        break;
    case 3:
        x = (u32)s[2] >> 4;
        emitSurfaceParticle((VECTOR *)v, x & 0xFF);
        break;
    case 4:
        x = (u32)s[2] >> 4;
        dispatchCoordinateEffect(v, x & 0xFF);
        break;
    case 5:
        x = (u32)s[2] >> 4;
        dispatchProjectileExplosion(v, x & 0xFF);
        break;
    case 6:
        x = (u32)s[2] >> 4;
        y = (u32)s[1] >> 8;
        dispatchPositionEffect((int *)v, x & 0xFF, y & 0xF);
        break;
    }
}

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(PackedEffect) == 16, "effect record");
#endif

void dispatchPackedEffect(u32 sel, PackedEffect *s)
{
    s32 p[3];
    s32 q[3];
    /* FAKE(var): x and y also hold the shifted header in cases 4 and 5. */
    s32 x, y, z;

    x = s->posX;
    y = s->posY;
    z = s->posZ;
    p[0] = (u32)x << 12;
    p[1] = (u32)y << 12;
    p[2] = (u32)z << 12;
    x = s->velX;
    y = s->velY;
    z = s->velZ;
    q[0] = (u32)x << 12;
    q[1] = (u32)y << 12;
    q[2] = (u32)z << 12;
    switch (sel) {
    case 0:
        emitProjectileImpact(p, q);
        break;
    case 1:
        emitAircraftExplosion(p, q, ((u8 *)s)[2]);
        break;
    case 2:
        dispatchVelocityEffect(p, q, ((u8 *)s)[2]);
        break;
    case 3:
        emitPlayerCrashExplosion(p, q);
        break;
    case 4:
        x = s->header >> 9;
        emitPlayerCrashTrail(p, q, x & 0x7F);
        break;
    case 5:
        y = s->header >> 9;
        emitSurfaceOrFlashTrail(p, q, y & 0x7F, y);
        break;
    case 6:
        emitPresetTrailParticle(p, q, ((u8 *)s)[2]);
        break;
    case 7:
        emitScrapeSpark(p, q);
        break;
    case 8:
        emitReverseTrailParticle(p, q);
        break;
    case 9:
        startTerrainStrikeEffect(p, q);
        break;
    }
}

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(ExtendedEffect) == 20, "extended effect record");
#endif

void dispatchExtendedEffect(u32 mode, ExtendedEffect *s)
{
    s32 a[3], b[3];
    /* FAKE(var): reuse axis temporaries for the header byte and final fields. */
    s32 x, y, z;

    x = s->motion.posX;
    y = s->motion.posY;
    z = s->motion.posZ;
    a[0] = (u32)x << 12;
    a[1] = (u32)y << 12;
    a[2] = (u32)z << 12;
    x = s->motion.velX;
    y = s->motion.velY;
    z = s->motion.velZ;
    b[0] = (u32)x << 12;
    b[1] = (u32)y << 12;
    b[2] = (u32)z << 12;
    switch (mode) {
    case 0:
        y = s->lo;
        z = s->hi;
        emitOrientedProjectileImpact(a, b, y | (z << 16));
        break;
    case 1:
        x = ((u8 *)s)[2];
        y = s->lo;
        z = s->hi;
        if (y) {
            b[0] = (u32)b[0] << y;
            b[1] = (u32)b[1] << y;
            b[2] = (u32)b[2] << y;
        }
        b[0] += (u32)a[0];
        b[1] += (u32)a[1];
        b[2] += (u32)a[2];
        spawnLineEffect(a, b, z, x);
        break;
    }
}

EffectBurstSlot *reserveEffectPoolSlot(s32 *p, int n, int stride)
{
    char *end;
    int i;
    int bit;
    s32 w;

    end = (char *)(p + n);
    for (i = 0; i < n; i++) {
        w = *p;
        if (w != -1) {
            bit = 1;
            while (w & bit) {
                bit <<= 1;
                end += stride * 4;
            }
            *p = w | bit;
            return (EffectBurstSlot *)end;
        }
        p++;
        end += stride * 128;
    }
    return 0;
}

void emitShotImpact(void *position, int type)
{
    EffectPoint *e;
    StageParticle *q;
    s32 x, y, z;
    s32 r;
    s32 n;
    s32 v;

    if ((u32)type > 5) {
        return;
    }
    x = ((s32 *)position)[0];
    y = ((s32 *)position)[1];
    z = ((s32 *)position)[2];
    e = (EffectPoint *)reserveEffectPoolSlot(stageEffects->pointPool.activeMasks, 3, 7);
    if (e != 0) {
        e->packedAgeLifetime = 0x8FFFF;
        r = 0x32;
        e->x = x;
        e->y = y;
        e->z = z;
        e->motionFlags = 0;
        if (type == 2) {
            r = 0x64;
        }
        e->drawParams = 0x100;
        e->baseSize = r + (rand() & 0x1F);
    }
    n = 2;
    if (type == 2) {
        n = 5;
    }
    for (; n > 0; n--) {
        q = (StageParticle *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);
        if (q == 0) {
            break;
        }
        q->age = 0;
        q->lifetime = n + 0x1D;
        r = rand();
        q->x = x + (((r & 0x7F) - 0x40) * 1024);
        q->y = y + ((((r >> 3) & 0x7F) - 0x40) * 1024);
        q->z = z + ((((r >> 6) & 0x7F) - 0x40) * 1024);
        r = (r >> 8) | (r << 7);
        q->velocityXOrBurstPitch = (r & 0x7F) - 0x40;
        q->velocityYOrBurstYaw = ((r >> 3) & 0x7F) - 0x50;
        q->velocityZOrBurstKind = ((r >> 6) & 0x7F) - 0x40;
        if (n == 1) {
            v = 0x1604;
            q->drawParams = v;
            v = (r & 0x3F) + 0x6E;
            q->baseSize = v;
            q->motionFlagsOrBurstSize = 0;
            v = 0x91;
        } else {
            s32 t = (r & 3) + 0xB;

            v = n + t;
            q->baseSize = v;
            v = 0x188;
            q->drawParams = 0;
        }
        q->motionFlagsOrBurstSize = v;
    }
    if ((u32)type < 3) {
        return;
    }
    q = (StageParticle *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);
    if (q == 0) {
        return;
    }
    switch ((u32)type) {
    case 3:
        *(s32 *)&q->age = 0xE0001;
        q->drawParams = 0x801;
        q->baseSize = (rand() & 0x1F) + 0x90;
        break;
    case 4:
        *(s32 *)&q->age = 0x120001;
        q->drawParams = 0xC00;
        q->baseSize = (rand() & 0x1F) + 0xB8;
        break;
    default:
    case 5:
        *(s32 *)&q->age = 0x120001;
        q->drawParams = 0xC03;
        q->baseSize = (rand() & 0x1F) + 0xB8;
        break;
    }
    q->x = x;
    q->y = y;
    q->z = z;
    r = rand();
    q->velocityXOrBurstPitch = (r & 0x3F) - 0x20;
    q->velocityYOrBurstYaw = ((r >> 3) & 0x3F) - 0x84;
    q->velocityZOrBurstKind = ((r >> 6) & 0x3F) - 0x20;
    q->motionFlagsOrBurstSize = 0x90;
}

void recordAndEmitShotImpact(void *a0, int a1)
{
    int *p = queuePositionEffect(0, a0);
    int v = (p[2] & 0xFFFFF00F) | ((a1 & 0xFF) << 4);
    p[2] = v;
    emitShotImpact(a0, a1);
}

void emitSurfaceShotImpact(void *position, int kind, int type)
{
    EffectPoint *e;
    StageParticle *q;
    s32 x, y, z;
    s32 r;
    s32 py;
    s32 i;

    if ((u32)type > 5) {
        return;
    }
    x = ((s32 *)position)[0];
    y = ((s32 *)position)[1];
    z = ((s32 *)position)[2];
    if ((u32)type >= 3) {
        q = (StageParticle *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);
        if (q == 0) {
            return;
        }
        q->motionFlagsOrBurstSize = 0x90;
        q->x = x;
        q->y = y;
        q->z = z;
        q->velocityZOrBurstKind = 0;
        switch ((u32)type) {
        case 3:
            *(s32 *)&q->age = 0x100000;
            *(s32 *)&q->velocityXOrBurstPitch = 0xFF800000;
            q->drawParams = 0x601;
            q->baseSize = (rand() & 0x3F) + 0xD0;
            break;
        case 4:
            *(s32 *)&q->age = 0x140000;
            *(s32 *)&q->velocityXOrBurstPitch = 0xFF600000;
            q->drawParams = 0x800;
            q->baseSize = (rand() & 0x3F) + 0x10C;
            break;
        default:
        case 5:
            *(s32 *)&q->age = 0x140000;
            *(s32 *)&q->velocityXOrBurstPitch = 0xFF600000;
            q->drawParams = 0x803;
            q->baseSize = (rand() & 0x3F) + 0x10C;
            break;
        }
    } else {
        e = (EffectPoint *)reserveEffectPoolSlot(stageEffects->pointPool.activeMasks, 3, 7);
        e->x = x;
        e->y = y;
        e->z = z;
        if (type == 2) {
            if (kind == 1) {
                e->packedAgeLifetime = 0xEFFFF;
                e->motionFlags = 0;
                *(s32 *)&e->drawParams = 0x640120;
            } else {
                e->packedAgeLifetime = 0xBFFFF;
                e->motionFlags = 0;
                e->drawParams = 0x100;
                e->baseSize = (rand() & 0x7F) + 0x78;
                for (i = 0; i < 4; i++) {
                    q = (StageParticle *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);
                    if (q == 0) {
                        break;
                    }
                    q->age = 0;
                    q->lifetime = i + 0x10;
                    r = rand();
                    q->x = x + (((r & 0xFF) - 0x80) << 8);
                    py = ((((r >> 3) & 0xFF) - 0x80) << 8) - 0x28000;
                    q->y = y + py;
                    q->z = z + ((((r >> 6) & 0xFF) - 0x80) << 8);
                    r = (r >> 8) | (r << 7);
                    q->velocityXOrBurstPitch = ((r & 0xFF) - 0x80) << 2;
                    q->velocityYOrBurstYaw = ((r >> 1) & 0x3FC) - 0x280;
                    q->velocityZOrBurstKind = (((r >> 6) & 0xFF) - 0x80) << 2;
                    q->motionFlagsOrBurstSize = 0x18A;
                    q->drawParams = 0;
                    q->baseSize = (i & 3) + 0xE;
                }
            }
        } else {
            switch (kind) {
            default:
            case 0:
                e->packedAgeLifetime = 0xAFFFF;
                e->motionFlags = 0;
                *(s32 *)&e->drawParams = 0x500000;
                break;
            case 1:
                e->packedAgeLifetime = 0xCFFFF;
                e->motionFlags = 0;
                *(s32 *)&e->drawParams = 0x500120;
                break;
            case 2:
                e->packedAgeLifetime = 0xAFFFF;
                e->motionFlags = 0;
                *(s32 *)&e->drawParams = 0x500121;
                break;
            case 3:
                e->packedAgeLifetime = 0xAFFFF;
                e->motionFlags = 0;
                *(s32 *)&e->drawParams = 0x500122;
                break;
            case 4: {
                s32 n;

                e->packedAgeLifetime = 0xCFFFF;
                n = rand();
                e->velocityX = (n & 0x3F) - 0x20;
                e->velocityY = ((n >> 3) & 0x3F) - 0x20;
                e->velocityZ = ((n >> 6) & 0x3F) - 0x20;
                e->motionFlags = 0x88;
                *(s32 *)&e->drawParams = 0x640123;
                break;
            }
            case 5:
                e->packedAgeLifetime = 0xAFFFF;
                e->motionFlags = 0;
                *(s32 *)&e->drawParams = 0x500124;
                break;
            }
        }
    }
}

void recordAndEmitSurfaceShotImpact(VECTOR *x, int a1, int a2)
{
    int *p;

    a1 &= 0xF;
    p = queuePositionEffect(1, x);
    p[2] = (((p[2] & ~0xFF0) | ((a2 & 0xFF) << 4)) & ~0xF) | a1;
    emitSurfaceShotImpact(x, a1, a2);
}

void emitProjectileImpact(s32 *a0, s32 *a1)
{
    s32 x = a0[0];
    s32 y = a0[1];
    s32 z = a0[2];
    EffectPoint *p;
    EffectBurstSlot *q;
    int i;
    int bx, by, bz;
    int r, speed;
    int r2, vertical;
    StageParticle *e;

    p = (EffectPoint *)reserveEffectPoolSlot(stageEffects->pointPool.activeMasks, 3, 7);
    if (p) {
        p->packedAgeLifetime = 0xEFFFF;
        p->x = x;
        p->y = y;
        p->z = z;
        p->motionFlags = 0;
        *(s32 *)&p->drawParams = 0x1000100;
    }
    q = reserveEffectPoolSlot(&stageEffects->burstMask, 1, 6);
    if (q) {
        r2 = rand();
        *(s16 *)q = 0;
        *((s16 *)q + 1) = (r2 & 3) + 9;
        q->x = x;
        q->y = y;
        q->z = z;
        q->drawKind = 0;
        q->baseSize = (r2 & 0x3F) + 0x190;
    }
    bx = a1[0] >> 9;
    by = a1[1] >> 9;
    bz = (a1[2] >> 9) - 0x80;
    i = 0;
    do {
        e = (StageParticle *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);
        if (!e)
            break;
        e->age = 0;
        e->lifetime = i + 0x20;
        r = rand();
        e->x = x + (((r & 0xFF) - 0x80) * 256);
        e->y = y + ((((r >> 3) & 0xFF) - 0x80) * 256);
        e->z = z + ((((r >> 6) & 0xFF) - 0x80) * 256);
        r = (r >> 8) | (r << 7);
        speed = bx - 0x80;
        e->velocityXOrBurstPitch = speed + (r & 0xFF);
        vertical = ((r >> 3) & 0xFF) - 0x100;
        e->velocityYOrBurstYaw = by + vertical;
        e->velocityZOrBurstKind = bz + ((r >> 6) & 0xFF);
        if (i < 2) {
            e->motionFlagsOrBurstSize = 0x93;
            e->drawParams = 0x1504;
            e->baseSize = (r & 0x1F) + 0xF0;
        } else {
            e->motionFlagsOrBurstSize = 0x188;
            e->drawParams = 0;
            e->baseSize = i + 0x14;
        }
        i++;
    } while (i < 8);
}

void recordAndEmitProjectileImpact(void *a, void *b, int c)
{
    void *p;

    p = queuePackedEffect(0, a, b);
    *(char *)((char *)p + 2) = c;
    emitProjectileImpact(a, b);
}

void emitOrientedProjectileImpact(void *position, void *velocity, int burstPitch)
{
    EffectPoint *e;
    /* The 0x33C0 slot is written through the 0x1098 slot layout here. */
    StageParticle *q;
    s32 x, y, z;
    s32 vx, vy, vz;
    s32 i;

    x = ((s32 *)position)[0];
    y = ((s32 *)position)[1];
    z = ((s32 *)position)[2];
    e = (EffectPoint *)reserveEffectPoolSlot(stageEffects->pointPool.activeMasks, 3, 7);
    if (e != 0) {
        e->packedAgeLifetime = 0xEFFFF;
        e->x = x;
        e->y = y;
        e->z = z;
        e->motionFlags = 0;
        *(s32 *)&e->drawParams = 0x1000100;
    }
    q = (StageParticle *)reserveEffectPoolSlot(&stageEffects->burstMask, 1, 6);
    if (q != 0) {
        s32 n = rand();

        q->age = 0;
        q->lifetime = (n & 3) + 9;
        q->x = x;
        q->y = y;
        q->z = z;
        *(s32 *)&q->velocityXOrBurstPitch = burstPitch;
        q->velocityZOrBurstKind = 1;
        q->motionFlagsOrBurstSize = (n & 0x3F) + 0x190;
    }
    vx = -((s32 *)velocity)[0] >> 11;
    vy = -((s32 *)velocity)[1] >> 11;
    vz = -((s32 *)velocity)[2] >> 11;
    for (i = 0; i < 8; i++) {
        s32 r;
        s32 t;

        q = (StageParticle *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);
        if (q == 0) {
            break;
        }
        q->age = 0;
        q->lifetime = i + 0x18;
        r = rand();
        q->x = x + (((r & 0xFF) - 0x80) << 9);
        q->y = y + ((((r >> 3) & 0xFF) - 0x80) << 9);
        q->z = z + ((((r >> 6) & 0xFF) - 0x80) << 9);
        r = (r >> 8) | (r << 7);
        q->velocityXOrBurstPitch = vx + (((r & 0xFF) - 0x80) << 1);
        t = ((r >> 2) & 0x1FE) - 0x130;
        q->velocityYOrBurstYaw = vy + t;
        q->velocityZOrBurstKind = vz + ((((r >> 6) & 0xFF) - 0x80) << 1);
        if (i < 2) {
            q->motionFlagsOrBurstSize = 0x8B;
            q->drawParams = 0x1504;
            q->baseSize = (r & 0x1F) + 0xF0;
            q->velocityYOrBurstYaw -= 0x80;
        } else {
            q->motionFlagsOrBurstSize = 0x188;
            q->drawParams = 0;
            q->baseSize = i + 0x14;
        }
    }
}

void recordAndEmitOrientedProjectileImpact(void *a0, void *a1, void *a2, int a3)
{
    S_800809F0 *p;
    int r;

    r = packDirectionPitchYaw(a2);
    p = (S_800809F0 *)queueExtendedEffect(0, a0, a1);
    p->b2 = a3;
    p->x = r;
    p->y = r >> 16;
    emitOrientedProjectileImpact(a0, a1, r);
}

void emitFanExplosion(s32 x, s32 y, s32 z)
{
    EffectBurstSlot *g;
    StageParticle *e;
    s32 r;
    s32 i;
    s32 k;
    s32 px, py, pz;

    g = reserveEffectPoolSlot(&stageEffects->burstMask, 1, 6);
    if (g != 0) {
        g->packedAgeLifetime = 0x29000A;
        g->x = x;
        g->y = y;
        g->z = z;
        *(s32 *)&g->drawKind = 0x3200002;
    }
    i = 0;
    k = 0x320;
    while (i < 20) {
        e = (StageParticle *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);
        if (e == 0)
            break;
        e->age = 0;
        e->lifetime = (i & 3) + 0x3C;
        r = rand();
        px = x + (((r & 0xFF) - 0x80) * 256);
        py = y + ((((r >> 3) & 0xFF) - 0x80) * 256);
        pz = z + ((((r >> 6) & 0xFF) - 0x80) * 256);
        r = (r >> 8) | (r << 7);
        e->baseSize = k;
        k += 2;
        i++;
        e->x = px;
        e->y = py;
        e->z = pz;
        e->velocityXOrBurstPitch = ((r & 0xFF) - 0x80) * 2;
        e->velocityYOrBurstYaw = ((r >> 2) & 0x1FE) - 0x180;
        e->velocityZOrBurstKind = (((r >> 6) & 0xFF) - 0x80) * 2;
        e->motionFlagsOrBurstSize = 0x18E;
        e->drawParams = 0x1A02;
    }
}

void emitStaggeredRingExplosion(s32 x, s32 y, s32 z)
{
    /* All three pools are written through the 0x1098 slot layout here
     * (s16 halves of the first word). */
    StageParticle *q;
    s32 r;
    s32 i;

    q = (StageParticle *)reserveEffectPoolSlot(stageEffects->pointPool.activeMasks, 3, 7);
    if (q != 0) {
        r = rand();
        q->age = -1;
        q->lifetime = (r & 7) + 0x28;
        q->x = x;
        q->y = y;
        q->z = z;
        q->velocityXOrBurstPitch = 0;
        q->motionFlagsOrBurstSize = 0x95;
        q->velocityYOrBurstYaw = -0x200 - (r & 0x3F);
        q->velocityZOrBurstKind = 0;
        q->drawParams = 0x210;
        q->baseSize = (r & 0x7F) + 0x2D0;
        for (i = 0; i < 7; i++) {
            q = (StageParticle *)reserveEffectPoolSlot(stageEffects->pointPool.activeMasks, 3, 7);
            if (q == 0) {
                break;
            }
            r = rand();
            q->age = -1 - i * 2;
            q->lifetime = (r & 3) + 0xC;
            q->x = x + (((r & 0xFF) - 0x80) << 14);
            q->y = y;
            q->z = z + ((((r >> 6) & 0xFF) - 0x80) << 14);
            q->motionFlagsOrBurstSize = 0;
            q->drawParams = 0x100;
            q->baseSize = ((r >> 7) & 0x7F) + 0x1F4;
        }
    }
    q = (StageParticle *)reserveEffectPoolSlot(&stageEffects->burstMask, 1, 6);
    if (q != 0) {
        r = rand();
        q->age = 0;
        q->lifetime = (r & 3) + 0x18;
        q->x = x;
        q->y = y;
        q->z = z;
        q->velocityZOrBurstKind = 1;
        q->motionFlagsOrBurstSize = (r & 0x7F) + 0x4B0;
        *(s32 *)&q->velocityXOrBurstPitch = 0x400;
    }
    y -= 0x50000;
    for (i = 0; i < 10; i++) {
        q = (StageParticle *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);
        if (q == 0) {
            break;
        }
        r = rand();
        q->age = 0;
        q->lifetime = (r & 0xF) + 0x1E;
        q->x = x + (((r & 0xFF) - 0x80) << 13);
        q->y = y;
        q->z = z + ((((r >> 4) & 0xFF) - 0x80) << 13);
        r = rand();
        q->velocityXOrBurstPitch = ((r & 0xFF) - 0x80) << 1;
        q->velocityYOrBurstYaw = ((r >> 2) & 0x1FE) - 0x240;
        q->velocityZOrBurstKind = (((r >> 6) & 0xFF) - 0x80) << 1;
        q->motionFlagsOrBurstSize = 0x8D;
        q->drawParams = 0x1C04;
        q->baseSize = ((r >> 8) & 0x7F) + 0x320;
    }
}

void dispatchProjectileExplosion(int *arg, int sel)
{
    void (*tbl[2])(s32, s32, s32) = { emitFanExplosion, emitStaggeredRingExplosion };
    tbl[sel & 1](arg[0], arg[1], arg[2]);
}

void recordAndDispatchProjectileExplosion(void *a0, int a1)
{
    int *p;
    int t;

    p = queuePositionEffect(5, a0);
    t = (p[2] & ~0xFF0) | ((a1 & 0xFF) << 4);
    p[2] = t;
    dispatchProjectileExplosion(a0, a1);
}

void emitAircraftExplosion(void *position, void *velocity, int flag)
{
    extern void emitMovingFlashExplosion(s32, s32, s32);
    EffectPoint *e;
    StageParticle *q;
    s32 x, y, z;
    s32 dx, dy, dz;
    s32 py;
    s32 k;
    /* FAKE(var): the burst and the four sparks share one random value,
     * the debris loop has its own. */
    s32 n;
    s32 r;
    s32 i;

    x = ((s32 *)position)[0];
    y = ((s32 *)position)[1];
    z = ((s32 *)position)[2];
    if (flag == 1) {
        emitMovingFlashExplosion(x, y, z);
        return;
    }
    e = (EffectPoint *)reserveEffectPoolSlot(stageEffects->pointPool.activeMasks, 3, 7);
    if (e != 0) {
        n = rand();
        e->packedAgeLifetime = 0x1CFFFF;
        e->x = x;
        e->y = y;
        e->z = z;
        e->motionFlags = 0;
        e->drawParams = 0x210;
        e->baseSize = (n & 0x3F) + 0x24C;
    }
    for (i = 0; i < 4; i++) {
        /* These slots of the 0x600 pool are written with the halves of f0. */
        q = (StageParticle *)reserveEffectPoolSlot(stageEffects->pointPool.activeMasks, 3, 7);
        if (q == 0) {
            break;
        }
        n = rand();
        q->age = -(n & 1) - i * 2;
        q->lifetime = ((n >> 1) & 3) + 0xF;
        q->x = x + (((n & 0xFF) - 0x80) << 12);
        q->y = y + ((((n >> 3) & 0xFF) - 0x80) << 12);
        q->z = z + ((((n >> 6) & 0xFF) - 0x80) << 12);
        q->drawParams = 0x100;
        {
            s32 t = ((n >> 7) & 0x7F) + 0x12C;

            q->baseSize = t - i * 32;
        }
        q->motionFlagsOrBurstSize = 0;
    }
    /* Likewise the slot of the 0x33C0 pool: halves of f0, s16 at 0x14 and 0x16. */
    q = (StageParticle *)reserveEffectPoolSlot(&stageEffects->burstMask, 1, 6);
    if (q != 0) {
        s32 m = rand();

        q->age = 0;
        q->lifetime = (m & 3) + 0x10;
        q->x = x;
        q->y = y;
        q->z = z;
        q->velocityZOrBurstKind = 0;
        q->motionFlagsOrBurstSize = (m & 0xFF) + 0x640;
    }
    dx = ((s32 *)velocity)[0] >> 9;
    dy = ((s32 *)velocity)[1] >> 9;
    dz = (((s32 *)velocity)[2] >> 9) - 0x80;
    for (i = 0; i < 16; i++) {
        q = (StageParticle *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);
        if (q == 0) {
            break;
        }
        q->age = 0;
        q->lifetime = i + 0x1C;
        r = rand();
        q->x = x + (((r & 0xFF) - 0x80) << 9);
        py = ((((r >> 3) & 0xFF) - 0x80) << 9) - 0x28000;
        q->y = y + py;
        q->z = z + ((((r >> 6) & 0xFF) - 0x80) << 9);
        r = (r >> 8) | (r << 7);
        {
            s32 t = dx - 0x80;

            q->velocityXOrBurstPitch = t + (r & 0xFF);
        }
        k = ((r >> 3) & 0xFF) - 0xC0;
        q->velocityYOrBurstYaw = dy + k;
        q->velocityZOrBurstKind = dz + ((r >> 6) & 0xFF);
        if (i < 3) {
            q->motionFlagsOrBurstSize = 0x8C;
            q->drawParams = 0x1504;
            q->baseSize = i * 32 + 0x118;
            q->velocityYOrBurstYaw -= 0x80;
        } else {
            q->motionFlagsOrBurstSize = 0x188;
            q->drawParams = 0;
            q->baseSize = i + 0x18;
        }
    }
}

void recordAndEmitAircraftExplosion(void *a0, void *a1, int a2)
{
    int flag;
    void *p;

    flag = a2;
    if (stageScene->flags & 0x100)
        flag = 1;

    p = queuePackedEffect(1, a0, a1);
    *(u8 *)((char *)p + 2) = flag;
    emitAircraftExplosion(a0, a1, flag);
}

s32 recordAndDispatchCoordinateEffect(VECTOR *p, s32 b)
{
    int *v;
    unsigned int a2;

    v = queuePositionEffect(4, p);
    a2 = v[2] & ~0xFF0;
    a2 |= (b & 0xFF) << 4;
    v[2] = a2;
    dispatchCoordinateEffect(p, b);
}
