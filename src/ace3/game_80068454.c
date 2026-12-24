#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern u16 *hitNormal;
extern s32 hitSurface;

ParticlePools *particlePools;
PlayerFlightState *playerFlightState;

Unk800BD080_33E4 *queueDelayedEffect(int source, int target, unsigned short effect, int delay)
{
    u32 used = particlePools->delayedEffectMask;
    s32 i;
    Unk800BD080_33E4 *entry;

    if (used == 0xFFFFFFFF)
        return 0;
    for (i = 0; used & (1U << i); i++)
        ;
    used |= 1U << i;
    entry = &particlePools->delayedEffects[i];
    particlePools->delayedEffectMask = used;
    entry->delay = delay;
    entry->effectMask = effect;
    entry->targetFlags = target;
    entry->sourceFlags = source;
    return entry;
}

/* Expiry consumes the slot even if the target no longer accepts the effect. */
void tickDelayedEffects(void)
{
    u32 mask = particlePools->delayedEffectMask;
    Unk800BD080_33E4 *r;
    Unk800BCE4C *p;
    int i;

    if (mask) {
        r = particlePools->delayedEffects;
        for (i = 0; i < 32; i++, r++) {
            if (~mask & (1U << i))
                continue;
            if (--r->delay < 0) {
                p = sceneObjectSlots[r->targetFlags & 0x3F];
                mask &= ~(1U << i);
                if ((p->flags & 0x4200) == 0x4200) {
                    u32 filter = r->sourceFlags & 0x1C0;
                    if (p->flags & filter)
                        continue;
                    p->motionAndHitFlags |= (u16)r->effectMask;
                    p->hitSourceFlags = r->sourceFlags;
                }
            }
        }
        particlePools->delayedEffectMask = mask;
    }
}

Unk800BD080_C8 *allocateWeaponProjectile(s32 kind, void *arg1, void *arg2, s32 owner)
{
    u32 flags = particlePools->weaponProjectileMask;
    s32 i;
    u32 one;
    Unk800BD080_C8 *r;
    VECTOR *position, *velocity;
    s32 v;

    if (flags == 0xFFFFFFFF) return 0;
    for (i = 0; flags & (1U << i); i++)
        ;
    one = 1;
    flags |= one << i;
    particlePools->weaponProjectileMask = flags;
    particlePools->users[kind & 0x3F]++;
    r = &particlePools->weaponProjectiles[i];
    r->phase = 0;
    r->substate = 0;
    r->phaseTicks = 0;
    r->flags = 0;
    r->modelSelector = 1;
    r->renderFlags = 0;
    r->effectMask = 0x40;
    r->sourceFlags = kind;
    r->positionX = ((s32 *)arg1)[0];
    r->positionY = ((s32 *)arg1)[1];
    r->positionZ = ((s32 *)arg1)[2];
    r->pitch = ((s16 *)arg1)[8];
    r->yaw = ((s16 *)arg1)[9];
    r->roll = ((s16 *)arg1)[10];
    r->velocityX = ((s32 *)arg2)[0];
    r->velocityY = ((s32 *)arg2)[1];
    r->velocityZ = ((s32 *)arg2)[2];
    v = gteVectorLength(r->velocityX >> 12, r->velocityY >> 12, r->velocityZ >> 12);
    r->initialSpeed = (u32)v << 12;
    r->localVelocityZ = (u32)v << 12;
    r->speedGain = 0;
    r->localVelocityX = 0;
    r->localVelocityY = 0;
    r->pitchDelta = 0;
    r->yawDelta = 0;
    r->rollDelta = 0;
    r->guidanceDistance = 0x1D4C0;
    r->targetSlotOrFlags = owner;
    if (owner != -1) {
        s32 ownerIndex = owner & 0x3F;
        Unk800BCE4C *target = sceneObjectSlots[ownerIndex];
        particlePools->owners[ownerIndex]++;
        position = &target->position;
        particlePools->slots[ownerIndex] = i;
        velocity = &target->velocity;
        if (owner & 0x20) {
            particlePools->projectileTargetMaskHi |= one << (owner & 0x1F);
        } else {
            particlePools->projectileTargetMaskLo |= one << ownerIndex;
        }
    } else {
        velocity = (VECTOR *)&r->positionX;
        position = velocity;
        r->flags |= 1;
    }
    r->targetPosition = position;
    r->targetVelocity = velocity;
    return r;
}

/* Bits 16..23 pair a turn limit with a phase-zero delay.
 * Bits 8..15 select lifetime independently. */
u16 nearTurnLimits[4] = {26, 29, 32};
u16 nearLaunchDelays[4] = {8, 7, 6};
u16 nearLifetimes[4] = {120, 135, 150};
u16 farTurnLimits[4] = {22, 30, 38};
u16 farLaunchDelays[4] = {16, 13, 10};
u16 farLifetimes[4] = {180, 240, 300};

Unk800BD080_C8 *spawnPresetMissile(s32 arg0, void *arg1, void *arg2, s32 arg3, s32 flags)
{
    Unk800BD080_C8 *p;
    s32 a, b, c;

    p = allocateWeaponProjectile(arg0, arg1, arg2, arg3);
    if (p == 0) {
        return 0;
    }
    if (~flags & 0x1000000) {
        p->renderFlags |= 8;
    }
    if (flags & 0x2000000) {
        p->renderFlags |= 0x20;
    } else {
        p->renderFlags |= 0x10;
    }
    if (flags & 0x4000000) {
        p->flags |= 0x80;
    }
    if (flags & 0x8000000) {
        p->flags |= 0x100;
    }
    p->flags |= 8;
    p->phase1Index = 0;
    p->phase2Index = 0;
    a = flags & 0xFF;
    b = (flags >> 8) & 0xFF;
    c = (flags >> 16) & 0xFF;
    if (a == 2) {
        a = worldDistance(arg1, p->targetPosition) >= 5000;
    }
    switch (a) {
    case 0:
        p->phase0Index = 0;
        p->life = nearLifetimes[b];
        p->turnLimit = nearTurnLimits[c];
        p->launchDelay = nearLaunchDelays[c];
        p->speedThreshold = 0x50000;
        p->launchAcceleration = 0x1E00;
        p->guidanceAcceleration = 0xE00;
        break;
    case 1:
        p->phase0Index = a;
        p->life = farLifetimes[b];
        p->turnLimit = farTurnLimits[c];
        p->launchDelay = farLaunchDelays[c];
        p->speedThreshold = 0x78000;
        p->launchAcceleration = 0x1400;
        p->guidanceAcceleration = 0x1400;
        break;
    }
    return p;
}

Unk800BD080_C8 *spawnBallisticAreaProjectile(s32 arg0, void *arg1, void *arg2, s32 arg3)
{
    Unk800BD080_C8 *p = allocateWeaponProjectile(arg0, arg1, arg2, arg3);
    s32 f0;

    if (p == 0)
        return 0;

    p->effectMask = 0x2000;
    p->modelSelector = 4;
    p->phase0Index = 2;
    p->life = 0x12C;
    p->f9C = 0x190;
    f0 = p->flags;
    p->phase1Index = 0;
    p->phase2Index = 0;
    p->fA0 = 0xC0;
    p->flags = f0 | 0x10;
    return p;
}

Unk800BD080_C8 *spawnBoostedAreaProjectile(s32 arg0, void *arg1, void *arg2, s32 arg3)
{
    Unk800BD080_C8 *p;

    p = allocateWeaponProjectile(arg0, arg1, arg2, arg3);
    if (p == 0)
    {
        return 0;
    }
    p->effectMask = 0x200;
    p->modelSelector = 4;
    p->phase0Index = 2;
    p->phase2Index = 3;
    p->life = 0xF0;
    p->f9C = 0x400;
    p->fA0 = 0xC0;
    p->phase1Index = 0;
    p->velocityX = p->velocityX + (p->velocityX >> 1);
    p->velocityY = p->velocityY + (p->velocityY >> 1);
    p->velocityZ = p->velocityZ + (p->velocityZ >> 1);
    p->flags |= 0x10;
    return p;
}

Unk800BD080_C8 *spawnWideAreaProjectileWithTrail(s32 arg0, void *arg1, void *arg2, s32 arg3)
{
    Unk800BD080_C8 *p;

    p = allocateWeaponProjectile(arg0, arg1, arg2, arg3);
    if (p == 0) {
        return 0;
    }
    p->effectMask = 0x400;
    p->modelSelector = 4;
    p->phase0Index = 2;
    p->phase2Index = 1;
    p->life = 0xF0;
    p->f9C = 0x4EC;
    p->fA0 = 0xC0;
    p->velocityX += p->velocityX >> 1;
    p->velocityY += p->velocityY >> 1;
    p->phase1Index = 0;
    p->flags |= 0x10;
    p->velocityZ += p->velocityZ >> 1;
    p->flags |= 0x40;
    return p;
}

Unk800BD080_C8 *spawnUnguidedProjectile(s32 arg0, void *arg1, void *arg2, s32 arg3)
{
    Unk800BD080_C8 *p;

    p = allocateWeaponProjectile(arg0, arg1, arg2, arg3);
    if (p == 0)
    {
        return 0;
    }
    p->effectMask = 0x1000;
    p->phase0Index = 3;
    p->launchAcceleration = 0x1400;
    p->guidanceAcceleration = 0x1400;
    p->phase1Index = 0;
    p->phase2Index = 0;
    p->speedThreshold = 0x12C000;
    p->life = 0x5A;
    return p;
}

