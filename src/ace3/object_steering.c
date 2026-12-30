#include "ace3/mission_objects.h"

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(ObjectLinkDef) == 0x14, "object link stride");
_Static_assert(sizeof(MissionObjectStep) == 0x20, "object step parameters");
_Static_assert(__builtin_offsetof(PrimaryObjectBinding, stepIndex) == 0x24, "object step cursor");
_Static_assert(__builtin_offsetof(PrimaryObjectBinding, activeStep) == 0x30, "current step record");
_Static_assert(__builtin_offsetof(PrimaryObjectBinding, stepIds) == 0x28, "object step indices");
_Static_assert(sizeof(ObjectGroupDef) == 0xC, "group record stride");
_Static_assert(sizeof(GroupState) == 0xC, "group state stride");
#endif

ObjectController *objectControllers;
StageScene *stageScene;
SceneObject **sceneObjectSlots;
SceneObject **extendedSceneObjects;
SecondaryUpdateResult updateObjectGroup(s32 groupId);
s32 requestLocalGoalTurn(s32 objectSlot, VECTOR *localGoal, s16 angleLimit, SVECTOR *turn);
s32 requestObjectLeveling(s32 objectSlot);
void submitDisplayMessagePrimitives(void);
void clearDisplayMessage(void);
void beginDisplayMessageFrame(void);
void startObjectRemovalCountdown(s32 idx);
s32 stepDirectLeveling(s32 idx);
s32 requestPitchForHeight(s32 objectSlot, VECTOR *goal);
s32 stepBankedHeading(s32 index, VECTOR *target);
void appendMessageLine(MessageLine *line);
void activateSecondaryObject(s32 secondaryIndex);
void disableMissionObjectLink(s32 linkIndex);
extern ParticlePools *particlePools;

void steerToSampledGoal(s32 objectSlot)
{
    SVECTOR sp10;

    objectSlotFlags[objectSlot] |= 0x20;
    requestLocalGoalTurn(objectSlot, &objectControllers[objectSlot].localGoalDelta, objectControllers[objectSlot].goalAngle, &sp10);
}

/* The caller ignores v0. Some paths leave it unspecified. */
s32 stepAimThenAdjustHeight(s32 i)
{
    SceneObject *obj = sceneObjectSlots[i];
    ObjectController *p;
    VECTOR target;
    VECTOR local;
    SVECTOR rot;
    s32 d;
    s32 limit;

    objectSlotFlags[i] |= 0x20;
    p = &objectControllers[i];
    switch (p->steeringPhase) {
    case 0:
        target.vx = p->steeringGoal.position.vx >> 12;
        target.vz = p->steeringGoal.position.vz >> 12;
        d = obj->position.vy - angleAtan2(target.vx, target.vz);
        if (d < 0)
            d = -d;
        if (d > 0x400)
            p->steeringPhase = 1;
        else
            p->steeringPhase = 2;
        break;
    case 1:
        target.vx = p->steeringGoal.position.vx;
        target.vy = obj->position.vy;
        target.vz = p->steeringGoal.position.vz;
        getLocalPositionDelta(&obj->position, &target, &local);
        d = angleFromForward(&local.vx);
        requestLocalGoalTurn(i, &local, d, &rot);
        d = rot.vx;
        if (d < 0)
            d = -d;
        if (d < 16) {
            d = rot.vy;
            if (d < 0)
                d = -d;
            if (d < 16)
                p->steeringPhase = 2;
        }
        break;
    case 2:
        if (requestObjectLeveling(i) == 0)
            p->steeringPhase = 3;
        break;
    case 3:
        requestPitchForHeight(i, &p->steeringGoal.position);
        limit = 0x7FFFF;
        d = obj->position.vy - p->steeringGoal.position.vy;
        if (abs(d) <= limit)
            p->steeringPhase = 4;
        break;
    case 4:
        p->requestedSteeringId = 0xFF;
        break;
    default:
        p->steeringPhase = 0;
        break;
    }
}

void stepFormationAlignment(s32 objectSlot)
{
#ifdef REGION_INTERNATIONAL
    enum { FORMATION_TURN_DIVISOR = 64 };
#else
    enum { FORMATION_TURN_DIVISOR = 4 };
#endif
    ObjectController *p = &objectControllers[objectSlot];
    SceneObject *e = sceneObjectSlots[objectSlot];
    SceneObject *t = sceneObjectSlots[p->actionTargetSlot];
    s32 d;

    objectSlotFlags[objectSlot] |= 0x20;
    switch (p->steeringPhase) {
    case 0:
        p->steeringPhase = 1;
        break;
    case 1:
        d = (t->rotation.vx - e->rotation.vx) & 0x3FFF;
        if (d > 0x2000) {
            d -= 0x4000;
        }
        e->rotation.vx += d / FORMATION_TURN_DIVISOR;
        d = (t->rotation.vz - e->rotation.vz) & 0x3FFF;
        if (d > 0x2000) {
            d -= 0x4000;
        }
        e->rotation.vz += d / FORMATION_TURN_DIVISOR;
        d = (t->rotation.vy - e->rotation.vy) & 0x3FFF;
        if (d > 0x2000) {
            d -= 0x4000;
        }
        e->rotation.vy += d / FORMATION_TURN_DIVISOR;
        e->position.vx += (p->steeringGoal.position.vx - e->position.vx) >> 8;
        e->position.vy += (p->steeringGoal.position.vy - e->position.vy) >> 8;
        e->position.vz += (p->steeringGoal.position.vz - e->position.vz) >> 8;
        break;
    case 2:
        p->requestedSteeringId = 0xFF;
        break;
    default:
        p->steeringPhase = 0;
        break;
    }
}

