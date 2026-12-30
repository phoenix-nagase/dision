#include "ace3/secondary_control.h"

/* Sized declarations for the controller unit's small-data references. */
/* The targets are small-data objects: at -G8 they must be reachable with a
   single $gp-relative instruction, so they need sized declarations (a plain
   `extern` declaration is not placed in small data by this compiler). */
ObjectController *objectControllers;
PrimaryObjectBinding *primaryObjectBindings;
s32 missionActorGroupIndex;
extern u8 actorEventCodes[];
extern s32 actorSpawnX[];
extern s32 actorSpawnZ[];
u8 secondaryObjectCount;

PrimaryObjectDef *primaryObjectDefs;

void prepareMissionGuidanceActors(void)
{
    MissionActorGroup *r = &missionActorGroups[missionActorGroupIndex];
    SceneObject *o;
    ObjectController *q;
    s32 i;
    s32 id;
    u8 m;

    m = r->mode;
    if (m == 2 || m == 3 || m == 0 || m == 1 || (m == 7 && CURRENT_MISSION != 7)) {
        for (i = 2; i < 0x20; i++) {
            o = sceneObjectSlots[i];
            if ((o->flags & 0x40) && (objectSlotFlags[i] & 0x400000)) {
                o->flags &= ~0x400;
            } else {
                o->flags &= ~0x4000;
            }
        }
    }
    for (i = 0; i < 2; i++) {
        id = r->slots[i];
        if (id == 0)
            continue;
        o = sceneObjectSlots[id];
        o->flags |= 0x4000;
        q = &objectControllers[id];
        enablePrimaryObjectModel(id);
        activatePrimaryObject(id);
        q->taskId = 8;
        q->taskPhase = 0;
        q->f1E = 0;
        q->taskCounter = 0;
        q->actionPhase = 0;
        q->steeringPhase = 0;
        objectSlotFlags[id] &= ~0x100000;
        q->pitchRate = 0;
        q->yawRate = 0;
        q->rollRate = 0;
        q->fC = 0;
        q->f10 = 0;
        q->forwardAcceleration = 0;
        q->pendingTurn.vx = 0;
        q->pendingTurn.vy = 0;
        q->pendingTurn.vz = 0;
        switch (r->mode) {
        case 2:
        case 3: {
            SceneObject *a = sceneObjectSlots[id];
            SceneObject *pl = sceneObjectSlots[0];

            a->position = pl->position;
            a->position.vz += 0x1000000;
            a->position.vy -= 0x100000;
            if (gameDisplayState->difficulty >= 2) {
                if (rand() & 1) {
                    a->position.vx += 0x400000;
                } else {
                    a->position.vx -= 0x400000;
                }
            }
            a->rotation = pl->rotation;
            a->velocity = pl->velocity;
            a->localVelocity.vz = pl->velocity.vz;
            q->requestedActionId = 0x13;
            break;
        }
        case 5:
        case 6:
            *(ObjectPose *)&o->position = *(ObjectPose *)&primaryObjectDefs[id].position;
            q->requestedActionId = 0x14;
            break;
        case 7: {
            SceneObject *a = sceneObjectSlots[id];
            SceneObject *pl = sceneObjectSlots[0];

            a->position = pl->position;
            a->position.vx += pl->velocity.vx * 150;
            a->position.vz += pl->velocity.vz * 150;
            a->rotation = pl->rotation;
            if (i == 0) {
                q->requestedActionId = 0x15;
            } else {
                q->requestedActionId = 0x16;
            }
            break;
        }
        }
    }
}

s32 restoreMissionActorTasks(void)
{
    s32 i;
    MissionActorGroup *r = &missionActorGroups[missionActorGroupIndex];
    for (i = 0; i < 2; i++) {
        s32 n = r->slots[i];
        if (n != 0) {
            ObjectController *p = &objectControllers[n];
            u8 c = primaryObjectBindings[n].activeStep->task;
            p->taskPhase = 0;
            p->f1E = 0;
            p->taskCounter = 0;
            p->requestedActionId = 0xFF;
            p->currentActionId = 0xFF;
            p->flags |= 0x200000;
            p->taskId = c;
        }
    }
}

void enablePrimaryObjectModel(s32 objectSlot)
{
    sceneObjectSlots[objectSlot]->flags |= 0x10000;
}

void activatePrimaryObject(s32 objectSlot)
{
    SceneObject *o = sceneObjectSlots[objectSlot];
    PrimaryObjectDef *q = primaryObjectBindings[objectSlot].definition;
    ObjectKindProfile *c = primaryObjectBindings[objectSlot].kindParams;
    s32 *f = &objectSlotFlags[objectSlot];
    *f |= 1;
    if (q->activationFlags & 1) {
        *f |= 0x100;
    }
    if (q->activationFlags & 2) {
        *f |= 0x200;
    }
    if (q->activationFlags & 4) {
        *f |= 0x80000;
    }
    if (c->markerEnabled != 0) {
        *f |= 0x1000;
    }
    if (c->radarEnabled != 0) {
        *f |= 0x2000;
    }
    if (c->targetingFlags & 2) {
        *f |= 0x4000;
    }
    if (c->targetingFlags & 1) {
        *f |= 0x8000;
    }
    if (c->conditionalUpdates == 0) {
        *f |= 0x10;
    }
    if (c->panelCueSelector != 0xFF) {
        *f |= 0x800000;
    }
    if (c->radarStyle == 0) {
        *f |= 0x400;
    }
    if ((*f & 0x1000) && o->objectTypeId != 0) {
        *f |= 0x800;
    }
    configureTargetMarker(objectSlot, c);
    configureRadarBlip(objectSlot, c);
    if (c->collisionMode == 1) {
        o->flags |= 0x800;
    } else if (c->collisionMode == 2) {
        o->flags |= 0x1000;
    }
    if (c->weaponHitRadiusBase != -1) {
        o->weaponHitRadius = c->weaponHitRadiusBase;
        o->flags |= 0x200;
    } else {
        o->weaponHitRadius = 0;
    }
    if (c->playerContactRadiusBase != -1) {
        o->playerContactRadius = c->playerContactRadiusBase;
        o->flags |= 0x400;
    } else {
        o->playerContactRadius = 0;
    }
}