Unk800BD080_C8 *spawnQuickLaunchMissile(s32 arg0, void *arg1, void *arg2, s32 arg3)
{
    Unk800BD080_C8 *p;
    u8 v;

    p = allocateWeaponProjectile(arg0, arg1, arg2, arg3);
    if (p == 0)
    {
        return 0;
    }
    p->life = 0x53;
    p->turnLimit = 0x14;
    p->launchDelay = 1;
    p->speedThreshold = 0xA0000;
    v = p->renderFlags;
    p->roll = 0;
    p->phase1Index = 0;
    p->phase2Index = 0;
    p->phase0Index = 0;
    p->launchAcceleration = 0x5A00;
    p->guidanceAcceleration = 0x5A00;
    p->renderFlags = v | 0x18;
    return p;
}

int spawnTerrainGuidedMissile(s32 arg0, void *arg1, void *arg2, s32 arg3)
{
    Unk800BD080_C8 *p;

    p = allocateWeaponProjectile(arg0, arg1, arg2, arg3);

    if (p == 0) {
        return 0;
    }
    p->effectMask = 0x80;
    p->modelSelector = 3;
    p->phase1Index = 2;
    p->phase0Index = 1;
    p->life = 0x96;
    p->turnLimit = 0x12;
    p->launchDelay = 7;
    p->speedThreshold = 0x3E000;
    p->phase2Index = 0;
    p->launchAcceleration = 0x5A00;
    p->guidanceAcceleration = 0x5A00;
    p->renderFlags = p->renderFlags | 0x18;
    return (int)p;
}

Unk800BD080_C8 *spawnSplittingMissile(s32 arg0, void *arg1, void *arg2, s32 arg3)
{
    Unk800BD080_C8 *p = allocateWeaponProjectile(arg0, arg1, arg2, arg3);
    s32 d;

    if (p == 0) {
        return 0;
    }
    p->effectMask = 0x100;
    p->modelSelector = 2;
    p->phase1Index = 3;
    p->phase0Index = 1;
    p->life = 0x96;
    p->turnLimit = 0x1E;
    p->launchDelay = 7;
    p->launchAcceleration = 0x1200;
    p->speedThreshold = 0x48000;
    p->phase2Index = 0;
    p->guidanceAcceleration = 0xA00;
    p->renderFlags |= 0x18;
    if (arg3 != -1) {
        d = worldDistance(arg1, &sceneObjectSlots[arg3 & 0x3F]->position);
        if (arg3 & 0x20) {
            p->f98 = (d >> 2) + (d >> 1);
        } else {
            p->f98 = (d * 972) >> 10;
        }
        p->guidanceDistance = d;
    }
    return p;
}

Unk800BD080_C8 *spawnSplitMissileChild(s32 arg0, void *arg1, void *arg2, s32 arg3)
{
    Unk800BD080_C8 *p = allocateWeaponProjectile(arg0, arg1, arg2, arg3);
    s32 r;
    s16 t; /* FAKE(var): keeps the constant with the field, apart from the random term */

    if (p == 0) {
        return 0;
    }
    p->effectMask = 0x100;
    p->modelSelector = 2;
    p->phase1Index = 4;
    p->phase2Index = 0;
    p->phase0Index = 0;
    p->renderFlags |= 0x18;
    p->launchDelay = rand() & 3;
    r = rand() & 0x3FF;
    t = p->roll - 0x200;
    p->roll = t + r;
    if (arg3 & 0x20) {
        p->life = 0x96;
        p->turnLimit = 0x18;
        p->launchAcceleration = 0x1000;
        p->guidanceAcceleration = 0x1000;
        p->f9C = 0x280;
        p->speedThreshold = 0x3C000;
        p->fA0 = 0xC0;
        p->flags |= 0x10;
    } else {
        p->life = 0xF0;
        p->turnLimit = 0x30;
        p->launchAcceleration = 0x200;
        p->speedThreshold = 0x6E000;
        p->guidanceAcceleration = 0xC00;
    }
    return p;
}

Unk800BD080_C8 *spawnDelayedTargetStrike(s32 arg0, void *arg1, void *arg2, s32 arg3)
{
    Unk800BD080_C8 *p;

    p = allocateWeaponProjectile(arg0, arg1, arg2, arg3);
    if (p == 0)
    {
        return 0;
    }
    p->effectMask = 0x800;
    p->phase0Index = 4;
    p->phase2Index = 2;
    p->f9C = 0x10;
    p->modelSelector = 0;
    p->life = 0;
    p->velocityX = 0;
    p->velocityY = 0;
    p->velocityZ = 0;
    p->fA0 = 1;
    p->flags |= 0x20;
    return p;
}

Unk800BD080_C8 *spawnQuickTargetStrike(s32 arg0, void *arg1, void *arg2, s32 arg3)
{
    Unk800BD080_C8 *p = allocateWeaponProjectile(arg0, arg1, arg2, arg3);

    if (p == 0) {
        return 0;
    }
    p->effectMask = 0x4000;
    p->phase0Index = 4;
    p->phase2Index = 3;
    p->modelSelector = 0;
    p->life = 0;
    p->velocityX = 0;
    p->velocityY = 0;
    p->velocityZ = 0;
    p->f9C = 1;
    p->fA0 = 1;
    p->flags |= 0x20;
    return p;
}

void copyThreeWordsToFixedOffset(int *a0, int *a1)
{
    a0[0x12] = a1[0];
    a0[0x13] = a1[1];
    a0[0x14] = a1[2];
}

void updateNearMissileLaunch(Unk800BD080_C8 *arg0)
{
    switch (arg0->substate) {
    case 0:
        arg0->substate++;
    case 1:
        if (arg0->phaseTicks > arg0->launchDelay) {
            if (arg0->flags & 1) {
                arg0->substate++;
            } else {
                arg0->phase = 1;
                arg0->substate = 0;
                arg0->phaseTicks = -1;
            }
        }
        arg0->speedGain += arg0->launchAcceleration;
        arg0->localVelocityZ = arg0->speedGain + arg0->initialSpeed;
        arg0->flags |= 0x4000;
        break;
    case 2:
        break;
    }
    if (arg0->flags & 8) {
        s32 lim = arg0->turnLimit << 2;
        s32 v = arg0->roll;

        if (abs(v) > lim) {
            arg0->rollDelta = lim;
            if (v >= 0) {
                arg0->rollDelta = -lim;
            }
        } else {
            arg0->rollDelta = -arg0->roll;
            arg0->flags &= ~8;
        }
        arg0->flags |= 0x2000;
    }
}

void updateFarMissileLaunch(Unk800BD080_C8 *r)
{
    s32 lim;
    s32 sv;
    s32 uv;

    if (r->substate == 1) {
        goto L; /* FAKE(goto): enters the f8 == 0 arm past its increment */
    }
    if (r->substate < 2) {
        if (r->substate == 0) {
            r->substate++;
        L:
        if (r->phaseTicks > r->launchDelay) {
            if (r->flags & 1) {
                r->substate++;
            } else {
                r->phase = 1;
                r->substate = 0;
                r->phaseTicks = -1;
            }
            r->localVelocityY = 0;
        }
        if (r->phaseTicks < 7) {
            r->localVelocityY += 0x29D;
        } else {
            if (r->localVelocityZ < r->speedThreshold) {
                r->speedGain += r->launchAcceleration;
            }
            r->localVelocityZ = r->speedGain + r->initialSpeed;
        }
        r->flags |= 0x4000;
        }
    }
    if (r->flags & 8) {
        lim = r->turnLimit << 2;
        sv = r->roll;
        uv = (u16)r->roll;
        if (lim < (sv >= 0 ? sv : -sv)) {
            r->rollDelta = lim;
            if (sv >= 0) {
                r->rollDelta = -lim;
            }
        } else {
            r->rollDelta = -uv;
            r->flags &= ~8;
        }
        r->flags |= 0x2000;
    }
}

/* Slots 0 and 1 honor the direct-aim flag. Slot 4 always leads. */
static inline void updateLeadGuidance(Unk800BD080_C8 *p, int allowDirect)
{
    s32 scale = 1;
    s32 target[3];
    int rollBits;
    s16 delta, deltaY;
    VECTOR *velocity;
    int dx, dy, zOrRoll;

    if (p->localVelocityZ)
        scale = (p->guidanceDistance << 12) / p->localVelocityZ;
    if (allowDirect && (p->flags & 0x100))
        scale = 0;
    velocity = p->targetVelocity;
    dx = velocity->vx * scale;
    dy = velocity->vy * scale;
    zOrRoll = velocity->vz * scale;
    target[0] = p->targetPosition->vx + dx;
    target[1] = p->targetPosition->vy + dy;
    target[2] = p->targetPosition->vz + zOrRoll;
    p->guidanceDistance = getTargetAnglesIgnoringRoll(&p->positionX, target, &p->pitchDelta);

    scale = p->turnLimit;
    p->rollDelta = 0;
    delta = p->pitchDelta < -scale ? -scale : scale < p->pitchDelta ? scale : (u16)p->pitchDelta;
    p->pitchDelta = delta;
    deltaY = p->yawDelta < -scale ? -scale : scale < p->yawDelta ? scale : (u16)p->yawDelta;
    p->yawDelta = deltaY;
    if (p->localVelocityZ < p->speedThreshold)
        p->speedGain += p->guidanceAcceleration;
    p->localVelocityZ = p->speedGain + p->initialSpeed;
    p->flags |= 0x5000;
    if (p->flags & 8) {
        scale = p->turnLimit << 2;
        zOrRoll = p->roll;
        rollBits = (u16)p->roll;
        if (scale < (zOrRoll >= 0 ? zOrRoll : -zOrRoll)) {
            p->rollDelta = scale;
            if (zOrRoll >= 0)
                p->rollDelta = -scale;
        } else {
            p->rollDelta = -rollBits;
            p->flags &= ~8;
        }
        p->flags |= 0x2000;
    }
}

void updateMissileLeadSlot1(Unk800BD080_C8 *p)
{
    updateLeadGuidance(p, 1);
}

void updateMissileLeadSlot0(Unk800BD080_C8 *p)
{
    updateLeadGuidance(p, 1);
}