s32 stepPointSteering(s32 objectSlot)
{
    ObjectController *p;
    SVECTOR sp10;

    objectSlotFlags[objectSlot] |= 0x20;
    p = &objectControllers[objectSlot];
    switch (p->steeringPhase) {
    case 0:
        p->steeringPhase = 1;
        break;
    case 1:
        requestLocalGoalTurn(objectSlot, &p->localGoalDelta, p->goalAngle, &sp10);
        break;
    case 2:
        if (requestObjectLeveling(objectSlot) == 0) {
            p->steeringPhase = 3;
        }
        break;
    case 3:
        p->requestedSteeringId = 0xFF;
        break;
    default:
        p->steeringPhase = 0;
        break;
    }
}

/* The caller ignores v0. Some paths leave it unspecified. */
s32 stepBankedGoalTracking(s32 i)
{
    SceneObject *obj = sceneObjectSlots[i];
    ObjectController *p;
    s32 d;
    s32 limit;

    objectSlotFlags[i] |= 0x20;
    p = &objectControllers[i];
    switch (p->steeringPhase) {
    case 0:
        if (requestObjectLeveling(i) == 0)
            p->steeringPhase = 1;
        break;
    case 1:
        if (stepBankedHeading(i, &p->steeringGoal.position) == 0)
            p->steeringPhase = 2;
        break;
    case 2:
        if (requestObjectLeveling(i) == 0)
            p->steeringPhase = 3;
        break;
    case 3:
        requestPitchForHeight(i, &p->steeringGoal.position);
        limit = 0x3FFFF;
        d = obj->position.vy - p->steeringGoal.position.vy;
        if (abs(d) <= limit)
            p->steeringPhase = 0;
        break;
    case 4:
        if (requestObjectLeveling(i) == 0)
            p->requestedSteeringId = 0xFF;
        break;
    default:
        p->steeringPhase = 0;
        break;
    }
}

void stepGoalYawAndHeight(s32 objectSlot)
{
    SceneObject *e = sceneObjectSlots[objectSlot];
    PrimaryFlightProfile *q = primaryObjectBindings[objectSlot].flightParams;
    ObjectController *p;
    s32 dy;
    s16 d;

    objectSlotFlags[objectSlot] |= 0x20;
    p = &objectControllers[objectSlot];
    switch (p->steeringPhase) {
    case 0:
        e->orientationDelta.vz = 0;
        e->orientationDelta.vy = 0;
        e->orientationDelta.vx = 0;
        p->pendingTurn.vz = 0;
        p->pendingTurn.vy = 0;
        p->pendingTurn.vx = 0;
        p->steeringPhase = 1;
        break;
    case 1:
        d = (angleAtan2((p->steeringGoal.position.vx - e->position.vx) >> 12, (p->steeringGoal.position.vz - e->position.vz) >> 12) - e->rotation.vy) & 0x3FFF;
        if (d >= 0x2000) {
            d |= 0xC000;
        }
        if (abs(d) < q->yawStep) {
            e->rotation.vy += d;
        } else if (d > 0) {
            e->rotation.vy += q->yawStep;
        } else if (d < 0) {
            e->rotation.vy -= q->yawStep;
        }
        dy = p->steeringGoal.position.vy - e->position.vy;
        if (dy > 0x5000) {
            e->position.vy += 0x5000;
        } else if (dy < -0x5000) {
            e->position.vy -= 0x5000;
        } else {
            e->position.vy += dy;
        }
        break;
    case 2:
        if (requestObjectLeveling(objectSlot) == 0) {
            p->steeringPhase = 0;
        }
        break;
    case 3:
        if (requestObjectLeveling(objectSlot) == 0) {
            p->requestedSteeringId = 0xFF;
        }
        p->steeringPhase = 0;
        break;
    default:
        p->steeringPhase = 0;
        break;
    }
}

s32 stepLevelAndHold(s32 objectSlot)
{
    ObjectController *p = &objectControllers[objectSlot];

    switch (p->steeringPhase) {
    case 0:
        if (requestObjectLeveling(objectSlot) == 0) {
            p->steeringPhase = 1;
        }
        break;
    case 1:
        break;
    case 2:
        p->requestedSteeringId = 0xFF;
        break;
    default:
        p->steeringPhase = 0;
        break;
    }
}

s32 stepSteeringHold(s32 objectSlot)
{
    ObjectController *p = &objectControllers[objectSlot];

    switch (p->steeringPhase) {
    case 0:
        p->steeringPhase = 1;
        break;
    case 1:
        break;
    case 2:
        p->requestedSteeringId = 0xFF;
        break;
    default:
        p->steeringPhase = 0;
        break;
    }
}

