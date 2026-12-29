#include "common.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

PrimaryObjectBinding *primaryObjectBindings;
SecondaryObjectBinding *secondaryObjectBindings;
MissionObjectStep *missionObjectSteps;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(ObjectController) == 0xB8, "target state stride");
_Static_assert(__builtin_offsetof(ObjectController, localTargetDelta) == 0xA4, "target vector");
_Static_assert(sizeof(PrimaryObjectBinding) == 0x40, "object slot stride");
_Static_assert(__builtin_offsetof(PrimaryObjectBinding, destructionScript) == 0x34, "object event pointer");
#endif

s32 computeObjectSpeedLimits(s32 y, s32 *out0, s32 *midSpeed, s32 *out2);

s32 updateObjectForwardSpeed(s32 idx)
{
    s32 lowSpeed;
    s32 midSpeed;
    s32 highSpeed;
    SceneObject *o = sceneObjectSlots[idx];
    ObjectController *a = &objectControllers[idx];
    PrimaryFlightProfile *lim = primaryObjectBindings[idx].flightParams;
    s32 rate;
    s32 step;
    s32 lo;
    s32 hi;
    s32 tgt;
    s32 n;
    s32 d;

    if (objectSlotState[idx] == 0) {
        return 1;
    }
    rate = lim->accelerationLimit;
    step = primaryObjectBindings[idx].behaviorParams->responseScale + 1;
    computeObjectSpeedLimits(o->position.vy, &lowSpeed, &midSpeed, &highSpeed);
    lo = lim->minSpeed;
    tgt = lim->cruiseSpeed;
    hi = lim->maxSpeed;
    switch (a->speedMode) {
    case 0:
        tgt = lim->cruiseSpeed;
        break;
    case 1:
        tgt = lim->maxSpeed;
        break;
    case 2:
        tgt = lim->minSpeed;
        break;
    case 3:
        tgt = midSpeed;
        break;
    case 4: {
        SceneObject *t;

        n = a->actionTargetSlot;
        t = sceneObjectSlots[n];
        if (n == 0 || a->pursuitTargetSlot == 0) {
            if (a->localGoalDelta.vz >= 0) {
                tgt = midSpeed + a->goalDistance * 8;
            } else {
                tgt = midSpeed;
            }
        } else if (o->flags & 0x40) {
            if (a->localGoalDelta.vz >= 0) {
                tgt = t->localVelocity.vz + a->goalDistance * 8;
            } else {
                tgt = lim->cruiseSpeed;
            }
        } else {
            tgt = lim->cruiseSpeed;
        }
        break;
    }
    case 5: {
        SceneObject *t;

        rate = 0x100;
        step = 8;
        n = a->actionTargetSlot;
        t = sceneObjectSlots[n];
        if (n == 0) {
            tgt = midSpeed;
        } else {
            tgt = t->localVelocity.vz;
        }
        if (a->localGoalDelta.vz < 0) {
            d = -a->goalDistance;
        } else {
            d = a->goalDistance;
        }
        if (a->goalDistance > 0x4000) {
            d <<= 3;
        }
        tgt += d;
        break;
    }
    case 6: {
        SceneObject *t;

        t = sceneObjectSlots[a->actionTargetSlot];
        if (a->localGoalDelta.vz < 0) {
            tgt = lim->cruiseSpeed;
        } else {
            s32 gap = a->goalDistance;

            tgt = t->localVelocity.vz + gap;
        }
        break;
    }
    case 7: {
        SceneObject *t;

        n = a->actionTargetSlot;
        t = sceneObjectSlots[n];
        if (n == 0) {
            tgt = midSpeed;
        } else {
            tgt = t->localVelocity.vz;
        }
        if (a->localGoalDelta.vz < 0) {
            d = -a->goalDistance;
        } else {
            d = a->goalDistance;
        }
        if (a->goalDistance > 0x4000) {
            d <<= 3;
        }
        tgt += d;
        break;
    }
    case 8:
        rate = 0x100;
        step = 8;
        tgt = midSpeed - (midSpeed >> 3);
        break;
    case 9:
        return 0;
    case 10:
        tgt = lo;
        lo = 0;
        rate = 0x100;
        step = 8;
        break;
    }
    if (hi < tgt) {
        tgt = hi;
    } else if (tgt < lo) {
        tgt = lo;
    }
    tgt -= o->localVelocity.vz;
    if (a->forwardAcceleration < tgt) {
        a->forwardAcceleration += step;
    } else if (tgt < a->forwardAcceleration) {
        a->forwardAcceleration -= step;
    }
    if (rate < a->forwardAcceleration) {
        a->forwardAcceleration = rate;
    } else if (a->forwardAcceleration < -rate) {
        a->forwardAcceleration = -rate;
    }
    o->motionAndHitFlags |= 0x200000;
    o->localVelocity.vz += a->forwardAcceleration;
    if (hi < o->localVelocity.vz) {
        o->localVelocity.vz = hi;
    } else if (o->localVelocity.vz < lo) {
        o->localVelocity.vz = lo;
    }
    return 0;
}