void updateTerrainMissileGuidance(Unk800BD080_C8 *p)
{
    StageScene *g;
    StageTerrain *t;
    int x, y, z, tileX, tileZ, limit, v, gain, scaled, clearance;
    WorldBounds *lim;
    u16 *tab;
    TerrainCell *cell;

    updateMissileLeadSlot0(p);
    if (p->guidanceDistance <= 0x1000)
        return;
    v = p->roll;
    if (v < 0)
        v = -v;
    if (v >= 0xE3)
        return;

    /* Sample terrain twenty steps ahead. Empty cells leave pitch at zero. */
    x = p->velocityX * 20 + p->positionX;
    y = p->velocityY * 20 + p->positionY;
    g = stageScene;
    t = &g->terrain;
    tab = t->tileMap;
    z = p->velocityZ * 20 + p->positionZ;
    p->pitchDelta = 0;
    lim = &g->bounds;
    if (x < lim->minX) x = lim->minX;
    if (lim->maxX < x) x = lim->maxX;
    if (y < lim->minY) y = lim->minY;
    if (lim->maxY < y) y = lim->maxY;
    if (z < lim->minZ) z = lim->minZ;
    if (lim->maxZ < z) z = lim->maxZ;
    tileX = (x >> 23) + 0x80;
    tileZ = (z >> 23) + 0x80;
    if (tileX < 0) tileX &= 7;
    if (tileZ < 0) tileZ &= 7;
    if (tileX >= 0x100) tileX = (tileX & 7) + 0xF8;
    if (tileZ >= 0x100) tileZ = (tileZ & 7) + 0xF8;
    v = tab[tileX + (tileZ << 8)] & 0x1FF;
    if (v == 0)
        return;
    cell = t->cellModels[v];
    limit = p->turnLimit;
    clearance = (y >> 12) + 0x190;
    gain = limit * 4;
    clearance -= cell->collisionThresholdY;
    scaled = clearance * gain;
    v = scaled / 200;
    p->pitchDelta = v;
    if ((s16)v < -gain * 4)
        p->pitchDelta = -gain * 4;
    if (limit * 16 < p->pitchDelta)
        p->pitchDelta = limit * 16;
}

void updateSplittingMissileGuidance(Unk800BD080_C8 *entry)
{
    Unk8007A260_A0 a;
    updateMissileLeadSlot0(entry);
    if (entry->guidanceDistance < entry->f98) {
        a.position[0] = entry->positionX;
        a.position[1] = entry->positionY;
        a.position[2] = entry->positionZ;
        a.pitch = entry->pitch;
        a.yaw = entry->yaw;
        a.roll = entry->roll;
        if (entry->targetSlotOrFlags & 0x20) {
            a.pitch += 0x2AA;
            a.yaw += 0x2AA;
            spawnSplitMissileChild(entry->sourceFlags, &a, &entry->velocityX, entry->targetSlotOrFlags);
            a.yaw -= 0x555;
            spawnSplitMissileChild(entry->sourceFlags, &a, &entry->velocityX, entry->targetSlotOrFlags);
            a.pitch -= 0x2AA;
            spawnSplitMissileChild(entry->sourceFlags, &a, &entry->velocityX, entry->targetSlotOrFlags);
            a.yaw += 0x555;
            spawnSplitMissileChild(entry->sourceFlags, &a, &entry->velocityX, entry->targetSlotOrFlags);
        } else {
            a.roll = 0;
            spawnSplitMissileChild(entry->sourceFlags, &a, &entry->velocityX, entry->targetSlotOrFlags);
            a.pitch += 0x471;
            spawnSplitMissileChild(entry->sourceFlags, &a, &entry->velocityX, entry->targetSlotOrFlags);
            a.pitch -= 0x8E3;
            a.yaw += 0x800;
            spawnSplitMissileChild(entry->sourceFlags, &a, &entry->velocityX, entry->targetSlotOrFlags);
            a.yaw -= 0x1000;
            spawnSplitMissileChild(entry->sourceFlags, &a, &entry->velocityX, entry->targetSlotOrFlags);
        }
        entry->life = 0;
    }
}

void updateSplitMissileChildGuidance(Unk800BD080_C8 *p)
{
    updateLeadGuidance(p, 0);
}

void handleWeaponProjectileImpact(Unk800BD080_C8 *entry)
{
    if (entry->flags & 4) {
        recordAndEmitOrientedProjectileImpact((char *)entry + 0x1C, (char *)entry + 0x8C, (char *)entry + 0x10, 0);
        playGameSampleAtPosition(0x1D, (char *)entry + 0x1C, 0);
    } else {
        recordAndEmitProjectileImpact((char *)entry + 0x1C, (char *)entry + 0x8C, 0);
        if ((entry->targetSlotOrFlags & 0x3F) < 2)
            playGameSampleAtPosition(0x1C, (char *)entry + 0x1C, 0);
    }
}

void updateBallisticProjectileLaunch(Unk800BD080_C8 *entry)
{
    switch (entry->substate) {
    case 0:
        entry->substate++;
    case 1:
        entry->velocityY += 0x29D;
        if (entry->pitch >= -0x7FF) {
            entry->pitch -= 0x20;
        }
        break;
    }
}

void advanceTargetStrikeSubstate(Unk800BD080_C8 *entry)
{
    if (entry->substate == 0)
        entry->substate++;
}

void handleFanExplosionImpact(Unk800BD080_C8 *entry)
{
    if (entry->flags & 4)
    {
        char *q = (char *)entry + 0x1C;
        recordAndDispatchProjectileExplosion(q, 0);
        playGameSampleAtPosition(0x25, q, 0);
    }
    else
    {
        char *r = (char *)entry + 0x1C;
        recordAndDispatchProjectileExplosion(r, 0);
        if ((entry->targetSlotOrFlags & 0x3F) < 2)
        {
            playGameSampleAtPosition(0x1C, r, 0);
        }
    }
}

void emitProjectileImpactAtTarget(Unk800BD080_C8 *entry)
{
    Unk800BCE4C *src;

    if (entry->flags & 1)
        return;
    src = sceneObjectSlots[entry->targetSlotOrFlags & 0x3F];
    entry->positionX = src->position.vx;
    entry->positionY = src->position.vy;
    entry->positionZ = src->position.vz;
    entry->pitch = src->rotation.vx;
    entry->yaw = src->rotation.vy;
    entry->roll = src->rotation.vz;
    recordAndEmitOrientedProjectileImpact(&entry->positionX, &entry->impactVelocityX, &entry->normal, 0);
    playGameSampleAtPosition(0x1D, &entry->positionX, 0);
}

void handleRingExplosionImpact(Unk800BD080_C8 *entry)
{
    if (entry->flags & 4) {
        int *arg = &entry->positionX;
        recordAndDispatchProjectileExplosion(arg, 1);
        playGameSampleAtPosition(0x1D, arg, 0);
    } else {
        int *q = &entry->positionX;
        recordAndDispatchProjectileExplosion(q, 1);
        if ((entry->targetSlotOrFlags & 0x3F) < 2) {
            playGameSampleAtPosition(0x1C, q, 0);
        }
    }
}

void updateUnguidedProjectileLaunch(Unk800BD080_C8 *entry)
{
    switch (entry->substate) {
    case 0:
        entry->substate++;
    case 1:
        if (entry->localVelocityZ < entry->speedThreshold) {
            entry->speedGain = entry->speedGain + entry->launchAcceleration;
        }
        entry->localVelocityZ = entry->speedGain + entry->initialSpeed;
        entry->flags |= 0x4000;
        break;
    }
}

void ignoreEffectPhase(Unk800BD080_C8 *entry)
{
}

typedef void (*EffectHandler)(Unk800BD080_C8 *);
extern EffectHandler effectPhase0[5], effectPhase1[5], effectPhase2[5];

/* Visit the slots active at frame start. Read the counter after the handler. */
void dispatchEffectPhases(void)
{
    u32 mask = particlePools->weaponProjectileMask;
    Unk800BD080_C8 *p;
    EffectHandler f;
    int i = 0;

    if (mask) {
        p = particlePools->weaponProjectiles;
        for (; i < 32; i++, p++) {
            if (~mask & (1U << i))
                continue;
            switch (p->phase) {
            case 0:
                f = effectPhase0[p->phase0Index];
                break;
            case 1:
                f = effectPhase1[p->phase1Index];
                break;
            case 2:
                f = effectPhase2[p->phase2Index];
                break;
            default:
                f = ignoreEffectPhase;
                break;
            }
            f(p);
            p->phaseTicks++;
        }
    }
}

const SVECTOR projectileBoundaryNormals[] = {
    {      0,       0,       0, 0},
    { 0x1000,       0,       0, 0},
    {-0x1000,       0,       0, 0},
    {      0,  0x1000,       0, 0},
    {      0, -0x1000,       0, 0},
    {      0,       0,  0x1000, 0},
    {      0,       0, -0x1000, 0},
};

typedef struct {
    s32 x, y, z, flags;
} CollisionTarget;

typedef struct {
    s32 reach, radiusSq;
} CollisionRadius;

typedef struct {
    Unk800BD080_C8 *slot;
    Unk800BCE4C *obj;
} CollisionPair;

/* The stores precede the count check. Pair 8 uses the first two words
 * of the result vector, which only becomes live in the second pass. */
typedef union {
    CollisionPair pairs[9];
    struct {
        CollisionPair pairs[8];
        VECTOR point;
    } result;
} CollisionWork;

int castSegmentAgainstObject(VECTOR *, VECTOR *, Unk8009B4EC *, VECTOR *, u_long *);

#define SLOT_ABS(x) ((x) >= 0 ? (x) : -(x))

