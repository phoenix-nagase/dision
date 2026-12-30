#include "ace3/effect_render.h"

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
    StageParticle *base;
    StageParticle *e;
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
        base = (StageParticle *)((s32 *)p + n);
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
    SceneObject *e;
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

struct StageFlareSource;
struct FlareFanSource;
struct PointEffectPoolView;
struct ParticleDrawPool;

u_long *drawStageEffects(u_long *orderingTable, u_long *packets)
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

    extern void drawStageFlare(struct StageFlareSource *, s32, s32);
    extern void drawMirroredFlareFan(struct FlareFanSource *, s32);
    extern void drawLayeredStageQuads(void);
    extern void drawActivePointEffects(struct PointEffectPoolView *);
    extern void drawActiveParticles(struct ParticleDrawPool *);
    extern void drawActiveBursts(u32 *);
    Scratch *sp = (Scratch *)0x1F800000;
    StageScene *g = stageScene;
#ifdef REGION_INTERNATIONAL
    StageCamera *camera = g->activeCamera;
    GameDisplayState *display = gameDisplayState;
    StageEffects *effects = stageEffects;
    StageEnvironment *environment;
    s32 v, y, z;

    sp->orderingTable = orderingTable;
    sp->packetCursor = packets;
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
        drawStageFlare((struct StageFlareSource *)&effects->effectFlags, v, -missionParameters->altitudeOffset);
        v = *(s32 *)((char *)environment + 0x70);
        if (v != 0) {
            if (display->stageEntryId == 0x19 && camera->mode == 2) {
                effects->effectFlags |= 4;
            } else {
                drawMirroredFlareFan((struct FlareFanSource *)&effects->effectFlags, v);
            }
        }
    }
#define FRAME_ENV environment
#define POOLS effects
#else
    s32 v;

    sp->orderingTable = orderingTable;
    sp->packetCursor = packets;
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

        drawStageFlare((struct StageFlareSource *)e, v, -missionParameters->altitudeOffset);
        v = *(s32 *)((char *)stageScene->terrain.environment + 0x70);
        if (v != 0) {
            if (gameDisplayState->stageEntryId == 0x19 && stageScene->activeCamera->mode == 2) {
                *e |= 4;
            } else {
                drawMirroredFlareFan((struct FlareFanSource *)e, v);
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
    drawActivePointEffects((struct PointEffectPoolView *)&POOLS->pointPool);
    drawActiveParticles((struct ParticleDrawPool *)POOLS->particleMasks);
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
