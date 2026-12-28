#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"
#include "psyq/inline_c.h"
#include "psyq/libgpu.h"
#include "ace3/packets.h"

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
DisplayScene *displayScene;
extern PlayerFlightOutput *playerFlightOutput;

void emitDestructionSmoke(s32 *, s32 *);
void emitVelocityTrailFlash(s32 *, s32 *);
void emitVelocityTrailAhead(s32 *, s32 *);
void emitVelocityTrailBehind(s32 *, s32 *);

const Fns_80081BC8 velocityEffects = {{
    emitDestructionSmoke, emitVelocityTrailFlash, emitVelocityTrailAhead, emitVelocityTrailBehind,
}};

/* 800827E0 copies eleven pairs of words, then selects one by index.
   The mask adds a random offset to the base value at slot offset 0x1A. */
typedef struct {
    u16 base;
    u8 mask;
    s8 kind;
    u16 value18, value16;
} EffectPreset;

typedef struct { EffectPreset items[11]; } EffectPresetSet;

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

typedef struct {
    u8 kind, threshold;
    u16 clut;
    s16 radius, scale;
} FlareLayer;

/* What drawExpandingPointQuad, drawPointStripFrame and drawPulsingPointQuad prepare for setPointQuadVertices: a quad's size, offset and
   centre, and the angle its rotation was last loaded for. */
typedef struct {
    u_long *orderingTable;
    POLY_FT4 *packetCursor;
    s32 blendSelector;
    s32 drawVariant;
    s32 rotationAngle;
    u16 width;
    u16 height;
    s16 offsetX;
    s16 offsetY;
    s16 centerX;
    s16 centerY;
    s16 ascendingU;
    s16 baseU;
    char pad24[0x34];
    s32 loadedRotationIndex;
    char pad5C[4];
    s32 colorCommand;
} PointEffectDrawState;

/* Shared scratchpad fields prepared before the burst draw pass. */
typedef struct {
    char pad0[0x24];
    u16 ringSamples[0x2A];
    u32 restoreMaskCommand;
    char pad7C[0xC];
    MATRIX savedRotation;
} BurstSetup;

/* Shared projection workspace for burst kinds 0 and 2. */
typedef struct {
    s32 ringColor;
    s16 outerRadius;
    s16 innerRadius;
    char pad8[4];
    u_long *otEntry;
    SVECTOR cameraRelativePosition;
    union {
        s32 packed;
        struct { s16 x, y; } xy;
    } center;
    char pad1C[8];
    s16 ringSamples[0x2A];
    s32 restoreMaskCommand;
} Unk80089F44_w;

/* drawOrientedBurstRing's work area. */
typedef struct {
    s32 outerColor;
    char pad4[4];
    s32 projectionFlags;
    u_long *otSlot;
    SVECTOR relativeCenter;
    char pad18[4];
    s32 innerXY;
    s32 outerXY;
    s16 anglePairs[16][2];
    char pad64[0x14];
    s32 restoreMaskCommand;
    s32 firstInnerXY;
    s32 firstOuterXY;
    s32 firstProjectionFlags;
    MATRIX savedRotation;
    MATRIX ringMatrix;
    SVECTOR ringAngles;
    VECTOR ringScale;
} Unk8008A61C_w;

typedef union {
    BurstSetup setup;
    Unk80089F44_w first;
    Unk8008A61C_w second;
} BurstDrawWork;

/* The mask at +0x33C0 precedes 32 six-word slots. Kind 1 uses both angles. */
typedef struct {
    s16 age, lifetime;
    s32 x, y, z;
    u16 pitch, yaw;
    s16 drawKind, baseSize;
} BurstDrawRecord;

void drawCameraMotionStreaks(void);
void drawFallingStageStreaks(void);
void drawFallingStageQuads(void);
void drawTintedStageStreaks(void);
void drawHorizontalStageQuads(void);
void drawPointFlash(PointEffectDrawState *, SVECTOR *, s32 *);
void drawExpandingPointQuad(PointEffectDrawState *, SVECTOR *, s32 *);
void drawPointStripFrame(PointEffectDrawState *, SVECTOR *, s32 *);
void drawPulsingPointQuad(PointEffectDrawState *, SVECTOR *, s32 *);
void drawScreenBurstRing(BurstDrawRecord *, BurstDrawWork *);
void drawOrientedBurstRing(BurstDrawRecord *, BurstDrawWork *);
void drawBurstFan(BurstDrawRecord *, BurstDrawWork *);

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
_Static_assert(__builtin_offsetof(Unk80089F44_w, center) == 0x18, "projected position");
_Static_assert(__builtin_offsetof(Unk80089F44_w, ringSamples) == 0x24, "fan ring");
_Static_assert(__builtin_offsetof(Unk80089F44_w, restoreMaskCommand) == 0x78, "mask restore");
_Static_assert(sizeof(BurstDrawRecord) == 0x18, "burst stride");
_Static_assert(__builtin_offsetof(BurstSetup, ringSamples) == 0x24, "burst angle samples");
_Static_assert(__builtin_offsetof(Unk80089F44_w, restoreMaskCommand) == 0x78, "first burst mask");
_Static_assert(__builtin_offsetof(Unk8008A61C_w, restoreMaskCommand) == 0x78, "second burst mask");
_Static_assert(__builtin_offsetof(Unk8008A61C_w, savedRotation) == 0x88, "burst rotation");
_Static_assert(sizeof(burstDrawers) == 0xC, "burst drawers");
_Static_assert(sizeof(flareLayers) == 0x50, "flare layers");
#endif

void emitStationaryParticlePair(int *, int);
void emitSparkWithOptionalColumn(int *, int);
void emitSparkWithOptionalFlash(int *, int);
void emitSmallSparkWithOptionalFlash(int *, int);

const Unk80083C3C positionEffects = {{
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

Unk800BCF90_33C0 *reserveEffectPoolSlot(s32 *p, int n, int stride)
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
            return (Unk800BCF90_33C0 *)end;
        }
        p++;
        end += stride * 128;
    }
    return 0;
}

void emitShotImpact(void *arg0, int type)
{
    Unk800BCF90_60C *e;
    Unk800BCF90_1098 *q;
    s32 x, y, z;
    s32 r;
    s32 n;
    s32 v;

    if ((u32)type > 5) {
        return;
    }
    x = ((s32 *)arg0)[0];
    y = ((s32 *)arg0)[1];
    z = ((s32 *)arg0)[2];
    e = (Unk800BCF90_60C *)reserveEffectPoolSlot(stageEffects->pointPool.activeMasks, 3, 7);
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
        q = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);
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
    q = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);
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

void emitSurfaceShotImpact(void *arg0, int kind, int type)
{
    Unk800BCF90_60C *e;
    Unk800BCF90_1098 *q;
    s32 x, y, z;
    s32 r;
    s32 py;
    s32 i;

    if ((u32)type > 5) {
        return;
    }
    x = ((s32 *)arg0)[0];
    y = ((s32 *)arg0)[1];
    z = ((s32 *)arg0)[2];
    if ((u32)type >= 3) {
        q = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);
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
        e = (Unk800BCF90_60C *)reserveEffectPoolSlot(stageEffects->pointPool.activeMasks, 3, 7);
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
                    q = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);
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
    Unk800BCF90_60C *p;
    Unk800BCF90_33C0 *q;
    int i;
    int bx, by, bz;
    int r, speed;
    int r2, vertical;
    Unk800BCF90_1098 *e;

    p = (Unk800BCF90_60C *)reserveEffectPoolSlot(stageEffects->pointPool.activeMasks, 3, 7);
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
        e = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);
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

void emitOrientedProjectileImpact(void *arg0, void *arg1, int arg2)
{
    Unk800BCF90_60C *e;
    /* The 0x33C0 slot is written through the 0x1098 slot layout here. */
    Unk800BCF90_1098 *q;
    s32 x, y, z;
    s32 vx, vy, vz;
    s32 i;

    x = ((s32 *)arg0)[0];
    y = ((s32 *)arg0)[1];
    z = ((s32 *)arg0)[2];
    e = (Unk800BCF90_60C *)reserveEffectPoolSlot(stageEffects->pointPool.activeMasks, 3, 7);
    if (e != 0) {
        e->packedAgeLifetime = 0xEFFFF;
        e->x = x;
        e->y = y;
        e->z = z;
        e->motionFlags = 0;
        *(s32 *)&e->drawParams = 0x1000100;
    }
    q = (Unk800BCF90_1098 *)reserveEffectPoolSlot(&stageEffects->burstMask, 1, 6);
    if (q != 0) {
        s32 n = rand();

        q->age = 0;
        q->lifetime = (n & 3) + 9;
        q->x = x;
        q->y = y;
        q->z = z;
        *(s32 *)&q->velocityXOrBurstPitch = arg2;
        q->velocityZOrBurstKind = 1;
        q->motionFlagsOrBurstSize = (n & 0x3F) + 0x190;
    }
    vx = -((s32 *)arg1)[0] >> 11;
    vy = -((s32 *)arg1)[1] >> 11;
    vz = -((s32 *)arg1)[2] >> 11;
    for (i = 0; i < 8; i++) {
        s32 r;
        s32 t;

        q = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);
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
    Unk800BCF90_33C0 *g;
    Unk800BCF90_1098 *e;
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
        e = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);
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
    Unk800BCF90_1098 *q;
    s32 r;
    s32 i;

    q = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->pointPool.activeMasks, 3, 7);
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
            q = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->pointPool.activeMasks, 3, 7);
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
    q = (Unk800BCF90_1098 *)reserveEffectPoolSlot(&stageEffects->burstMask, 1, 6);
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
        q = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);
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

void emitAircraftExplosion(void *arg0, void *arg1, int flag)
{
    extern void emitMovingFlashExplosion(s32, s32, s32);
    Unk800BCF90_60C *e;
    Unk800BCF90_1098 *q;
    s32 x, y, z;
    s32 dx, dy, dz;
    s32 py;
    s32 k;
    /* FAKE(var): the burst and the four sparks share one random value,
     * the debris loop has its own. */
    s32 n;
    s32 r;
    s32 i;

    x = ((s32 *)arg0)[0];
    y = ((s32 *)arg0)[1];
    z = ((s32 *)arg0)[2];
    if (flag == 1) {
        emitMovingFlashExplosion(x, y, z);
        return;
    }
    e = (Unk800BCF90_60C *)reserveEffectPoolSlot(stageEffects->pointPool.activeMasks, 3, 7);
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
        q = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->pointPool.activeMasks, 3, 7);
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
    q = (Unk800BCF90_1098 *)reserveEffectPoolSlot(&stageEffects->burstMask, 1, 6);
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
    dx = ((s32 *)arg1)[0] >> 9;
    dy = ((s32 *)arg1)[1] >> 9;
    dz = (((s32 *)arg1)[2] >> 9) - 0x80;
    for (i = 0; i < 16; i++) {
        q = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);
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

int approximateSquareRoot(int a0)
{
    int n;

    gte_mtc2(a0, 30);
    if (a0 <= 0)
        return 0;
    gte_mfc2_n(n, 31);
    n &= 0x1E;
    if (n < 0x18)
        a0 >>= 0x18 - n;
    else
        a0 <<= n - 0x18;
    a0 = sqrtMantissas[a0 - 0x40];
    n = (0x1F - n) >> 1;
    return (a0 << n) >> 12;
}

s32 worldDistance(void *arg0, void *arg1)
{
    VECTOR *a = arg0;
    VECTOR *b = arg1;
    int dx, dy, dz;
    int x, y, z;
    int shift;
    int s, t;
    int lim;

    x = a->vx;
    y = a->vy;
    z = a->vz;
    t = b->vx;
    lim = b->vy;
    shift = b->vz;
    dx = (s32)((u32)x - (u32)t);
    x = dx >> 12;
    dy = (s32)((u32)y - (u32)lim);
    y = dy >> 12;
    dz = (s32)((u32)z - (u32)shift);
    z = dz >> 12;
    gte_mtc2(x, 9);
    gte_mtc2(y, 10);
    gte_mtc2(z, 11);
    lim = 0xB000;
    shift = 0;
    gte_sqr0_b();
    s = abs(x) + abs(y);
    t = s + abs(z);
    if (t > 0x58000)
        return 0x100000;
    if (t > lim) {
        gte_mtc2(dx >> 15, 9);
        gte_mtc2(dy >> 15, 10);
        gte_mtc2(dz >> 15, 11);
        shift = 3;
        gte_sqr0_1();
    }
    gte_mfc2(x, 25);
    gte_mfc2(y, 26);
    gte_mfc2(z, 27);
    x = (s32)((u32)x + (u32)y + (u32)z);
    gte_mtc2(x, 30);
    if (x <= 0)
        return 0;
    gte_mfc2_n(y, 31);
    y &= 0xFE;
    if (y < 0x18)
        x >>= 0x18 - y;
    else
        x <<= y - 0x18;
    x = sqrtMantissas[x - 0x40];
    y = (0x1F - y) >> 1;
    return ((x << y) >> 12) << shift;
}

int gteVectorLength(int a0, int a1, int a2)
{
    int n;
    int t;

    gte_mtc2(a0, 9);
    gte_mtc2(a1, 10);
    gte_mtc2(a2, 11);
    gte_sqr0();
    gte_mfc2(a0, 25);
    gte_mfc2(a1, 26);
    gte_mfc2(t, 27);
    a0 = a0 + a1 + t;
    gte_mtc2(a0, 30);
    if (a0 <= 0)
        return 0;
    gte_mfc2_n(n, 31);
    n &= 0xFE;
    if (n < 0x18)
        a0 >>= 0x18 - n;
    else
        a0 <<= n - 0x18;
    a0 = sqrtMantissas[a0 - 0x40];
    n = (0x1F - n) >> 1;
    return (a0 << n) >> 12;
}