void resolveWeaponProjectileCollisions(void)
{
    CollisionRadius radii[64];
    CollisionWork work;
    VECTOR hit;
    u32 active;
    CollisionTarget *targets = (CollisionTarget *)0x1F800000;
    CollisionRadius *r = radii;
    Unk800BCE4C *obj;
    Unk800BD080_C8 *slot;
    WorldBounds *bounds;
    StageTerrain *map;
    u16 *tiles;
    s32 i, j, count, pending = 0;
    s32 flags, radius, speed, mask, dx, dy, dz, reachSq;
    s32 x, y, z, vx, vy, vz;
    s32 side, surface, result, start, end, index, limit;
    s32 x0, z0, x1, z1;
    const SVECTOR *normal;

    active = particlePools->weaponProjectileMask;
    if (!active)
        return;
    count = 0;
    for (i = 0; i < 64; i++) {
        s32 px, py, pz, flags;
        Unk800BCE4C *obj = sceneObjectSlots[i];
        flags = obj->flags;
        if ((flags & 0x4200) == 0x4200) {
            count++;
            radius = obj->f4A;
            px = obj->position.vx;
            py = obj->position.vy;
            pz = obj->position.vz;
            px = px >> 12;
            py = py >> 12;
            pz = pz >> 12;
            targets->x = px;
            targets->y = py;
            targets->z = pz;
            targets->flags = flags;
            targets++;
            r->reach = radius * 3;
            r->radiusSq = radius * radius;
            r++;
        }
    }

    slot = particlePools->weaponProjectiles;
    for (i = 0; i < 32; i++, slot++) {
        s32 x, y, z;
        if (~active & (1U << i))
            continue;
        vx = slot->velocityX;
        vy = slot->velocityY;
        vz = slot->velocityZ;
        j = (SLOT_ABS(vx) + SLOT_ABS(vy) + SLOT_ABS(vz)) >> 13;
        speed = j;
        targets = (CollisionTarget *)0x1F800000;
        r = radii;
        x = (slot->positionX + vx) >> 12;
        y = (slot->positionY + vy) >> 12;
        z = (slot->positionZ + vz) >> 12;
        mask = slot->sourceFlags & 0x1C0;
        reachSq = speed * speed / 9;
        for (j = 0; j < count; j++, targets++, r++) {
            Unk800BCE4C *obj;
            s32 extent;
            s32 accept = ~mask & 0x1C0;
            flags = targets->flags;
            if (!(flags & accept))
                continue;
            dx = targets->x - x;
            dy = targets->y - y;
            dz = targets->z - z;
            if (SLOT_ABS(dx) + SLOT_ABS(dy) + SLOT_ABS(dz) > r->reach + speed)
                continue;
            extent = r->radiusSq;
            if (dx * dx + dy * dy + dz * dz > extent + reachSq)
                continue;
            obj = sceneObjectSlots[flags & 0x3F];
            if (!(flags & 0x1800)) {
                obj->motionAndHitFlags |= (u16)slot->effectMask;
                obj->hitSourceFlags = slot->sourceFlags;
                slot->positionX = x << 12;
                slot->positionY = y << 12;
                slot->positionZ = z << 12;
                slot->impactVelocityX = slot->velocityX;
                slot->impactVelocityY = slot->velocityY;
                slot->impactVelocityZ = slot->velocityZ;
                slot->velocityX = 0;
                slot->velocityY = 0;
                slot->velocityZ = 0;
                slot->flags |= 2;
                slot->life = 0;
                slot->phase = 2;
                slot->substate = 0;
                slot->phaseTicks = 0;
            } else {
                work.pairs[pending].slot = slot;
                work.pairs[pending].obj = obj;
                if (pending < 8)
                    pending++;
            }
        }
    }

    for (i = 0; i < pending; i++) {
        Unk800BD080_C8 *slot;
        obj = work.pairs[i].obj;
        slot = work.pairs[i].slot;
        if ((obj->flags & 0x1020) == 0x1020 && (~obj->modelFlags & 2)) {
            result = castSegmentAgainstObject((VECTOR *)&slot->positionX, (VECTOR *)&slot->velocityX,
                                   (Unk8009B4EC *)obj, &work.result.point, (u_long *)0x1F800000);
        } else {
            work.result.point.vx = slot->positionX;
            work.result.point.vy = slot->positionY;
            work.result.point.vz = slot->positionZ;
            result = 0;
        }
        if (result <= 0x7FFFFFFE) {
            obj->motionAndHitFlags |= (u16)slot->effectMask;
            obj->hitSourceFlags = slot->sourceFlags;
            slot->positionX = work.result.point.vx;
            slot->positionY = work.result.point.vy;
            slot->positionZ = work.result.point.vz;
            slot->impactVelocityX = slot->velocityX;
            slot->impactVelocityY = slot->velocityY;
            slot->impactVelocityZ = slot->velocityZ;
            slot->velocityX = 0;
            slot->velocityY = 0;
            slot->velocityZ = 0;
            slot->life = 0;
            slot->substate = 0;
            slot->phaseTicks = 0;
            slot->flags |= 2;
            slot->phase = 2;
        }
    }

    bounds = &stageScene->bounds;
    map = &stageScene->terrain;
    tiles = map->tileMap;
    slot = particlePools->weaponProjectiles;
    for (i = 0; i < 32; i++, slot++) {
        s32 px, py, pz;
        side = 0;
        if (~active & (1U << i))
            continue;
        px = slot->positionX;
        py = slot->positionY;
        pz = slot->positionZ;
        x = slot->velocityX + px;
        y = slot->velocityY + py;
        z = slot->velocityZ + pz;
        surface = 0;
        if (x < bounds->minX) {
            side = 1;
            surface = 4;
            x = bounds->minX;
        }
        if (x > bounds->maxX) {
            side = 2;
            surface = 4;
            x = bounds->maxX;
        }
        if (y < bounds->minY) {
            side = 3;
            surface = 3;
            y = bounds->minY;
        }
        if (y > bounds->maxY) {
            side = 4;
            surface = 1;
            y = bounds->maxY;
        }
        if (z < bounds->minZ) {
            side = 5;
            surface = 4;
            z = bounds->minZ;
        }
        if (z > bounds->maxZ) {
            side = 6;
            surface = 4;
            z = bounds->maxZ;
        }
        if (side) {
            slot->flags |= 4;
            normal = &projectileBoundaryNormals[side];
            slot->life = 0;
            slot->positionX = x;
            slot->positionY = y;
            slot->positionZ = z;
            slot->normal.vx = normal->vx;
            slot->normal.vy = normal->vy;
            slot->normal.vz = normal->vz;
            hitSurface = surface;
            slot->surface = surface;
            slot->impactVelocityX = slot->velocityX;
            slot->impactVelocityY = slot->velocityY;
            slot->impactVelocityZ = slot->velocityZ;
            slot->velocityX = 0;
            slot->velocityY = 0;
            slot->velocityZ = 0;
            slot->phase = 2;
            slot->substate = 0;
            slot->phaseTicks = 0;
            continue;
        }
        x0 = (px >> 23) + 0x80;
        z0 = (pz >> 23) + 0x80;
        x1 = (x >> 23) + 0x80;
        z1 = (z >> 23) + 0x80;
        if (x0 < 0) x0 &= 7;
        if (z0 < 0) z0 &= 7;
        if (x1 < 0) x1 &= 7;
        if (z1 < 0) z1 &= 7;
        if (x0 >= 256) x0 = (x0 & 7) + 248;
        if (z0 >= 256) z0 = (z0 & 7) + 248;
        if (x1 >= 256) x1 = (x1 & 7) + 248;
        if (z1 >= 256) z1 = (z1 & 7) + 248;
        start = x0 + (z0 << 8);
        end = x1 + (z1 << 8);
        work.result.point.vx = x;
        work.result.point.vy = y;
        work.result.point.vz = z;
        if (start == end) {
            TerrainCell *cell;
            s32 h1, h2;
            index = tiles[start] & 0x1FF;
            if (!index)
                continue;
            cell = map->cellModels[index];
            h1 = py >> 12;
            limit = cell->collisionThresholdY;
            h2 = y >> 12;
            if (h1 < limit && h2 < limit)
                continue;
            side = castTerrainAtStart(&slot->positionX, (s32 *)&work.result.point, (s32 *)&hit, 0x1F800000);
        } else {
            side = castTerrainAcrossCells((VECTOR *)&slot->positionX, &work.result.point, &hit, 0x1F800000);
        }
        if (side <= 0x7FFFFFFE) {
            slot->flags |= 4;
            slot->life = 0;
            slot->positionX = hit.vx;
            slot->positionY = hit.vy;
            slot->positionZ = hit.vz;
            slot->impactVelocityX = slot->velocityX;
            slot->impactVelocityY = slot->velocityY;
            slot->impactVelocityZ = slot->velocityZ;
            slot->velocityX = 0;
            slot->velocityY = 0;
            slot->velocityZ = 0;
            slot->normal.vx = hitNormal[0];
            slot->normal.vy = hitNormal[1];
            slot->normal.vz = hitNormal[2];
            slot->surface = hitSurface;
            slot->phase = 2;
            slot->substate = 0;
            slot->phaseTicks = 0;
        }
    }
}

void queueEffectsInRange(Unk800BD080_C8 *p, int range)
{
    int i;
    int limit = range * 3;
    s32 px = p->positionX;
    s32 py = p->positionY;
    s32 pz = p->positionZ;
    s32 mask = p->sourceFlags & 0x1C0;
    Unk800BCE4C *e;
    s32 flags;
    s32 dx, dy, dz, d;

    for (i = 0; i < 64; i++) {
        e = sceneObjectSlots[i];
        flags = e->flags;
        if ((flags & 0x4200) != 0x4200 || (flags & mask))
            continue;
        dx = e->position.vx - (u32)px;
        dy = e->position.vy - (u32)py;
        dz = e->position.vz - (u32)pz;
        dx >>= 12;
        dy >>= 12;
        dz >>= 12;
        if (SLOT_ABS(dx) + SLOT_ABS(dy) + SLOT_ABS(dz) + e->f4A > limit)
            continue;
        d = worldDistance(&e->position, &p->positionX);
        if (range < d)
            continue;
        queueDelayedEffect(p->sourceFlags, flags, p->effectMask, d / p->fA0);
    }
}