s32 stepHighSpeedPointSteering(s32 objectSlot)
{
    ObjectController *p;
    SVECTOR sp10;

    objectSlotFlags[objectSlot] |= 0x20;
    p = &objectControllers[objectSlot];
    p->speedMode = 1;
    switch (p->steeringPhase) {
    case 0:
        p->steeringPhase = 1;
        break;
    case 1:
        requestLocalGoalTurn(objectSlot, &p->localGoalDelta, p->goalAngle, &sp10);
        break;
    case 2:
        if (requestObjectLeveling(objectSlot) == 0) {
            p->steeringPhase = 3;
        }
        break;
    case 3:
        p->requestedSteeringId = 0xFF;
        break;
    default:
        p->steeringPhase = 0;
        break;
    }
}

s32 stepMotionReset(s32 objectSlot)
{
    ObjectController *p = &objectControllers[objectSlot];
    SceneObject *e = sceneObjectSlots[objectSlot];

    switch (p->steeringPhase) {
    case 0:
        p->steeringPhase = 1;
        e->velocity.vx = 0;
        e->velocity.vy = 0;
        e->velocity.vz = 0;
        e->localVelocity.vx = 0;
        e->localVelocity.vy = 0;
        e->localVelocity.vz = 0;
        p->pendingTurn.vx = 0;
        p->pendingTurn.vy = 0;
        p->pendingTurn.vz = 0;
        break;
    case 1:
        break;
    case 2:
        p->requestedSteeringId = 0xFF;
        break;
    default:
        p->steeringPhase = 0;
        break;
    }
}

/* PROTO: the result register stays live for delay slots. Callers ignore it. */
s32 stepTurnAndApproach(int a)
{
    ObjectController *p = &objectControllers[a];
    SceneObject *e = sceneObjectSlots[a];
    s32 dx, dz;
    s16 d;

    switch (p->steeringPhase) {
    case 0:
        p->steeringPhase = 1;
        e->velocity.vx = 0;
        e->velocity.vy = 0;
        e->velocity.vz = 0;
        e->localVelocity.vx = 0;
        e->localVelocity.vy = 0;
        e->localVelocity.vz = 0;
        p->pendingTurn.vx = 0;
        p->pendingTurn.vy = 0;
        p->pendingTurn.vz = 0;
        break;
    case 1:
        d = (angleAtan2((p->steeringGoal.position.vx - e->position.vx) >> 12, (p->steeringGoal.position.vz - e->position.vz) >> 12) - e->rotation.vy) & 0x3FFF;
        if (d >= 0x2000)
            d |= 0xC000;
        if (d > 0x40)
            e->rotation.vy += 0x40;
        else if (d < -0x40)
            e->rotation.vy -= 0x40;
        else
            e->rotation.vy += d;
        if (d == 0)
            p->steeringPhase = 2;
        break;
    case 2:
        e->position.vx += angleSinTable[e->rotation.vy & 0x3FFF] * 5 >> 2;
        e->position.vz += angleSinTable[(e->rotation.vy & 0x3FFF) + 0x1000] * 5 >> 2;
        dx = (p->steeringGoal.position.vx - e->position.vx) >> 12;
        dz = (p->steeringGoal.position.vz - e->position.vz) >> 12;
        if (abs(dx) < 5 && abs(dz) < 5) {
            e->position.vx = p->steeringGoal.position.vx;
            e->position.vz = p->steeringGoal.position.vz;
            p->steeringPhase = 3;
        }
        break;
    case 3:
        p->requestedSteeringId = 0xFF;
        break;
    default:
        p->steeringPhase = 0;
        break;
    }
}

s32 stepFullPitchTurn(s32 objectSlot)
{
    ObjectController *p = &objectControllers[objectSlot];

    switch (p->steeringPhase) {
    case 0:
        if (requestObjectLeveling(objectSlot) == 0) {
            p->steeringPhase = 1;
            p->pendingTurn.vx = 0x4000;
        }
        break;
    case 1:
        if (p->pendingTurn.vx == 0) {
            p->steeringPhase = 2;
        }
        break;
    case 2:
        p->requestedSteeringId = 0xFF;
        break;
    default:
        p->steeringPhase = 0;
        break;
    }
}

s32 stepHalfPitchTurn(s32 objectSlot)
{
    ObjectController *p = &objectControllers[objectSlot];

    switch (p->steeringPhase) {
    case 0:
        if (requestObjectLeveling(objectSlot) == 0) {
            p->steeringPhase = 1;
            p->pendingTurn.vx = 0x2000;
        }
        break;
    case 1:
        if (p->pendingTurn.vx == 0) {
            p->steeringPhase = 2;
        }
        break;
    case 2:
        if (requestObjectLeveling(objectSlot) == 0) {
            p->steeringPhase = 3;
        }
        break;
    case 3:
        p->requestedSteeringId = 0xFF;
        break;
    default:
        p->steeringPhase = 0;
        break;
    }
}