/* The scratchpad as drawProjectedDotField uses it. */
typedef struct {
    SVECTOR v;
    MATRIX m;
    s32 seed;
} Unk80083FE0;

/* One dot of its packets. */
typedef struct {
    u_long rgb;
    u_long xy;
} Unk80083FE0_dot;

u_long *drawProjectedDotField(u_long *ot, u_long *buf)
{
    Unk80083FE0 *s = (Unk80083FE0 *)0x1F800000;
    u_long *head;
    u_long *q;
    u_long *g;
    u_long *next;
    Unk80083FE0_dot *p;
    int x;
    int y;
    int c;
    int d;
    int n;
    int i;

    gte_ReadRotMatrix((MATRIX *)0x1F800008);
    gte_mtc2z(0);
    gte_mtc2(0x1C00, 1);
    head = buf;
    q = head + 5;
    gte_rtv0tr_b();
    head[0] = ((u_long)q << 8 >> 8) | 0x04000000;
    head[1] = 0xE1000240;
    head[2] = 0x620F1F1F;
    head[3] = 0;
    head[4] = RENDER_SIZE_WH;
    g = head + 7;
    head[5] = ((u_long)g << 8 >> 8) | 0x01000000;
    q[1] = 0xE1000220;
    s->seed = rand();
    srand(0x2FD);
    TransposeMatrix((MATRIX *)0x1F800008, (MATRIX *)0x1F800008);
    gte_mfc2(x, 25);
    gte_mfc2(y, 26);
    gte_mfc2(c, 27);
    x = -x;
    y = -y;
    c = -c;
    s->v.vx = (x & 0x1FFF) - 0x1000;
    s->v.vy = (y & 0x1FFF) - 0x1000;
    s->m.t[0] = x;
    s->m.t[1] = y;
    s->m.t[2] = c;
    s->v.vz = (c & 0x1FFF) - 0x1000;
    gte_SetRotMatrix((MATRIX *)0x1F800008);
    gte_ctc2z(5);
    gte_ctc2z(6);
    gte_ctc2(0x1C00, 7);
    gte_ctc2(0x360, 21);
    gte_ctc2(0x370, 22);
    gte_ctc2(0x380, 23);
    gte_ldrgbdir(0x6AC0B0A0);
    n = 0;
    for (i = 0; i < 0x200; i++) {
        gte_ldv0(&s->v);
        x = s->m.t[0];
        y = s->m.t[1];
        gte_rtps_b();
        s->v.vx = ((x + rand()) & 0x1FFF) - 0x1000;
        s->v.vy = ((y + rand()) & 0x1FFF) - 0x1000;
        s->v.vz = ((s->m.t[2] + rand()) & 0x1FFF) - 0x1000;
        gte_mfc2(x, 14);
        gte_mfc2(y, 19);
        c = x >> 16;
        if ((u32)c < RENDER_HEIGHT + 1) {
            c = (s16)x;
            if ((u32)c < 0x141) {
                d = y - 0x1C00;
                if (d < 0)
                    d = 0x1C00 - y;
                y = d;
                if (y < 0x1000) {
                    gte_lddp(y);
                    p = (Unk80083FE0_dot *)(g + 1);
                    p += n;
                    gte_dpcs_b();
                    n++;
                    p->xy = x;
                    if (n >= 7) {
                        next = g + 15;
                        g[0] = ((u_long)next << 8 >> 8) | 0x0E000000;
                        g = next;
                        n = 0;
                    }
                    gte_strgb(p);
                }
            }
        }
    }
    if (n != 0) {
        buf = (u_long *)((char *)g + (n * 8 + 4));
        g[0] = n << 25;
    } else {
        buf = g;
        g = q;
        if (g + 2 != buf)
            g = buf - 15;
    }
    addPrims_l(ot, head, g, c);
    srand(s->seed);
    return buf;
}

u_long *appendNoiseSprites(u_long *p, int clut, int xy, int wh)
{
    int x0, y0, w0, h0;
    int y, h;
    int x, w;
    int rgb;
    int r;

    gte_ldfc123(0x30);
    x0 = (short)xy;
    gte_dpcs_b();
    y0 = xy >> 16;
    w0 = (short)wh;
    h0 = wh >> 16;
    gte_mfc2(rgb, 22);
    for (h = h0, y = y0; h > 0; h -= 0x30, y += 0x30) {
        for (w = w0, x = x0; w > 0; w -= 0x20, x += 0x20) {
            *p = ((u_long)(p + 5) << 8 >> 8) | 0x04000000;
            p[1] = rgb;
            ((SPRT *)p)->x0 = x;
            ((SPRT *)p)->y0 = y;
            r = rand();
            if (clut == 0x4696)
                r &= 0x7C7E;
            else
                r &= 0x7E7F;
            *(u_short *)&((SPRT *)p)->u0 = r;
            ((SPRT *)p)->clut = clut;
            if (w < 0x20)
                ((SPRT *)p)->w = w;
            else
                ((SPRT *)p)->w = 0x20;
            if (h < 0x30)
                ((SPRT *)p)->h = h;
            else
                ((SPRT *)p)->h = 0x30;
            p += 5;
        }
    }
    return p;
}

u_long *drawScreenNoise(u_long *ot, u_long *buf, int a2)
{
    u_long *p;
    u_long *q;
    int m;

    if (a2 == 0)
        return buf;
    m = 1;
    if (a2 < 0) {
        m = 2;
        a2 = -a2;
    }
    p = buf + 4;
    buf[0] = ((u_long)p << 8 >> 8) | 0x03000000;
    buf[1] = (m << 5) | 0xE1000218;
    buf[2] = 0xE20C4318;
    buf[3] = 0;
    gte_ldrgbdir(0x66838383);
    gte_lddp(0x1000 - a2);
    q = appendNoiseSprites(p, 0x46D6, RENDER_ORIGIN_XY, RENDER_SIZE_WH);
    q[1] = 0xE1000220;
    q[0] = 0x03000000;
    q[2] = 0xE2000000;
    q[3] = 0;
    addPrims_lu(ot, buf, q);
    return q + 4;
}

u_long *drawScreenNoiseFade(u_long *ot, u_long *buf, s32 arg2)
{
    int n = arg2 >> 8;
    u_long *p;
    u_short *c;
    u_long *t;
    u_long *q;
    int i;

    if (n <= 0)
        return buf;
    t = buf + 15;
    p = buf + 2;
    buf[0] = ((u_long)p << 8 >> 8) | 0x01000000;
    buf[1] = 0xE6000000;
    buf[2] = ((u_long)t << 8 >> 8) | 0x0C000000;
    p[1] = 0xA0000000;
    p[2] = 0x010001D0;
    p[3] = 0x00010010;
    p[12] = 0x01000000;
    for (i = 0; i < 16; i++) {
        c = (u_short *)p + i;
        if (i >= 16 - n)
            c[8] = 0x8000;
        else
            c[8] = 0;
    }
    q = t + 4;
    t[0] = ((u_long)q << 8 >> 8) | 0x03000000;
    t[1] = 0xE1000238;
    t[2] = 0xE20C4318;
    t[3] = 0;
    gte_ldrgbdir(0x64838383);
    gte_mtc2z(8);
    t = appendNoiseSprites(q, 0x401D, RENDER_ORIGIN_XY, RENDER_SIZE_WH);
    t[1] = 0xE1000220;
    t[0] = 0x03000000;
    t[2] = 0xE2000000;
    t[3] = 0;
    addPrims_lu(ot, buf, t);
    return t + 4;
}

u_long *drawStreamNoiseRect(u_long *ot, u_long *buf, RECT *r, int dp)
{
    u_long *p;
    u_long *q;

    if (r->w <= 0 || r->h <= 0)
        return buf;
    p = buf + 4;
    buf[0] = ((u_long)p << 8 >> 8) | 0x03000000;
    buf[1] = 0xE1000218;
    buf[2] = 0xE20C6318;
    buf[3] = 0;
    gte_ldrgbdir(0x64838383);
    gte_lddp(dp);
    q = appendNoiseSprites(p, 0x4696, ((int *)r)[0], ((int *)r)[1]);
    q[1] = 0xE1000220;
    q[0] = 0x03000000;
    q[2] = 0xE2000000;
    q[3] = 0;
    addPrims_lu(ot, buf, q);
    return q + 4;
}

u_long *drawStageNoiseRect(u_long *ot, u_long *buf, RECT *r, int dp)
{
    u_long *p;
    u_long *q;

    if (r->w <= 0 || r->h <= 0)
        return buf;
    p = buf + 4;
    buf[0] = ((u_long)p << 8 >> 8) | 0x03000000;
    buf[1] = 0xE1000218;
    buf[2] = 0xE20C4318;
    buf[3] = 0;
    gte_ldrgbdir(0x64838383);
    gte_lddp(0x1000 - dp);
    q = appendNoiseSprites(p, 0x46D6, ((int *)r)[0], ((int *)r)[1]);
    q[1] = 0xE1000220;
    q[0] = 0x03000000;
    q[2] = 0xE2000000;
    q[3] = 0;
    addPrims_lu(ot, buf, q);
    return q + 4;
}

int drawGreenScreenNoise(int a0, int a1, int a2)
{
    u_long *buf = (u_long *)a1;
    u_long *p;
    u_long *q;
    int m;

    if (a2 == 0)
        return a1;
    m = 1;
    if (a2 < 0) {
        m = 2;
        a2 = -a2;
    }
    p = buf + 4;
    buf[0] = ((u_long)p << 8 >> 8) | 0x03000000;
    buf[1] = (m << 5) | 0xE1000218;
    buf[2] = 0xE20C4318;
    buf[3] = 0;
    gte_ldrgbdir(0x66008300);
    gte_lddp(0x1000 - a2);
    q = appendNoiseSprites(p, 0x46D6, RENDER_ORIGIN_XY, RENDER_SIZE_WH);
    q[1] = 0xE1000220;
    q[0] = 0x03000000;
    q[2] = 0xE2000000;
    q[3] = 0;
    addPrims_lu((u_long *)a0, buf, q);
    return (int)(q + 4);
}

void compressOrderingTableLinks(int *base, int n)
{
    int v1;
    int a3;
    int t0;
    int *p;

    v1 = (int)(((unsigned)base << 8) >> 8);
    a3 = 0;
    t0 = 1;
    if (t0 < n) {
        p = base + 1;
        do {
            if (*p == v1) {
                a3 += 4;
            } else {
                if (a3 >= 5) {
                    p[-1] = v1 - a3;
                }
                a3 = 0;
            }
            p++;
            t0++;
            v1 += 4;
        } while (t0 < n);
    }
    if (a3 != 0) {
        base[t0 - 1] = v1 - a3;
    }
}

void resetEffectPools(void)
{
    /* The International code retains the pool pointer across all three loops. */
#ifdef REGION_INTERNATIONAL
    StageEffects *pools = stageEffects;
#define POOLS pools
#else
#define POOLS stageEffects
#endif
    int i;

    for (i = 0; i < 3; i++) {
        POOLS->pointPool.activeMasks[i] = 0;
        POOLS->pointPool.movieFrameMasks[i] = 0;
    }
    for (i = 9; i >= 0; i--)
        POOLS->particleMasks[i] = 0;
    POOLS->callbackMask = 0;
    for (i = 31; i >= 0; i--)
        POOLS->callbacks[i].callback = 0;
    POOLS->burstMask = 0;
    POOLS->gun.tick = 0;
    POOLS->gun.command.packed = 0;
    POOLS->lineMasks = 0;
    POOLS->strike.active = 0;
#undef POOLS
}