#undef SLOT_ABS

void queueTargetedEffect(Unk800BD080_C8 *p)
{
    int target;
    int source;
    int mask;

    if (p->flags & 1)
        return;
    target = sceneObjectSlots[p->targetSlotOrFlags & 0x3F]->flags;
    if ((target & 0x4200) != 0x4200)
        return;
    source = p->sourceFlags;
    mask = source & 0x1C0;
    if (target & mask)
        return;
    queueDelayedEffect(source, target, (u16)p->effectMask, p->f9C / p->fA0);
}

void moveWeaponProjectiles(void)
{
    u32 active = particlePools->weaponProjectileMask;
    Unk800BD080_C8 *slot;
    s32 i;

    if (!active)
        return;
    slot = particlePools->weaponProjectiles;
    for (i = 0; i < 32; i++, slot++) {
        if (~active & (1U << i))
            continue;
        slot->positionX += slot->velocityX;
        slot->positionY += slot->velocityY;
        slot->positionZ += slot->velocityZ;
    }
}

void rotateVectorByAngles(VECTOR *m, SVECTOR *r, VECTOR *v);
void recordAndEmitPresetTrailParticle(void *a0, void *a1, int a2);
void recordReplayMissilePose(int a0, void *a1, int a2);
void recordReplayMissileEnd(void *a0);

/* One pass over the 32 entries of fC8 whose bit is set in f1548: apply the
 * pending flag bits, count f18 down, and when it runs out close the entry
 * and release its two counts. */
void finishWeaponProjectileFrame(void)
{
    ParticlePools *tbl = particlePools;
    u32 active = tbl->weaponProjectileMask;
    s32 i;
    u32 bit;
    u32 flags;
    s32 owner;
    Unk800BD080_C8 *e;

    if (active == 0) {
        return;
    }
    for (i = 0, e = tbl->weaponProjectiles; i < 32; i++, e++) {
        if (~active & (bit = 1 << i)) {
            continue;
        }
        flags = e->flags;
        if (flags & 0x2000) {
            flags &= ~0x2000;
            e->roll += e->rollDelta;
        }
        if (flags & 0x1000) {
            applyOrientationDelta((SVECTOR *)&e->pitch, (SVECTOR *)&e->pitchDelta);
            flags &= ~0x1000;
        }
        if (flags & 0x4000) {
            rotateVectorByAngles((VECTOR *)&e->localVelocityX, (SVECTOR *)&e->pitch, (VECTOR *)&e->velocityX);
            flags &= ~0x4000;
        }
        if (flags & 0x40) {
            recordAndEmitPresetTrailParticle(&e->positionX, &e->velocityX, 0);
        }
        if (flags & 0x80) {
            recordAndEmitPresetTrailParticle(&e->positionX, &e->velocityX, 1);
        }
        e->flags = flags;
        if (--e->life >= 0) {
            if (e->sourceFlags & 0x2000) {
                recordReplayMissilePose(i, (void *)(s32)*(s16 *)&e->modelSelector, (s32)&e->positionX);
            }
            continue;
        }
        if (e->flags & 0x10) {
            queueEffectsInRange(e, e->f9C);
        }
        if (e->flags & 0x20) {
            queueTargetedEffect(e);
        }
        if (e->sourceFlags & 0x2000) {
            recordReplayMissileEnd((void *)i);
        }
        active &= ~bit;
        particlePools->users[e->sourceFlags & 0x3F]--;
        owner = e->targetSlotOrFlags;
        if (owner != -1) {
            if (--particlePools->owners[owner & 0x3F] == 0) {
                if (owner & 0x20) {
                    particlePools->projectileTargetMaskHi &= ~(1U << (owner & 0x1F));
                } else {
                    particlePools->projectileTargetMaskLo &= ~(1U << (owner & 0x1F));
                }
                if (~e->flags & 2) {
                    Unk800BCE4C *obj = sceneObjectSlots[owner & 0x3F];

                    if ((obj->motionAndHitFlags & 0x7FC0) == 0) {
                        obj->motionAndHitFlags |= 0x8000;
                        obj->hitSourceFlags = e->sourceFlags;
                    }
                }
            }
        }
    }
    particlePools->weaponProjectileMask = active;
}

void updateWeaponProjectiles(void)
{
    resolveWeaponProjectileCollisions();
    moveWeaponProjectiles();
    dispatchEffectPhases();
    finishWeaponProjectileFrame();
}

/* Reserve the first clear bit immediately. launchQueuedGunShots drains the queue later. */
s32 queueParticle(s32 flags, ObjectPose *owner, void *velocity)
{
    u32 *word;
    u32 mask;
    int base, bit;
    ParticleRequest *req;
    int i;

    word = particlePools->gunShotMasks;
    if (particlePools->requestCount >= 8)
        return 0;
    base = 0;
    while ((mask = *word) == 0xFFFFFFFF) {
        word++;
        base += 32;
        if (base >= 128)
            return 0;
    }
    bit = 0;
    while (mask & (1U << bit))
        bit++;
    *word |= 1U << bit;
    i = bit + base;
    req = &particlePools->requests[particlePools->requestCount++];
    req->slot = i;
    req->kind = 0;
    req->ownerFlags = flags;
    req->owner = owner;
    req->velocity = velocity;
    return 1;
}

s32 queueParticleKind(s32 flags, ObjectPose *owner, void *velocity, s32 kind)
{
    u32 *word;
    u32 mask;
    int base, bit;
    ParticleRequest *req;
    int i;

    word = particlePools->gunShotMasks;
    if (particlePools->requestCount >= 8)
        return 0;
    base = 0;
    while ((mask = *word) == 0xFFFFFFFF) {
        word++;
        base += 32;
        if (base >= 128)
            return 0;
    }
    bit = 0;
    while (mask & (1U << bit))
        bit++;
    *word |= 1U << bit;
    i = bit + base;
    req = &particlePools->requests[particlePools->requestCount++];
    req->slot = i;
    req->kind = kind;
    req->ownerFlags = flags;
    req->owner = owner;
    req->velocity = velocity;
    return 1;
}

/* Three angles without SVECTOR's padding word, as launchQueuedGunShots keeps them. */
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} Angles3;

void recordReplayShotLaunch(void *a, int b, int c, int d);

/* Launches every queued particle and empties the queue. Each one starts at
   its owner's position less one step of velocity; the velocity is the kind's
   muzzle speed along the owner's facing plus the queued velocity, with a
   random spread unless flag bit 16 is set and a downward bias unless bit 1
   is. A request whose kept word has bit 13 set is also reported through
   recordReplayShotLaunch. */
void launchQueuedGunShots(void)
{
    VECTOR out0;
    VECTOR out1;
    MATRIX m;
    Angles3 sv0;
    Angles3 sv1;
    ObjectPose pose;
    s32 i;
    Unk800BD080_15D0 *p;
    ObjectPose *owner;
    s32 rx;
    s32 ry;
    s32 rz;
    ParticleRequest *req;
    s32 x;
    s32 y;
    s32 z;

    req = particlePools->requests;
    for (i = 0; i < particlePools->requestCount; i++, req++) {
        owner = req->owner;
        p = &particlePools->gunShots[req->slot];
        p->ownerFlags = req->ownerFlags;
        x = owner->rotation.vx;
        y = owner->rotation.vy;
        z = owner->rotation.vz;
        sv0.vx = x;
        sv0.vy = y;
        sv0.vz = z;
        buildYxzRotationQ12((SVECTOR *)&sv0, &m);
        gte_SetRotMatrix(&m);
        switch (req->kind) {
        case 0:
            p->flags = 0x20410;
            p->life = 0x25;
            sv0.vx = 0;
            sv0.vy = 0;
            sv0.vz = 0x1580;
            sv1.vx = 0;
            sv1.vy = 0;
            sv1.vz = 0x800;
            break;
        case 1:
            p->flags = 0x20820;
            p->life = 0x18;
            sv0.vx = 0;
            sv0.vy = 0;
            sv0.vz = 0x19C0;
            sv1.vx = 0;
            sv1.vy = 0;
            sv1.vz = 0x990;
            break;
        case 2:
            p->flags = 0x41040;
            p->life = 0x3E;
            sv0.vx = 0;
            sv0.vy = 0;
            sv0.vz = 0x1020;
            sv1.vx = 0;
            sv1.vy = 0;
            sv1.vz = 0x4C0;
            break;
        case 3:
            p->flags = 0x82080;
            p->life = 0x23;
            sv0.vx = 0;
            sv0.vy = 0;
            sv0.vz = 0x1120;
            sv1.vx = 0;
            sv1.vy = 0;
            sv1.vz = 0;
            break;
        case 4:
            p->flags = 0x94103;
            p->life = 0x10;
            sv0.vx = 0;
            sv0.vy = 0;
            sv0.vz = 0x35C0;
            sv1.vx = 0;
            sv1.vy = 0;
            sv1.vz = 0;
            break;
        case 5:
            p->flags = 0x98202;
            p->life = 0x10;
            sv0.vx = 0;
            sv0.vy = 0;
            sv0.vz = 0x2B00;
            sv1.vx = 0;
            sv1.vy = 0;
            sv1.vz = 0x800;
            break;
        }
        gte_ldv0(&sv0);
        gte_rtv0();
        gte_stlvnl(&out0);
        gte_ldv0(&sv1);
        gte_rtv0();
        gte_stlvnl(&out1);
        rx = ry = rz = 0;
        if (~p->flags & 0x10000) {
            rx = (0x4000 - rand()) >> 1;
            ry = (0x4000 - rand()) >> 1;
            rz = (0x4000 - rand()) >> 1;
        }
        if (~p->flags & 2) {
            ry -= 0x3332;
        }
        p->velocity.vx = (out0.vx << 7) + req->velocity->vx + rx;
        p->velocity.vy = (out0.vy << 7) + req->velocity->vy + ry;
        p->velocity.vz = (out0.vz << 7) + req->velocity->vz + rz;
        x = owner->position.vx - p->velocity.vx;
        y = owner->position.vy - p->velocity.vy;
        z = owner->position.vz - p->velocity.vz;
        p->start.vx = x;
        p->start.vy = y;
        p->start.vz = z;
        p->end.vx = x + (out1.vx << 8);
        p->end.vy = y + (out1.vy << 8);
        p->end.vz = z + (out1.vz << 8);
        if (p->ownerFlags & 0x2000) {
            pose.position.vx = p->start.vx;
            pose.position.vy = p->start.vy;
            pose.position.vz = p->start.vz;
            pose.rotation.vx = owner->rotation.vx;
            pose.rotation.vy = owner->rotation.vy;
            pose.rotation.vz = owner->rotation.vz;
            recordReplayShotLaunch((void *)(s32)req->slot, (int)&pose, (int)&p->velocity, req->kind);
        }
    }
    particlePools->requestCount = 0;
}