void getLocalPositionDelta(void *a, void *b, VECTOR *c)
{
    MATRIX m;
    VECTOR v;

    buildTransposedYxzRotationQ12((SVECTOR *)((char *)a + 0x10), &m);
    v.vx = (((VECTOR *)b)->vx - ((VECTOR *)a)->vx) >> 12;
    v.vy = (((VECTOR *)b)->vy - ((VECTOR *)a)->vy) >> 12;
    v.vz = (((VECTOR *)b)->vz - ((VECTOR *)a)->vz) >> 12;
    ApplyMatrixLV(&m, &v, c);
}

void rotatePositionDelta(VECTOR *a, MATRIX *m, VECTOR *b, VECTOR *out)
{
    VECTOR v;

    v.vx = (b->vx - a->vx) >> 12;
    v.vy = (b->vy - a->vy) >> 12;
    v.vz = (b->vz - a->vz) >> 12;
    ApplyMatrixLV(m, &v, out);
}

int angleFromForward(int *p) {
    int x, y, s, shift, r;

    x = p[0];
    y = p[1];
    s = abs(x) + abs(y);
    if (s <= 0x57FFF) {
        if (s <= 0xAFFF) {
            shift = 0;
        } else {
            shift = 3;
        }
        r = SquareRoot0((x >> shift) * (x >> shift) + (y >> shift) * (y >> shift)) << shift;
    } else {
        r = 0x100000;
    }
    return abs(angleAtan2(r, p[2]));
}

static inline s32 greater(s32 a, s32 b)
{
    if (a > b)
        return a;
    return b;
}

s32 maxAxisAngle(VECTOR *v)
{
    s32 extent = greater(abs(v->vx), abs(v->vy));

    return abs(angleAtan2(extent, v->vz));
}

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(SceneObject, position) == 8, "object position");
_Static_assert(__builtin_offsetof(SceneObject, rotation) == 24, "object angles");
#endif
s32 transformLocalPoint(ObjectPose *pose, VECTOR *local, VECTOR *out)
{
    MATRIX m;

    buildYxzRotationQ12(&pose->rotation, &m);
    ApplyMatrixLV(&m, local, out);

    out->vx += pose->position.vx;
    out->vy += pose->position.vy;
    out->vz += pose->position.vz;

    return 0;
}

void refreshObjectTargetRanges(void)
{
    updateTargetRanges();
    copyLinkedTargetRanges();
    updateControllerTargetGeometry();
    updateTargetRangeCounters();
}