void initStageEffects(void)
{
    s16 a0;
    u16 a1;

    initEffectNoise(stageEffects = allocResidentBytes(0x3B54));
    initStageFlareGeometry((char *)stageEffects + 0x5C8);
    copyEffectParams(&stageEffects->gun);
    resetEffectPools();

#ifdef REGION_INTERNATIONAL
    if (((u32)gameDisplayState->menuModeFlags & 0x10) == 0)
#else
    if (((u32)gameDisplayState->menuRecordBlock.menuModeFlags & 0x10) == 0)
#endif
        return;

    a0 = gameDisplayState->missionSlot;
    a1 = gameDisplayState->padInput[0].held;

#ifdef REGION_INTERNATIONAL
    if (a0 == 0x13 || a0 == 0x11 || a0 == 0x10)
#else
    if (a0 == 0xD || a0 == 0x2A || a0 == 0x38)
#endif
        return;

    if ((a1 & 0x1008) == 0x1008) {
#ifdef REGION_INTERNATIONAL
        if (a0 != 0x22 && a0 != -1 && a0 != 0x21 && a0 != 0x20) {
#else
        if (a0 != 0x20 && a0 != 0x2F && a0 != 0x35 && a0 != 0x37) {
#endif
            gameDisplayState->primaryWeaponId = 7;
            gameDisplayState->alternateWeaponId = 7;
            return;
        }
    }

    if ((a1 & 0x4008) == 0x4008) {
        gameDisplayState->primaryWeaponId = 0xA;
        gameDisplayState->alternateWeaponId = 0xA;
        return;
    }

    if ((a1 & 0x8008) == 0x8008) {
        gameDisplayState->primaryWeaponId = 5;
        gameDisplayState->alternateWeaponId = 5;
        return;
    }

    if ((a1 & 0x2008) == 0x2008) {
        gameDisplayState->alternateWeaponId = 9;
    }
}

void initEffectNoise(StageEffects *p)
{
    s32 i;
    s32 x, y, z;

    for (i = 0; i < 0x210; i++) {
        x = rand();
        if (rand() & 1)
            x = -x;
        p->noise[i] = x;
    }
    for (i = 0; i < 0x6A; i++) {
        x = ((rand() & 0x7FF) + (rand() & 0x7FF) + (rand() & 0x7FF) + (rand() & 0x7FF)) >> 2;
        y = ((rand() & 0x7FF) + (rand() & 0x7FF) + (rand() & 0x7FF) + (rand() & 0x7FF)) >> 2;
        z = ((rand() & 0x7FF) + (rand() & 0x7FF) + (rand() & 0x7FF) + (rand() & 0x7FF)) >> 2;
        p->packedNoise[i] = ((x - 0x400) & 0x7FF) | (((y - 0x400) & 0x7FE) << 10)
            | ((u32)(z - 0x400) << 21);
    }
}

void updateParticlePool(void *p, s32 n)
{
    s32 *mask = p;
    Unk800BCF90_1098 *base;
    Unk800BCF90_1098 *e;
    s32 *q;
    u32 m;
    s32 k;
    s32 j;
    s32 c;
    s32 vx, vy, vz;
    s32 f;
    s32 s;

    for (k = 0; k < n; mask++, k++) {
        m = *mask;
        base = (Unk800BCF90_1098 *)((s32 *)p + n);
        e = base + k * 32;
        j = 0;
        if (m == 0)
            continue;
        q = mask;
        for (; m != 0; j++, e++, m >>= 1) {
            if (!(m & 1))
                continue;
            c = (u16)e->age + 1;
            e->age = c;
            f = (s16)c;
            if (f >= e->lifetime) {
                *q &= ~(1u << j);
                continue;
            }
            f = (u16)e->motionFlagsOrBurstSize;
            if ((f & 0xFF) == 0)
                continue;
            vx = e->velocityXOrBurstPitch;
            vy = e->velocityYOrBurstYaw;
            vz = e->velocityZOrBurstKind;
            vx *= 256;
            vy *= 256;
            vz *= 256;
            e->x += vx;
            e->y += vy;
            e->z += vz;
            if ((f & 0x1F) == 0)
                continue;
            s = f & 7;
            if (s != 0) {
                vx -= vx >> s;
                vy -= vy >> s;
                vz -= vz >> s;
            }
            s = f & 0x18;
            if (s != 0) {
                if (s == 8)
                    vy += 0x8AA;
                else if (s == 0x10)
                    vy += 0x1A00;
                else
                    vy += 0x3400;
            }
            e->velocityXOrBurstPitch = vx >> 8;
            e->velocityYOrBurstYaw = vy >> 8;
            e->velocityZOrBurstKind = vz >> 8;
        }
    }
}

void trySpawnZeroGravityParticle(VECTOR *a, VECTOR *b)
{
    VECTOR *p;
    VECTOR *q;
    int baseY, deltaY, threshold, baseZ, deltaX, deltaZ;

    baseY = a->vy;
    deltaY = b->vy;
    threshold = ((baseY - missionParameters->altitudeOffset) >> 12) + (deltaY >> 10);
    if (threshold < 0)
        return;
    if (threshold < (rand() & 0xFFF))
        return;
    p = (VECTOR *)0x1F800000;
    q = (VECTOR *)0x1F800010;
    threshold = a->vx; /* FAKE(var): sharing the threshold keeps base x in s0 */
    baseZ = a->vz;
    deltaX = b->vx;
    deltaZ = b->vz;
    p->vy = baseY + deltaY;
    q->vy = deltaY;
    p->vx = threshold + deltaX * 2;
    p->vz = baseZ + deltaZ * 2;
    q->vx = deltaX;
    q->vz = deltaZ;
    if (stageScene->flags & 2)
        recordAndEmitPresetTrailParticle(p, q, 8);
    else
        emitPresetTrailParticle(p, q, 8);
}

extern AxisFilter *flightAxisFilter;

void tryEmitPlayerSpeedTrail(s32 missionSlot, s32 stageEntryId)
{
    s32 throttleLimit;
    s32 speedLimit;
    s32 preset;
    VECTOR *velocity;
    VECTOR *pos;
    s32 x, y, z;

#ifdef REGION_INTERNATIONAL
    if (missionSlot != 37) {
#else
    if (missionSlot != 58) {
#endif
checkEntry:
        if (stageEntryId != 25 && stageEntryId != 26)
            return;
        throttleLimit = 3072;
        speedLimit = 60;
    } else {
        throttleLimit = 1920;
        speedLimit = 30;
        preset = 5;
        goto ready; /* FAKE(goto): the special mission skips the entry-based preset. */
    }
    preset = stageEntryId - 19;
ready:
    /* FAKE(asm): take the guard label as an immediate so GCC 2.8.1 keeps
     * the ordinary case first. This emits no code or indirect jump. */
    __asm__ volatile("" : : "i"(&&checkEntry));
    if (flightAxisFilter->throttle < throttleLimit)
        return;
    velocity = &(*sceneObjectSlots)->velocity;
    x = velocity->vx;
    y = velocity->vy;
    z = velocity->vz;
    if (gteVectorLength(x >> 12, y >> 12, z >> 12) < speedLimit)
        return;
    pos = (VECTOR *)0x1F800000;
#ifdef REGION_INTERNATIONAL
    {
        VECTOR *src = &(*sceneObjectSlots)->position;
        s32 px = src->vx;
        s32 py = src->vy;
        s32 pz = src->vz;
        if ((u32)(stageEntryId - 25) >= 3) {
            px -= x - (x >> 2);
            py -= y - (y >> 2);
            pz -= z - (z >> 2);
        }
        pos->vx = px;
        pos->vy = py;
        pos->vz = pz;
    }
#else
    pos->vx = (*sceneObjectSlots)->position.vx;
    pos->vy = (*sceneObjectSlots)->position.vy;
    pos->vz = (*sceneObjectSlots)->position.vz;
    if ((u32)(stageEntryId - 25) >= 3) {
        pos->vx -= x - (x >> 2);
        pos->vy -= y - (y >> 2);
        pos->vz -= z - (z >> 2);
    }
#endif
    recordAndEmitPresetTrailParticle(pos, velocity, preset);
}

void updateStageEffects(void)
{
    Unk800BCE4C *e;
#ifdef REGION_INTERNATIONAL
    StageEffects *pools = stageEffects;
    enum { ZERO_GRAVITY_SLOT = 17 };
#define POOLS pools
#else
    enum { ZERO_GRAVITY_SLOT = 42 };
#define POOLS stageEffects
#endif

    if (stageScene->flags & 2) {
        e = *sceneObjectSlots;
        emitSpeedBasedSurfaceTrail(&e->position, (VECTOR *)&e->velocity, -missionParameters->altitudeOffset);
        if ((*sceneObjectSlots)->hitPoints > 0)
            tryEmitPlayerSpeedTrail(gameDisplayState->missionSlot, gameDisplayState->stageEntryId);
    }
    if (gameDisplayState->missionSlot == ZERO_GRAVITY_SLOT) {
        e = *sceneObjectSlots;
        if (e->hitPoints > 0)
            trySpawnZeroGravityParticle(&e->position, (VECTOR *)&e->velocity);
    }
    updateEffectCallbacks(&POOLS->callbackMask);
    updateParticlePool(&POOLS->pointPool, 3);
    updateParticlePool(POOLS->particleMasks, 10);
    ageActiveBursts(&POOLS->burstMask);
    stepGunEffect(&POOLS->gun);
    ageLineEffectMasks((u16 *)&POOLS->lineMasks);
    stepTerrainStrikeEffect(&POOLS->strike);
#undef POOLS
}

struct Unk8008BA8C_e;
struct Unk8008B310;
struct Unk800854B8;
struct Unk8008700C;

u_long *drawStageEffects(u_long *arg0, u_long *arg1)
{
    /* The scratchpad header the effect routines share: the ordering table,
     * the packet cursor, the viewer's position and angles. */
    typedef struct {
        u_long *orderingTable;
        u_long *packetCursor;
        s32 cameraX;
        s32 cameraY;
        s32 cameraZ;
        s16 cameraAngleX;
        s16 cameraAngleY;
        s16 cameraAngleZ;
        s16 projectionScale;
    } Scratch;

    extern void drawStageFlare(struct Unk8008BA8C_e *, s32, s32);
    extern void drawMirroredFlareFan(struct Unk8008B310 *, s32);
    extern void drawLayeredStageQuads(void);
    extern void drawActivePointEffects(struct Unk800854B8 *);
    extern void drawActiveParticles(struct Unk8008700C *);
    extern void drawActiveBursts(u32 *);
    Scratch *sp = (Scratch *)0x1F800000;
    StageScene *g = stageScene;
#ifdef REGION_INTERNATIONAL
    Unk800BCE54_28 *camera = g->activeCamera;
    GameDisplayState *display = gameDisplayState;
    StageEffects *effects = stageEffects;
    StageEnvironment *environment;
    s32 v, y, z;

    sp->orderingTable = arg0;
    sp->packetCursor = arg1;
    /* Group the camera loads before the scratchpad writes. The two
     * adjacent 16-bit angles travel together as one PSX word. */
    v = camera->positionX;
    y = camera->positionY;
    z = camera->positionZ;
    sp->cameraX = v;
    sp->cameraY = y;
    sp->cameraZ = z;
    v = *(u32 *)&camera->angleX;
    y = camera->angleZ;
    z = camera->projectionScale;
    *(u32 *)&sp->cameraAngleX = v;
    sp->cameraAngleZ = y;
    sp->projectionScale = z;
    if ((camera->mode & 0x870) || (display->flags & 0x20000000)) {
        effects->effectFlags |= 1;
    }
    environment = g->terrain.environment;
    v = *(s16 *)((char *)environment + 0x6C);
    if (v != 0) {
        drawStageFlare((struct Unk8008BA8C_e *)&effects->effectFlags, v, -missionParameters->altitudeOffset);
        v = *(s32 *)((char *)environment + 0x70);
        if (v != 0) {
            if (display->stageEntryId == 0x19 && camera->mode == 2) {
                effects->effectFlags |= 4;
            } else {
                drawMirroredFlareFan((struct Unk8008B310 *)&effects->effectFlags, v);
            }
        }
    }
#define FRAME_ENV environment
#define POOLS effects
#else
    s32 v;

    sp->orderingTable = arg0;
    sp->packetCursor = arg1;
    sp->cameraX = g->activeCamera->positionX;
    sp->cameraY = g->activeCamera->positionY;
    sp->cameraZ = g->activeCamera->positionZ;
    sp->cameraAngleX = g->activeCamera->angleX;
    sp->cameraAngleY = g->activeCamera->angleY;
    sp->cameraAngleZ = g->activeCamera->angleZ;
    sp->projectionScale = g->activeCamera->projectionScale;
    if ((g->activeCamera->mode & 0x870) || (gameDisplayState->flags & 0x20000000)) {
        stageEffects->effectFlags |= 1;
    }
    v = *(s16 *)((char *)stageScene->terrain.environment + 0x6C);
    if (v != 0) {
        s32 *e = &stageEffects->effectFlags;

        drawStageFlare((struct Unk8008BA8C_e *)e, v, -missionParameters->altitudeOffset);
        v = *(s32 *)((char *)stageScene->terrain.environment + 0x70);
        if (v != 0) {
            if (gameDisplayState->stageEntryId == 0x19 && stageScene->activeCamera->mode == 2) {
                *e |= 4;
            } else {
                drawMirroredFlareFan((struct Unk8008B310 *)e, v);
            }
        }
    }
#define FRAME_ENV stageScene->terrain.environment
#define POOLS stageEffects
#endif
    if (*(u8 *)((char *)FRAME_ENV + 0x6E) != 0) {
        drawLayeredStageQuads();
    }
    v = *(u8 *)((char *)FRAME_ENV + 0x6F);
    if (v > 0) {
        if (v < 6) {
            stageEffectDrawers[v - 1]();
        }
    }
#undef FRAME_ENV
    drawActivePointEffects((struct Unk800854B8 *)&POOLS->pointPool);
    drawActiveParticles((struct Unk8008700C *)POOLS->particleMasks);
    drawActiveBursts((u32 *)&POOLS->burstMask);
    drawGunFlash(&POOLS->gun);
    drawActiveLineEffects((u16 *)&POOLS->lineMasks);
#undef POOLS
#ifdef REGION_INTERNATIONAL
    if (camera->mode & 0x200) {
#else
    if (gameDisplayState->replayCycleMode != 0 || (stageScene->activeCamera->mode & 0x200)) {
#endif
        drawToggledScreenEffects((int *)sp);
    }
    return sp->packetCursor;
}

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
} Unk800854B8_pt;

/* drawActivePointEffects's input: a mask of live points for each group. */
typedef struct Unk800854B8 {
    u32 activeMasks[3];
    Unk800854B8_pt slots[3][0x20];
} Unk800854B8;

/* A projected point kept for the second pass. */
typedef struct {
    s32 xy;
    s16 otz;
    s16 size;
} Unk800854B8_out;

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
    Unk800854B8_out projectedPoints[1];
} Unk800854B8_1C;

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
} Unk800854B8_sp;

void drawActivePointEffects(Unk800854B8 *a0)
{
    Unk800854B8_sp *sp;
    Unk800854B8_1C *work;
    Unk800854B8_pt *pt;
    Unk800854B8_out *out;
    u32 mask;
    int n;
    int j;
    int bit;
    int a; /* FAKE(var): retail keeps a2 for the x offset, the shift, the screen x and y, the context word and the point's flags in turn; apart they take other registers */
    int b; /* FAKE(var): likewise a0: the y offset, the packed xy, the projection distance, the depth and the handler index */
    int c; /* FAKE(var): likewise a3: the z offset and the screen point */
    int size;
    int u;

    sp = (Unk800854B8_sp *)0x1F800000;
    work = (Unk800854B8_1C *)0x1F80001C;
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
} Unk8008700C_e;

/* The scratchpad header as drawParticleDotCluster reads it. */
typedef struct {
    u_long *orderingTable;
    u_long *packetCursor;
    s32 cameraX;
    s32 cameraY;
    s32 cameraZ;
    char pad14[6];
    u16 projectionScale;
} Unk80086A0C_sp;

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
} Unk80086A0C_w;