void recordAndEmitShotImpact(void *a0, int a1);
void recordReplayShotEnd(void *a0);

/* Advances the 128 shots of the pool at 0x15D0 by one frame, in five passes.
   1: lists the live targets (flags 0x4200 of the table at 0x800BCE5C) in the
      scratchpad as whole-unit positions, with a reach and its square per target.
   2: tests each shot's next position against every target of another side,
      first by taxicab distance and then by squared distance. A plain target
      takes the hit at once; one with flags 0x1800 is queued, up to 8.
   3: resolves the queue, with the exact segment test for a shaped target.
   4: clips each shot to the world box and to the ground of the cell or cells
      its step crosses.
   5: ages the shots, moves the survivors, applies gravity and drag, and frees
      the trail of each expired shot.
   The word at 0x38 of a shot holds its owner's
   flags; the side bits are 0x1C0 and 0x2000 marks a shot with a trail. */
typedef struct {
    s32 x, y, z;
    s32 flags;
} ShotTarget;

typedef struct {
    s32 reach;
    s32 reach2;
} ShotRange;

typedef struct {
    Unk800BD080_15D0 *shot;
    Unk800BCE4C *target;
} ShotPair;

#define TARGETS ((ShotTarget *)0x1F800000)

void updateGunShots(void)
{
    ShotRange range[64];
    u8 dead[8];
    ShotPair pairs[8];
    VECTOR at;
    VECTOR hit;
    ShotTarget *tg;
    ShotRange *rg;
    u32 *wp;
    int count;
    int pending;
    int i;
    int j;
    int n;
    WorldBounds *box;
    StageTerrain *grid;
    u16 *cells;

    tg = TARGETS;
    rg = range;
    pending = 0;
    count = 0;
    for (i = 0; i < 64; i++) {
        Unk800BCE4C *t = sceneObjectSlots[i];
        int f = t->flags;
        int x, y, z, r;

        if ((f & 0x4200) == 0x4200) {
            count++;
            x = t->position.vx;
            y = t->position.vy;
            z = t->position.vz;
            r = t->f4A;
            x >>= 12;
            y >>= 12;
            z >>= 12;
            tg->x = x;
            tg->y = y;
            tg->z = z;
            tg->flags = f;
            tg++;
            rg->reach = r * 3;
            rg->reach2 = r * r;
            rg++;
        }
    }
    wp = particlePools->gunShotMasks;
    for (i = 0; i < 128; i += 32, wp++) {
        u32 mask = *wp;
        int bit;

        if (mask == 0) {
            continue;
        }
        for (bit = 0; bit < 32; bit++) {
            Unk800BD080_15D0 *s;
            int vx, vy, vz;
            int px, py, pz;
            int reach;
            int reach2;
            int own;

            if (!(mask & (1 << bit))) {
                continue;
            }
            s = &particlePools->gunShots[i + bit];
            vx = s->velocity.vx;
            vy = s->velocity.vy;
            vz = s->velocity.vz;
            j = (abs(vx) + abs(vy) + abs(vz)) >> 13;
            reach = j;
            px = (s->start.vx + vx) >> 12;
            py = (s->start.vy + vy) >> 12;
            pz = (s->start.vz + vz) >> 12;
            own = s->ownerFlags & 0x1C0;
            reach2 = j * j / 9;
            tg = TARGETS;
            rg = range;
            for (j = 0; j < count; j++, tg++, rg++) {
                Unk800BCE4C *t;
                int side = ~own & 0x1C0;
                int f = tg->flags;
                int dx, dy, dz;

                if (!(f & side)) {
                    continue;
                }
                dx = tg->x - px;
                dy = tg->y - py;
                dz = tg->z - pz;
                if (abs(dx) + abs(dy) + abs(dz) > rg->reach + reach) {
                    continue;
                }
                if (rg->reach2 + reach2 < dx * dx + dy * dy + dz * dz) {
                    continue;
                }
                t = sceneObjectSlots[f & 0x3F];
                if (!(f & 0x1800)) {
                    int sf = s->flags;
                    int id;
                    int loud;
                    int kind;

                    if (sf & 0x400) {
                        t->motionAndHitFlags |= 1;
                    } else if (sf & 0x800) {
                        t->motionAndHitFlags |= 2;
                    } else if (sf & 0x1000) {
                        t->motionAndHitFlags |= 4;
                    } else if (sf & 0x2000) {
                        t->motionAndHitFlags |= 8;
                    } else if (sf & 0x4000) {
                        t->motionAndHitFlags |= 0x10;
                    } else if (sf & 0x8000) {
                        t->motionAndHitFlags |= 0x20;
                    }
                    id = 0x1E;
                    t->hitSourceFlags = s->ownerFlags;
                    loud = 2;
                    s->start.vx = px << 12;
                    s->start.vy = py << 12;
                    s->start.vz = pz << 12;
                    s->life = 0;
                    if (j == 0) {
                        if (s->flags & 0xC0000) {
                            id = 0x2A;
                        } else {
                            id = 0x1F;
                        }
                    } else if (s->flags & 0x40000) {
                        id = 0x28;
                    } else if (s->flags & 0x80000) {
                        id = 0x29;
                        loud = 1;
                    }
                    retriggerGameSampleAtPosition(id, &s->start, loud);
                    sf = s->flags;
                    kind = 0;
                    if (sf & 0x20) {
                        kind = 1;
                    } else if (sf & 0x40) {
                        kind = 2;
                    } else if (sf & 0x80) {
                        kind = 3;
                    } else if (sf & 0x100) {
                        kind = 4;
                    } else if (sf & 0x200) {
                        kind = 5;
                    }
                    recordAndEmitShotImpact(&s->start, kind);
                } else {
                    pairs[pending].shot = s;
                    pairs[pending].target = t;
                    if (pending < 8) {
                        pending++;
                    }
                }
            }
        }
    }
    for (i = 0; i < pending; i++) {
        Unk800BCE4C *t = pairs[i].target;
        Unk800BD080_15D0 *s = pairs[i].shot;
        int f;
        int kind;
        int id;
        int loud;
        int r;

        if ((t->flags & 0x1020) == 0x1020 && (~t->modelFlags & 2)) {
            r = castSegmentAgainstObject(&s->start, &s->velocity, (Unk8009B4EC *)t, &at, (u_long *)0x1F800000);
        } else {
            at.vx = s->start.vx;
            at.vy = s->start.vy;
            at.vz = s->start.vz;
            r = 0;
        }
        if (r > 0x7FFFFFFE) {
            continue;
        }
        f = s->flags;
        if (f & 0x400) {
            t->motionAndHitFlags |= 1;
        } else if (f & 0x800) {
            t->motionAndHitFlags |= 2;
        } else if (f & 0x1000) {
            t->motionAndHitFlags |= 4;
        }
        id = 0x1E;
        t->hitSourceFlags = s->ownerFlags;
        loud = 2;
        s->life = 0;
        f = s->flags;
        if (f & 0x20000) {
            if ((hitSurface & 0xF) == 1) {
                id = 0x23;
            }
        } else if (f & 0x40000) {
            id = 0x28;
            if ((hitSurface & 0xF) == 1) {
                id = 0x23;
            }
        } else if (f & 0x80000) {
            id = 0x29;
            loud = 1;
        }
        retriggerGameSampleAtPosition(id, &at, loud);
        f = s->flags;
        kind = 0;
        if (f & 0x20) {
            kind = 1;
        } else if (f & 0x40) {
            kind = 2;
        } else if (f & 0x80) {
            kind = 3;
        } else if (f & 0x100) {
            kind = 4;
        } else if (f & 0x200) {
            kind = 5;
        }
        recordAndEmitSurfaceShotImpact(&at, hitSurface, kind);
    }
    box = &stageScene->bounds;
    grid = &stageScene->terrain;
    wp = particlePools->gunShotMasks;
    cells = grid->tileMap;
    for (i = 0; i < 128; i += 32, wp++) {
        u32 mask = *wp;
        int bit;

        if (mask == 0) {
            continue;
        }
        for (bit = 0; bit < 32; bit++) {
            Unk800BD080_15D0 *s;
            int id;
            int loud;
            int edge;
            int ox, oy, oz;
            int nx, ny, nz;
            int f;
            int kind;

            if (!(mask & (1 << bit))) {
                continue;
            }
            s = &particlePools->gunShots[i + bit];
            ox = s->start.vx;
            oy = s->start.vy;
            oz = s->start.vz;
            nx = s->velocity.vx + ox;
            ny = s->velocity.vy + oy;
            nz = s->velocity.vz + oz;
            edge = 0;
            if (nx < box->minX) {
                edge = 4;
                nx = box->minX;
            }
            if (box->maxX < nx) {
                edge = 4;
                nx = box->maxX;
            }
            if (ny < box->minY) {
                edge = 3;
                ny = box->minY;
            }
            if (box->maxY < ny) {
                edge = 1;
                ny = box->maxY;
            }
            if (nz < box->minZ) {
                edge = 4;
                nz = box->minZ;
            }
            if (box->maxZ < nz) {
                edge = 4;
                nz = box->maxZ;
            }
            if (edge != 0) {
                id = 0x1E;
                s->life = 0;
                hit.vx = nx;
                hit.vy = ny;
                hit.vz = nz;
                f = s->flags;
                hitSurface = edge;
                loud = 2;
                if (f & 0x20000) {
                    if ((hitSurface & 0xF) == 1) {
                        id = 0x23;
                    }
                } else if (f & 0x40000) {
                    id = 0x28;
                } else if (f & 0x80000) {
                    id = 0x29;
                    loud = 1;
                }
                retriggerGameSampleAtPosition(id, &hit, loud);
                f = s->flags;
                kind = 0;
                if (f & 0x20) {
                    kind = 1;
                } else if (f & 0x40) {
                    kind = 2;
                } else if (f & 0x80) {
                    kind = 3;
                } else if (f & 0x100) {
                    kind = 4;
                } else if (f & 0x200) {
                    kind = 5;
                }
                recordAndEmitSurfaceShotImpact(&hit, hitSurface, kind);
            } else {
                int cx0, cz0, cx1, cz1;
                int cell0, cell1;

                cx0 = (ox >> 23) + 0x80;
                cz0 = (oz >> 23) + 0x80;
                cx1 = (nx >> 23) + 0x80;
                cz1 = (nz >> 23) + 0x80;
                if (cx0 < 0) {
                    cx0 &= 7;
                }
                if (cz0 < 0) {
                    cz0 &= 7;
                }
                if (cx1 < 0) {
                    cx1 &= 7;
                }
                if (cz1 < 0) {
                    cz1 &= 7;
                }
                if (cx0 >= 0x100) {
                    cx0 = (cx0 & 7) + 0xF8;
                }
                if (cz0 >= 0x100) {
                    cz0 = (cz0 & 7) + 0xF8;
                }
                if (cx1 >= 0x100) {
                    cx1 = (cx1 & 7) + 0xF8;
                }
                if (cz1 >= 0x100) {
                    cz1 = (cz1 & 7) + 0xF8;
                }
                cell0 = cx0 + (cz0 << 8);
                cell1 = cx1 + (cz1 << 8);
                at.vx = nx;
                at.vy = ny;
                at.vz = nz;
                if (cell0 == cell1) {
                    int n = cells[cell0] & 0x1FF;
                    TerrainCell *cell;
                    int y0, y1;

                    if (n == 0) {
                        continue;
                    }
                    cell = grid->cellModels[n];
                    y0 = oy >> 12;
                    y1 = ny >> 12;
                    if (y0 < cell->collisionThresholdY && y1 < cell->collisionThresholdY) {
                        continue;
                    }
                    edge = castTerrainAtStart((s32 *)&s->start, (s32 *)&at, (s32 *)&hit, 0x1F800000);
                } else {
                    edge = castTerrainAcrossCells(&s->start, &at, &hit, 0x1F800000);
                }
                if (edge > 0x7FFFFFFE) {
                    continue;
                }
                loud = 2;
                id = 0x1E;
                f = s->flags;
                s->life = 0;
                if (f & 0x20000) {
                    if ((hitSurface & 0xF) == 1) {
                        id = 0x23;
                    }
                } else if (f & 0x40000) {
                    id = 0x28;
                    if ((hitSurface & 0xF) == 1) {
                        id = 0x23;
                    }
                } else if (f & 0x80000) {
                    id = 0x29;
                    loud = 1;
                }
                retriggerGameSampleAtPosition(id, &hit, loud);
                f = s->flags;
                kind = 0;
                if (f & 0x20) {
                    kind = 1;
                } else if (f & 0x40) {
                    kind = 2;
                } else if (f & 0x80) {
                    kind = 3;
                } else if (f & 0x100) {
                    kind = 4;
                } else if (f & 0x200) {
                    kind = 5;
                }
                recordAndEmitSurfaceShotImpact(&hit, hitSurface, kind);
            }
        }
    }
    wp = particlePools->gunShotMasks;
    gte_lddp(0xFA0);
    n = 0;
    for (i = 0; i < 128; i += 32, wp++) {
        u32 mask = *wp;
        int bit;

        if (mask == 0) {
            continue;
        }
        for (bit = 0; bit < 32; bit++) {
            Unk800BD080_15D0 *s;
            int b = 1 << bit;
            int k;
            int f;
            int vx, vy, vz;

            if (!(mask & b)) {
                continue;
            }
            k = i + bit;
            s = &particlePools->gunShots[k];
            if (--s->life < 0) {
                mask &= ~b;
                dead[n] = k;
                n++;
                continue;
            }
            vx = s->velocity.vx;
            vy = s->velocity.vy;
            vz = s->velocity.vz;
            s->start.vx += vx;
            s->start.vy += vy;
            s->start.vz += vz;
            s->end.vx += vx;
            s->end.vy += vy;
            s->end.vz += vz;
            f = ~s->flags;
            if (f & 2) {
                vy += 0x444;
            }
            vx >>= 6;
            vy >>= 6;
            vz >>= 6;
            if (f & 1) {
                gte_mtc2(vx, 9);
                gte_mtc2(vy, 10);
                gte_mtc2(vz, 11);
                gte_gpf12();
                gte_stMAC123(vx, vy, vz);
            }
            s->velocity.vx = vx << 6;
            s->velocity.vy = vy << 6;
            s->velocity.vz = vz << 6;
        }
        *wp = mask;
    }
    for (i = 0; i < n; i++) {
        int k = dead[i];
        Unk800BD080_15D0 *shot = &particlePools->gunShots[k];

        if (shot->ownerFlags & 0x2000) {
            recordReplayShotEnd((void *)k);
        }
    }
}