s32 stepPositionBasedRoll(s32 objectSlot)
{
    SceneObject *e = sceneObjectSlots[objectSlot];
    ObjectController *p = &objectControllers[objectSlot];

    switch (p->steeringPhase) {
    case 0:
        if (e->position.vz > 0) {
            p->pendingTurn.vz = -0x4000 - e->rotation.vz;
        } else if (e->position.vz < 0) {
            p->pendingTurn.vz = 0x4000 - e->rotation.vz;
        } else if (e->position.vz == 0) {
            if (e->position.vx & 1) {
                p->pendingTurn.vz = -0x4000;
            } else {
                p->pendingTurn.vz = 0x4000;
            }
        }
        p->steeringPhase = 1;
    case 1:
        if (p->pendingTurn.vz == 0) {
            p->steeringPhase = 2;
        }
        break;
    case 2:
        p->requestedSteeringId = 0xFF;
        break;
    default:
        p->steeringPhase = 0;
        break;
    }
}

s32 stepRollWithLocalYSpeed(s32 objectSlot)
{
    SceneObject *e = sceneObjectSlots[objectSlot];
    ObjectController *p = &objectControllers[objectSlot];

    switch (p->steeringPhase) {
    case 0:
        if (e->position.vz > 0) {
            p->pendingTurn.vz = -0x4000 - e->rotation.vz;
        } else if (e->position.vz < 0) {
            p->pendingTurn.vz = 0x4000 - e->rotation.vz;
        } else if (e->position.vx & 1) {
            p->pendingTurn.vz = -0x4000;
        } else {
            p->pendingTurn.vz = 0x4000;
        }
        p->steeringPhase = 1;
    case 1:
        e->localVelocity.vy = -0x15000;
        e->motionAndHitFlags |= 0x200000;
        if (p->pendingTurn.vz == 0) {
            e->localVelocity.vy = 0;
            p->steeringPhase = 2;
        }
        break;
    case 2:
        p->requestedSteeringId = 0xFF;
        break;
    default:
        p->steeringPhase = 0;
        break;
    }
}