void initSecondaryObjectSlots(void)
{
    s32 i;
    SceneObject *o;
    SecondaryObjectDef *q;
    ObjectKindProfile *c;
    SecondaryObjectBinding *r;
    for (i = 0; i < 0x20; i++) {
        o = extendedSceneObjects[i];
        o->flags = i + 0x20;
        objectSlotFlags[i + 0x20] = 0;
    }
    for (i = 0; i < secondaryObjectCount; i++) {
        o = extendedSceneObjects[i];
        r = &secondaryObjectBindings[i];
        q = r->definition;
        c = r->kindParams;
        o->flags |= 0x4000;
        targetMarkerSlots[i + 0x20] = allocResidentBytes(0xC);
        objectSlotState[i + 0x20] = allocResidentBytes(0x28);
        resetObjectSlotState(i + 0x20);
        if (q->targetGroup == 0) {
            o->flags |= 0x40;
        } else if (q->targetGroup == 1) {
            o->flags |= 0x80;
        } else if (q->targetGroup == 2) {
            o->flags |= 0x100;
        }
        o->motionAndHitFlags = 0;
        o->modelFlags = 0;
        *(ObjectPose *)&o->position = *(ObjectPose *)&q->position; /* FAKE(expr): the position and the angles are copied as one 24-byte record */
        if (q->modelIndex == 0xFF) {
            o->modelIndex = 0;
        } else {
            o->modelIndex = q->modelIndex;
        }
        if (q->usePlainDrawList == 1) {
            o->modelFlags |= 2;
        }
        o->modelFrameQ12 = 0;
        o->objectTypeId = q->objectTypeId;
        o->hitPoints = c->initialHitPoints;
        o->localVelocity.vx = 0;
        o->localVelocity.vy = 0;
        o->localVelocity.vz = 0;
        o->orientationDelta.vx = 0;
        o->orientationDelta.vy = 0;
        o->orientationDelta.vz = 0;
        o->velocity.vx = 0;
        o->velocity.vy = 0;
        o->velocity.vz = 0;
        o->motionAndHitFlags = 0x80000000;
        objectSlotState[i + 0x20]->playerDistance = worldDistance(&o->position, &sceneObjectSlots[0]->position);
        o->movementPhase = 0;
        o->sequenceFrame = 0;
        o->attackPhase = 0;
        o->attackTargetSlot = 0xFF;
        o->movementTicks = 0;
        o->frameTicks = 0;
        o->attackTicks = 0;
        o->frameStep = 1;
    }
}

void applySecondaryObjectEvents(void)
{
    s32 i;
    u8 v = actorEventCodes[stageScene->sceneArgument];
    s32 m = v;
    s32 h = v & 0xF0;
    for (i = 0; i < 0x20; i++) {
        SceneObject *o = sceneObjectSlots[i + 0x20];
        if ((~o->flags & 0x4000) == 0 && o->hitPoints > 0) {
            SecondaryObjectDef *q = secondaryObjectBindings[i].definition;
            if (q->modelEnableEvent == m || q->modelEnableEvent == h) {
                enableSecondaryObjectModel(i);
            }
            if (q->activationEvent == m || q->activationEvent == h) {
                activateSecondaryObject(i);
            }
        }
    }
    if (CURRENT_MISSION == 0xD && stageScene->sceneArgument == 0) {
        resetFormationCounters();
    }
    if (CURRENT_MISSION == 0x15 && stageScene->sceneArgument == 1) {
        runMissionEventScriptZero();
    }
    if (CURRENT_MISSION == 0x2B && stageScene->sceneArgument == 0) {
        resetWaypointEventFlags();
    }
    if (CURRENT_MISSION == 0x37 && stageScene->sceneArgument == 0) {
        shuffleSecondarySequenceRecords();
    }
    resetSecondarySourceVoice();
}

s32 enableGuidanceSecondaryModels(void)
{
    s32 i;
    MissionActorGroup *r = &missionActorGroups[missionActorGroupIndex];
    s32 t = 0x10;
    if (r->mode != 5 && r->mode != 6) {
        return 0;
    }
    for (i = 0; i < 0x20; i++) {
        SceneObject *o = sceneObjectSlots[i + 0x20];
        if ((~o->flags & 0x4000) == 0 && o->hitPoints > 0) {
            s32 c = secondaryObjectBindings[i].definition->modelEnableEvent;
            if (c != 0x11) {
                if (c != t) {
                    continue;
                }
            }
            enableSecondaryObjectModel(i);
        }
    }
}

void enableSecondaryObjectModel(s32 secondaryIndex)
{
    SecondaryObjectDef *q = secondaryObjectBindings[secondaryIndex].definition;
    SceneObject *p = sceneObjectSlots[secondaryIndex + 0x20];
    if (q->modelIndex != 0xFF) {
        p->flags |= 0x10000;
    }
}

void activateSecondaryObject(s32 secondaryIndex)
{
    s32 *f = &objectSlotFlags[secondaryIndex + 0x20];
    SceneObject *o = sceneObjectSlots[secondaryIndex + 0x20];
    SecondaryObjectDef *q = secondaryObjectBindings[secondaryIndex].definition;
    ObjectKindProfile *c = secondaryObjectBindings[secondaryIndex].kindParams;
    *f |= 1;
    if (q->activationFlags & 1) {
        *f |= 0x100;
    }
    if (q->activationFlags & 2) {
        *f |= 0x200;
    }
    if (c->markerEnabled != 0) {
        *f |= 0x1000;
    }
    if (c->radarEnabled != 0) {
        *f |= 0x2000;
    }
    if (c->targetingFlags & 2) {
        *f |= 0x4000;
    }
    if (c->targetingFlags & 1) {
        *f |= 0x8000;
    }
    if (c->conditionalUpdates == 0) {
        *f |= 0x10;
    }
    if (c->panelCueSelector != 0xFF) {
        *f |= 0x800000;
    }
    if (c->radarStyle == 0) {
        *f |= 0x400;
    }
    if (*f & 0x1000) {
        *f |= 0x800;
    }
    configureTargetMarker(secondaryIndex + 0x20, c);
    configureRadarBlip(secondaryIndex + 0x20, c);
    if (c->collisionMode == 1) {
        o->flags |= 0x800;
    } else if (c->collisionMode == 2) {
        o->flags |= 0x1000;
    }
    if (c->weaponHitRadiusBase != -1) {
        o->weaponHitRadius = c->weaponHitRadiusBase;
        o->flags |= 0x200;
    } else {
        o->weaponHitRadius = 0;
    }
    if (c->playerContactRadiusBase != -1) {
        o->playerContactRadius = c->playerContactRadiusBase;
        o->flags |= 0x400;
    } else {
        o->playerContactRadius = 0;
    }
}

s32 configureTargetMarker(s32 objectSlot, ObjectKindProfile *kindProfile)
{
    TargetMarkerSlot *q = targetMarkerSlots[objectSlot];
    SceneObject *o;
    if (q == 0) {
        return -1;
    }
    o = sceneObjectSlots[objectSlot];
    if (kindProfile->markerEnabled == 0) {
        q->markerStyleFlags = 0;
    } else if ((~kindProfile->targetingFlags & 2) == 0) {
        if (kindProfile->radarStyle == 0) {
            q->markerStyleFlags = 1;
        } else if (kindProfile->radarStyle == 1) {
            q->markerStyleFlags = 2;
        }
    } else {
        q->markerStyleFlags = 3;
    }
    if (kindProfile->useRadarLockBrightness == 1) {
        q->markerStyleFlags |= 0x80;
    }
    q->smallLabelIndex = kindProfile->panelCueSelector;
    q->labelIndex = o->objectTypeId;
    if (objectSlotFlags[objectSlot] & 0x100) {
        q->iconKind = 1;
    } else if (o->flags & 0x40) {
        q->iconKind = 3;
    } else if (o->flags & 0x100) {
        q->iconKind = 2;
    } else {
        q->iconKind = 0;
    }
}