void buildScaledParticleRotation(SVECTOR *r, int scale, MATRIX *m);
void composeGteRotation(MATRIX *);

/* The three 11-bit fields of a packed word (the middle one shares bit 10). */
#define P_LO(a) (((a) << 21) >> 21)
#define P_MID(a) (((a) << 11) >> 21)
#define P_HI(a) ((a) >> 21)

void drawParticleShard(Unk8008700C_e *e, void *arg1, MATRIX *arg2)
{
    Unk80086A0C_sp *sp = (Unk80086A0C_sp *)arg1;
    Unk80086A0C_w *w = (Unk80086A0C_w *)arg2;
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

void drawParticleDotCluster(Unk8008700C_e *e, void *arg1, MATRIX *arg2)
{
    Unk80086A0C_sp *sp = (Unk80086A0C_sp *)arg1;
    Unk80086A0C_w *w = (Unk80086A0C_w *)arg2;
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
typedef struct Unk8008700C {
    u32 particleMasks[10];
    Unk8008700C_e particles[10][32];
} Unk8008700C;

void drawParticleShard(Unk8008700C_e *, void *, MATRIX *);
void drawParticleDotCluster(Unk8008700C_e *, void *, MATRIX *);

void drawActiveParticles(Unk8008700C *a0)
{
    MATRIX *m = (MATRIX *)0x1F80001C;
    void *sp = (void *)0x1F800000;
    int i;
    u32 mask;
    Unk8008700C_e *e;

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
} Unk80089F44_sp;

/* A halfword of a packet. */
#define PKT_H(p, n) (((s16 *)(p))[n])

void drawScreenBurstRing(BurstDrawRecord *e, BurstDrawWork *work)
{
    Unk80089F44_w *w = &work->first;
    Unk80089F44_sp *sp;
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

    sp = (Unk80089F44_sp *)0x1F800000;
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
} Unk8008A61C_sp;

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
    Unk8008A61C_w *w = &work->second;
    Unk8008A61C_sp *sp;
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

    sp = (Unk8008A61C_sp *)0x1F800000;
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
    Unk80089F44_sp *sp;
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

    sp = (Unk80089F44_sp *)0x1F800000;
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

/* Two words copied as one. */
typedef struct {
    s32 w[2];
} Unk8008B178_w2;

/* What initStageFlareGeometry fills: a direction, the four corners and a short direction. */
typedef struct {
    s32 effectFlags;
    s32 f4;
    Unk8008B178_w2 flareDirection;
    SVECTOR flareCorners[4];
    Unk8008B178_w2 f30;
} Unk8008B178;

void initStageFlareGeometry(void *arg0)
{
    Unk8008B178 *out = arg0;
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
    out->flareDirection = *(Unk8008B178_w2 *)sv;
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
    *(Unk8008B178_w2 *)o = *(Unk8008B178_w2 *)sv;
}

/* Two words copied as one. */
typedef struct {
    s32 f0;
    s32 f4;
} Unk8008B310_w;

/* drawMirroredFlareFan's argument: a position at +8. */
typedef struct Unk8008B310 {
    char pad0[8];
    Unk8008B310_w flareDirection;
} Unk8008B310;

/* A vector read as unsigned halves. */
typedef struct {
    u16 vx;
    u16 vy;
    u16 vz;
    u16 pad;
} Unk8008B310_v;

/* A screen point, also copied as one word. */
typedef union {
    s32 w;
    DVECTOR v;
} Unk8008B310_xy;

/* drawMirroredFlareFan's work area on the scratchpad. */
typedef struct {
    Unk8008B310_v v;
    Unk8008B310_xy centerXY;
    VECTOR fanScale;
    MATRIX fanTransform;
    s32 rimXY[17];
} Unk8008B310_1C;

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
} Unk8008B310_sp;

void drawMirroredFlareFan(Unk8008B310 *a0, s32 a1)
{
    Unk8008B310_sp *sp;
    Unk8008B310_1C *work;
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

    sp = (Unk8008B310_sp *)0x1F800000;
    d = sp->cameraY;
    if (d < (s32)0xF8800000)
        return;
    work = (Unk8008B310_1C *)((s32)sp | 0x1C);
    *(Unk8008B310_w *)&work->v = a0->flareDirection;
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
        *(Unk8008B310_xy *)&q[4] = work->centerXY;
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
} Unk8008BA8C_vec;

/* The record drawStageFlare draws: flags, a level, the centre and four corners. */
typedef struct Unk8008BA8C_e {
    s32 effectFlags;
    s32 gradientStrength;
    Unk8008BA8C_vec flareDirection;
    SVECTOR flareCorner0;
    SVECTOR flareCorner1;
    SVECTOR flareCorner2;
    SVECTOR flareCorner3;
} Unk8008BA8C_e;

/* The scratchpad work area of drawStageFlare at 0x1F80001C. */
typedef struct {
    Unk8008BA8C_vec flareDirection;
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
} Unk8008BA8C_w;

/* The scratchpad header as drawStageFlare reads it. */
typedef struct {
    u_long *orderingTable;
    u_long *packetCursor;
    s32 f8;
    s32 cameraY;
    char pad10[0xA];
    u16 projectionScale;
} Unk8008BA8C_sp;

void emitFlareLayers(Unk8008BA8C_w *P, Unk8008BA8C_sp *b)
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

#ifdef REGION_INTERNATIONAL
void drawStageFlare(Unk8008BA8C_e *e, s32 mode, s32 depth);
INCLUDE_ASM(RESIDENT_ASM "/game_8007F9E8", drawStageFlare);
#else
void drawStageFlare(Unk8008BA8C_e *e, s32 mode, s32 depth)
{
    Unk8008BA8C_w *w = (Unk8008BA8C_w *)0x1F80001C;
    Unk8008BA8C_sp *sp = (Unk8008BA8C_sp *)0x1F800000;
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
    s32 x2;
    s32 y2;
    s32 h;
    s32 tx;
    s32 ty;
    s32 neg;

    w->flareDirection = e->flareDirection;
    gte_ldv0(w);
    gte_rtps();
    p = sp->packetCursor;
    p[1] = 0x2E808080;
    p[3] = 0x4F162080;
    p[5] = 0x0039209F;
    ((s16 *)p)[14] = 0x3F80;
    ((s16 *)p)[18] = 0x3F9F;
    gte_cfc2_n(i, 31);
    if (i < 0)
        return;
    gte_stsxy((s32 *)0x1F800024);
    x = abs(w->centerX);
    if (x > 0xB0)
        return;
    y = abs(w->centerY);
    if (y > 0x88)
        return;
    if (mode & 0xFF00) {
        gte_ldv0(&e->flareCorner0);
        gte_ldv1(&e->flareCorner1);
        gte_ldv2(&e->flareCorner2);
        gte_rtpt();
        s = x + y;
        w->flareStrengthQ12 = ((0x138 - s) << 12) / 0x138;
        gte_stsxy3(&p[2], &p[4], &p[6]);
        gte_ldv0(&e->flareCorner3);
        gte_rtps();
        next = p + 10;
        x2 = w->centerX;
        y2 = w->centerY;
        p[0] = ((u_long)next << 8 >> 8) | 0x09000000;
        s = 0xD0 - (abs(x2) + abs(y2));
        gte_stsxy(&p[8]);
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
            gte_SetTransMatrix(&stageScene->viewMatrix);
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
        w->flareStrengthQ12 = ((0x138 - s) << 12) / 0x138;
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
            wh = 0x00F00140;
            tag = *sp->orderingTable | 0x03000000;
            t = sp->packetCursor;
            t[0] = tag;
            *sp->orderingTable = (u_long)t << 8 >> 8;
            t[1] = c | 0x62000000;
            ((s16 *)t)[4] = -0xA0;
            ((s16 *)t)[5] = -0x78;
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
#endif

/* The drawing context drawTrailSprites appends to. */
typedef struct {
    char pad0[4];
    u_long *packetCursor;
    char pad8[0x3F0];
    u_long *nearOt;
    s32 filterAddress;
} Unk8008C644_ctx;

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
} Unk8008C644;

void drawTrailSprites(Unk8008C644_ctx *a0, Unk8008C644 *a1);

/* A vector copied as two words. */
typedef union {
    SVECTOR s;
    s32 w[2];
} Unk8008C0A0_vec;

/* The trail emitter's settings: a count and flag word, a colour, a packed far
   colour, two records of four vectors, two pairs of vectors and a word. */
typedef struct {
    char pad0[0xC];
    s32 trailCountAndFlags;
    s32 trailColor;
    s32 trailFarColor;
    Unk8008C0A0_vec trailCorners[2][4];
    Unk8008C0A0_vec f58[2][2];
    s32 packedSpriteStartStep;
} Unk8008C0A0_set;

/* What the context's last word points at here. */
typedef struct {
    s32 packedZX;
    s16 f4;
    s16 throttle;
    char pad8[4];
    s32 trailHistory;
} Unk8008C0A0_src;

/* The trail as drawThrottleTrails fills it (Unk8008C644 for the drawing half). */
typedef struct {
    s32 trailCount;
    s32 framePhase;
    s32 packedYWeights;
    u32 spriteHistory;
    u32 trailSpriteBits;
    Unk8008C0A0_vec trailEndpoints[2];
    SVECTOR throttlePoint;
    Unk8008C0A0_vec rimVertices[2];
    char pad3C[8];
    s32 otOffset;
    s16 spreadX;
    s16 spreadY;
    s32 packedSpriteStartStep;
    s32 freezeHistory;
    char pad54[0xC];
} Unk8008C0A0_10;

typedef struct {
    char pad0[4];
    u_long *packetCursor;
    char pad8[4];
    s32 depthShift;
    Unk8008C0A0_10 trailWork;
    char pad70[0x3F6 - 0x70];
    s16 depthBias;
    u_long *nearOt;
    Unk8008C0A0_src *filter;
} Unk8008C0A0_ctx;

/* The settings behind displayScene, as this function reads them. */
#define TRAIL_SET ((Unk8008C0A0_set *)displayScene->secondary.effects)

void drawThrottleTrails(void *work)
{
    Unk8008C0A0_10 *t;
    Unk8008C0A0_src *src;
    Unk8008C0A0_vec *r;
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
    src = ((Unk8008C0A0_ctx *)work)->filter;
    ((Unk8008C0A0_ctx *)work)->trailWork.trailCount = n;
    dp = src->throttle;
    t = &((Unk8008C0A0_ctx *)work)->trailWork;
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
    v = ((Unk8008C0A0_ctx *)work)->filter->trailHistory;
    t->spriteHistory = v;
    if (t->freezeHistory == 0)
        t->spriteHistory = v << 2;
    t->packedSpriteStartStep = TRAIL_SET->packedSpriteStartStep;
    for (i = 0; i < n; i++) {
        r = (Unk8008C0A0_vec *)((char *)TRAIL_SET + (i * 16 + 0x58));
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
        p = ((Unk8008C0A0_ctx *)work)->packetCursor;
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
        w >>= ((Unk8008C0A0_ctx *)work)->depthShift + 10;
        w = w + (4 - ((Unk8008C0A0_ctx *)work)->depthBias);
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
        ot = (u_long *)(w * 4 + (s32)((Unk8008C0A0_ctx *)work)->nearOt);
        first = ((Unk8008C0A0_ctx *)work)->packetCursor;
        addPrims_l(ot, first, q, tmp);
        ((Unk8008C0A0_ctx *)work)->packetCursor = p + 18;
        if (t->trailSpriteBits != 0)
            drawTrailSprites((Unk8008C644_ctx *)work, (Unk8008C644 *)t);
        t->framePhase += 0x20;
    }
    if (t->freezeHistory == 0)
        ((Unk8008C0A0_ctx *)work)->filter->trailHistory = t->spriteHistory;
}

void drawTrailSprites(Unk8008C644_ctx *a0, Unk8008C644 *a1)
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
} Unk8008C9D4_pt;

/* drawMaskedPartFan's work area. */
typedef struct {
    MATRIX f0;
    MATRIX fanTransform;
    s32 fanScaleWords[12];
    Unk8008C9D4_pt fanPoints[18];
} Unk8008C9D4_10;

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
} Unk8008C9D4;

void drawMaskedPartFan(void *work)
{
    Unk8008C9D4 *a0 = work;
    Unk8008C9D4_10 *w;
    SVECTOR *v;
    s16 *z;
    SVECTOR *u;
    s16 *tbl;
    s16 *a;
    s16 *b;
    MATRIX *m;
    Unk8008C9D4_pt *e;
    Unk8008C9D4_pt *n;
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
    w = (Unk8008C9D4_10 *)&a0->savedTransform;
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
} Unk8008D140_10;

typedef struct {
    u_long *orderingTable;
    POLY_FT4 *packetCursor;
    char pad8[4];
    s32 lodShift;
    Unk8008D140_10 scratch;
} Unk8008D140;


int prepareRotorTransform(Unk8008D140_10 *, s32, int);
void emitRotorBlades(Unk8008D140 *, Unk8008D140_10 *, int, int);

int prepareRotorTransform(Unk8008D140_10 *p, s32 sh, int h)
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