s32 stepRollAndPitch(s32 objectSlot)
{
    ObjectController *p = &objectControllers[objectSlot];

#ifdef REGION_INTERNATIONAL
    if (primaryObjectBindings[objectSlot].behaviorParams->behaviorMode < 2 || activeMissionId == 0x20 || activeMissionId == 0x2F || activeMissionId == 0x35) {
#else
    if (primaryObjectBindings[objectSlot].behaviorParams->behaviorMode < 2 || gameDisplayState->missionSlot == 0x20 || gameDisplayState->missionSlot == 0x2F || gameDisplayState->missionSlot == 0x35) {
#endif
        switch (p->steeringPhase) {
        case 0:
            p->pendingTurn.vz = p->steeringGoal.rotation.vz;
            p->pendingTurn.vy = 0;
            p->pendingTurn.vx = 0;
            p->steeringPhase = 2;
        case 2:
            if (p->pendingTurn.vz == 0) {
                p->steeringPhase = 3;
                p->pendingTurn.vx = p->steeringGoal.rotation.vx;
            }
            break;
        case 3:
            if (p->pendingTurn.vx == 0) {
                p->steeringPhase = 4;
            }
            break;
        case 4:
            p->requestedSteeringId = 0xFF;
            break;
        default:
            p->steeringPhase = 0;
            break;
        }
    } else {
        switch (p->steeringPhase) {
        case 0:
            p->pendingTurn = p->steeringGoal.rotation;
            p->steeringPhase = 1;
        case 1:
            if (p->pendingTurn.vx == 0 && p->pendingTurn.vz == 0) {
                p->steeringPhase = 4;
            }
            break;
        case 4:
            p->requestedSteeringId = 0xFF;
            break;
        default:
            p->steeringPhase = 0;
            break;
        }
    }
}

/* The caller ignores v0. Some paths leave it unspecified. */
s32 stepPitchAndSpeedRecovery(s32 a)
{
    SceneObject *obj = sceneObjectSlots[a];
    ObjectController *p = &objectControllers[a];
    PrimaryFlightProfile *q = primaryObjectBindings[a].flightParams;
    s32 t;
    s32 v;
    s32 c;

    switch (p->steeringPhase) {
    case 0:
        p->speedMode = 0;
        if (requestObjectLeveling(a) == 0) {
            p->speedMode = 9;
            obj->localVelocity.vz = 0;
            obj->localVelocity.vy = 0;
            obj->localVelocity.vx = 0;
            p->pendingTurn.vz = p->steeringGoal.rotation.vz;
            p->steeringPhase = 1;
        }
        break;
    case 1:
        if (p->pendingTurn.vz == 0)
            p->steeringPhase = 2;
        break;
    case 2:
        v = obj->velocity.vx;
        if (abs(v) > 0xA000)
            obj->velocity.vx = v >> 1;
        v = obj->velocity.vz;
        if (abs(v) > 0xA000)
            obj->velocity.vz = v >> 1;
        c = (s16)q->maxPitchRate * 2;
        t = p->steeringGoal.rotation.vx;
        if (t < c)
            c = t;
        obj->rotation.vx += c;
        p->steeringGoal.rotation.vx -= c;
        if (p->steeringGoal.rotation.vx == 0)
            p->steeringPhase = 3;
        break;
    case 3:
        p->speedMode = 10;
        if (obj->rotation.vx > 0 && abs(obj->rotation.vz) < 0x1000) {
            if (obj->rotation.vx > (s16)q->maxPitchRate)
                obj->rotation.vx -= q->maxPitchRate;
        } else if (obj->rotation.vx > -0x1000) {
            obj->rotation.vx -= q->maxPitchRate;
        }
        if (obj->localVelocity.vz >= q->minSpeed) {
            if (p->steeringGoal.rotation.vy == 0) {
                if (requestObjectLeveling(a) != 0)
                    break;
            }
            p->steeringPhase = 4;
        }
        break;
    case 4:
        p->requestedSteeringId = 0xFF;
        break;
    default:
        p->steeringPhase = 0;
        break;
    }
}

void stepSpiralDescent(s32 objectSlot)
{
    SceneObject *obj = sceneObjectSlots[objectSlot];
    ObjectController *c = &objectControllers[objectSlot];
    s32 duration;
    s32 step;
    s32 t; /* FAKE(var): one local holds the angle, then the frames left */

#ifdef REGION_INTERNATIONAL
    if (activeMissionId == 0x1A) {
#else
    if (gameDisplayState->missionSlot == 0x1A) {
#endif
        duration = 0xA8C;
        step = 0x5000;
    } else {
        duration = 0x1C20;
        step = 0x4000;
    }
    c->speedMode = 9;
    switch (c->steeringPhase) {
    case 0:
        obj->position.vx = 0xFDBE0000;
        obj->position.vy = 0xFF59A000 - step * duration;
        obj->position.vz = 0xF15CC000;
        obj->rotation.vx = 0;
        obj->rotation.vy = 0;
        obj->rotation.vz = 0x400;
        obj->velocity.vx = 0;
        obj->velocity.vy = 0;
        obj->velocity.vz = 0;
        obj->localVelocity.vx = 0;
        obj->localVelocity.vy = 0;
        obj->localVelocity.vz = 0;
        c->steeringPhase = 1;
        break;
    case 1:
        t = ((c->steeringTicks << 15) / duration) & 0x3FFF;
        obj->position.vx = 0xFDBE0000 - (angleSinTable[t] << 11);
        obj->position.vz = 0xF35CC000 - (angleSinTable[t + 0x1000] << 11);
        if (c->steeringTicks == duration) {
            obj->position.vy = 0xFF59A000;
            c->steeringPhase = 2;
        } else {
            obj->position.vy = 0xFF59A000 - step * (duration - c->steeringTicks);
        }
        obj->rotation.vy = t - 0x1000;
        t = duration - c->steeringTicks;
        if (t < obj->rotation.vz) {
            obj->rotation.vz = t;
        }
        break;
    case 2:
        t = 0x130 - (c->steeringTicks - duration);
        obj->position.vx -= t << 9;
        if (obj->position.vy > (s32)0xFFB9A000) {
            obj->position.vy = 0xFFB9A000;
        } else if (obj->position.vy < (s32)0xFFB9A000) {
            obj->position.vy += 0x8000;
        }
        obj->position.vz = 0xF15CC000;
        if (t == 0) {
            c->steeringPhase = 3;
        }
        break;
    case 3:
        break;
    default:
        c->steeringPhase = 0;
        break;
    }
}

s32 stepVerticalClimb(s32 objectSlot)
{
    SceneObject *e = sceneObjectSlots[objectSlot];
    ObjectController *p = &objectControllers[objectSlot];
    PrimaryFlightProfile *q = primaryObjectBindings[objectSlot].flightParams;

    p->speedMode = 9;
    switch (p->steeringPhase) {
    case 0:
        e->velocity.vx = 0;
        e->velocity.vy = 0;
        e->velocity.vz = 0;
        e->localVelocity.vx = 0;
        e->localVelocity.vy = 0;
        e->localVelocity.vz = 0;
        p->steeringPhase = 1;
        break;
    case 1:
        if (-q->cruiseSpeed < e->velocity.vy) {
            e->velocity.vy -= q->accelerationLimit;
        }
        if (e->position.vy < (s32)0xE7000000) {
            p->steeringPhase = 2;
        }
        break;
    case 2:
        e->velocity.vy = 0;
        break;
    case 3:
        p->requestedSteeringId = 0xFF;
        break;
    default:
        p->steeringPhase = 0;
        break;
    }
}

void updateDelayedPose(s32 objectSlot)
{
    SceneObject *e = sceneObjectSlots[objectSlot];
    SceneObject *lead = sceneObjectSlots[0];
    ObjectController *p = &objectControllers[objectSlot];
    ObjectPose *h;
    u8 *fl;
    s32 i;
    ObjectPose *tbl; /* FAKE(var): the table's address is formed before the index */

    p->speedMode = 9;
    switch (p->steeringPhase) {
    case 0:
        for (i = 0; i < 0x40; i++) {
            leadPoseHistory[i].position.vx = lead->position.vx - lead->velocity.vx * (0x40 - i);
            leadPoseHistory[i].position.vy = lead->position.vy - lead->velocity.vy * (0x40 - i);
            leadPoseHistory[i].position.vz = lead->position.vz - lead->velocity.vz * (0x40 - i);
            leadPoseHistory[i].rotation = lead->rotation;
            leadPoseFlags[i] = 1;
        }
        p->steeringPhase = 1;
        break;
    case 1:
        tbl = leadPoseHistory;
        i = gameDisplayState->presentationCount & 0x3F;
        h = &tbl[i];
        fl = &leadPoseFlags[i];
        *(ObjectPose *)&e->position = *h;
        if (*fl == 0) {
            e->hitPoints = 0;
        }
        *h = *(ObjectPose *)&lead->position;
        if (lead->hitPoints > 0) {
            *fl = 1;
        } else {
            *fl = 0;
        }
        e->velocity = lead->velocity;
        break;
    case 2:
        p->requestedSteeringId = 0xFF;
        break;
    default:
        p->steeringPhase = 0;
        break;
    }
}

void stepVerticalLimitRecovery(s32 objectSlot)
{
    SceneObject *e = sceneObjectSlots[objectSlot];
    ObjectController *p = &objectControllers[objectSlot];
    PrimaryBehaviorProfile *h = primaryObjectBindings[objectSlot].behaviorParams;
    s32 hi = h->floorY;
    s32 lo = h->ceilingY;
    VECTOR v;

    switch (p->steeringPhase) {
    case 0:
        if (stepDirectLeveling(objectSlot) == 0) {
            if (e->position.vy > hi) {
                p->steeringPhase = 1;
            } else if (e->position.vy < lo) {
                p->steeringPhase = 1;
            } else {
                p->steeringPhase = 2;
            }
        }
        break;
    case 1:
        if (e->position.vy > hi) {
            v.vz = 0;
            v.vx = 0;
            v.vy = lo;
            requestPitchForHeight(objectSlot, &v);
        } else if (e->position.vy < lo) {
            v.vz = 0;
            v.vx = 0;
            v.vy = hi;
            requestPitchForHeight(objectSlot, &v);
        } else {
            p->steeringPhase = 2;
        }
        break;
    case 2:
        p->requestedSteeringId = 0xFF;
        break;
    default:
        p->steeringPhase = 0;
        break;
    }
}

void stepMissionBoundaryTurn(s32 objectSlot)
{
    SceneObject *e = sceneObjectSlots[objectSlot];
    ObjectController *p = &objectControllers[objectSlot];
    VECTOR v;
    s16 d;

    switch (p->steeringPhase) {
    case 0:
#ifdef REGION_INTERNATIONAL
        if (activeMissionId == 0x20 || activeMissionId == 0x2F || activeMissionId == 0x35) {
#else
        if (gameDisplayState->missionSlot == 0x20 || gameDisplayState->missionSlot == 0x2F || gameDisplayState->missionSlot == 0x35) {
#endif
            v.vx = (e->position.vx >> 12) + 0xE000;
            v.vz = (e->position.vz >> 12) + 0x2000;
        } else {
            v.vx = e->position.vx >> 12;
            v.vz = e->position.vz >> 12;
        }
        d = (angleAtan2(v.vx, v.vz) - e->rotation.vy - 0x2000) & 0x3FFF;
        if (d >= 0x2000) {
            d |= 0xC000;
        }
        p->steeringGoal.rotation.vx = d;
        p->pendingTurn.vy = 0;
        p->pendingTurn.vx = 0;
        if (d > 0) {
            p->pendingTurn.vz = 0x1000 - e->rotation.vz;
        } else if (d < 0) {
            p->pendingTurn.vz = -0x1000 - e->rotation.vz;
        } else {
            p->pendingTurn.vz = 0;
        }
        p->pendingTurn.vz &= 0x3FFF;
        if (p->pendingTurn.vz >= 0x2000) {
            p->pendingTurn.vz -= 0x4000;
        }
        p->steeringPhase = 1;
        p->speedMode = 2;
        break;
    case 1:
        if (p->pendingTurn.vz == 0) {
            p->steeringPhase = 2;
            p->pendingTurn.vx = p->steeringGoal.rotation.vx;
        }
        p->speedMode = 2;
        break;
    case 2:
        p->speedMode = 2;
        if (p->pendingTurn.vx == 0) {
            p->steeringPhase = 3;
            p->speedMode = 0;
        }
        break;
    case 3:
        p->speedMode = 0;
        p->requestedSteeringId = 0xFF;
        break;
    default:
        p->steeringPhase = 0;
        break;
    }
}

void stepImmediateDestruction(s32 objectSlot)
{
    SceneObject *e = sceneObjectSlots[objectSlot];
    ObjectController *p = &objectControllers[objectSlot];
    s32 flag = 0;

    switch (p->steeringPhase) {
    case 0:
        p->steeringPhase = 1;
#ifdef REGION_INTERNATIONAL
        if (e->objectTypeId == 0x3E) {
#else
        if (e->objectTypeId == 0x2C) {
#endif
            flag = 1;
        }
        recordAndEmitAircraftExplosion(&e->position, &e->velocity, flag);
        break;
    case 1:
        p->steeringPhase = 2;
        break;
    case 2:
        startObjectRemovalCountdown(objectSlot);
        break;
    default:
        p->steeringPhase = 0;
        break;
    }
}

void stepDelayedDestruction(s32 objectSlot)
{
    SceneObject *e = sceneObjectSlots[objectSlot];
    ObjectController *p = &objectControllers[objectSlot];
    VECTOR *pos;
    void *vel;

    switch (p->steeringPhase) {
    case 0:
        p->steeringPhase = 1;
        break;
    case 1:
        pos = &e->position;
        vel = &e->velocity;
        emitTimedVelocityEffect(pos, vel, p->steeringTicks, 1);
        if (p->steeringTicks >= (e->position.vx & 0x1F) + 0x10) {
            recordAndEmitAircraftExplosion(pos, vel, 0);
            playGameSampleAtPosition(0x1B, pos, 0);
            p->steeringPhase = 2;
        }
        break;
    case 2:
        startObjectRemovalCountdown(objectSlot);
        break;
    default:
        p->steeringPhase = 0;
        break;
    }
}

void stepSpinningDestruction(s32 objectSlot)
{
    SceneObject *e = sceneObjectSlots[objectSlot];
    ObjectController *p = &objectControllers[objectSlot];
    s32 lim;
    s32 r;

    switch (p->steeringPhase) {
    case 0:
        p->pendingTurn.vz = 0;
        p->pendingTurn.vy = 0;
        p->pendingTurn.vx = 0;
        p->rollRate = 0;
        p->yawRate = 0;
        p->pitchRate = 0;
        e->localVelocity.vz = 0;
        e->localVelocity.vy = 0;
        e->localVelocity.vx = 0;
        e->orientationDelta.vx = 0;
        e->orientationDelta.vy = 0;
        e->orientationDelta.vz = 0;
        e->motionAndHitFlags |= 0x800000;
        r = rand();
        switch (*(s32 *)&stageScene->sceneTicks & 3) {
        case 0:
            e->orientationDelta.vz = (r & 0x3FF) - 0x200;
            break;
        case 1:
            e->orientationDelta.vy = (r & 0xFF) - 0x80;
            break;
        case 2:
            e->orientationDelta.vx = (r & 0xFF) - 0x80;
            break;
        case 3:
            e->orientationDelta.vx = -0x10;
            break;
        }
        p->steeringPhase = 1;
        break;
    case 1:
        e->motionAndHitFlags |= 0x800000;
        e->velocity.vy += 0x400;
        emitTimedVelocityEffect(&e->position, &e->velocity, p->steeringTicks, 0);
#ifdef REGION_INTERNATIONAL
        if (activeMissionId == 0x20 || activeMissionId == 0x2F || activeMissionId == 0x35) {
#else
        if (gameDisplayState->missionSlot == 0x20 || gameDisplayState->missionSlot == 0x2F || gameDisplayState->missionSlot == 0x35) {
#endif
            lim = 0;
        } else {
            lim = 0xFF800000;
        }
        if (e->position.vy > lim) {
            recordAndEmitAircraftExplosion(&e->position, &e->velocity, 0);
            playGameSampleAtPosition(0x1B, &e->position, 0);
            p->steeringPhase = 2;
        }
        break;
    case 2:
        startObjectRemovalCountdown(objectSlot);
        break;
    default:
        p->steeringPhase = 0;
        break;
    }
}

void stepBankingDestruction(s32 objectSlot)
{
    SceneObject *e = sceneObjectSlots[objectSlot];
    ObjectController *p = &objectControllers[objectSlot];
    VECTOR *pos;
    void *vel;

    switch (p->steeringPhase) {
    case 0:
        p->pendingTurn.vz = 0;
        p->pendingTurn.vy = 0;
        p->pendingTurn.vx = 0;
        p->rollRate = 0;
        p->yawRate = 0;
        p->pitchRate = 0;
        e->localVelocity.vz = 0;
        e->localVelocity.vy = 0;
        e->localVelocity.vx = 0;
        p->steeringPhase = 1;
        break;
    case 1:
        if (e->rotation.vz < 0 && e->rotation.vz > -0x400) {
            e->rotation.vz -= 4;
        } else if (e->rotation.vz >= 0 && e->rotation.vz < 0x400) {
            e->rotation.vz += 4;
        } else if (e->rotation.vx < 0 && e->rotation.vx > -0x800) {
            e->rotation.vx -= 4;
        } else if (e->rotation.vx >= 0 && e->rotation.vx < 0x800) {
            e->rotation.vx -= 4;
        }
        pos = &e->position;
        vel = &e->velocity;
        e->motionAndHitFlags |= 0x800000;
        e->velocity.vy += 0x29D;
        emitTimedVelocityEffect(pos, vel, p->steeringTicks, 0);
        if (e->position.vy > (s32)0xFF800000) {
            recordAndEmitAircraftExplosion(pos, vel, 0);
            playGameSampleAtPosition(0x1B, pos, 0);
            p->steeringPhase = 2;
        }
        break;
    case 2:
        startObjectRemovalCountdown(objectSlot);
        break;
    default:
        p->steeringPhase = 0;
        break;
    }
}

void stepAccelerationAndPitchUp(s32 objectSlot)
{
    SceneObject *e = sceneObjectSlots[objectSlot];
    ObjectController *p = &objectControllers[objectSlot];
    PrimaryFlightProfile *q = primaryObjectBindings[objectSlot].flightParams;

    switch (p->steeringPhase) {
    case 0:
        e->velocity.vz = 0;
        e->velocity.vy = 0;
        e->velocity.vx = 0;
        e->localVelocity.vz = 0;
        e->localVelocity.vy = 0;
        e->localVelocity.vx = 0;
        p->forwardAcceleration = q->minSpeed / ((p->steeringGoal.position.vz * 2) / q->minSpeed);
        p->steeringPhase = 1;
        break;
    case 1:
        e->localVelocity.vz += p->forwardAcceleration;
        if (e->localVelocity.vz >= q->minSpeed) {
            p->steeringPhase = 2;
            p->pendingTurn.vx = 0x400;
        }
        break;
    case 2:
        if (e->position.vy < primaryObjectBindings[objectSlot].behaviorParams->floorY) {
            p->steeringPhase = 3;
        }
        break;
    case 3:
        p->requestedSteeringId = 0xFF;
        break;
    default:
        p->steeringPhase = 0;
        break;
    }
    e->motionAndHitFlags |= 0x200000;
}

void updateActiveObjectGroups(void)
{
    s32 i;

    for (i = 0; i < objectGroupCount; i++) {
        if (objectGroupStates[i].flags & 1) {
            updateObjectGroup(i);
        }
    }
}

SecondaryUpdateResult updateObjectGroup(s32 groupId)
{
    void getGroupMemberOffset(s32 groupId, s32 memberIndex, VECTOR *offset);
    void releaseObjectGroup(s32 groupId);
    u8 members[8];
    ObjectGroupDef *group = &objectGroupDefs[groupId];
    GroupState *state = &objectGroupStates[groupId];
    ObjectSlotState *lead;
    ObjectController *c;
    s32 count = 0;
    s32 i;
    s32 bit;

    for (i = 0; i < group->memberCount; i++) {
        if (objectSlotFlags[group->memberSlots[i]] & 1) {
            if (count == 0) {
                state->leaderSlot = group->memberSlots[i];
                objectSlotFlags[group->memberSlots[i]] &= ~0x100000;
            } else {
                objectSlotFlags[group->memberSlots[i]] |= 0x100000;
            }
            members[count] = group->memberSlots[i];
            count++;
            if (state->breakawayMode != 1) {
                bit = 1 << group->memberSlots[i];
                if (particlePools->projectileTargetMaskLo & bit) {
                    state->breakawayMode = 1;
                    state->modeTicks = 0;
                }
            }
        }
    }
    state->memberCount = count;
    if (state->memberCount < 2) {
        releaseObjectGroup(groupId);
    }
    lead = objectSlotState[state->leaderSlot];
    if (lead == 0) {
#ifdef REGION_INTERNATIONAL
        return;
#else
        return 1;
#endif
    }
    if (state->breakawayMode != 1 && (lead->trackingFlags & 0x20)) {
        state->breakawayMode = 1;
        state->modeTicks = 0;
    }
    for (i = 1; i < state->memberCount; i++) {
        c = &objectControllers[members[i]];
        if (state->breakawayMode == 1) {
            if (state->modeTicks == 0) {
                c->requestedSteeringId = 0xC;
                c->requestedActionId = 0x17;
                c->speedMode = 0;
                c->steeringGoal.rotation.vx = 0x1000;
                c->steeringGoal.rotation.vy = 0;
                c->steeringGoal.rotation.vz = c->actionVector.vx >> 7;
            }
            if (c->flags & 0x400000) {
                releaseObjectGroup(groupId);
                c->requestedActionId = 0xFF;
                c->requestedSteeringId = 0xFF;
            }
        } else {
            c->requestedActionId = 3;
            c->actionTargetSlot = state->leaderSlot;
            getGroupMemberOffset(state->memberCount, i, &c->actionVector);
        }
    }
    state->modeTicks++;
}

void getGroupMemberOffset(s32 groupId, s32 memberIndex, VECTOR *offset)
{
    *offset = groupOffsets[groupOffsetIndices[groupId - 2][memberIndex]];
}

void getGroupMemberRoll(s32 groupId, s32 memberIndex, SVECTOR *rotation)
{
    rotation->vx = 0;
    rotation->vy = 0;
    rotation->vz = groupRolls[groupRollIndices[groupId - 2][memberIndex]];
}

void releaseObjectGroup(s32 groupId)
{
    GroupState *q = &objectGroupStates[groupId];
    ObjectGroupDef *p;
    s32 i;

    q->flags &= ~1;
    p = &objectGroupDefs[groupId];
    for (i = 0; i < p->memberCount; i++) {
        objectSlotFlags[p->memberSlots[i]] &= ~0x100000;
    }
}