/* Both callers discard the result. A void declaration fills the last branch delay slot. */
s32 configureRadarBlip(s32 objectSlot, ObjectKindProfile *kindProfile)
{
    RadarBlip *p = &radarBlips[objectSlot];
    if (kindProfile->useRadarLockBrightness == 1) {
        p->flags |= 0x10;
    }
    if (kindProfile->radarStyle == 0) {
        p->style = 0;
    } else if (kindProfile->radarStyle == 1) {
        p->style = 1;
    }
    if (objectSlotFlags[objectSlot] & 0x100) {
        p->color = 1;
    } else if (sceneObjectSlots[objectSlot]->flags & 0x40) {
        p->color = 2;
    } else if (sceneObjectSlots[objectSlot]->flags & 0x100) {
        p->color = 3;
    } else {
        p->color = 0;
    }
}

void stepPredictedTargetAction(s32 objectSlot)
{
    ObjectController *p = &objectControllers[objectSlot];
    SceneObject *o = sceneObjectSlots[p->actionTargetSlot];
    if (p->actionPhase == 0) {
        p->actionPhase = 1;
    }
    p->steeringGoal.position.vx = o->position.vx + o->velocity.vx;
    p->steeringGoal.position.vy = o->position.vy + o->velocity.vy;
    p->steeringGoal.position.vz = o->position.vz + o->velocity.vz;
    p->steeringGoal.rotation = o->rotation;
    clampObjectGoal(objectSlot, &p->steeringGoal.position);
    p->requestedSteeringId = 4;
    p->speedMode = 4;
}

void stepTargetOffsetAction(s32 objectSlot)
{
    ObjectController *p = &objectControllers[objectSlot];
    SceneObject *o = sceneObjectSlots[objectSlot];
    SceneObject *t = sceneObjectSlots[p->actionTargetSlot];
    if (p->actionPhase == 0) {
        p->actionPhase = 1;
    }
    transformLocalPoint((ObjectPose *)&t->position, &p->actionVector, &p->steeringGoal.position);
    clampObjectGoal(objectSlot, &p->steeringGoal.position);
    if (p->goalDistance < 0x2000) {
        objectSlotFlags[objectSlot] |= 0x20;
        p->requestedSteeringId = 0;
    } else {
        p->requestedSteeringId = 4;
    }
    if ((~o->flags & 0x40) && p->actionTargetSlot == 0) {
        p->speedMode = 4;
    } else {
        p->speedMode = 7;
    }
}

void stepFormationOffsetAction(s32 objectSlot)
{
    ObjectController *p = &objectControllers[objectSlot];
    SceneObject *o = sceneObjectSlots[p->actionTargetSlot];
    if (p->actionPhase == 0) {
        p->actionPhase = 1;
    }
    transformLocalPoint((ObjectPose *)&o->position, &p->actionVector, &p->steeringGoal.position);
    clampObjectGoal(objectSlot, &p->steeringGoal.position);
    if (p->goalDistance < 0x2000) {
        p->requestedSteeringId = 7;
    } else {
        p->requestedSteeringId = 4;
    }
    p->speedMode = 5;
}

void stepDirectTargetAction(s32 objectSlot)
{
    ObjectController *p = &objectControllers[objectSlot];
    SceneObject *o = sceneObjectSlots[p->actionTargetSlot];
    if (p->actionPhase == 0) {
        p->actionPhase = 1;
    }
    p->steeringGoal.position = o->position;
    clampObjectGoal(objectSlot, &p->steeringGoal.position);
    p->requestedSteeringId = 4;
    p->speedMode = 6;
}

/* As with stepVerticalLimitAction, the caller must ignore the result. */
s32 stepPlayerFollowAction(s32 objectSlot)
{
    ObjectController *p = &objectControllers[objectSlot];
    SceneObject *o = sceneObjectSlots[objectSlot];
    SceneObject *lead = sceneObjectSlots[0];
    PrimaryBehaviorProfile *k = primaryObjectBindings[objectSlot].behaviorParams;
    PrimaryFlightProfile *r = primaryObjectBindings[objectSlot].flightParams;
    s32 clock;
    s32 a;

    if (p->actionPhase == 0) {
        p->actionPhase = 1;
        p->actionCounter = k->playerFollowTicks;
        if (gameDisplayState->difficulty >= 2) {
            p->actionCounter >>= 1;
        }
        p->steeringGoal.position.vy = lead->position.vy;
    } else if (p->actionPhase == 1) {
        p->actionTargetSlot = 0;
        clock = (u8)stageScene->sceneTicks;
        a = clock << 6;
        p->steeringGoal.position.vx = (u32)lead->position.vx + ((u32)lead->velocity.vx << 12);
        p->steeringGoal.position.vz = (u32)lead->position.vz + ((u32)lead->velocity.vz << 12);
        if (gameDisplayState->difficulty >= 2) {
            s32 sine = angleSinTable[a & 0x3FFF];
            s32 cosine = angleSinTable[(a & 0x3FFF) + 0x1000];
            p->steeringGoal.position.vx += (u32)(sine * k->responseScale) << 12;
            p->steeringGoal.position.vz += (u32)(cosine * k->responseScale) << 12;
        }
        clampObjectGoal(objectSlot, &p->steeringGoal.position);
        p->requestedSteeringId = 4;
        p->speedMode = 3;
        if (--p->actionCounter == 0) {
            p->actionPhase = 2;
        }
    } else if (p->actionPhase == 2) {
        p->actionPhase = 3;
        if (r->flightMode != 3) {
            if (r->flightMode == 1) {
                s16 v = r->bankAngleLimit;
                if (v == 0) {
                    v = 0x1000;
                }
                if (!(stageScene->sceneTicks & 1)) {
                    v = -v;
                }
                p->steeringGoal.rotation.vx = 0x800;
                p->steeringGoal.rotation.vy = 0;
                p->steeringGoal.rotation.vz = v;
                p->requestedSteeringId = 0xC;
            } else if (CURRENT_MISSION == 0x20 || CURRENT_MISSION == 0x2F || CURRENT_MISSION == 0x35) {
                p->steeringGoal.rotation.vx = 0x2000;
                p->steeringGoal.rotation.vy = 0;
                if (stageScene->sceneTicks & 1) {
                    p->steeringGoal.rotation.vz = -0x1000 - o->rotation.vz;
                } else {
                    p->steeringGoal.rotation.vz = 0x1000 - o->rotation.vz;
                }
                p->requestedSteeringId = 0xC;
            } else if (k->behaviorMode >= 2 && !(stageScene->sceneTicks & 7)) {
                switch (o->position.vx & 3) {
                case 0:
                    p->steeringGoal.rotation.vx = 0x1000;
                    p->steeringGoal.rotation.vy = 0;
                    p->steeringGoal.rotation.vz = 0;
                    break;
                case 1:
                    p->steeringGoal.rotation.vx = 0x2000;
                    p->steeringGoal.rotation.vy = 0;
                    p->steeringGoal.rotation.vz = 0;
                    break;
                case 2:
                    p->steeringGoal.rotation.vx = 0x1000;
                    p->steeringGoal.rotation.vy = 0;
                    p->steeringGoal.rotation.vz = 0x1000;
                    break;
                case 3:
                    p->steeringGoal.rotation.vx = (o->position.vy & 0x1FFF) + 0x2000;
                    p->steeringGoal.rotation.vy = 0;
                    p->steeringGoal.rotation.vz = o->position.vz & 0x1FFF;
                    break;
                }
                p->requestedSteeringId = 0xF;
            } else if (k->behaviorMode != 0 && (stageScene->sceneTicks & 7) == 1) {
                switch (o->position.vx & 3) {
                case 0:
                    p->requestedSteeringId = 0xA;
                    break;
                case 1:
                    p->requestedSteeringId = 0xB;
                    break;
                case 2:
                    p->requestedSteeringId = 0xD;
                    break;
                case 3:
                    p->requestedSteeringId = 0xE;
                    break;
                }
            } else {
                p->steeringGoal.rotation.vx = 0x2000;
                p->steeringGoal.rotation.vy = 0;
                p->steeringGoal.rotation.vz = (rand() & 0x3FFF) - 0x2000;
                p->requestedSteeringId = 0xC;
            }
            p->speedMode = 0;
        }
    } else if (p->actionPhase == 3) {
        if (p->flags & 0x400000) {
            p->requestedActionId = 0xFF;
        }
    }
}