#undef TARGETS

/* Projects every live particle of the pool into one of six line lists, picked
   by the particle's flag bits 4 to 8 (else the sixth); each list ends with a
   state of -1. Both ends are taken relative to the camera in 1/4096 units and
   must fit 16 bits; near particles are scaled up by 2 or 4 before the
   projection and the depths scaled back down. A depth outside 1..0x77F7
   zeroes the state, which is otherwise the remaining lifetime. */
#define ABS(v) ((v) >= 0 ? (v) : -(v))

void projectGunShotsByKind(Unk80090A74 *a, Unk80090A74 *b, Unk80090A74 *c,
                   Unk80090A74 *d, Unk80090A74 *e, Unk80090A74 *f)
{
    int i;
    int j;
    int range;
    int cx;
    int cy;
    int cz;
    u32 *bits;
    u32 mask;
    Unk800BD080_15D0 *p;
    Unk80090A74 *q;
    int x;
    int y;
    int z;
    int sum;
    int scale;
    int state;
    int depth;
    int screen;
    int dummy;
    VECTOR *camera;

    camera = (VECTOR *)&stageScene->activeCamera->positionX;
    cx = camera->vx;
    cy = camera->vy;
    cz = camera->vz;
    range = stageScene->activeCamera->projectionScale << 2;
    range += stageScene->activeCamera->projectionScale << 3;
    bits = particlePools->gunShotMasks;
    for (i = 0; i < 128; i += 32, bits++) {
        mask = *bits;
        if (mask == 0) {
            continue;
        }
        for (j = 0; j < 32; j++) {
            if (!(mask & (1 << j))) {
                continue;
            }
            p = &particlePools->gunShots[i + j];
            x = (p->start.vx - cx) >> 12;
            y = (p->start.vy - cy) >> 12;
            z = (p->start.vz - cz) >> 12;
            if (ABS(x) > 0x7FFF || ABS(y) > 0x7FFF || ABS(z) > 0x7FFF) {
                continue;
            }
            sum = ABS(x) + ABS(y) + ABS(z);
            if (sum > range) {
                scale = 0;
            } else if (sum > (range >> 1)) {
                scale = 1;
            } else {
                scale = 2;
            }
            x <<= scale;
            y <<= scale;
            z <<= scale;
            gte_mtc2((x & 0xFFFF) | (y << 16), 0);
            gte_mtc2(z, 1);
            x = (p->end.vx - cx) >> 12;
            y = (p->end.vy - cy) >> 12;
            z = (p->end.vz - cz) >> 12;
            if (ABS(x) > 0x7FFF || ABS(y) > 0x7FFF || ABS(z) > 0x7FFF) {
                continue;
            }
            x <<= scale;
            y <<= scale;
            z <<= scale;
            gte_mtc2((x & 0xFFFF) | (y << 16), 2);
            gte_mtc2(z, 3);
            gte_rtpt();
            /* one variable: the flag word picks the list, then it holds the
               lifetime that becomes the line's state */
            state = p->flags;
            if (state & 0x10) {
                q = a++;
            } else if (state & 0x20) {
                q = b++;
            } else if (state & 0x40) {
                q = c++;
            } else if (state & 0x80) {
                q = d++;
            } else if (state & 0x100) {
                q = e++;
            } else {
                q = f++;
            }
            state = p->life;
            gte_mfc2_n(depth, 17);
            if (depth <= 0 || depth >= 0x77F8) {
                state = 0;
            }
            depth >>= scale;
            gte_mfc2_n(screen, 12);
            q->startXY = screen;
            q->startDepth = depth;
            gte_mfc2(dummy, 12);
            gte_mfc2_n(depth, 18);
            if (depth <= 0 || depth >= 0x77F8) {
                state = 0;
            }
            depth >>= scale;
            gte_mfc2_n(screen, 13);
            q->endXY = screen;
            q->endDepth = depth;
            q->drawLife = state;
        }
    }
    a->drawLife = -1;
    b->drawLife = -1;
    c->drawLife = -1;
    d->drawLife = -1;
    e->drawLife = -1;
    f->drawLife = -1;
}