int updateTargetRanges(void)
{
    SceneObject *self = sceneObjectSlots[0];
    int i;

    buildTransposedYxzRotationQ12(&self->rotation, &objectViewState.rotation);
    for (i = 2; i < 64; i++) {
        SceneObject *obj = sceneObjectSlots[i];
        ObjectSlotState *target = objectSlotState[i];

        obj->flags &= ~0x2000;
        if (~obj->flags & 0x4000)
            continue;
        if (objectSlotFlags[i] & 0x400000)
            continue;
        target->trackingFlags = 0;
        /* Stagger full distance checks for sentinel and far targets. */
        if (target->playerDistance == 0x100000) {
            if (i != (stageScene->sceneTicks & 63))
                continue;
        } else if (target->playerDistance > 0x84D0) {
            if ((i & 15) != (stageScene->sceneTicks & 15))
                continue;
        }
        target->playerDistance = worldDistance(&obj->position, &self->position);
        if (i < 32) {
            if (target->playerDistance < 0x84D0)
                target->trackingFlags |= 0x80;
        } else if (target->playerDistance < 0x3000) {
            target->trackingFlags |= 0x80;
        }
        if (target->playerDistance > 0x7FFF)
            continue;
        target->trackingFlags |= 1;
        obj->flags |= 0x2000;
        if (target->playerDistance > 0x7FFF)
            continue;
        target->trackingFlags |= 0x1000000;
        rotatePositionDelta(&self->position, &objectViewState.rotation, &obj->position, (VECTOR *)&target->playerLocalX);
        target->angleFromForward = angleFromForward(&target->playerLocalX);
        if (target->angleFromForward < 0x600)
            target->trackingFlags |= 2;
        if (target->playerDistance < 0x3000 && target->angleFromForward < 0x600)
            target->trackingFlags |= 0x40;
        if (target->playerDistance < 0x2000 && target->angleFromForward < 0x600)
            target->trackingFlags |= 4;
        if (target->playerDistance < objectViewState.targetRangeLimit) {
            target->trackingFlags |= 0x100;
            if (target->angleFromForward < objectViewState.targetAngleLimit)
                target->trackingFlags |= 8;
            if (target->angleFromForward < 0x600)
                target->trackingFlags |= 0x10;
        }
        if (target->playerDistance < objectViewState.closeTargetRange && (target->trackingFlags & 2))
            target->trackingFlags |= 0x20;
    }
    return 0;
}

s32 updateControllerTargetGeometry(void)
{
    int i;
    SceneObject *plane;
    ObjectController *p;
    VECTOR *target;

    for (i = 2; i < 0x20; i++) {
        plane = sceneObjectSlots[i];
        p = &objectControllers[i];
        if (~plane->flags & 0xC000)
            continue;
        if (objectSlotFlags[i] & 0x20) {
            target = &p->steeringGoal.position;
            p->goalDistance = worldDistance(&plane->position, target);
            getLocalPositionDelta(&plane->position, target, &p->localGoalDelta);
            p->goalAngle = angleFromForward((int *)&p->localGoalDelta);
            objectSlotFlags[i] &= ~0x20;
        }

        if (p->pursuitTargetSlot != 0xFF) {
            target = &sceneObjectSlots[p->pursuitTargetSlot]->position;
            p->targetDistance = worldDistance(&plane->position, target);
            getLocalPositionDelta(&plane->position, target, &p->localTargetDelta);
            p->targetAngle = angleFromForward((int *)&p->localTargetDelta);
            if ((s32)p->targetDistance < 0x2000)
                p->closeTargetCounter += 0x10;
        } else {
            p->targetDistance = p->goalDistance;
            p->localTargetDelta = p->localGoalDelta;
            p->targetAngle = p->goalAngle;
            p->closeTargetCounter = 0;
        }
    }
    return 0;
}

s32 updateTargetRangeCounters(void)
{
    int i;
    PrimaryObjectBinding *q = &primaryObjectBindings[2];
    SceneObject **p = &sceneObjectSlots[2];
    ObjectSlotState *a;

    for (i = 2; i < 0x40; q++, i++, p++) {
        a = objectSlotState[i];
        if ((~(*p)->flags & 0xC000) != 0)
            continue;
        if (a == 0)
            continue;
        if (a->trackingFlags & 0x40) {
            s16 s = a->tracking40Ticks;
            if (s < 0x7FFF)
                a->tracking40Ticks = s + 1;
        } else {
            a->tracking40Ticks = 0;
        }
        if (a->trackingFlags & 0x8) {
            s16 s = a->tracking08Ticks;
            if (s < 0x7FFF)
                a->tracking08Ticks = s + 1;
        } else {
            a->tracking08Ticks = 0;
        }
        if (i < 0x20) {
            if (a->trackingFlags & 0x4) {
                PrimaryBehaviorProfile *r = q->behaviorParams;
                s16 t = ++a->tracking04Ticks;
                if (t >= r->tracking04TickThreshold)
                    a->trackingFlags |= 0x2000000;
            } else {
                a->tracking04Ticks = 0;
            }
        }
    }
    return 0;
}

void processObjectRemovalsHitsAndLinks(void)
{
    tickObjectRemovalCountdowns();
    applyObjectHits();
    propagateLinkedObjectDestruction();
    reconcileObjectLinks();
}