void stepPointAction(s32 objectSlot)
{
    ObjectController *p = &objectControllers[objectSlot];
    if (p->actionPhase == 0) {
        p->actionPhase = 1;
        p->steeringGoal.position = p->actionVector;
        clampObjectGoal(objectSlot, &p->steeringGoal.position);
        p->speedMode = 0;
    }
    if (p->flags & 0x2000000) {
        p->requestedSteeringId = 5;
    } else {
        p->requestedSteeringId = 0;
    }
}

extern ParticlePools *particlePools;
extern s32 actorPitchBase[];
extern s32 actorPitchShift[];

/* The per-object indices at +8 correspond to ParticlePools.slots[64]. */
typedef struct { char pad0[8]; u8 projectileSlotByTarget[0x40]; } ProjectileTargetMap;

s32 stepThreatResponseAction(s32 objectSlot)
{
    PrimaryBehaviorProfile *w = primaryObjectBindings[objectSlot].behaviorParams;
    PrimaryFlightProfile *k = primaryObjectBindings[objectSlot].flightParams;
    SceneObject *o = sceneObjectSlots[objectSlot];
    ObjectController *p = &objectControllers[objectSlot];
    WeaponProjectile *m = &particlePools->weaponProjectiles[((ProjectileTargetMap *)particlePools)->projectileSlotByTarget[objectSlot]];
    s32 lvl;
    s16 ang;

    if (p->actionPhase == 0) {
        if (k->flightMode != 0 && k->flightMode != 5 && k->flightMode != 2 && k->flightMode != 1) {
            p->requestedActionId = 0xFF;
        }
        p->actionPhase = 1;
        p->actionCounter = w->threatResponseTicks + (w->baseThreatDelayTicks - (w->responseScale - 0x16));
        if (~objectSlotFlags[objectSlot] & 0x800000) {
            s32 fl = particlePools->weaponProjectiles[((ProjectileTargetMap *)particlePools)->projectileSlotByTarget[objectSlot]].sourceFlags;

            if ((fl & 0x3F) && (fl & 0x40)) {
                p->actionPhase = 0x10;
            }
        }
        if (p->taskId == 0xA && (stageScene->sceneTicks & 3)) {
            p->actionPhase = 7;
        }
    }
    p->actionCounter--;
    if (p->actionCounter <= 0) {
        p->requestedActionId = 0xFF;
    }
    if (p->actionPhase == 0x10) {
        o->modelFlags |= 8;
        p->requestedSteeringId = 0;
        p->speedMode = 0;
        return 0;
    }
    if (p->actionCounter > w->threatResponseTicks) {
        return 0;
    }
    o->modelFlags |= 8;
    if (p->actionPhase == 7) {
        p->steeringGoal = *(ObjectPose *)&sceneObjectSlots[0]->position;
        p->requestedSteeringId = 4;
        p->speedMode = 6;
        return 0;
    }
    if (p->actionPhase == 3) {
        s32 d = gameDisplayState->difficulty;

        if (d == 3) {
            p->actionPhase = 1;
        } else if (d == 2) {
            p->requestedSteeringId = 0;
            if (p->steeringTicks == 0x3C) {
                p->actionPhase = 1;
            }
        } else if (d == 1) {
            p->requestedSteeringId = 0;
            if (p->steeringTicks == 0x5A) {
                p->actionPhase = 1;
            }
        } else if (d == 0) {
            p->requestedSteeringId = 0;
        }
    }
    if (p->actionPhase == 2 && p->requestedSteeringId == 0xFF) {
        p->requestedSteeringId = 0x32;
        if (p->taskId == 0xA) {
            p->speedMode = 1;
        } else {
            p->speedMode = 0;
        }
        p->actionPhase = 3;
    }
    if (p->actionPhase == 1) {
        if (p->actionCounter <= w->threatResponseTicks) {
            p->actionPhase = 2;
            lvl = gameDisplayState->difficulty & 3;
            ang = (rand() & 0x3FFF) - 0x2000;
            if (k->flightMode == 1) {
                s16 v = k->bankAngleLimit;

                if (v == 0) {
                    v = 0x1000;
                }
                if (!(stageScene->sceneTicks & 1)) {
                    v = -v;
                }
                p->steeringGoal.rotation.vx = 0x800;
                p->steeringGoal.rotation.vy = 0;
                p->steeringGoal.rotation.vz = v;
                p->requestedSteeringId = 0xC;
                if (p->taskId == 0xA) {
                    p->speedMode = 1;
                } else {
                    p->speedMode = 0;
                }
                return 0;
            }
            if (CURRENT_MISSION == 0x20 || CURRENT_MISSION == 0x2F || CURRENT_MISSION == 0x35) {
                if (stageScene->sceneTicks & 1) {
                    ang = -0x1000 - o->rotation.vz;
                } else {
                    ang = 0x1000 - o->rotation.vz;
                }
            } else if (lvl == 3) {
                s32 q = m->guidanceDistance;

                if (q < 0x400) {
                    ang >>= 3;
                } else if (q < 0x800) {
                    ang >>= 2;
                } else if (q < 0x1000) {
                    ang >>= 1;
                }
            } else if ((lvl == 0 && w->behaviorMode != 3) || w->behaviorMode == 0) {
                if (abs(o->rotation.vz) > 0x1000) {
                    p->steeringGoal.rotation.vx = 0;
                    p->steeringGoal.rotation.vy = 0;
                    p->steeringGoal.rotation.vz = -o->rotation.vz;
                    p->requestedSteeringId = 0xC;
                    if (p->taskId == 0xA) {
                        p->speedMode = 1;
                    } else {
                        p->speedMode = 0;
                    }
                    return 0;
                }
                if (o->rotation.vz > 0) {
                    ang = -0x1000 - o->rotation.vz;
                } else {
                    ang = 0x1000 - o->rotation.vz;
                }
            }
            p->steeringGoal.rotation.vx = actorPitchBase[lvl] + (w->responseScale << actorPitchShift[lvl]);
            p->steeringGoal.rotation.vy = 0;
            p->steeringGoal.rotation.vz = ang;
            p->requestedSteeringId = 0xC;
            if (p->taskId == 0xA) {
                p->speedMode = 1;
            } else {
                p->speedMode = 0;
            }
        }
    }
#ifdef REGION_INTERNATIONAL
    return 0;
#endif
}