void emitRotorBlades(Unk8008D140 *a0, Unk8008D140_10 *a1, int n, int ang)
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
    Unk8008D140 *a0 = work;
    Unk8008D140_10 *m = &a0->scratch;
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
    Unk8008D140 *a0 = work;
    Unk8008D140_10 *m = &a0->scratch;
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
    Unk8008D140 *a0 = work;
    Unk8008D140_10 *m = &a0->scratch;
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
    xy = (s16 *)&((Unk8008D140 *)work)->scratch;
    p = ((Unk8008D140 *)work)->packetCursor;
    gte_rtps_b();
    *(u32 *)&p->r0 = 0x2E838383;
    *(u32 *)&p->u0 = 0x46562020;
    *(u32 *)&p->u1 = 0x37203F;
    *(u16 *)&p->u2 = 0x3F20;
    *(u16 *)&p->u3 = 0x3F3F;
    gte_stsxy(xy);
    gte_mfc2(sz, 19);
    gte_cfc2(h, 26);
    sz >>= ((Unk8008D140 *)work)->lodShift;
    if ((u32)(sz - 0x1F) < 0x77D9) {
        w = (h << 3) / sz;
        if (w < 3)
            w = 3;
        sz >>= 3;
        p->tag = ((Unk8008D140 *)work)->orderingTable[sz] | 0x09000000;
        ((Unk8008D140 *)work)->orderingTable[sz] = (u_long)p << 8 >> 8;
        ((Unk8008D140 *)work)->packetCursor = p + 1;
        half = w >> 1;
        *(s16 *)&((Unk8008D140 *)work)->scratch -= half;
        xy[1] -= half;
        p->x0 = *(s16 *)&((Unk8008D140 *)work)->scratch;
        p->y0 = xy[1];
        p->x1 = *(s16 *)&((Unk8008D140 *)work)->scratch + w;
        p->y1 = xy[1];
        p->x2 = *(s16 *)&((Unk8008D140 *)work)->scratch;
        p->y2 = xy[1] + w;
        p->x3 = *(s16 *)&((Unk8008D140 *)work)->scratch + w;
        p->y3 = xy[1] + w;
    }
}

/* One packet of drawMissileStarburst: two gouraud quads behind one tag. */
typedef struct {
    u_long rgb;
    s16 x;
    s16 y;
} Unk8008D678_v;

typedef struct {
    u_long tag;
    Unk8008D678_v v[8];
} Unk8008D678_prim;

/* How drawMissileStarburst uses the work area: the screen point, the size and two colours. */
typedef struct {
    char pad0[8];
    DVECTOR centerXY;
    char padC[0xC];
    s32 burstSize;
    s32 baseColor;
    s32 depthCuedColor;
} Unk8008D678_10;