void tickObjectRemovalCountdowns(void) {
    int i;
    int *p;
    int *q;
    unsigned char *c;

    for (i = 2; i < 0x40; i++) {
        p = (int *)(sceneObjectSlots[i]);
        q = &objectSlotFlags[i];
        if ((~*q) & 4)
            continue;
        c = &objectCountdowns[i];
        if (*c != 0) {
            *c = *c - 1;
            if (*c != 0)
                continue;
        }
        *q = *q & ~4;
        *p = *p & ~0x4000;
    }
}

void flushPendingObjectRemovals(void)
{
    int i;
    int *p;

    for (i = 2; i < 0x20; i++) {
        if (objectSlotFlags[i] & 2)
            startObjectRemovalCountdown(i);
    }
    for (i = 2; i < 0x40; i++) {
        p = (int *)(sceneObjectSlots[i]);
        if (objectSlotFlags[i] & 4) {
            objectCountdowns[i] = 0;
            objectSlotFlags[i] &= ~4;
            *p &= ~0x4000;
        }
    }
}

/* All three weapon records store the unsigned damage halfword at offset 2. */
#define WEAPON_DAMAGE(record) (*(u16 *)((u8 *)(record) + 2))

#ifdef REGION_EUR
enum { HIT_SAMPLE = 100 };
#else
enum { HIT_SAMPLE = 88 };
#endif
#ifdef REGION_INTERNATIONAL
#define HIT_MISSION activeMissionId
#define HIT_EXEMPT(id) ((id) == 86 || (id) == 87)
#else
#define HIT_MISSION gameDisplayState->missionSlot
#define HIT_EXEMPT(id) ((id) == 0x46)
#endif