s32 stepVerticalLimitAction(s32 objectSlot)
{
    ObjectController *p = &objectControllers[objectSlot];
    if (p->actionPhase == 0) {
        p->actionPhase = 1;
        p->requestedSteeringId = 0x1E;
    } else if (p->flags & 0x400000) {
        p->requestedActionId = 0xFF;
    }
    if (p->steeringPhase == 0) {
        p->speedMode = 2;
    } else {
        p->speedMode = 0;
    }
}

void stepMissionBoundaryAction(s32 objectSlot)
{
    ObjectController *p = &objectControllers[objectSlot];
    if (p->actionPhase == 0) {
        p->actionPhase = 1;
        p->requestedSteeringId = 0x1F;
        return;
    }
    if (p->flags & 0x400000) {
        p->requestedActionId = 0xFF;
    }
}

void stepDyingObjectAction(s32 objectSlot)
{
    ObjectController *p = &objectControllers[objectSlot];
    SceneObject *o = sceneObjectSlots[objectSlot];
    if (p->actionPhase == 0) {
        s32 k = primaryObjectBindings[objectSlot].flightParams->flightMode;
        if (k == 1 || k == 3) {
            p->requestedSteeringId = 0x2B;
#ifdef REGION_INTERNATIONAL
        } else if (o->objectTypeId == 20 || o->objectTypeId == 21) {
#else
        } else if (o->objectTypeId == 0x1A) {
#endif
            p->requestedSteeringId = 0x2A;
#ifdef REGION_INTERNATIONAL
        } else if (o->objectTypeId == 62) {
#else
        } else if (o->objectTypeId == 0x2C) {
#endif
            p->requestedSteeringId = 0x28;
        } else {
            p->requestedSteeringId = rand() % 3 + 0x28;
        }
        p->actionPhase = 1;
    }
    p->speedMode = 9;
}

void stepSpiralDescentAction(s32 objectSlot)
{
    ObjectController *p = &objectControllers[objectSlot];
    if (p->actionPhase == 0) {
        p->actionPhase = 1;
        p->requestedSteeringId = 0x19;
    }
    p->speedMode = 9;
}

void stepVerticalClimbAction(s32 objectSlot)
{
    ObjectController *p = &objectControllers[objectSlot];
    SceneObject *o = sceneObjectSlots[objectSlot];
    if (p->actionPhase == 0) {
        p->actionPhase = 1;
        o->position.vy -= 0x1000000;
        p->requestedSteeringId = 0x1A;
    }
    p->speedMode = 9;
}

s32 stepSpawnAndClimbAction(s32 objectSlot)
{
    ObjectController *p = &objectControllers[objectSlot];
    SceneObject *o = sceneObjectSlots[objectSlot];
    if (p->actionPhase == 0) {
        s32 k = 0;
        s32 n = findLastColorZeroSlot();
        if (n != -1 && sceneObjectSlots[n]->position.vx < 0) {
            k = 3;
        }
        k += rand() % 3;
        o->position.vx = actorSpawnX[k];
        o->position.vz = actorSpawnZ[k];
        o->rotation.vx = 0x1000;
        o->rotation.vy = 0x2000;
        o->rotation.vz = 0;
        p->actionPhase = 1;
    }
    if (p->actionPhase == 1) {
        p->speedMode = 9;
        p->requestedSteeringId = 0x1A;
        if (o->position.vy < -0x1400000) {
            p->actionPhase = 2;
        }
    }
    if (p->actionPhase == 2) {
        p->speedMode = 0;
        p->requestedSteeringId = 0;
        if (o->position.vz < -0x20000000) {
            p->actionPhase = 3;
            p->steeringGoal.position.vx = o->position.vx;
            p->steeringGoal.position.vy = -0x19000000;
            p->steeringGoal.position.vz = -0x39000000;
        }
    }
    if (p->actionPhase == 3) {
        p->speedMode = 0;
        p->requestedSteeringId = 5;
        if (o->position.vy < -0x19000000) {
            p->actionPhase = 4;
            runMissionScript(missionScriptState->eventScripts[0]);
        }
    }
}

void stepHeadingOscillation(s32 objectSlot)
{
    ObjectController *p = &objectControllers[objectSlot];
    SceneObject *o = sceneObjectSlots[objectSlot];
    SceneObject *t = sceneObjectSlots[p->actionTargetSlot];

    if (p->actionPhase == 0) {
        p->actionPhase = 1;
        p->requestedSteeringId = 4;
        p->speedMode = 0;
    }
    if (p->actionPhase == 1) {
        p->steeringGoal.position = t->position;
        if (p->goalDistance > 0x2000) {
            s32 s = angleSinTable[((u32)stageScene->sceneTicks << 7) & 0x3FFF];
            s32 x, z;

            x = (angleSinTable[o->rotation.vy & 0x3FFF] * s) >> 14;
            o->position.vx += x;
            z = (angleSinTable[(o->rotation.vy & 0x3FFF) + 0x1000] * s) >> 14;
            o->position.vz += z;
        }
        if (p->goalDistance < 0x200) {
            runMissionScript(missionScriptState->eventScripts[0]);
        }
    }
}

void stepDelayedPoseAction(s32 objectSlot)
{
    ObjectController *p = &objectControllers[objectSlot];
    if (p->actionPhase == 0) {
        p->requestedSteeringId = 0x1B;
        p->speedMode = 9;
        p->actionPhase = 1;
    }
}

void stepLevelAndHoldAction(s32 objectSlot)
{
    ObjectController *p = &objectControllers[objectSlot];
    if (p->actionPhase == 0) {
        p->pendingTurn.vx = 0;
        p->pendingTurn.vy = 0;
        p->pendingTurn.vz = 0;
        p->actionPhase = 1;
    }
    p->speedMode = 8;
    p->requestedSteeringId = 0;
}