void drawMissileStarburst(void *work)
{
    Unk8008D140 *a0 = work;
    Unk8008D678_10 *w;
    Unk8008D678_prim *p;
    Unk8008D678_prim *q;
    Unk8008D678_prim *r;
    int c;
    int i;
    int size;
    int xy;
    Unk8008D678_prim *last;
    u_long *ot;

    c = 0xC04343;
    gte_ldfc0();
    gte_ldrgbdir(c);
    gte_lddp(0x45E);
    w = (Unk8008D678_10 *)&a0->scratch;
    p = (Unk8008D678_prim *)a0->packetCursor;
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

/* Scratchpad header shared by the stage effect drawers. */
typedef struct {
    u_long *orderingTable;
    POLY_FT4 *packetCursor;
    s32 cameraX;
    s32 cameraY;
    s32 cameraZ;
} Unk8008F1B8_sp;

/* drawLayeredStageQuads's work area on the scratchpad. */
typedef struct {
    SVECTOR v[4];
    char pad20[8];
    s32 color;
    s32 baseColor;
    s32 count[2];
    s32 height[2];
    s32 step[2];
    char pad48[0x10];
    POLY_FT4 nearUV;
} Unk8008D9F4_1C;

/* Draw two layers of depth-cued textured quads from the packed noise coordinates. */
#ifdef REGION_INTERNATIONAL
void drawLayeredStageQuads(void);
INCLUDE_ASM(RESIDENT_ASM "/game_8007F9E8", drawLayeredStageQuads);
#else
void drawLayeredStageQuads(void)
{
    Unk8008D9F4_1C *work;
    Unk8008D9F4_1C *wj;
    Unk8008D9F4_1C *wk;
    Unk8008F1B8_sp *sp;
    POLY_FT4 *p;
    s32 *src;

    int a;
    int b;
    int i;
    /* FAKE(var): reuse the shifted coordinates for the UV addresses to keep both base copies. */
    int d;
    int c;
    int y;
    int ny;
    int code;
    int tpage;
    int j;
    int bx;
    int bz;
    int m;
    int flag;
    int cz; /* FAKE(var): the table base and camera Z share a1. */

    work = (Unk8008D9F4_1C *)0x1F80001C;
    i = 0;
    sp = (Unk8008F1B8_sp *)0x1F800000;
    p = sp->packetCursor;
    y = sp->cameraY >> 12;
    ny = -y;
    cz = (s32)stageScene->effectSettings + 8;
    do {
        s32 k;
        Unk8008D9F4_1C *q;
        s32 n; /* FAKE(var): finish extracting the count before loading the height. */

        k = i << 2;
        q = (Unk8008D9F4_1C *)(k + cz);
        /* FAKE(expr): keep the word load and shifts instead of a separate byte load. */
        a = *(volatile s32 *)q;
        n = (u32)a << 8;
        b = (u32)n >> 24;
        n = *(s16 *)q;
        q = (Unk8008D9F4_1C *)((char *)work + k);
        k = i + 1;
        q->height[0] = (ny + n) >> k;

        if (b > 0x80)
            b = 0x80;
        i = k;
        q->step[0] = -((u32)a >> 25);
        q->count[0] = b;
    } while (i < 2);
    a = ((s32 *)cz)[3];
    work->baseColor = ((u32)a << 8 >> 8) | 0x2E000000;
    code = 0x39;
    if (a >> 24)
        code = 0x59;
    gte_ldfc0();
    j = 0;
    tpage = code << 16;
    wj = work;
    for (; j < 2; j++, wj = (Unk8008D9F4_1C *)((char *)wj + 4)) {
        {
            s32 cx;

            cx = sp->cameraX;
            cz = sp->cameraZ;
            c = cx >> 13;
            bx = c;
            d = cz >> 13;
            bz = d;
            if (j == 0) {
                bx = c + (cx >> 15);
                bz = d + (cz >> 15);
            }
        }
        y = wj->height[0];
        b = work->baseColor;
        a = y >> 2;
        if (a >= 0x1000)
            continue;
        if (a > 0) {
            gte_ldrgbdir(b);
            gte_lddp(a);
            gte_dpcs();
            gte_mfc2_n(b, 22);
        }
        if (((u32)b << 8) == 0)
            continue;
        gte_ldrgbdir(b);
        work->color = b;
        i = wj->count[0];
        src = (s32 *)stageEffects;
        if (i <= 0)
            continue;
        wk = wj;
        do {
            a = *src;
            work->v[0].vy = y;
            b = a >> 16;
            work->v[0].vx = ((a - bx) & 0x7FFF) - 0x4000;
            work->v[0].vz = ((b - bz) & 0x7FFF) - 0x4000;
            gte_ldv0(work);
            a = ((i & 7) << 4) + 0x26A;
            gte_rtps_b();
            b = *(s32 *)&work->v[0].vz;
            if (i & 1)
                a = -a;
            a += b;
            m = ((i & 0xF) << 4) + 0x555;
            *(s32 *)&work->v[3].vz = a;
            *(s32 *)&work->v[2].vz = a;
            a = *(s32 *)&work->v[0].vx;
            *(s32 *)&work->v[1].vz = b;
            b = a + m;
            *(s32 *)&work->v[2].vx = a;
            *(s32 *)&work->v[3].vx = b;
            *(s32 *)&work->v[1].vx = b;
            gte_cfc2_n(flag, 31);
            if (flag < 0)
                goto next_n; /* FAKE(goto): skip the packet and advance to the next point. */
            gte_mfc2_n(a, 14);
            if (abs((s16)a) >= 0xF1)
                goto next_n;
            if (abs(a >> 16) >= RENDER_CENTER_Y + 81)
                goto next_n;
            gte_lwc2o(work, 0, 8);
            gte_lwc2o(work, 1, 0xC);
            gte_lwc2o(work, 2, 0x10);
            gte_lwc2o(work, 3, 0x14);
            gte_lwc2o(work, 4, 0x18);
            gte_lwc2o(work, 5, 0x1C);
            *(s32 *)&p->x0 = a;
            a = j << 6;
            gte_rtpt_b();
            a += 0x4DD6;
            if (y > 0)
                a += 0x80;
            {
                s32 u = i & 3;
                s32 uv0, right, uv2, clut, uv3, nearUV0, nearRight;

                b = u << 5;
                uv0 = b | 0x2000;
                right = b + 0x1F;
                uv2 = b | 0x2F00;
                b = u << 6;
                clut = a << 16;
                c = (s32)&p->u0;
                d = (s32)&p->u1;
                *(u_long *)c = clut | uv0;
                {
                    u32 uv1 = right | 0x2000;

                    *(u_long *)d = tpage | uv1;
                }
                uv3 = right | 0x2F00;
                nearUV0 = clut | b;
                *(u16 *)&p->u2 = uv2;
                *(u16 *)&p->u3 = uv3;
                *(u_long *)&work->nearUV.u0 = nearUV0;
                nearRight = b + 0x3F;
                *(u_long *)&work->nearUV.u1 = tpage | nearRight;
                *(u16 *)&work->nearUV.u2 = b | 0x1F00;
                *(u16 *)&work->nearUV.u3 = nearRight | 0x1F00;
            }
            gte_cfc2_n(flag, 31);
            if (flag < 0)
                goto next_n;
            gte_avsz4_b();
            b = 0x09000000;
            if (code == 0x59) {
                b = 0x0A000000;
                ((u_long *)p)[10] = 0xE1000220;
            }
            gte_mfc2_n(a, 7);
            if (a >= 0x22D) {
                *(u_long *)&p->r0 = work->color;
                if (a >= 0xFFF)
                    a = 0xFFE;
            } else {
                if (a < 0x12C)
                    goto next_n;
                gte_lddp((0x22C - a) << 4);
                gte_dpcs();
                gte_swc2o(p, 22, 4);
            }
            {
                s32 o = a << 2;

                *(u_long *)p = *(u_long *)(o + (s32)sp->orderingTable) | b;
                *(u_long *)(o + (s32)sp->orderingTable) = (u_long)p << 8 >> 8;
            }
            if (a < 0x600) {
                a = *(u_long *)&work->nearUV.u0;
                b = *(u_long *)&work->nearUV.u1;
                *(u_long *)&p->u0 = a;
                *(u_long *)&p->u1 = b;
                a = *(s32 *)&work->nearUV.u2;
                b = *(s32 *)&work->nearUV.u3;
                *(u32 *)&p->u2 = a;
                *(u32 *)&p->u3 = b;
            }
            gte_swc2o(p, 12, 0x10);
            gte_swc2o(p, 13, 0x18);
            gte_swc2o(p, 14, 0x20);
            p++;
            if (code == 0x59)
                p = (POLY_FT4 *)((u_long *)p + 1);
        next_n:
            i--;
            src++;
            y += wk->step[0];
        } while (i > 0);
    }
    sp->packetCursor = p;
}
#endif

/* A segment for setSegmentQuadVertices: its direction, the two ends and the half width at each. */
typedef struct {
    SVECTOR segmentDirection;
    u16 startX;
    u16 startY;
    u16 endX;
    u16 endY;
    s32 startHalfWidth;
    s32 endHalfWidth;
} Unk8008DE18;

void setSegmentQuadVertices(POLY_FT4 *p, s32 *arg1)
{
    Unk8008DE18 *s = (Unk8008DE18 *)arg1;
    int n;
    int a1, b1, x1;
    int a2, b2, x2;
    int a3, b3, x3;
    int a4, b4, x4, y4;

    s->segmentDirection.vx = s->endX - s->startX;
    s->segmentDirection.vy = s->endY - s->startY;
    s->segmentDirection.vz = 0;
    if (*(s32 *)&s->segmentDirection != 0)
        VectorNormalSS(&s->segmentDirection, &s->segmentDirection);
    else
        s->segmentDirection.vx = 0x1000;
    n = s->startHalfWidth;
    if (n != 0) {
        gte_mtc2(n, 8);
        gte_mtc2(s->startX, 25);
        gte_mtc2(s->startY, 26);
        a1 = s->segmentDirection.vx;
        b1 = s->segmentDirection.vy;
        x1 = -a1 - b1;
        gte_mtc2(x1, 9);
        a1 -= b1;
        gte_mtc2(a1, 10);
        gte_gpl12();
        gte_mfc2_n(n, 25);
        p->x0 = n;
        gte_mfc2_n(n, 26);
        p->y0 = n;
        gte_mtc2(s->startX, 25);
        gte_mtc2(s->startY, 26);
        a2 = -s->segmentDirection.vx;
        b2 = s->segmentDirection.vy;
        x2 = a2 + b2;
        gte_mtc2(x2, 9);
        a2 -= b2;
        gte_mtc2(a2, 10);
        gte_gpl12();
        gte_mfc2_n(n, 25);
        p->x1 = n;
        gte_mfc2(n, 26);
        p->y1 = n;
    } else {
        *(s32 *)&p->x0 = *(s32 *)&p->x1 = *(s32 *)&s->startX;
    }
    n = s->endHalfWidth;
    if (n != 0) {
        gte_mtc2(n, 8);
        gte_mtc2(s->endX, 25);
        gte_mtc2(s->endY, 26);
        a3 = s->segmentDirection.vx;
        b3 = s->segmentDirection.vy;
        x3 = a3 - b3;
        gte_mtc2(x3, 9);
        a3 += b3;
        gte_mtc2(a3, 10);
        gte_gpl12();
        gte_mfc2_n(n, 25);
        p->x2 = n;
        gte_mfc2_n(n, 26);
        p->y2 = n;
        gte_mtc2(s->endX, 25);
        gte_mtc2(s->endY, 26);
        a4 = s->segmentDirection.vx;
        b4 = s->segmentDirection.vy;
        x4 = a4 + b4;
        gte_mtc2(x4, 9);
        y4 = b4 - a4;
        gte_mtc2(y4, 10);
        gte_gpl12();
        gte_mfc2_n(n, 25);
        p->x3 = n;
        gte_mfc2(n, 26);
        p->y3 = n;
    } else {
        *(s32 *)&p->x2 = *(s32 *)&p->x3 = *(s32 *)&s->endX;
    }
}

/* The scratchpad header as drawCameraMotionStreaks reads it. */
typedef struct {
    u_long *orderingTable;
    u_long *packetCursor;
    s32 cameraX;
    s32 cameraY;
    s32 cameraZ;
    char pad14[6];
    u16 projectionScale;
} Unk8008E038_sp;

/* drawCameraMotionStreaks's work area: the target, a scattered point, the two ends
   made from them and the segment setSegmentQuadVertices draws. */
typedef struct {
    SVECTOR scaledCameraDelta;
    SVECTOR midpoint;
    SVECTOR segmentStart;
    SVECTOR segmentEnd;
    Unk8008DE18 screenSegment;
} Unk8008E038_1C;

void drawCameraMotionStreaks(void)
{
    Unk8008E038_1C *work;
    Unk8008E038_sp *sp;
    u_long *p;
    u_long *first;
    u_long *last;
    u_long *ot;
    u16 *src;
    s32 x;
    s32 y;
    s32 z;
    s32 d; /* FAKE(var): the distance sum, the depth cue and the texture column share one variable (a1) */
    s32 col;
    s32 w;
    s32 t;
    s32 i; /* FAKE(var): the fade factor and the loop counter share one variable (s2) */
    s32 v;
    s32 flag;

    work = (Unk8008E038_1C *)0x1F80001C;
    sp = (Unk8008E038_sp *)0x1F800000;
    x = stageScene->activeCamera->delta.pos.vx;
    y = stageScene->activeCamera->delta.pos.vy;
    z = stageScene->activeCamera->delta.pos.vz;
    x >>= 7;
    y >>= 7;
    z >>= 7;
    d = abs(x) + abs(y) + abs(z);
    work->scaledCameraDelta.vx = x;
    work->scaledCameraDelta.vy = y;
    work->scaledCameraDelta.vz = z;
    if (d < 0x200 || d > 0x3000)
        return;
    col = 0x2E0F0F0F;
    gte_ldfc0();
    gte_ldrgbdir(col);
    i = (0x800 - d) << 2;
    if (i > 0) {
        gte_lddp(i);
        gte_dpcs();
        gte_mfc2_n(col, 22);
        gte_ldrgbdir(col);
    }
    gte_SetRotMatrix(&stageScene->cameraMatrix);
    gte_mtc2z(0);
    gte_mtc2(0x1000, 1);
    p = sp->packetCursor;
    src = (u16 *)stageEffects;
    gte_rtv0_b();
    x = -(sp->cameraX >> 9);
    y = -(sp->cameraY >> 9);
    z = -(sp->cameraZ >> 9);
    w = (s16)sp->projectionScale * 140;
    gte_mfc2_n(t, 25);
    x -= t;
    gte_mfc2_n(t, 26);
    y -= t;
    gte_mfc2_n(t, 27);
    z -= t;
    gte_SetRotMatrix(&stageScene->viewMatrix);
    gte_ctc2(0x1000, 7);
    d = (d - 0x800) >> 8;
    if (d < 0)
        d = 0;
    else if (d > 10)
        d = 10;
    d = 0xA0 - d;
    gte_ctc2(d, 26);
    for (i = 0; i < 16; i++, src += 4) {
        work->midpoint.vx = ((src[0] + x) & 0x3FFF) - 0x2000;
        work->midpoint.vy = ((src[1] + y) & 0x3FFF) - 0x2000;
        work->midpoint.vz = ((src[2] + z) & 0x3FFF) - 0x2000;
        gte_ldv0(&work->midpoint);
        work->segmentStart.vx = work->midpoint.vx - work->scaledCameraDelta.vx;
        work->segmentStart.vy = work->midpoint.vy - work->scaledCameraDelta.vy;
        work->segmentStart.vz = work->midpoint.vz - work->scaledCameraDelta.vz;
        work->segmentEnd.vx = work->midpoint.vx + work->scaledCameraDelta.vx;
        work->segmentEnd.vy = work->midpoint.vy + work->scaledCameraDelta.vy;
        work->segmentEnd.vz = work->midpoint.vz + work->scaledCameraDelta.vz;
        gte_ldv1(&work->segmentStart);
        gte_ldv2(&work->segmentEnd);
        p[0] = ((u_long)(p + 10) << 8 >> 8) | 0x09000000;
        gte_rtpt_b();
        d = (i << 1) & 0xE0;
        p[3] = d | 0x40D6C000;
        v = d + 0x3F;
        p[5] = v | 0x37C000;
        *(s16 *)&p[7] = d | 0xFF00;
        *(s16 *)&p[9] = v | 0xFF00;
        gte_cfc2_n(flag, 31);
        if (flag < 0)
            continue;
        gte_swc2o(work, 13, 0x28);
        if (abs((s16)work->screenSegment.startX) >= 0xF1)
            continue;
        if (abs((s16)work->screenSegment.startY) >= RENDER_CENTER_Y + 81)
            continue;
        p[1] = col;
        gte_swc2o(work, 14, 0x2C);
        gte_mfc2_n(t, 18);
        if (t != 0)
            work->screenSegment.startHalfWidth = w / t;
        else
            work->screenSegment.startHalfWidth = 0;
        gte_mfc2_n(t, 19);
        if (t != 0)
            work->screenSegment.endHalfWidth = w / t;
        else
            work->screenSegment.endHalfWidth = 0;
        setSegmentQuadVertices((POLY_FT4 *)p, (s32 *)&work->screenSegment);
        p += 10;
    }
    first = sp->packetCursor;
    last = p - 10;
    if (first != p) {
        ot = sp->orderingTable + 0x1C;
        addPrims_lu(ot, first, last);
        sp->packetCursor = p;
    }
    gte_ctc2(sp->projectionScale, 26);
    gte_ctc2z(7);
}

/* The scratchpad as drawTintedStageStreaks and drawFallingStageStreaks use it. */
typedef struct {
    u_long *orderingTable;
    u_long *packetCursor;
    s32 cameraX;
    s32 cameraY;
    s32 cameraZ;
    u16 cameraAngleX;
    u16 cameraAngleY;
    u16 cameraAngleZ;
} Unk8008E4F8_sp;

/* Their work area on the scratchpad: the saved rotation, three points and a second matrix. */
typedef struct {
    MATRIX f0;
    SVECTOR point0;
    SVECTOR point1;
    SVECTOR point2;
    char pad38[8];
    MATRIX previousViewRotation;
    char pad60[0x14];
    s32 streakPacketCount;
} Unk8008E4F8_1C;

/* One point of the field: the base position plus three bytes of a random word, wrapped to +-0x1000. */
#define SCATTER(v) \
    { \
        int a_; \
        int b_; \
        a_ = x + r; \
        r >>= 8; \
        b_ = y + r; \
        r >>= 8; \
        (v).vx = (a_ & 0x1FFF) - 0x1000; \
        (v).vy = (b_ & 0x1FFF) - 0x1000; \
        (v).vz = ((z + r) & 0x1FFF) - 0x1000; \
    }

void drawTintedStageStreaks(void)
{
    Unk8008E4F8_1C *work;
    Unk8008E4F8_sp *sp;
    MATRIX *m;
    u_long *q;
    u_long *next;
    u_long *first;
    u_long *last;
    u_long *ot;
    u_long *p;
    s32 *src;
    int x;
    int y;
    int z;
    int n; /* FAKE(var): the fade factor, the shaded colour and both loop counters share one variable (t1) */
    int t;
    int r; /* FAKE(var): the camera height, the first fade, the random word and the depth share one variable (a0) */
    int d;
    int j;

    work = (Unk8008E4F8_1C *)0x1F80001C;
    sp = (Unk8008E4F8_sp *)0x1F800000;
    gte_ReadRotMatrix(work);
    gte_SetRotMatrix(&stageScene->cameraMatrix);
    gte_mtc2z(0);
    gte_mtc2(0x2000, 1);
    x = -sp->cameraX >> 10;
    gte_rtv0_b();
    r = sp->cameraY;
    y = -r >> 10;
    z = -sp->cameraZ >> 10;
    r += missionParameters->altitudeOffset;
    n = r >> 14;
    if (n < 0) {
        n = 0;
    } else if (n > 0x1000) {
        n = 0x1000;
    }
    gte_mfc2_n(t, 25);
    x -= t;
    gte_mfc2_n(t, 26);
    y -= t;
    gte_mfc2_n(t, 27);
    z -= t;
    gte_SetRotMatrix(work);
    gte_ctc2(0x2000, 7);
    if (n > 0) {
        gte_ctc2(0x30, 21);
        gte_ctc2z(22);
        gte_ctc2z(23);
        gte_ldrgbdir(0x6203135F);
        r = 0x1080 - n * 2;
        if (r < 0) {
            r = 0;
        }
        gte_lddp(r);
        p = sp->packetCursor;
        sp->packetCursor = p + 4;
        gte_dpcs_b();
        p[0] = sp->orderingTable[1] | 0x03000000;
        sp->orderingTable[1] = (u_long)p << 8 >> 8;
        p[2] = RENDER_ORIGIN_XY;
        p[3] = RENDER_SIZE_WH;
        gte_swc2o(p, 22, 4);
    }
    gte_ldrgbdir(0x52534333);
    gte_ctc2(0xC30, 21);
    gte_ctc2(0xB30, 22);
    gte_ctc2(0x1F0, 23);
    gte_lddp(n);
    q = sp->packetCursor;
    src = (s32 *)stageEffects;
    gte_dpcs_b();
    work->point0.vx = (x & 0x1FFF) - 0x1000;
    work->point0.vy = (y & 0x1FFF) - 0x1000;
    work->point0.vz = (z & 0x1FFF) - 0x1000;
    gte_mfc2(n, 22);
    gte_ldfc123(0x30);
    gte_ldrgbdir(n);
    for (n = 0; n < 0x40; n++, q += 13) {
        for (j = 0; j < 0xC; j += 4) {
            gte_lwc2o(work, 0, 0x20);
            gte_lwc2o(work, 1, 0x24);
            r = *src++;
            gte_rtps_b();
            SCATTER(work->point0);
            gte_mfc2(r, 19);
            gte_mfc2(q[j + 2], 14);
            d = r - 0x2000;
            if (d < 0) {
                d = 0x2000 - r;
            }
            r = d;
            if (r > 0x1000) {
                r = 0x1000;
            }
            gte_lddp(r);
            gte_dpcs();
            q[j + 3] = 0x30303;
            gte_mfc2_n(q[j + 1], 22);
        }
    }
    work->point0.vx = sp->cameraAngleX - (u16)stageScene->activeCamera->delta.rot.vx;
    work->point0.vy = sp->cameraAngleY - (u16)stageScene->activeCamera->delta.rot.vy;
    work->point0.vz = sp->cameraAngleZ - (u16)stageScene->activeCamera->delta.rot.vz;
    m = &work->previousViewRotation;
    buildTransposedYxzRotationQ12(&work->point0, m);
    gte_SetRotMatrix(m);
    work->point0.vx = stageScene->activeCamera->delta.pos.vx >> 9;
    work->point0.vy = stageScene->activeCamera->delta.pos.vy >> 9;
    work->point0.vz = stageScene->activeCamera->delta.pos.vz >> 9;
    gte_lwc2o(work, 0, 0x20);
    gte_lwc2o(work, 1, 0x24);
    gte_rtv0();
    gte_mfc2_n(t, 25);
    gte_ctc2(t, 5);
    gte_mfc2_n(t, 26);
    gte_ctc2(t, 6);
    gte_mfc2_n(t, 27);
    gte_ctc2(t + 0x2000, 7);
    n = 0;
    q = sp->packetCursor;
    work->point0.vx = (x & 0x1FFF) - 0x1000;
    work->point0.vy = (y & 0x1FFF) - 0x1000;
    work->point0.vz = (z & 0x1FFF) - 0x1000;
    src = (s32 *)stageEffects;
    r = *src++;
    SCATTER(work->point1);
    r = *src++;
    SCATTER(work->point2);
    for (; n < 0x40; n++) {
        gte_lwc2o(work, 0, 0x20);
        gte_lwc2o(work, 1, 0x24);
        gte_lwc2o(work, 2, 0x28);
        gte_lwc2o(work, 3, 0x2C);
        gte_lwc2o(work, 4, 0x30);
        gte_lwc2o(work, 5, 0x34);
        r = *src++;
        gte_rtpt_b();
        SCATTER(work->point0);
        r = *src++;
        SCATTER(work->point1);
        r = *src++;
        SCATTER(work->point2);
        next = q + 13;
        *q = ((u_long)next << 8 >> 8) | 0x0C000000;
        gte_swc2o(q, 12, 0x10);
        gte_swc2o(q, 13, 0x20);
        gte_swc2o(q, 14, 0x30);
        q = next;
    }
    first = sp->packetCursor;
    if (first != q) {
        last = q - 13;
        ot = sp->orderingTable + 0xFFE;
        addPrims_lu(ot, first, last);
        sp->packetCursor = q;
    }
    gte_SetRotMatrix(work);
    gte_ctc2z(5);
    gte_ctc2z(6);
    gte_ctc2z(7);
}

/* How drawFallingStageStreaks reads stageScene->effectSettings. */
typedef struct {
    char pad0[0xC];
    s32 packedHeightFade;
    char pad10[0xC];
    s32 packedCountAndFade;
} Unk8008EB58_268;

void drawFallingStageStreaks(void)
{
    Unk8008E4F8_1C *work;
    Unk8008E4F8_sp *sp;
    Unk8008EB58_268 *s;
    MATRIX *m;
    u_long *q;
    u_long *next;
    u_long *last;
    u_long *first;
    u_long *ot;
    s32 *src;
    int x; /* FAKE(var): x, y and z first hold the fade inputs (effectSettings's fC, f1C and the height sum); apart, the saved registers s2-s4 rotate */
    int y;
    int z;
    int n;
    int t;
    int r; /* FAKE(var): the camera height, the random word and the depth share one variable (a0) */
    int d;
    int j;
    int k;
    int u;

    work = (Unk8008E4F8_1C *)0x1F80001C;
    sp = (Unk8008E4F8_sp *)0x1F800000;
    s = (Unk8008EB58_268 *)stageScene->effectSettings;
    x = s->packedHeightFade;
    n = ((u8 *)&s->packedCountAndFade)[1];
    y = s->packedCountAndFade;
    if (n == 0)
        return;
    gte_ldfc123(0x30);
    gte_ldrgbdir(0x5225211D);
    y >>= 16;
    gte_lddp(y);
    if (y >= 0x1000)
        return;
    gte_dpcs_b();
    r = sp->cameraY;
    z = r + missionParameters->altitudeOffset;
    if (n > 0x55)
        n = 0x55;
    if (z < 0) {
        x = (s16)x - ((x >> 17) & 0x7F) * ((u32)x >> 24);
        k = (r >> 12) + 0x800;
        x -= k;
    } else {
        x = z >> 8;
    }
    gte_mfc2(y, 22);
    if (x >= 0x1000)
        return;
    gte_lddp(x);
    gte_ldrgbdir(y);
    if (x > 0) {
        gte_dpcs_b();
        n -= n * x / 4096;
        gte_mfc2(x, 22);
        if (n <= 0)
            return;
        gte_ldrgbdir(x);
    }
    gte_ReadRotMatrix(work);
    gte_SetRotMatrix(&stageScene->cameraMatrix);
    gte_mtc2z(0);
    gte_mtc2(0x2000, 1);
    work->streakPacketCount = n;
    gte_rtv0_1();
    x = -sp->cameraX >> 8;
    y = -sp->cameraY >> 8;
    z = -sp->cameraZ >> 8;
    y += gameDisplayState->frameCounter << 7;
    gte_mfc2_n(t, 25);
    x -= t;
    gte_mfc2_n(t, 26);
    y -= t;
    gte_mfc2_n(t, 27);
    z -= t;
    gte_SetRotMatrix(work);
    gte_ctc2(0x2000, 7);
    q = sp->packetCursor;
    work->point0.vx = (x & 0x1FFF) - 0x1000;
    work->point0.vy = (y & 0x1FFF) - 0x1000;
    work->point0.vz = (z & 0x1FFF) - 0x1000;
    src = (s32 *)stageEffects;
    for (; n > 0; n--, q += 13) {
        for (j = 0; j < 0xC; j += 4) {
            gte_lwc2o(work, 0, 0x20);
            gte_lwc2o(work, 1, 0x24);
            r = *src++;
            gte_rtps_b();
            SCATTER(work->point0);
            gte_mfc2(r, 19);
            gte_mfc2(q[j + 2], 14);
            d = r - 0x2000;
            if (d < 0) {
                d = 0x2000 - r;
            }
            r = d;
            if (r > 0x1000) {
                r = 0x1000;
            }
            gte_lddp(r);
            gte_dpcs();
            q[j + 3] = 0x30303;
            gte_mfc2_n(q[j + 1], 22);
        }
    }
    work->point0.vx = sp->cameraAngleX - (u16)stageScene->activeCamera->delta.rot.vx;
    work->point0.vy = sp->cameraAngleY - (u16)stageScene->activeCamera->delta.rot.vy;
    work->point0.vz = sp->cameraAngleZ - (u16)stageScene->activeCamera->delta.rot.vz;
    m = &work->previousViewRotation;
    buildTransposedYxzRotationQ12(&work->point0, m);
    gte_SetRotMatrix(m);
    work->point0.vx = stageScene->activeCamera->delta.pos.vx >> 8;
    work->point0.vy = stageScene->activeCamera->delta.pos.vy >> 8;
    u = stageScene->activeCamera->delta.pos.vz; /* read here: a load between the two vy stores keeps the first one */
    work->point0.vy -= 0x80;
    work->point0.vz = u >> 8;
    gte_lwc2o(work, 0, 0x20);
    gte_lwc2o(work, 1, 0x24);
    gte_rtv0();
    gte_mfc2_n(t, 25);
    gte_ctc2(t, 5);
    gte_mfc2_n(t, 26);
    gte_ctc2(t, 6);
    gte_mfc2_n(t, 27);
    gte_ctc2(t + 0x2000, 7);
    q = sp->packetCursor;
    work->point0.vx = (x & 0x1FFF) - 0x1000;
    work->point0.vy = (y & 0x1FFF) - 0x1000;
    work->point0.vz = (z & 0x1FFF) - 0x1000;
    src = (s32 *)stageEffects;
    n = work->streakPacketCount;
    r = *src++;
    SCATTER(work->point1);
    r = *src++;
    SCATTER(work->point2);
    for (; n > 0; n--) {
        gte_lwc2o(work, 0, 0x20);
        gte_lwc2o(work, 1, 0x24);
        gte_lwc2o(work, 2, 0x28);
        gte_lwc2o(work, 3, 0x2C);
        gte_lwc2o(work, 4, 0x30);
        gte_lwc2o(work, 5, 0x34);
        r = *src++;
        gte_rtpt_b();
        SCATTER(work->point0);
        r = *src++;
        SCATTER(work->point1);
        r = *src++;
        SCATTER(work->point2);
        next = q + 13;
        *q = ((u_long)next << 8 >> 8) | 0x0C000000;
        gte_swc2o(q, 12, 0x10);
        gte_swc2o(q, 13, 0x20);
        gte_swc2o(q, 14, 0x30);
        q = next;
    }
    last = q - 13;
    ot = sp->orderingTable;
    first = sp->packetCursor;
    ot += 0x1C;
    addPrims_lu(ot, first, last);
    sp->packetCursor = q;
    gte_SetRotMatrix(work);
    gte_ctc2z(5);
    gte_ctc2z(6);
    gte_ctc2z(7);
}

/* drawFallingStageQuads's work area on the scratchpad. */
typedef struct {
    MATRIX f0;
    SVECTOR quadCenter;
    char pad28[0x48];
    DVECTOR screenCenter;
} Unk8008F1B8_1C;

/* How drawFallingStageQuads reads stageScene->effectSettings. */
typedef struct {
    char pad0[8];
    s16 fadeReferenceHeight;
    char padA[0x12];
    s32 packedCountAndFade;
} Unk8008F1B8_268;

void drawFallingStageQuads(void)
{
    Unk8008F1B8_1C *work;
    Unk8008F1B8_sp *sp;
    Unk8008F1B8_268 *s;
    POLY_FT4 *p;
    POLY_FT4 *next;
    POLY_FT4 *first;
    POLY_FT4 *last;
    s32 *src;
    u_long *ot;
    int n;
    int x;
    int y;
    int z;
    int t;
    int r;
    int sz;
    int h;

    work = (Unk8008F1B8_1C *)0x1F80001C;
    sp = (Unk8008F1B8_sp *)0x1F800000;
    s = (Unk8008F1B8_268 *)stageScene->effectSettings;
    n = ((u8 *)&s->packedCountAndFade)[1];
    x = s->packedCountAndFade;
    if (n == 0)
        return;
    gte_ldfc0();
    gte_ldrgbdir(0x2E838383);
    x >>= 16;
    gte_lddp(x);
    if (x >= 0x1000)
        return;
    gte_dpcs_b();
    y = s->fadeReferenceHeight;
    y -= sp->cameraY >> 12;
    gte_mfc2(x, 22);
    if (y >= 0x1000)
        return;
    gte_ldrgbdir(x);
    gte_lddp(y);
    if (y > 0) {
        gte_dpcs_b();
        n -= (s32)((u32)n * y) / 4096;
        gte_mfc2(y, 22);
        if (n <= 0)
            return;
        gte_ldrgbdir(y);
    }
    gte_ldrfc(0x100);
    gte_ldgfc(0x100);
    gte_ldbfc(0x100);
    gte_ReadRotMatrix(work);
    gte_SetRotMatrix(&stageScene->cameraMatrix);
    gte_mtc2z(0);
    gte_mtc2(0x3800, 1);
    gte_rtv0();
    x = -sp->cameraX >> 8;
    y = -sp->cameraY >> 8;
    z = -sp->cameraZ >> 8;
    y += gameDisplayState->frameCounter << 7;
    gte_mfc2_n(t, 25);
    x -= t;
    gte_mfc2_n(t, 26);
    y -= t;
    gte_mfc2_n(t, 27);
    z -= t;
    gte_SetRotMatrix(work);
    gte_ctc2(0x3800, 7);
    p = sp->packetCursor;
    work->quadCenter.vx = (x & 0x3FFF) - 0x2000;
    work->quadCenter.vy = (y & 0x3FFF) - 0x2000;
    work->quadCenter.vz = (z & 0x3FFF) - 0x2000;
    src = (s32 *)stageEffects;
    for (; n > 0; n--) {
        gte_lwc2o(work, 0, 0x20);
        gte_lwc2o(work, 1, 0x24);
        r = *src++;
        gte_rtps_b();
        work->quadCenter.vx = ((x + r) & 0x3FFF) - 0x2000;
        r >>= 9;
        work->quadCenter.vy = ((y + r) & 0x3FFF) - 0x2000;
        r >>= 9;
        work->quadCenter.vz = ((z + r) & 0x3FFF) - 0x2000;
        *(u16 *)&p->u2 = 0x1FF0;
        *(u_long *)&p->u0 = 0x461610F0;
        *(u_long *)&p->u1 = 0x3810FF;
        *(u16 *)&p->u3 = 0x1FFF;
        gte_mfc2(sz, 19);
        gte_swc2o(work, 14, 0x70);
        if (sz - 0x1C00 >= 0)
            r = (sz - 0x1C00) >> 2;
        else
            r = (0x1C00 - sz) >> 2;
        if (r > 0x1000)
            r = 0x1000;
        gte_lddp(r);
        sz = (0x5C86 - sz) >> 12;
        gte_dpcs_b();
        if (sz < 2)
            sz = 2;
        if (abs(work->screenCenter.vx) - sz < 0xA1 && abs(work->screenCenter.vy) - sz < RENDER_CENTER_Y + 1) {
            next = p + 1;
            *(u_long *)p = ((u_long)next << 8 >> 8) | 0x09000000;
            h = sz >> 1;
            r = work->screenCenter.vx - h;
            t = r + sz;
            p->x2 = r;
            p->x0 = r;
            p->x3 = t;
            p->x1 = t;
            r = work->screenCenter.vy - h;
            t = r + sz;
            p->y1 = r;
            p->y0 = r;
            p->y3 = t;
            p->y2 = t;
            gte_swc2o(p, 22, 4);
            p = next;
        }
    }
    first = sp->packetCursor;
    if (first != p) {
        last = p - 1;
        ot = sp->orderingTable + 0x1C;
        addPrims_lu(ot, first, last);
        sp->packetCursor = p;
    }
    gte_SetRotMatrix(work);
    gte_ctc2z(7);
}

/* drawHorizontalStageQuads's work area on the scratchpad. */
typedef struct {
    MATRIX rotation;
    SVECTOR corner[3];
    char pad38[0x38];
    DVECTOR screen;
} StageQuadWork;

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(StageQuadWork, corner) == 0x20, "stage quad vertices");
_Static_assert(__builtin_offsetof(StageQuadWork, screen) == 0x70, "stage quad projection");
#endif