void applyObjectHits(void)
{
    SceneObject *o;
    s32 i;
    s32 src;
    s32 flags;
    u16 hp;

    for (i = 2; i < 0x40; i++) {
        o = sceneObjectSlots[i];
        if (~o->flags & 0x200) {
            continue;
        }
        if (~objectSlotFlags[i] & 1) {
            continue;
        }
        hp = o->hitPoints;
        if (o->hitPoints >= 10000) {
            continue;
        }
        src = o->hitSourceFlags & 0x3F;
        flags = o->motionAndHitFlags;
        if (flags & 0x3F) {
            if ((stageScene->sceneState & 4) && HIT_MISSION != 0xD && !(HIT_MISSION == 0x16 && HIT_EXEMPT(o->objectTypeId))) {
                if (src == 0) {
                    s32 dmg = 0;

                    if (flags & 1) {
                        dmg = 10;
                    } else if (flags & 2) {
                        dmg = 0x10;
                    } else if (flags & 4) {
                        dmg = 0x32;
                    } else if (flags & 8) {
                        dmg = 0x12;
                    } else if (flags & 0x10) {
                        dmg = 0x20;
                    } else if (flags & 0x20) {
                        dmg = 0x82;
                    }
                    if (gameDisplayState->difficulty == 0) {
                        dmg <<= 1;
                    }
                    o->hitPoints -= dmg;
                } else {
                    void *weapon;

                    if (src < 0x20) {
                        weapon = primaryObjectBindings[src].gunParams;
                    } else if (src < 0x40) {
                        weapon = secondaryObjectBindings[src - 0x20].attackParams;
                    } else {
                        goto dead; /* FAKE(goto): retail retains both range checks after masking the source to six bits */
                    }
                    if (weapon != 0) {
                        o->hitPoints = hp - WEAPON_DAMAGE(weapon);
                    }
                }
            }
        dead:
            if (o->hitPoints <= 0) {
                if (HIT_MISSION == 0x2A) {
                    playGameSampleAtPosition(HIT_SAMPLE, &o->position, 0);
                } else if (i < 0x20) {
                    playGameSampleAtPosition(0x1B, &o->position, 0);
                } else {
                    playGameSampleAtPosition(0x1D, &o->position, 0);
                }
            }
        }
        if (o->motionAndHitFlags & 0x7FC0) {
            if ((stageScene->sceneState & 4) && !(HIT_MISSION == 0x16 && HIT_EXEMPT(o->objectTypeId) && (~o->motionAndHitFlags & 0x4000))) {
                if (src == 0) {
                    s32 dmg = 0;

                    if (o->motionAndHitFlags & 0x40) {
                        dmg = 0x46;
                    } else if (o->motionAndHitFlags & 0x80) {
                        dmg = 0x5A;
                    } else if (o->motionAndHitFlags & 0x100) {
                        dmg = 0x28;
                    } else if (o->motionAndHitFlags & 0x200) {
                        dmg = 0xD2;
                    } else if (o->motionAndHitFlags & 0x400) {
                        dmg = o->hitPoints;
                    } else if (o->motionAndHitFlags & 0x800) {
                        dmg = o->hitPoints;
                    } else if (o->motionAndHitFlags & 0x1000) {
                        dmg = 0x46;
                    } else if (o->motionAndHitFlags & 0x2000) {
                        dmg = 0x46;
                    } else if (o->motionAndHitFlags & 0x4000) {
                        dmg = o->hitPoints;
                    }
                    if (gameDisplayState->difficulty == 0) {
                        dmg <<= 1;
                    }
                    o->hitPoints -= dmg;
                } else {
                    void *weapon;

                    if (src < 0x20) {
                        weapon = primaryObjectBindings[src].launcherParams;
                    } else if (src < 0x40) {
                        weapon = secondaryObjectBindings[src - 0x20].attackParams;
                    } else {
                        goto hit;
                    }
                    if (weapon != 0) {
                        o->hitPoints -= WEAPON_DAMAGE(weapon);
                    }
                }
            }
        hit:
            if (!(o->motionAndHitFlags & 0x4000)) {
                if (HIT_MISSION == 0x2A) {
                    playGameSampleAtPosition(HIT_SAMPLE, &o->position, 0);
                } else if (i < 0x20) {
                    playGameSampleAtPosition(0x1B, &o->position, 0);
                } else {
                    playGameSampleAtPosition(0x1D, &o->position, 0);
                }
            }
        }
#ifndef REGION_INTERNATIONAL
        if (o->motionAndHitFlags & 0x8000) {
            if (objectSlotFlags[i] & 0x800000) {
                requestPanelCue(5, 0, primaryObjectBindings[i].kindParams->panelCueSelector);
            }
        }
        if ((objectSlotFlags[i] & 0x800000) && o->hitPoints > 0 && (o->motionAndHitFlags & 0x7FC0) && (o->flags & 0x80)) {
            requestPanelCue(9, 0, primaryObjectBindings[src].kindParams->panelCueSelector);
        }
#endif
        if (o->motionAndHitFlags & 0x7FFF) {
#ifndef REGION_INTERNATIONAL
            if (src < 0x20 && (objectSlotFlags[src] & 0x800000) && o->hitPoints <= 0) {
                requestPanelCue(4, 0, primaryObjectBindings[src].kindParams->panelCueSelector);
            }
#endif
#if defined(REGION_JPN) || defined(REGION_INTERNATIONAL)
            if (HIT_MISSION == 9) {
                if (o->flags & 0x40) {
                    if (o->hitPoints <= 70) {
                        selectDisplayMessage(52);
                    } else if (o->hitPoints < 300) {
                        selectDisplayMessage(53);
                    }
                }
            } else if (HIT_MISSION == 0x29 || HIT_MISSION == 0x2B) {
#else
            if (HIT_MISSION == 9 || HIT_MISSION == 0x29 || HIT_MISSION == 0x2B) {
#endif
                if (o->flags & 0x40) {
                    if (o->hitPoints <= 20) {
                        selectDisplayMessage(8);
                    } else if (o->hitPoints < 60) {
                        selectDisplayMessage(0x24);
                    }
                }
            }
        }
        o->motionAndHitFlags &= ~0x3F;
        o->motionAndHitFlags &= ~0x7FC0;
    }
}

#undef HIT_MISSION
#undef HIT_EXEMPT
#undef WEAPON_DAMAGE


void resetObjectLinks(void)
{
    int i;

    for (i = 0; i < 64; i++) {
        objectLinks[i].a = 0;
        objectLinks[i].d = 0xFF;
        objectLinks[i].c = 0xFF;
        objectLinks[i].b = 0xFF;
    }
    objectLinks[0].a = 0xFF;
}

void reconcileObjectLinks(void)
{
    s32 i;

    for (i = 2; i < 0x40; i++) {
        if (objectLinks[i].a == 0) {
            if (objectSlotFlags[i] & 1) {
                objectLinks[i].a = 0xFF;
            }
        } else {
            if (~objectSlotFlags[i] & 1) {
                clearObjectSlotLinks(i);
            }
        }
    }

    if (objectLinks[0].b != 0xFF) {
        if (objectLinks[0].b == objectLinks[0].c) {
            detachObjectLink(objectLinks[0].c);
        }
        if (objectLinks[0].b == objectLinks[0].d) {
            detachObjectLink(objectLinks[0].d);
        }
    }
}

int chooseObjectParent(s32 slot)
{
    SceneObject *child, *candidate;
    int group, candidateGroup;
    int best, bestDistance;
    int i, distance, flags;

    child = sceneObjectSlots[slot];
    if (slot != (stageScene->sceneTicks & 0x3F)) {
        return 0xFF;
    }
    bestDistance = 0x100000;
    group = child->flags & 0x1C0;
    best = 0xFF;
    if (child->flags & 0x80) {
        if (gameDisplayState->difficulty == 0) {
            if (objectLinks[0].c == 0xFF && objectLinks[0].b != slot)
                best = 0;
        } else {
            if ((objectLinks[0].c == 0xFF || objectLinks[0].d == 0xFF) && objectLinks[0].b != slot)
                best = 0;
        }
    }
    if (best == 0xFF) {
        for (i = 2; i < 0x40; i++) {
            if (slot == i)
                continue;
            candidate = sceneObjectSlots[i];
            if (~candidate->flags & 0x4000)
                continue;
            flags = objectSlotFlags[i];
            if (!(flags & 1))
                continue;
            if (flags & 0x800000)
                continue;
            candidateGroup = candidate->flags & 0x1C0;
            if (candidateGroup == group || candidateGroup == 0x100)
                continue;
            if (objectLinks[i].c != 0xFF && objectLinks[i].d != 0xFF)
                continue;
            if (objectLinks[slot].c == i || objectLinks[slot].d == i)
                continue;
#ifdef REGION_INTERNATIONAL
            if (group == 0x40 && (flags & 0x100) && activeMissionId != 0x1E)
#else
            if (group == 0x40 && (flags & 0x100) && gameDisplayState->missionSlot != 0x1E)
#endif
                continue;
            if (abs((child->position.vx - candidate->position.vx) >> 12) > bestDistance)
                continue;
            if (abs((child->position.vz - candidate->position.vz) >> 12) > bestDistance)
                continue;
            distance = worldDistance(&child->position, &candidate->position);
            if (distance < bestDistance) {
                best = i;
                bestDistance = distance;
            }
        }
    }
    return attachObjectLink(slot, best);
}

int attachObjectLink(s32 child, s32 parent)
{
    ObjectLinks *p;

    if (parent != 0xFF) {
        if (parent == 0 && objectLinks[0].b == child) {
            return 0xFF;
        }
        {
            ObjectLinks *base = objectLinks;
            p = base + parent;
        }
        if (p->c == 0xFF) {
            p->c = child;
        } else if (p->d == 0xFF) {
            if (gameDisplayState->difficulty == 0 && parent == 0) {
                return 0xFF;
            }
            objectLinks[parent].d = child;
        } else {
            if (child != 0) {
                return 0xFF;
            }
            detachObjectLink(p->d);
            p->d = 0;
        }
        objectLinks[child].b = parent;
    }
    return parent;
}

u8 detachObjectLink(s32 a0)
{
    ObjectLinks *q;
    int b;

    if (a0 == 0xFF) {
        return 0xFF;
    }
    b = objectLinks[a0].b;
    objectLinks[a0].b = 0xFF;
    if (b == 0xFF) {
        return 0xFF;
    }
    q = &objectLinks[b];
    if (q->c == a0) {
        q->c = 0xFF;
    } else if (q->d == a0) {
        q->d = 0xFF;
    }
    return 0xFF;
}

int clearObjectSlotLinks(int a0)
{
    ObjectLinks *base = objectLinks;
    ObjectLinks *p = base + a0;
    int index;

    index = p->c;
    p->a = 0;
    p->c = 0xFF;
    if (index != 0xFF)
        base[index].b = 0xFF;

    index = p->d;
    p->d = 0xFF;
    if (index != 0xFF)
        base[index].b = 0xFF;

    detachObjectLink(a0);
    return 0xFF;
}

/* International callers discard the result. An int function falling off
 * the end keeps GCC 2.8.1 from moving the mission constant into the first
 * branch delay slot. The original declaration is unknown. */
MotionUpdateResult updateObjectLinksAndRangesAfterMotion(void)
{
    StageScene *scene;

    applyMissionObjectLinks();
    refreshObjectTargetRanges();
    scene = stageScene;
    if (scene->sceneState & 4) {
        if (CURRENT_MISSION != 9 || scene->sceneArgument <= 0) {
            sampleDebriefPath();
        }
    }
}

void handlePrimaryObjectHpDepletion(void)
{
#ifdef REGION_INTERNATIONAL
    enum { HIT_EVENT_TYPE = 21, HIT_NO_TRACK_TYPE = 62 };
#define HIT_MISSION activeMissionId
#else
    enum { HIT_EVENT_TYPE = 0x1B, HIT_NO_TRACK_TYPE = 0x2C };
#define HIT_MISSION gameDisplayState->missionSlot
#endif
    int i;
    SceneObject *o;

    for (i = 2; i < 0x20; i++) {
        o = sceneObjectSlots[i];
        if ((~objectSlotFlags[i] & 1) || o->hitPoints > 0)
            continue;
        if (objectSlotFlags[i] & 0x100)
            missionPhaseState->firstGoalCount++;
        if (objectSlotFlags[i] & 0x200)
            missionPhaseState->secondGoalCount++;
        if (objectSlotFlags[i] & 0x80000) {
            runMissionScript(missionScriptState->eventScripts[3]);
            o->hitPoints = primaryObjectBindings[i].kindParams->initialHitPoints;
            objectSlotFlags[i] &= ~0x80000;
            if (o->objectTypeId == HIT_EVENT_TYPE && (HIT_MISSION == 0x21 || HIT_MISSION == 0x3A)) {
                objectSlotFlags[i] |= 0x800;
                recordDebriefEvent(i);
            }
            continue;
        }
        if ((objectSlotFlags[i] & 0x800) && !(o->hitSourceFlags & 0x3F) && (~o->flags & 0x40) && o->objectTypeId != HIT_NO_TRACK_TYPE) {
            if (gameDisplayState->targetTrackingEnabled & 1)
                tryStartTargetTrackingCamera(o->flags);
            if (o->flags & 0x80) {
                if (!(stageScene->sceneTicks & 7))
                    selectDisplayMessage(6);
                else
                    selectDisplayMessage(7);
            }
        }
        recordDebriefEvent(i);
        markObjectDying(i);
        if (primaryObjectBindings[i].destructionScript)
            runMissionScript(primaryObjectBindings[i].destructionScript);
    }
#undef HIT_MISSION
}

int advanceObjectStep(int);
void updateActiveObjectGroups(void);
void markActiveMissionLinks(void);

void updateObjectSteps(void)
{
    int i;

    for (i = 2; i < 32; i++) {
        u32 v = sceneObjectSlots[i]->flags;
        ObjectController *p = &objectControllers[i];
        if ((~v & 0xC000) == 0) {
            u8 c = p->taskId;
            if (c == 0xFF && advanceObjectStep(i) == 0) {
                p->requestedActionId = c;
                p->currentActionId = c;
                p->requestedSteeringId = c;
                p->currentSteeringId = c;
            }
        }
    }
    if (stageScene->sceneState & 0xE)
        updateActiveObjectGroups();
    markActiveMissionLinks();
}

int advanceObjectStep(int i)
{
    ObjectController *state = &objectControllers[i];
    PrimaryObjectBinding *slot = &primaryObjectBindings[i];
    int current = slot->stepIndex;
    int next;
    int stepId;
    MissionObjectStep *step;

    if (current >= 7)
        return 1;

    next = current + 1;
    stepId = slot->stepIds[next];
    if (stepId == 0xFF)
        return 1;

    step = &missionObjectSteps[stepId];
    slot->stepIndex = next;
    slot->activeStep = step;
    state->taskId = step->task;
    state->taskPhase = 0;
    state->f1E = 0;
    state->stepTargetSlot = step->targetSlot;
    state->stepTargetPoint = step->targetPoint;
    state->outerHalfWidth = step->outerHalfWidth;
    state->innerHalfWidth = step->innerHalfWidth;
    return 0;
}