void stepDelayedPitchUpAction(s32 objectSlot)
{
    ObjectController *p = &objectControllers[objectSlot];
    s32 v = p->actionPhase;
    if (v == 0) {
        s32 m = CURRENT_MISSION;
        p->requestedSteeringId = 0x32;
        if (m == 7) {
            p->actionCounter = 0x96;
        } else if (m == 0x1F) {
            p->actionCounter = 0x168;
        } else if (m == 0x29) {
            if (objectSlot == 2) {
                p->actionCounter = 0xF0;
            } else {
                p->actionCounter = 0x1A4;
            }
        } else if (m == 0x32) {
            p->actionCounter = 0xD2;
        } else {
            p->actionCounter = 0x28;
        }
        p->actionPhase = 1;
    } else if (v == 1) {
        if (p->actionCounter == 0) {
            p->actionPhase = 2;
        }
    } else if (v == 2) {
        p->requestedSteeringId = 0x34;
        p->steeringGoal.position.vy = 0;
        p->steeringGoal.position.vx = 0;
        if (CURRENT_MISSION == 0x1F) {
            p->steeringGoal.position.vz = 0x200000;
        } else {
            p->steeringGoal.position.vz = 0x800000;
        }
        p->actionPhase = 3;
    } else if (p->flags & 0x400000) {
        p->requestedActionId = 0xFF;
        primaryObjectBindings[objectSlot].stepIndex = -1;
    }
    p->speedMode = 9;
    if (p->actionCounter > 0) {
        p->actionCounter--;
    }
}

void stepHudCueRollAndPitchAction(s32 objectSlot)
{
    ObjectController *p = &objectControllers[objectSlot];
    s32 v = p->actionPhase;
    if (v == 0) {
        p->requestedSteeringId = 0;
        if (stageScene->sceneState & 0x800) {
            p->actionCounter++;
        }
        if (p->actionCounter > 0x96) {
            p->actionPhase = 1;
        }
    } else if (v == 1) {
        p->requestedSteeringId = 0xC;
        p->steeringGoal.rotation.vz = 0x800;
        p->steeringGoal.rotation.vx = 0x400;
        p->steeringGoal.rotation.vy = 0;
        p->actionPhase = 2;
    } else if (v == 2) {
        if (p->flags & 0x400000) {
            p->actionPhase = 3;
        }
    } else if (v == 3) {
        p->requestedSteeringId = 0;
    }
    if (stageScene->sceneState & 0x800) {
        ObjectSlotState *e = objectSlotState[objectSlot];
        if (e->playerDistance <= 0x1000 || (e->trackingFlags & 2)) {
            if (!(missionPhaseState->guidanceCounter & 0xF)) {
                if (CURRENT_MISSION == 7) {
                    startHudCueMessage(7);
                } else if (CURRENT_MISSION == 0x2C) {
                    startHudCueMessage(8);
                } else {
                    startHudCueMessage(6);
                }
            }
            missionPhaseState->guidanceCounterUp = 1;
            missionPhaseState->guidanceCounter++;
        } else {
            missionPhaseState->guidanceCounterUp = 0;
            missionPhaseState->guidanceCounter--;
        }
    }
    if ((stageScene->sceneState & 0x2000) && missionPhaseState->mode7Result == 1 && !(*(s32 *)&stageScene->sceneTicks & 0xF)) {
        if (CURRENT_MISSION == 7) {
            startHudCueMessage(0xF);
        } else if (CURRENT_MISSION == 0x2C) {
            startHudCueMessage(0x10);
        } else {
            startHudCueMessage(0xE);
        }
    }
    p->speedMode = 8;
}

void stepNegativeRollAndPitchAction(s32 objectSlot)
{
    ObjectController *p = &objectControllers[objectSlot];
    s32 v = p->actionPhase;
    if (v == 0) {
        p->requestedSteeringId = 0;
        p->actionPhase = 1;
    } else if (v == 1) {
        p->requestedSteeringId = 0xC;
        p->steeringGoal.rotation.vz = -0x800;
        p->steeringGoal.rotation.vx = 0x800;
        p->steeringGoal.rotation.vy = 0;
        p->actionPhase = 2;
    } else if (v == 2) {
        if (p->flags & 0x400000) {
            p->actionPhase = 3;
        }
    } else if (v == 3) {
        p->requestedSteeringId = 0;
    }
    p->speedMode = 8;
}

void clampObjectGoal(s32 objectSlot, VECTOR *goal)
{
    s32 v;
    clampObjectGoalY(objectSlot, goal);
    v = missionParameters->minX + 0x4000000;
    if (goal->vx < v) {
        goal->vx = v;
    }
    v = missionParameters->maxX - 0x4000000;
    if (v < goal->vx) {
        goal->vx = v;
    }
    v = missionParameters->minZ + 0x4000000;
    if (goal->vz < v) {
        goal->vz = v;
    }
    v = missionParameters->maxZ - 0x4000000;
    if (v < goal->vz) {
        goal->vz = v;
    }
}

void clampObjectGoalY(s32 objectSlot, VECTOR *goal)
{
    s32 v;
    v = primaryObjectBindings[objectSlot].behaviorParams->floorY;
    if (v < goal->vy) {
        goal->vy = v;
    }
    v = primaryObjectBindings[objectSlot].behaviorParams->ceilingY;
    if (goal->vy < v) {
        goal->vy = v;
    }
}

void resetActionAndSteeringRequests(s32 objectSlot)
{
    ObjectController *p = &objectControllers[objectSlot];
    p->requestedActionId = 0;
    p->requestedSteeringId = 0;
}

s32 updateDefaultPursuitTask(s32 objectSlot)
{
    ObjectController *p = &objectControllers[objectSlot];
    s32 k = p->pursuitTargetSlot;
    if (k == 0xFF) {
        p->requestedActionId = 0;
        p->actionTargetSlot = k;
        p->actionVector = p->stepTargetPoint;
        if (p->flags & 0x2000000) {
            return 1;
        }
        p->pursuitTargetSlot = chooseObjectParent(objectSlot);
        if (p->pursuitTargetSlot == k) {
            return 1;
        }
        p->requestedActionId = 1;
        p->actionVector.vz = 0;
        p->actionVector.vy = 0;
        p->actionVector.vx = 0;
        p->actionTargetSlot = p->pursuitTargetSlot;
        return 1;
    }
    if (p->currentActionId == 0) {
        return 1;
    }
    if (p->currentActionId == 1) {
        if (!(p->flags & 0x1000000)) {
            if (p->targetDistance < primaryObjectBindings[objectSlot].launcherParams->rangeLimit) {
                p->requestedActionId = 4;
            }
            return 1;
        }
    } else if (p->currentActionId == 4) {
        if (!(p->flags & 0x1000000)) {
            if (primaryObjectBindings[objectSlot].launcherParams->rangeLimit < p->targetDistance) {
                p->requestedActionId = 1;
            }
            return 1;
        }
    }
    p->pursuitTargetSlot = detachObjectLink(objectSlot);
    p->requestedActionId = 0;
    p->actionTargetSlot = 0xFF;
    p->actionVector = p->stepTargetPoint;
    return 1;
}