void resetParticlePools(void)
{
    ParticlePools *p = particlePools;
    int i;

    p->projectileTargetMaskHi = 0;
    p->projectileTargetMaskLo = 0;
    for (i = 0; i < 64; i++) {
        p->slots[i] = 0xFF;
        p->users[i] = 0;
        p->owners[i] = 0;
    }
    p->requestCount = 0;
    for (i = 3; i >= 0; i--)
        p->gunShotMasks[i] = 0;
    p->weaponProjectileMask = 0;
    p->delayedEffectMask = 0;
}

void allocateParticlePools(void)
{
    particlePools = allocResidentBytes(sizeof(ParticlePools));
    resetParticlePools();
}

void updateMissionProjectiles(void)
{
    launchQueuedGunShots();
    updateGunShots();
    updateWeaponProjectiles();
    tickDelayedEffects();
}

u_long *drawGunShots(u_long *ot, u_long *prim)
{
    Unk80090A74 buf1[129];
    Unk80090A74 buf2[129];
    Unk80090A74 buf3[129];
    Unk80090A74 buf4[129];
    Unk80090A74 buf5[129];
    Unk80090A74 buf6[129];
    u_long *r;

    projectGunShotsByKind(buf1, buf2, buf3, buf4, buf5, buf6);
    r = drawGun1TracerLines(buf1, ot, prim);
    r = drawGun2TracerQuads(buf2, ot, (POLY_FT4 *)r);
    r = drawGun3TracerQuads(buf3, ot, (POLY_FT4 *)r);
    r = drawGun4ProjectileQuads(buf4, ot, r);
    return drawGun6TracerQuads(buf6, ot, (POLY_FT4 *)r);
}

void setPlaybackProjectilePose(int index, int flags, ObjectPose *pose)
{
    Unk800BD080_C8 *slot = particlePools->weaponProjectiles;

    slot += index;

    particlePools->weaponProjectileMask |= 1U << index;
    slot->modelSelector = flags;
    slot->renderFlags = flags >> 8;
    slot->positionX = pose->position.vx;
    slot->positionY = pose->position.vy;
    slot->positionZ = pose->position.vz;
    slot->pitch = pose->rotation.vx;
    slot->yaw = pose->rotation.vy;
    slot->roll = pose->rotation.vz;
}

void clearPlaybackProjectile(int index)
{
    particlePools->weaponProjectileMask &= ~(1U << index);
}

/* Starts particle `slot` of the pool stepReplayGunShots steps: marks it live, sets
   its flags and lifetime by kind, puts both ends at pos (the second pushed
   out along the facing that follows pos, by a length that depends on the
   kind) and stores the velocity. An unknown kind leaves the offset vector
   unset, as retail does. */
void launchReplayGunShot(int slot, ObjectPose *pose, VECTOR *velocity, int kind)
{
    MATRIX m;
    VECTOR out;
    SVECTOR sv;
    Unk800BD080_15D0 *e;
    u32 *mask;

    mask = particlePools->gunShotMasks;
    mask += slot >> 5;
    *mask |= 1 << (slot & 0x1F);
    buildYxzRotationQ12(&pose->rotation, &m);
    gte_SetRotMatrix(&m);
    e = &particlePools->gunShots[slot];
    switch (kind) {
    case 0:
        e->flags = 0x20410;
        e->life = 0x25;
        sv.vx = 0;
        sv.vy = 0;
        sv.vz = 0x800;
        break;
    case 1:
        e->flags = 0x20820;
        e->life = 0x18;
        sv.vx = 0;
        sv.vy = 0;
        sv.vz = 0x990;
        break;
    case 2:
        e->flags = 0x41040;
        e->life = 0x3E;
        sv.vx = 0;
        sv.vy = 0;
        sv.vz = 0x4C0;
        break;
    case 3:
        e->flags = 0x82080;
        e->life = 0x23;
        sv.vx = 0;
        sv.vy = 0;
        sv.vz = 0;
        break;
    case 4:
        e->flags = 0x94103;
        e->life = 0x10;
        sv.vx = 0;
        sv.vy = 0;
        sv.vz = 0;
        break;
    case 5:
        e->flags = 0x98202;
        e->life = 0x10;
        sv.vx = 0;
        sv.vy = 0;
        sv.vz = 0x800;
        break;
    }
    gte_ldv0(&sv);
    gte_rtv0();
    gte_stlvnl(&out);
    e->start.vx = pose->position.vx;
    e->start.vy = pose->position.vy;
    e->start.vz = pose->position.vz;
    e->end.vx = e->start.vx + (out.vx << 8);
    e->end.vy = e->start.vy + (out.vy << 8);
    e->end.vz = e->start.vz + (out.vz << 8);
    e->velocity.vx = velocity->vx;
    e->velocity.vy = velocity->vy;
    e->velocity.vz = velocity->vz;
}

void markReplayGunShotForExpiry(int a0)
{
    Unk800BD080_15D0 *entry = &particlePools->gunShots[a0];

    entry->life = 0;
}

/* Steps the 128 particles of the pool at +0x15D0 (60 bytes each, live ones
   marked in the four mask words at +0x33D0): counts the lifetime down and
   clears the bit when it runs out, adds the velocity to the two positions,
   then, by the complement of the flag word, adds gravity (bit 1) and scales
   the velocity by 4000/4096 through GPF (bit 0). */
void stepReplayGunShots(void)
{
    u32 *mask;
    int i;
    int j;
    u32 m;

    mask = (u32 *)((char *)particlePools + 0x33D0);
    gte_mtc2(4000, 8);
    for (i = 0; i < 0x80; i += 0x20, mask++) {
        m = *mask;
        if (m == 0) {
            continue;
        }
        for (j = 0; j < 0x20; j++) {
            int bit;
            int *p;
            int flags;
            int vx;
            int vy;
            int vz;

            bit = 1 << j;
            if (!(m & bit)) {
                continue;
            }
            p = (int *)((char *)particlePools + 0x15D0 + (i + j) * 60);
            if (--p[1] < 0) {
                m &= ~bit;
                continue;
            }
            vx = p[10];
            vy = p[11];
            vz = p[12];
            p[2] += vx;
            p[3] += vy;
            p[4] += vz;
            p[6] += vx;
            p[7] += vy;
            p[8] += vz;
            flags = ~p[0];
            if (flags & 2) {
                vy += 0x444;
            }
            vx >>= 6;
            vy >>= 6;
            vz >>= 6;
            if (flags & 1) {
                gte_mtc2(vx, 9);
                gte_mtc2(vy, 10);
                gte_mtc2(vz, 11);
                gte_gpf12();
                gte_mfc2(vx, 25);
                gte_mfc2(vy, 26);
                gte_mfc2(vz, 27);
            }
            p[10] = vx << 6;
            p[11] = vy << 6;
            p[12] = vz << 6;
        }
        *mask = m;
    }
}

void updatePlaybackProjectiles(void)
{
    stepReplayGunShots();
}

s32 getPlayerControlFlags(void)
{
    return playerFlightState->controlFlags;
}

extern u16 cameraBonusOffsets[8][2];
extern u16 cameraZeroOffsets[8][2];
extern u16 cameraNonzeroOffsets[8][2];

static inline void addCameraOffset(u16 offsets[][2], int frame)
{
    stageScene->drawOffsetX += offsets[frame][0];
    stageScene->drawOffsetY += offsets[frame][1];
    stageScene->centerOffsetX += offsets[frame][0];
    stageScene->centerOffsetY += offsets[frame][1];
}

void addCameraShake(s32 mode)
{
    int frame;

    if (stageScene->activeCamera->mode & 3) {
        frame = gameDisplayState->frameCounter & 7;
        if (mode == 1) {
            addCameraOffset(cameraBonusOffsets, frame);
        }
        if (mode == 0) {
            addCameraOffset(cameraZeroOffsets, frame);
        } else {
            addCameraOffset(cameraNonzeroOffsets, frame);
        }

        if (stageScene->drawOffsetX >= 7)
            stageScene->drawOffsetX = 6;
        if (stageScene->drawOffsetY >= 7)
            stageScene->drawOffsetY = 6;
        if (stageScene->centerOffsetX >= 7)
            stageScene->centerOffsetX = 6;
        if (stageScene->centerOffsetY >= 7)
            stageScene->centerOffsetY = 6;
    }
}

EffectHandler effectPhase0[5] = {
    updateNearMissileLaunch, updateFarMissileLaunch, updateBallisticProjectileLaunch, updateUnguidedProjectileLaunch, advanceTargetStrikeSubstate
};

EffectHandler effectPhase1[5] = {
    updateMissileLeadSlot0, updateMissileLeadSlot1, updateTerrainMissileGuidance, updateSplittingMissileGuidance, updateSplitMissileChildGuidance
};

EffectHandler effectPhase2[5] = {
    handleWeaponProjectileImpact, handleFanExplosionImpact, emitProjectileImpactAtTarget, handleRingExplosionImpact, ignoreEffectPhase
};

u16 cameraBonusOffsets[8][2] = {
    {0, 2}, {5, 6}, {6, 6}, {0, 2}, {5, 3}, {0, 2}, {6, 4}, {3, 1}
};

u16 cameraZeroOffsets[8][2] = {
    {0, 0}, {1, 0}, {1, 2}, {2, 0}, {0, 1}, {1, 2}, {0, 1}, {1, 1}
};

u16 cameraNonzeroOffsets[8][2] = {
    {0, 0}, {0, 1}, {0, 0}, {0, 1}, {0, 0}, {0, 1}, {0, 0}, {0, 1}
};