void drawHorizontalStageQuads(void)
{
    StageQuadWork *work;
    Unk8008F1B8_sp *sp;
    POLY_FT4 *p;
    s32 *src;
    int n;
    int x;
    int y;
    int z;
    int t;
    int seed;
    int dp;
    s16 farX, farZ;
    int nextX, nextZ;
    int width;
    s16 height;

    int yOrDepth;
    int tx;
    int tz;
    int lastDepth;

    work = (StageQuadWork *)0x1F80001C;
    sp = (Unk8008F1B8_sp *)0x1F800000;
    gte_ldrgbdir(0x2E838383);
    gte_ldrfc(0x30);
    gte_ldgfc(0x30);
    gte_ldbfc(0x30);
    gte_ReadRotMatrix(work);
    gte_SetRotMatrix(&stageScene->cameraMatrix);
    gte_mtc2z(0);
    gte_mtc2(0x2400, 1);
    src = (s32 *)stageEffects;
    p = sp->packetCursor;
    gte_rtv0_b();
    x = (s32)(0u - sp->cameraX) >> 12;
    z = (s32)(0u - sp->cameraZ) >> 12;
    y = (s32)(0u - sp->cameraY) >> 12;
    n = stageScene->effectSettings->horizontalQuadAndSkyPointCount;
    if (n <= 0)
        n = 1;
    gte_mfc2_n(tx, 25);
    x -= tx;
    gte_mfc2(yOrDepth, 26);
    gte_mfc2_n(tz, 27);
    z -= tz;
    gte_SetRotMatrix(work);
    gte_ctc2(0x2400, 7);
    t = (x & 0x3FFF) - 0x2000;
    work->corner[0].vx = t;
    t = y - yOrDepth;
    work->corner[0].vy = work->corner[1].vy = work->corner[2].vy = t;
    t = (z & 0x3FFF) - 0x2000;
    work->corner[0].vz = t;
    for (; n > 0; n--) {
        gte_lwc2o(work, 0, 0x20);
        gte_lwc2o(work, 1, 0x24);
        seed = *src++;
        gte_rtps_b();
        /* Complete the current quad while preparing the next origin. */
        width = seed & 0xFF;
        nextX = ((u32)x + seed) & 0x3FFF;
        nextX -= 0x2000;
        height = seed >> 16;
        height &= 0xFF;
        height += 0x320;
        work->corner[1].vx = work->corner[0].vx;
        work->corner[1].vz = work->corner[0].vz;
        farX = work->corner[0].vx;
        work->corner[0].vx = nextX;
        seed >>= 9;
        width += 0x320;
        farX += width;
        work->corner[2].vx = farX;
        farZ = work->corner[0].vz;
        farZ += height;
        work->corner[2].vz = farZ;
        nextZ = ((z + seed) & 0x3FFF) - 0x2000;
        work->corner[0].vz = nextZ;
        gte_mfc2(yOrDepth, 19);
        gte_swc2o(work, 14, 0x70);
        if (yOrDepth <= 0)
            continue;
        if (abs(work->screen.vy) >= RENDER_CENTER_Y + 41)
            continue;
        if (abs(work->screen.vx) >= 0xFB)
            continue;
        if (yOrDepth < 0x890)
            dp = (0x890 - yOrDepth) << 1;
        else
            dp = (yOrDepth - 0x113F) >> 2;
        if (dp >= 0x1001)
            continue;
        gte_lwc2o(work, 1, 0x34);
        gte_lwc2o(work, 2, 0x30);
        gte_lwc2o(work, 3, 0x2C);
        gte_lwc2o(work, 4, 0x30);
        gte_lwc2o(work, 5, 0x34);
        *(s32 *)&p->x0 = *(s32 *)&work->screen;
        gte_rtpt_b();
        if (dp <= 0)
            *(u_long *)&p->r0 = 0x2E838383;
        if (seed & 1) {
            p->u2 = 0;
            p->u0 = 0;
            p->u3 = 0x3F;
            p->u1 = 0x3F;
        } else {
            p->u2 = 0x3F;
            p->u0 = 0x3F;
            p->u3 = 0;
            p->u1 = 0;
        }
        if (seed & 2) {
            p->v1 = 0x80;
            p->v0 = 0x80;
            p->v3 = 0xBF;
            p->v2 = 0xBF;
        } else {
            p->v1 = 0xBF;
            p->v0 = 0xBF;
            p->v3 = 0x80;
            p->v2 = 0x80;
        }
        yOrDepth >>= 2;
        p->clut = 0x4ED6;
        p->tpage = 0x39;
        if (yOrDepth >= 0xFFF)
            yOrDepth = 0xFFE;
        gte_mfc2_n(lastDepth, 19);
        if (lastDepth > 0) {
            *(u_long *)p = sp->orderingTable[yOrDepth] | 0x09000000;
            sp->orderingTable[yOrDepth] = (u_long)p << 8 >> 8;
            gte_swc2o(p, 12, 0x18);
            gte_swc2o(p, 13, 0x10);
            gte_swc2o(p, 14, 0x20);
            if (dp > 0) {
                gte_lddp(dp);
                gte_dpcs();
                gte_swc2o(p, 22, 4);
            }
            p++;
        }
    }
    sp->packetCursor = p;
    gte_SetRotMatrix(work);
    gte_ctc2z(7);
}