s32 updateSlotPursuitTask(s32 objectSlot)
{
    ObjectController *p = &objectControllers[objectSlot];
    s32 t = p->stepTargetSlot;
    s32 k;
    s32 j;
    if (sceneObjectSlots[t]->hitPoints <= 0) {
        p->taskId = 0xFF;
        return 0;
    }
    if (p->taskId == 4 && p->currentActionId == 2 && (p->flags & 0x2000000) && p->actionTargetSlot == t) {
        return 1;
    }
    if (!(p->flags & 0x1000000)) {
        k = p->pursuitTargetSlot;
        if (k == 0xFF) {
            if (p->taskId == 2) {
                p->pursuitTargetSlot = attachObjectLink(objectSlot, p->stepTargetSlot);
            }
            j = p->pursuitTargetSlot;
            if (j == k) {
                p->pursuitTargetSlot = chooseObjectParent(objectSlot);
                if (p->pursuitTargetSlot == j) {
                    requestTargetOffsetAction(objectSlot);
                    return 1;
                }
            }
            p->requestedActionId = 1;
            p->actionVector.vx = 0;
            p->actionVector.vy = 0;
            p->actionVector.vz = 0;
            p->actionTargetSlot = p->pursuitTargetSlot;
            return 1;
        }
        if (p->currentActionId == 1) {
            if (p->targetDistance < primaryObjectBindings[objectSlot].launcherParams->rangeLimit) {
                p->requestedActionId = 4;
            }
            return 1;
        }
        if (p->currentActionId == 4) {
            if (primaryObjectBindings[objectSlot].launcherParams->rangeLimit < p->targetDistance) {
                p->requestedActionId = 1;
            }
            return 1;
        }
        if (p->currentActionId == 2) {
            return 1;
        }
    }
    p->pursuitTargetSlot = detachObjectLink(objectSlot);
    requestTargetOffsetAction(objectSlot);
    return 1;
}

void requestTargetOffsetAction(s32 objectSlot)
{
    ObjectController *p = &objectControllers[objectSlot];
    p->actionTargetSlot = p->stepTargetSlot;
    if (p->requestedActionId != 2) {
        s32 k = p->taskId;
        p->requestedActionId = 2;
        if (k == 2) {
            p->actionVector.vx = 0;
            p->actionVector.vy = ((rand() & 0x1FF) - 0x100) << 7;
            p->actionVector.vz = 0x1000000;
        } else if (k == 4) {
            s32 y, z;
            p->actionVector.vx = angleSinTable[((objectSlot & 0xF) << 10) & 0x3FFF] << 7;
            y = (rand() & 0x1FF) - 0x100;
            z = angleSinTable[(((objectSlot & 0xF) << 10) & 0x3FFF) + 0x1000];
            p->actionVector.vy = y << 7;
            p->actionVector.vz = z << 7;
        }
    }
}

s32 updateFixedTargetPursuitTask(s32 objectSlot)
{
    ObjectController *p = &objectControllers[objectSlot];
    s32 t = p->stepTargetSlot;
    s32 n;
    if (sceneObjectSlots[t]->hitPoints <= 0) {
        p->taskId = 0xFF;
        return 0;
    }
    p->actionTargetSlot = t;
    p->pursuitTargetSlot = p->stepTargetSlot;
    objectSlotFlags[objectSlot] |= 0x10000;
    n = p->taskCounter;
    if (n == 0) {
        p->requestedActionId = 1;
        p->actionVector.vx = 0;
        p->actionVector.vy = 0;
        p->actionTargetSlot = p->stepTargetSlot;
        if (p->taskPhase == 0) {
            p->taskPhase = 1;
            p->actionVector.vz = *(s32 *)&stageScene->sceneTicks << 13;
        } else {
            p->taskPhase = 0;
            p->actionVector.vz = (*(s32 *)&stageScene->sceneTicks * 2 - 20000) << 12;
        }
        p->taskCounter++;
        return 1;
    }
    if (n == primaryObjectBindings[objectSlot].behaviorParams->pursuitCounterLimit) {
        p->requestedActionId = 0;
        p->actionVector = sceneObjectSlots[0]->position;
        p->taskCounter++;
        return 1;
    }
    if (p->currentActionId == 1) {
        if (p->targetDistance < primaryObjectBindings[objectSlot].launcherParams->rangeLimit) {
            p->requestedActionId = 4;
        }
        p->taskCounter++;
        return 1;
    }
    if (p->currentActionId == 4) {
        if (primaryObjectBindings[objectSlot].launcherParams->rangeLimit < p->targetDistance) {
            p->requestedActionId = 1;
        }
        p->taskCounter++;
        return 1;
    }
    if (p->currentActionId == 0) {
        return 1;
    }
    p->requestedActionId = 1;
    p->actionVector.vx = 0;
    p->actionVector.vy = 0;
    p->actionTargetSlot = p->stepTargetSlot;
    if (p->taskPhase == 0) {
        p->taskPhase = 1;
        p->actionVector.vz = *(s32 *)&stageScene->sceneTicks << 13;
    } else {
        p->taskPhase = 0;
        p->actionVector.vz = (*(s32 *)&stageScene->sceneTicks * 2 - 20000) << 12;
    }
    p->taskCounter = 0;
    return 1;
}

s32 updateScriptedSteeringTask(s32 slotOrFlags)
{
    ObjectController *p = &objectControllers[slotOrFlags];
    SteeringStep *tbl = objectSteps[primaryObjectBindings[slotOrFlags].activeStep->tableIndex];
    SteeringStep *e;
    SceneObject *o;
    SceneObject *pl;
    if (p->taskPhase == 0) {
        p->taskCounter = 0;
        p->taskPhase = 1;
        loadObjectSteeringStep(p, &tbl[p->taskCounter]);
        return 1;
    }
    o = sceneObjectSlots[slotOrFlags];
    pl = sceneObjectSlots[0];
    if (o->objectTypeId == STEERING_OBJECT && pl->hitPoints < 0) {
        p->requestedSteeringId = 0x32;
        p->speedMode = 9;
        return 0;
    }
    slotOrFlags = p->flags; /* FAKE(var): the flags share the parameter's variable; a local of their own swaps two registers */
    e = &tbl[p->taskCounter];
    if (!(slotOrFlags & 0x400000)) {
        switch (e->advanceCondition) {
        case 1:
            if (p->goalDistance < e->advanceThreshold) {
                p->flags = slotOrFlags | 0x400000;
            }
            break;
        case 2:
            if (p->steeringTicks >= e->advanceThreshold) {
                p->flags = slotOrFlags | 0x400000;
            }
            break;
        }
        if (!(p->flags & 0x400000)) {
            goto end; /* FAKE(goto): skips the advance when the step has not ended; an if around the advance re-tests the flag */
        }
    }
    p->taskCounter++;
    loadObjectSteeringStep(p, &tbl[p->taskCounter]);
    if (p->requestedSteeringId == 0xFF) {
        p->taskId = p->requestedSteeringId;
        return 0;
    }
    p->flags &= ~0x400000;
end:
    p->requestedActionId = 0xD;
    return 1;
}

