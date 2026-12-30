#include "ace3/weapon_effects.h"

extern u16 *hitNormal;

DelayedEffect *queueDelayedEffect(int source, int target, unsigned short effect, int delay)
{
    u32 used = particlePools->delayedEffectMask;
    s32 i;
    DelayedEffect *entry;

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
    DelayedEffect *r;
    SceneObject *p;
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

WeaponProjectile *allocateWeaponProjectile(s32 kind, void *launchPose, void *launchVelocity, s32 owner)
{
    u32 flags = particlePools->weaponProjectileMask;
    s32 i;
    u32 one;
    WeaponProjectile *r;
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
    r->positionX = ((s32 *)launchPose)[0];
    r->positionY = ((s32 *)launchPose)[1];
    r->positionZ = ((s32 *)launchPose)[2];
    r->pitch = ((s16 *)launchPose)[8];
    r->yaw = ((s16 *)launchPose)[9];
    r->roll = ((s16 *)launchPose)[10];
    r->velocityX = ((s32 *)launchVelocity)[0];
    r->velocityY = ((s32 *)launchVelocity)[1];
    r->velocityZ = ((s32 *)launchVelocity)[2];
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
        SceneObject *target = sceneObjectSlots[ownerIndex];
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

WeaponProjectile *spawnPresetMissile(s32 kind, void *launchPose, void *launchVelocity, s32 owner, s32 flags)
{
    WeaponProjectile *p;
    s32 a, b, c;

    p = allocateWeaponProjectile(kind, launchPose, launchVelocity, owner);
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
        a = worldDistance(launchPose, p->targetPosition) >= 5000;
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

WeaponProjectile *spawnBallisticAreaProjectile(s32 kind, void *launchPose, void *launchVelocity, s32 owner)
{
    WeaponProjectile *p = allocateWeaponProjectile(kind, launchPose, launchVelocity, owner);
    s32 f0;

    if (p == 0)
        return 0;

    p->effectMask = 0x2000;
    p->modelSelector = 4;
    p->phase0Index = 2;
    p->life = 0x12C;
    p->effectRange = 0x190;
    f0 = p->flags;
    p->phase1Index = 0;
    p->phase2Index = 0;
    p->effectDelayDivisor = 0xC0;
    p->flags = f0 | 0x10;
    return p;
}

WeaponProjectile *spawnBoostedAreaProjectile(s32 kind, void *launchPose, void *launchVelocity, s32 owner)
{
    WeaponProjectile *p;

    p = allocateWeaponProjectile(kind, launchPose, launchVelocity, owner);
    if (p == 0)
    {
        return 0;
    }
    p->effectMask = 0x200;
    p->modelSelector = 4;
    p->phase0Index = 2;
    p->phase2Index = 3;
    p->life = 0xF0;
    p->effectRange = 0x400;
    p->effectDelayDivisor = 0xC0;
    p->phase1Index = 0;
    p->velocityX = p->velocityX + (p->velocityX >> 1);
    p->velocityY = p->velocityY + (p->velocityY >> 1);
    p->velocityZ = p->velocityZ + (p->velocityZ >> 1);
    p->flags |= 0x10;
    return p;
}

WeaponProjectile *spawnWideAreaProjectileWithTrail(s32 kind, void *launchPose, void *launchVelocity, s32 owner)
{
    WeaponProjectile *p;

    p = allocateWeaponProjectile(kind, launchPose, launchVelocity, owner);
    if (p == 0) {
        return 0;
    }
    p->effectMask = 0x400;
    p->modelSelector = 4;
    p->phase0Index = 2;
    p->phase2Index = 1;
    p->life = 0xF0;
    p->effectRange = 0x4EC;
    p->effectDelayDivisor = 0xC0;
    p->velocityX += p->velocityX >> 1;
    p->velocityY += p->velocityY >> 1;
    p->phase1Index = 0;
    p->flags |= 0x10;
    p->velocityZ += p->velocityZ >> 1;
    p->flags |= 0x40;
    return p;
}

WeaponProjectile *spawnUnguidedProjectile(s32 kind, void *launchPose, void *launchVelocity, s32 owner)
{
    WeaponProjectile *p;

    p = allocateWeaponProjectile(kind, launchPose, launchVelocity, owner);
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

WeaponProjectile *spawnQuickLaunchMissile(s32 kind, void *launchPose, void *launchVelocity, s32 owner)
{
    WeaponProjectile *p;
    u8 v;

    p = allocateWeaponProjectile(kind, launchPose, launchVelocity, owner);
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

int spawnTerrainGuidedMissile(s32 kind, void *launchPose, void *launchVelocity, s32 owner)
{
    WeaponProjectile *p;

    p = allocateWeaponProjectile(kind, launchPose, launchVelocity, owner);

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

WeaponProjectile *spawnSplittingMissile(s32 kind, void *launchPose, void *launchVelocity, s32 owner)
{
    WeaponProjectile *p = allocateWeaponProjectile(kind, launchPose, launchVelocity, owner);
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
    if (owner != -1) {
        d = worldDistance(launchPose, &sceneObjectSlots[owner & 0x3F]->position);
        if (owner & 0x20) {
            p->splitDistance = (d >> 2) + (d >> 1);
        } else {
            p->splitDistance = (d * 972) >> 10;
        }
        p->guidanceDistance = d;
    }
    return p;
}

WeaponProjectile *spawnSplitMissileChild(s32 kind, void *launchPose, void *launchVelocity, s32 owner)
{
    WeaponProjectile *p = allocateWeaponProjectile(kind, launchPose, launchVelocity, owner);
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
    if (owner & 0x20) {
        p->life = 0x96;
        p->turnLimit = 0x18;
        p->launchAcceleration = 0x1000;
        p->guidanceAcceleration = 0x1000;
        p->effectRange = 0x280;
        p->speedThreshold = 0x3C000;
        p->effectDelayDivisor = 0xC0;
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

WeaponProjectile *spawnDelayedTargetStrike(s32 kind, void *launchPose, void *launchVelocity, s32 owner)
{
    WeaponProjectile *p;

    p = allocateWeaponProjectile(kind, launchPose, launchVelocity, owner);
    if (p == 0)
    {
        return 0;
    }
    p->effectMask = 0x800;
    p->phase0Index = 4;
    p->phase2Index = 2;
    p->effectRange = 0x10;
    p->modelSelector = 0;
    p->life = 0;
    p->velocityX = 0;
    p->velocityY = 0;
    p->velocityZ = 0;
    p->effectDelayDivisor = 1;
    p->flags |= 0x20;
    return p;
}

WeaponProjectile *spawnQuickTargetStrike(s32 kind, void *launchPose, void *launchVelocity, s32 owner)
{
    WeaponProjectile *p = allocateWeaponProjectile(kind, launchPose, launchVelocity, owner);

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
    p->effectRange = 1;
    p->effectDelayDivisor = 1;
    p->flags |= 0x20;
    return p;
}

void copyThreeWordsToFixedOffset(int *a0, int *a1)
{
    a0[0x12] = a1[0];
    a0[0x13] = a1[1];
    a0[0x14] = a1[2];
}

void updateNearMissileLaunch(WeaponProjectile *projectile)
{
    switch (projectile->substate) {
    case 0:
        projectile->substate++;
    case 1:
        if (projectile->phaseTicks > projectile->launchDelay) {
            if (projectile->flags & 1) {
                projectile->substate++;
            } else {
                projectile->phase = 1;
                projectile->substate = 0;
                projectile->phaseTicks = -1;
            }
        }
        projectile->speedGain += projectile->launchAcceleration;
        projectile->localVelocityZ = projectile->speedGain + projectile->initialSpeed;
        projectile->flags |= 0x4000;
        break;
    case 2:
        break;
    }
    if (projectile->flags & 8) {
        s32 lim = projectile->turnLimit << 2;
        s32 v = projectile->roll;

        if (abs(v) > lim) {
            projectile->rollDelta = lim;
            if (v >= 0) {
                projectile->rollDelta = -lim;
            }
        } else {
            projectile->rollDelta = -projectile->roll;
            projectile->flags &= ~8;
        }
        projectile->flags |= 0x2000;
    }
}

void updateFarMissileLaunch(WeaponProjectile *r)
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
static inline void updateLeadGuidance(WeaponProjectile *p, int allowDirect)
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

void updateMissileLeadSlot1(WeaponProjectile *p)
{
    updateLeadGuidance(p, 1);
}

void updateMissileLeadSlot0(WeaponProjectile *p)
{
    updateLeadGuidance(p, 1);
}

void updateTerrainMissileGuidance(WeaponProjectile *p)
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

void updateSplittingMissileGuidance(WeaponProjectile *entry)
{
    ReplaySubjectPose a;
    updateMissileLeadSlot0(entry);
    if (entry->guidanceDistance < entry->splitDistance) {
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

void updateSplitMissileChildGuidance(WeaponProjectile *p)
{
    updateLeadGuidance(p, 0);
}

void handleWeaponProjectileImpact(WeaponProjectile *entry)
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

void updateBallisticProjectileLaunch(WeaponProjectile *entry)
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

void advanceTargetStrikeSubstate(WeaponProjectile *entry)
{
    if (entry->substate == 0)
        entry->substate++;
}

void handleFanExplosionImpact(WeaponProjectile *entry)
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

void emitProjectileImpactAtTarget(WeaponProjectile *entry)
{
    SceneObject *src;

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

void handleRingExplosionImpact(WeaponProjectile *entry)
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

void updateUnguidedProjectileLaunch(WeaponProjectile *entry)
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

void ignoreEffectPhase(WeaponProjectile *entry)
{
}

/* Visit the slots active at frame start. Read the counter after the handler. */
void dispatchEffectPhases(void)
{
    u32 mask = particlePools->weaponProjectileMask;
    WeaponProjectile *p;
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
    WeaponProjectile *slot;
    SceneObject *obj;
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

#define SLOT_ABS(x) ((x) >= 0 ? (x) : -(x))

void resolveWeaponProjectileCollisions(void)
{
    CollisionRadius radii[64];
    CollisionWork work;
    VECTOR hit;
    u32 active;
    CollisionTarget *targets = (CollisionTarget *)0x1F800000;
    CollisionRadius *r = radii;
    SceneObject *obj;
    WeaponProjectile *slot;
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
        SceneObject *obj = sceneObjectSlots[i];
        flags = obj->flags;
        if ((flags & 0x4200) == 0x4200) {
            count++;
            radius = obj->weaponHitRadius;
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
            SceneObject *obj;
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
        WeaponProjectile *slot;
        obj = work.pairs[i].obj;
        slot = work.pairs[i].slot;
        if ((obj->flags & 0x1020) == 0x1020 && (~obj->modelFlags & 2)) {
            result = castSegmentAgainstObject((VECTOR *)&slot->positionX, (VECTOR *)&slot->velocityX,
                                   (CastObjectView *)obj, &work.result.point, (u_long *)0x1F800000);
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

void queueEffectsInRange(WeaponProjectile *p, int range)
{
    int i;
    int limit = range * 3;
    s32 px = p->positionX;
    s32 py = p->positionY;
    s32 pz = p->positionZ;
    s32 mask = p->sourceFlags & 0x1C0;
    SceneObject *e;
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
        if (SLOT_ABS(dx) + SLOT_ABS(dy) + SLOT_ABS(dz) + e->weaponHitRadius > limit)
            continue;
        d = worldDistance(&e->position, &p->positionX);
        if (range < d)
            continue;
        queueDelayedEffect(p->sourceFlags, flags, p->effectMask, d / p->effectDelayDivisor);
    }
}

#undef SLOT_ABS

void queueTargetedEffect(WeaponProjectile *p)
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
    queueDelayedEffect(source, target, (u16)p->effectMask, p->effectRange / p->effectDelayDivisor);
}

void moveWeaponProjectiles(void)
{
    u32 active = particlePools->weaponProjectileMask;
    WeaponProjectile *slot;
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
    WeaponProjectile *e;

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
            queueEffectsInRange(e, e->effectRange);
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
                    SceneObject *obj = sceneObjectSlots[owner & 0x3F];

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