u_long *drawFrameStrips(u_long *ot, u_long *buf, u_long *a2)
{
    int t;
    u_long next;
    u_long *p;
    u_long *q;
    int x;

    t = (gameDisplayState->displayBufferIndex == 0) << 8;
    p = buf + 2;
    buf[0] = ((u_long)p << 8 >> 8) | 0x01000000;
    buf[1] = 0xE6000001;
    if (a2 != 0) {
        q = buf + 5;
        x = (t + 0x100) & 0x100;
        buf[2] = ((u_long)q << 8 >> 8) | 0x02000000;
        p[1] = (x << 11) | 0xE5000000;
        p[2] = 0;
    } else {
        q = p;
    }
    for (x = 0; x < 0x140; x += 0x100) {
        next = (u_long)(q + 6);
        q[0] = ((next << 8) >> 8) | 0x05000000;
        q[1] = getTPage(2, 0, x, t) | 0xE1000200;
        q[2] = 0x66838383;
        q[3] = x;
        *(u16 *)&q[4] = 0;
        q[5] = (RENDER_HEIGHT << 16) | 256;
        q += 6;
    }
    p = q;
    if (a2 != 0) {
        t = *a2;
        q[0] = 0x02000000;
        q[2] = 0;
        x = t & 0x7FF;
        t = (u_long)t << 5 >> 21;
        q[1] = x | (t << 11) | 0xE5000000;
        q += 3;
    } else {
        p = q - 6;
    }
    addPrims_l(ot, buf, p, next);
    return q;
}

u_long *drawWeightedFrameStrips(u_long *ot, u_long *buf, u_long *a2, int a3)
{
    int d;
    int t;
    u_long *p;
    u_long *q;
    int x;
    int rgb;

    d = 0x1000 - a3;
    if (d < 0)
        d = 0;
    gte_ldfc0();
    gte_ldrgbdir(0x7F7F7F);
    gte_lddp(d);
    t = (gameDisplayState->displayBufferIndex == 0) << 8;
    gte_dpcs_b();
    p = buf + 2;
    buf[0] = ((u_long)p << 8 >> 8) | 0x01000000;
    buf[1] = 0xE6000001;
    if (a2 != 0) {
        q = buf + 5;
        x = (t + 0x100) & 0x100;
        buf[2] = ((u_long)q << 8 >> 8) | 0x02000000;
        p[1] = (x << 11) | 0xE5000000;
        p[2] = 0;
    } else {
        q = p;
    }
    gte_mfc2(rgb, 22);
    for (x = 0; x < 0x140; x += 0x100) {
        q[0] = ((u_long)(q + 10) << 8 >> 8) | 0x09000000;
        q[1] = getTPage(2, 2, x, t) | 0xE1000200;
        q[5] = getTPage(2, 1, x, t) | 0xE1000200;
        q[2] = rgb | 0x62000000;
        q[6] = rgb | 0x66000000;
        q[7] = x;
        q[3] = x;
        *(u16 *)&q[8] = 0;
        if (x != 0) {
            q[9] = (RENDER_HEIGHT << 16) | 64;
            q[4] = (RENDER_HEIGHT << 16) | 64;
        } else {
            q[9] = (RENDER_HEIGHT << 16) | 256;
            q[4] = (RENDER_HEIGHT << 16) | 256;
        }
        q += 10;
    }
    p = q;
    if (a2 != 0) {
        t = *a2;
        q[0] = 0x02000000;
        q[2] = 0;
        x = t & 0x7FF;
        t = (u_long)t << 5 >> 21;
        q[1] = x | (t << 11) | 0xE5000000;
        q += 3;
    } else {
        p = q - 10;
    }
    addPrims_l(ot, buf, p, rgb);
    return q;
}

u_long *drawFrameBlend(u_long *ot, u_long *buf, int a)
{
    u_long *q;
    POLY_FT4 *r;
    u_long *last;
    u_long *end;
    u_long t;
    int v;
    int i;

    if (a < 0)
        return buf;
    if (a > 0x1000)
        a = 0x1000;
    gte_ldfc0();
    gte_ldrgbdir(0x62FFFFFF);
    if (a < 0x800)
        v = 0x1000 - (rsin(a >> 1) >> 1);
    else
        v = rsin(a >> 1) >> 1;
    gte_lddp(v);
    t = (gameDisplayState->displayBufferIndex == 0) << 8;
    gte_dpcs_b();
    q = buf + 3;
    buf[0] = ((u_long)q << 8 >> 8) | 0x02000000;
    buf[1] = 0xE6000001;
    buf[2] = 0xE1000340;
    r = (POLY_FT4 *)(buf + 7);
    buf[3] = ((u_long)r << 8 >> 8) | 0x03000000;
    q[2] = 0;
    q[3] = RENDER_SIZE_WH;
    if (a < 0x1000)
        gte_strgbo(q, 4);
    else
        q[1] = 0x60000000;
    if (a & 0xFFF) {
        v = 0x1000 - rsin(a >> 1);
        gte_lddp(v);
        gte_ldrgbdir(0x2E7C7F7D);
        i = 0;
        last = (u_long *)(r + 4);
        gte_dpcs_b();
        for (; i < 4; i++, r++) {
            *(u_long *)r = ((u_long)(r + 1) << 8 >> 8) | 0x09000000;
            r->tpage = getTPage(2, 1, (i & 2) << 6, t);
            if (i & 2) {
                r->x2 = 0xA0;
                r->x0 = 0xA0;
                r->x3 = 0x140;
                r->x1 = 0x140;
            } else {
                r->x2 = 0;
                r->x0 = 0;
                r->x3 = 0xA0;
                r->x1 = 0xA0;
            }
            if (i & 1) {
                r->y1 = RENDER_CENTER_Y;
                r->y0 = RENDER_CENTER_Y;
                r->y3 = RENDER_HEIGHT;
                r->y2 = RENDER_HEIGHT;
            } else {
                r->y1 = 0;
                r->y0 = 0;
                r->y3 = RENDER_CENTER_Y;
                r->y2 = RENDER_CENTER_Y;
            }
        }
        gte_mfc2(v, 22);
        r = (POLY_FT4 *)(q + 4);
        *(s32 *)&r[3].r0 = v;
        *(s32 *)&r[2].r0 = v;
        *(s32 *)&r[1].r0 = v;
        *(s32 *)&r[0].r0 = v;
        *(s16 *)&r[0].u0 = 0x203;
        *(s16 *)&r[0].u1 = 0x3A1;
        *(s16 *)&r[0].u2 = (s16)(((RENDER_CENTER_Y + 1) << 8) | 0x05);
        *(s16 *)&r[0].u3 = (s16)(((RENDER_CENTER_Y + 1) << 8) | 0xA1);
        *(s16 *)&r[1].u0 = (s16)(((RENDER_CENTER_Y - 1) << 8) | 0x05);
        *(s16 *)&r[1].u1 = (s16)(((RENDER_CENTER_Y - 1) << 8) | 0xA1);
        *(s16 *)&r[1].u2 = (s16)(((RENDER_HEIGHT - 2) << 8) | 0x03);
        *(s16 *)&r[1].u3 = (s16)(((RENDER_HEIGHT - 3) << 8) | 0xA1);
        *(s16 *)&r[2].u0 = 0x31F;
        *(s16 *)&r[2].u1 = 0x2BD;
        *(s16 *)&r[2].u2 = (s16)(((RENDER_CENTER_Y + 1) << 8) | 0x1F);
        *(s16 *)&r[2].u3 = (s16)(((RENDER_CENTER_Y + 1) << 8) | 0xBB);
        *(s16 *)&r[3].u0 = (s16)(((RENDER_CENTER_Y - 1) << 8) | 0x1F);
        *(s16 *)&r[3].u1 = (s16)(((RENDER_CENTER_Y - 1) << 8) | 0xBB);
        *(s16 *)&r[3].u2 = (s16)(((RENDER_HEIGHT - 3) << 8) | 0x1F);
        *(s16 *)&r[3].u3 = (s16)(((RENDER_HEIGHT - 2) << 8) | 0xBD);
    } else {
        last = (u_long *)r;
    }
    end = last + 3;
    last[0] = ((u_long)end << 8 >> 8) | 0x02000000;
    last[1] = 0xE6000000;
    last[2] = 0xE1000220;
    addPrims_l(ot, buf, last, i);
    return end;
}

void drawToggledScreenEffects(int *arg)
{
    int *p = arg;
    int f;
    unsigned short m;
    int t;

    f = gameDisplayState->screenEffectFlags;
    m = gameDisplayState->padInput[0].pressed;
    if (f & 4) {
        int *q = (int *)stageEffects;
        t = q[0x172];
        f &= -5;
        q[0x172] = t | 1;
        gameDisplayState->screenEffectFlags = f;
    }
    if (m & 0x300) {
        if (m & 0x200)
            f ^= 1;
        if (m & 0x100) {
            if (f & 2)
                f |= 4;
            f ^= 2;
        }
        gameDisplayState->screenEffectFlags = f;
    }
    if (f & 1) {
        p[1] = (int)drawFrameStrips((u_long *)p[0] - 1, (u_long *)p[1], 0);
    }
    if (f & 6) {
        ((int *)stageEffects)[0x172] |= 1;
        if (f & 2)
            p[1] = drawGreenScreenNoise(p[0], p[1], 0x400);
    }
}

void copyEffectParams(void *dst)
{
    ((GunEffect *)dst)->params.bytes = *(EffectParams *)((u8 *)displayScene->secondary.effects + 0x7C);
}

void queueReplayGunEffect(int, int);

void recordAndStartGunEffect(s32 packed)
{
    StageEffects *p = stageEffects;

    p->gun.command.packed = packed;
    p->gun.tick = 1;
    queueReplayGunEffect(packed & 0xF, packed >> 16);
}

extern void emitTerrainClippedForwardLine(VECTOR *v, SVECTOR *s, s32 a, s32 b);

void stepGunEffect(GunEffect *p)
{
    s32 x;
    s32 y;
    Unk800BCE4C *q;

    x = p->tick;
    if (x <= 0)
        return;

    y = p->command.packed;
    if (x >= (y >> 16)) {
        p->tick = 0;
    } else {
        p->tick = x + 1;
    }

    if ((stageScene->flags & 2) == 0)
        return;

    if ((y & 0xFFFF) != 5)
        return;

    x = (x - 1) << 6;
    y = (stageScene->activeCamera->mode == 1);

    if ((gameDisplayState->input.held & 0x800) == 0) {
        x += 0x100;
        if (x >= 0x401)
            x = 0x400;
    }

    q = *sceneObjectSlots;
    emitTerrainClippedForwardLine(&q->position, &q->rotation, x, y);
}