s32 loadObjectSteeringStep(ObjectController *controller, SteeringStep *steeringStep)
{
    controller->requestedSteeringId = steeringStep->steeringId;
    controller->steeringGoal = steeringStep->steeringGoal;
    if (controller->requestedSteeringId == 0x32 || controller->requestedSteeringId == 0x33) {
        controller->speedMode = 9;
    } else {
        controller->speedMode = 0;
    }
}

s32 updateScriptedPathTask(s32 objectSlot)
{
    VECTOR v;
    ObjectController *p = &objectControllers[objectSlot];
    SceneObject *o = sceneObjectSlots[objectSlot];
    ObjectPathPoint *tbl;
    ObjectPathPoint *a;
    ObjectPathPoint *b;
    s32 n;
    s32 f;
    s32 dx;
    s32 dy;
    s32 dz;
    if (CURRENT_MISSION == 3) {
        o->modelFlags |= 8;
    }
    tbl = objectPaths[primaryObjectBindings[objectSlot].activeStep->tableIndex];
    n = p->taskCounter / 8;
    f = p->taskCounter % 8;
    a = &tbl[n];
    b = &tbl[n + 1];
    if (b->positionX == -1) {
        p->taskId = 0xFF;
        return 0;
    }
    v = o->position; /* never read again */
    o->velocity.vx = (b->positionX - a->positionX) * f / 8 + a->positionX - o->position.vx;
    o->velocity.vy = (b->positionY - a->positionY) * f / 8 + a->positionY - o->position.vy;
    o->velocity.vz = (b->positionZ - a->positionZ) * f / 8 + a->positionZ - o->position.vz;
    dx = b->rotationX - a->rotationX;
    dy = b->rotationY - a->rotationY;
    dz = b->rotationZ - a->rotationZ;
    if ((dy & 0x3FFF) > 0x1C00 && (dy & 0x3FFF) < 0x2400) {
        if (dy > 0) {
            dy -= 0x2000;
        } else {
            dy += 0x2000;
        }
        dx = 0x2000 - b->rotationX - a->rotationX;
        dz = b->rotationZ + a->rotationZ - 0x2000;
    }
    if (dx >= 0x2000) {
        dx -= 0x4000;
    }
    if (dx < -0x2000) {
        dx += 0x4000;
    }
    if (dy >= 0x2000) {
        dy -= 0x4000;
    }
    if (dy < -0x2000) {
        dy += 0x4000;
    }
    if (dz >= 0x2000) {
        dz -= 0x4000;
    }
    if (dz < -0x2000) {
        dz += 0x4000;
    }
    o->rotation.vx = a->rotationX + dx * f / 8;
    o->rotation.vy = a->rotationY + dy * f / 8;
    o->rotation.vz = a->rotationZ + dz * f / 8;
    p->requestedActionId = 0xD;
    p->requestedSteeringId = 8;
    p->speedMode = 9;
    p->taskCounter++;
    return 1;
}

s32 selectProfileAndStageAction(s32 objectSlot)
{
    ObjectController *p = &objectControllers[objectSlot];
    s32 k = primaryObjectBindings[objectSlot].flightParams->flightMode;
    if (k == 7) {
        p->requestedActionId = 0xE;
    } else if (k == 8) {
        p->requestedActionId = 0xF;
    } else if (k == 6) {
        if (CURRENT_MISSION == 0x1C) {
            p->requestedActionId = 0x10;
            p->actionTargetSlot = p->stepTargetSlot;
        } else if (CURRENT_MISSION == 0x24) {
            p->requestedActionId = 0x11;
            p->actionTargetSlot = p->stepTargetSlot;
        }
    } else if (CURRENT_MISSION == 6 || CURRENT_MISSION == 0x37) {
        p->requestedActionId = 0x12;
        p->actionTargetSlot = p->stepTargetSlot;
    }
}

s32 finishTaskOnActionEnd(s32 objectSlot)
{
    ObjectController *p = &objectControllers[objectSlot];
    s32 v = p->requestedActionId;
    if (v == 0xFF) {
        p->taskId = v;
        return 0;
    }
#ifdef REGION_INTERNATIONAL
    return 1;
#endif
}

void updateSecondaryObjectBehavior(void)
{
    s32 i;
    for (i = 0; i < 0x20; i++) {
        if ((~extendedSceneObjects[i]->flags & 0xC000) == 0) {
            updateSecondaryObjectSlot(i);
        }
    }
    if (CURRENT_MISSION != 0x29) {
        updateNearestSecondaryVoice();
    }
}

void refreshSecondaryUpdateFlags(void)
{
    s32 i;
    for (i = 0; i < 0x20; i++) {
        s32 j = i + 0x20;
        SceneObject *o = extendedSceneObjects[i];
        o->flags &= ~0x8000;
        if ((~o->flags & 0x4000) == 0) {
            s32 f = objectSlotFlags[j];
            if (f & 1) {
                if (f & 0x10) {
                    o->flags |= 0x8000;
                } else if (objectSlotState[j]->trackingFlags & 0x80) {
                    o->flags |= 0x8000;
                } else if (sceneObjectSlots[j]->hitPoints <= 0) {
                    o->flags |= 0x8000;
                }
            } else if (f & 2) {
                o->flags |= 0x8000;
            }
        }
    }
}

void applySecondaryObjectMotion(void)
{
    s32 i;
    s32 m;
    for (i = 0; i < 0x20; i++) {
        SceneObject *o = extendedSceneObjects[i];
        if ((~o->flags & 0xC000) == 0 && !(objectSlotFlags[i + 0x20] & 0x400000)) {
            if (o->motionAndHitFlags & 0x80000000) {
                o->position.vx += o->velocity.vx;
                o->position.vy += o->velocity.vy;
                o->position.vz += o->velocity.vz;
            }
            o->motionAndHitFlags &= 0xFF000000;
        }
    }
    m = CURRENT_MISSION;
    if (m == 8) {
        for (i = 0; i < 0x20; i++) {
            SceneObject *o = extendedSceneObjects[i];
            if ((~o->flags & 0x4000) == 0 && (~objectSlotFlags[i + 0x20] & 1) == 0 && objectSlotState[i + 0x20]->playerDistance <= 0x3000 && o->objectTypeId == SECONDARY_OBJECT_A) {
                emitPositionEffect(&o->position, gameDisplayState->frameCounter + i * 8, 0);
            }
        }
    }
    if (m == 0x30) {
        for (i = 0; i < 0x20; i++) {
            SceneObject *o = extendedSceneObjects[i];
            if ((~o->flags & 0x4000) == 0 && (~objectSlotFlags[i + 0x20] & 1) == 0 && objectSlotState[i + 0x20]->playerDistance <= 0x3000 && o->objectTypeId == SECONDARY_OBJECT_B) {
                emitPositionEffect(&o->position, gameDisplayState->frameCounter + i * 8, 1);
            }
        }
    }
}
