#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/libpress.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "psyq/stdio.h"

/* Sized declarations for the controller unit's small-data references. */
s32 waypointEventFlags;
unsigned char secondarySourceVoice;
unsigned char nearestSecondarySlot;
int nearestSecondaryDistance;
/* The targets are small-data objects: at -G8 they must be reachable with a
   single $gp-relative instruction, so they need sized declarations (a plain
   `extern` declaration is not placed in small data by this compiler). */
short formationCounters[3];
short selectedFormation;
ObjectController *objectControllers;
PrimaryObjectBinding *primaryObjectBindings;
SecondaryObjectBinding *secondaryObjectBindings;
s32 missionActorGroupIndex;
extern u8 actorEventCodes[];
extern s32 actorSpawnX[];
extern s32 actorSpawnZ[];
extern Unk8002E8DC sourceAudio;
u8 secondaryObjectCount;
extern VECTOR particleZeroVelocity;
extern unsigned char actorPairStarts[];
extern unsigned char actorTripleStarts[];

PrimaryObjectDef *primaryObjectDefs;
/* The three words at +0xC of a objectControllers record, which the shared struct leaves as padding. */
typedef struct { char pad0[0xC]; s32 fC; s32 f10; s32 forwardAcceleration; } Unk800BCEC0_C;

void prepareMissionGuidanceActors(void)
{
    MissionActorGroup *r = &missionActorGroups[missionActorGroupIndex];
    Unk800BCE4C *o;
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
        ((Unk800BCEC0_C *)q)->fC = 0;
        ((Unk800BCEC0_C *)q)->f10 = 0;
        ((Unk800BCEC0_C *)q)->forwardAcceleration = 0;
        q->pendingTurn.vx = 0;
        q->pendingTurn.vy = 0;
        q->pendingTurn.vz = 0;
        switch (r->mode) {
        case 2:
        case 3: {
            Unk800BCE4C *a = sceneObjectSlots[id];
            Unk800BCE4C *pl = sceneObjectSlots[0];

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
            Unk800BCE4C *a = sceneObjectSlots[id];
            Unk800BCE4C *pl = sceneObjectSlots[0];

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

void enablePrimaryObjectModel(s32 arg0)
{
    sceneObjectSlots[arg0]->flags |= 0x10000;
}

void activatePrimaryObject(s32 arg0)
{
    Unk800BCE4C *o = sceneObjectSlots[arg0];
    PrimaryObjectDef *q = primaryObjectBindings[arg0].definition;
    ObjectKindProfile *c = primaryObjectBindings[arg0].kindParams;
    s32 *f = &objectSlotFlags[arg0];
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
    configureTargetMarker(arg0, c);
    configureRadarBlip(arg0, c);
    if (c->collisionMode == 1) {
        o->flags |= 0x800;
    } else if (c->collisionMode == 2) {
        o->flags |= 0x1000;
    }
    if (c->weaponHitRadiusBase != -1) {
        o->f4A = c->weaponHitRadiusBase;
        o->flags |= 0x200;
    } else {
        o->f4A = 0;
    }
    if (c->playerContactRadiusBase != -1) {
        o->f4C = c->playerContactRadiusBase;
        o->flags |= 0x400;
    } else {
        o->f4C = 0;
    }
}

void initSecondaryObjectSlots(void)
{
    s32 i;
    Unk800BCE4C *o;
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
        o->f58 = 0;
        o->f59 = 0;
        o->f5A = 0;
        o->f5B = 0xFF;
        o->f5C = 0;
        o->f60 = 0;
        o->f64 = 0;
        o->f68 = 1;
    }
}

void applySecondaryObjectEvents(void)
{
    s32 i;
    u8 v = actorEventCodes[stageScene->sceneArgument];
    s32 m = v;
    s32 h = v & 0xF0;
    for (i = 0; i < 0x20; i++) {
        Unk800BCE4C *o = sceneObjectSlots[i + 0x20];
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
        Unk800BCE4C *o = sceneObjectSlots[i + 0x20];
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

void enableSecondaryObjectModel(s32 arg0)
{
    SecondaryObjectDef *q = secondaryObjectBindings[arg0].definition;
    Unk800BCE4C *p = sceneObjectSlots[arg0 + 0x20];
    if (q->modelIndex != 0xFF) {
        p->flags |= 0x10000;
    }
}

void activateSecondaryObject(s32 arg0)
{
    s32 *f = &objectSlotFlags[arg0 + 0x20];
    Unk800BCE4C *o = sceneObjectSlots[arg0 + 0x20];
    SecondaryObjectDef *q = secondaryObjectBindings[arg0].definition;
    ObjectKindProfile *c = secondaryObjectBindings[arg0].kindParams;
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
    configureTargetMarker(arg0 + 0x20, c);
    configureRadarBlip(arg0 + 0x20, c);
    if (c->collisionMode == 1) {
        o->flags |= 0x800;
    } else if (c->collisionMode == 2) {
        o->flags |= 0x1000;
    }
    if (c->weaponHitRadiusBase != -1) {
        o->f4A = c->weaponHitRadiusBase;
        o->flags |= 0x200;
    } else {
        o->f4A = 0;
    }
    if (c->playerContactRadiusBase != -1) {
        o->f4C = c->playerContactRadiusBase;
        o->flags |= 0x400;
    } else {
        o->f4C = 0;
    }
}

s32 configureTargetMarker(s32 arg0, ObjectKindProfile *arg1)
{
    TargetMarkerSlot *q = targetMarkerSlots[arg0];
    Unk800BCE4C *o;
    if (q == 0) {
        return -1;
    }
    o = sceneObjectSlots[arg0];
    if (arg1->markerEnabled == 0) {
        q->markerStyleFlags = 0;
    } else if ((~arg1->targetingFlags & 2) == 0) {
        if (arg1->radarStyle == 0) {
            q->markerStyleFlags = 1;
        } else if (arg1->radarStyle == 1) {
            q->markerStyleFlags = 2;
        }
    } else {
        q->markerStyleFlags = 3;
    }
    if (arg1->useRadarLockBrightness == 1) {
        q->markerStyleFlags |= 0x80;
    }
    q->smallLabelIndex = arg1->panelCueSelector;
    q->labelIndex = o->objectTypeId;
    if (objectSlotFlags[arg0] & 0x100) {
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
s32 configureRadarBlip(s32 arg0, ObjectKindProfile *arg1)
{
    RadarBlip *p = &radarBlips[arg0];
    if (arg1->useRadarLockBrightness == 1) {
        p->flags |= 0x10;
    }
    if (arg1->radarStyle == 0) {
        p->style = 0;
    } else if (arg1->radarStyle == 1) {
        p->style = 1;
    }
    if (objectSlotFlags[arg0] & 0x100) {
        p->color = 1;
    } else if (sceneObjectSlots[arg0]->flags & 0x40) {
        p->color = 2;
    } else if (sceneObjectSlots[arg0]->flags & 0x100) {
        p->color = 3;
    } else {
        p->color = 0;
    }
}

void stepPredictedTargetAction(s32 arg0)
{
    ObjectController *p = &objectControllers[arg0];
    Unk800BCE4C *o = sceneObjectSlots[p->actionTargetSlot];
    if (p->actionPhase == 0) {
        p->actionPhase = 1;
    }
    p->steeringGoal.position.vx = o->position.vx + o->velocity.vx;
    p->steeringGoal.position.vy = o->position.vy + o->velocity.vy;
    p->steeringGoal.position.vz = o->position.vz + o->velocity.vz;
    p->steeringGoal.rotation = o->rotation;
    clampObjectGoal(arg0, &p->steeringGoal.position);
    p->requestedSteeringId = 4;
    p->speedMode = 4;
}

void stepTargetOffsetAction(s32 arg0)
{
    ObjectController *p = &objectControllers[arg0];
    Unk800BCE4C *o = sceneObjectSlots[arg0];
    Unk800BCE4C *t = sceneObjectSlots[p->actionTargetSlot];
    if (p->actionPhase == 0) {
        p->actionPhase = 1;
    }
    transformLocalPoint((ObjectPose *)&t->position, &p->actionVector, &p->steeringGoal.position);
    clampObjectGoal(arg0, &p->steeringGoal.position);
    if (p->goalDistance < 0x2000) {
        objectSlotFlags[arg0] |= 0x20;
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

void stepFormationOffsetAction(s32 arg0)
{
    ObjectController *p = &objectControllers[arg0];
    Unk800BCE4C *o = sceneObjectSlots[p->actionTargetSlot];
    if (p->actionPhase == 0) {
        p->actionPhase = 1;
    }
    transformLocalPoint((ObjectPose *)&o->position, &p->actionVector, &p->steeringGoal.position);
    clampObjectGoal(arg0, &p->steeringGoal.position);
    if (p->goalDistance < 0x2000) {
        p->requestedSteeringId = 7;
    } else {
        p->requestedSteeringId = 4;
    }
    p->speedMode = 5;
}

void stepDirectTargetAction(s32 arg0)
{
    ObjectController *p = &objectControllers[arg0];
    Unk800BCE4C *o = sceneObjectSlots[p->actionTargetSlot];
    if (p->actionPhase == 0) {
        p->actionPhase = 1;
    }
    p->steeringGoal.position = o->position;
    clampObjectGoal(arg0, &p->steeringGoal.position);
    p->requestedSteeringId = 4;
    p->speedMode = 6;
}

/* As with stepVerticalLimitAction, the caller must ignore the result. */
s32 stepPlayerFollowAction(s32 arg0)
{
    ObjectController *p = &objectControllers[arg0];
    Unk800BCE4C *o = sceneObjectSlots[arg0];
    Unk800BCE4C *lead = sceneObjectSlots[0];
    PrimaryBehaviorProfile *k = primaryObjectBindings[arg0].behaviorParams;
    PrimaryFlightProfile *r = primaryObjectBindings[arg0].flightParams;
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
        clampObjectGoal(arg0, &p->steeringGoal.position);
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

void stepPointAction(s32 arg0)
{
    ObjectController *p = &objectControllers[arg0];
    if (p->actionPhase == 0) {
        p->actionPhase = 1;
        p->steeringGoal.position = p->actionVector;
        clampObjectGoal(arg0, &p->steeringGoal.position);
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
typedef struct { char pad0[8]; u8 projectileSlotByTarget[0x40]; } Unk800BD080_8;

#ifdef REGION_INTERNATIONAL
INCLUDE_ASM(RESIDENT_ASM "/game_8004DC38", stepThreatResponseAction);
#else
s32 stepThreatResponseAction(s32 arg0)
{
    PrimaryBehaviorProfile *w = primaryObjectBindings[arg0].behaviorParams;
    PrimaryFlightProfile *k = primaryObjectBindings[arg0].flightParams;
    Unk800BCE4C *o = sceneObjectSlots[arg0];
    ObjectController *p = &objectControllers[arg0];
    Unk800BD080_C8 *m = &particlePools->weaponProjectiles[((Unk800BD080_8 *)particlePools)->projectileSlotByTarget[arg0]];
    s32 lvl;
    s16 ang;

    if (p->actionPhase == 0) {
        if (k->flightMode != 0 && k->flightMode != 5 && k->flightMode != 2 && k->flightMode != 1) {
            p->requestedActionId = 0xFF;
        }
        p->actionPhase = 1;
        p->actionCounter = w->threatResponseTicks + (w->baseThreatDelayTicks - (w->responseScale - 0x16));
        if (~objectSlotFlags[arg0] & 0x800000) {
            s32 fl = particlePools->weaponProjectiles[((Unk800BD080_8 *)particlePools)->projectileSlotByTarget[arg0]].sourceFlags;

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
            if (gameDisplayState->missionSlot == 0x20 || gameDisplayState->missionSlot == 0x2F || gameDisplayState->missionSlot == 0x35) {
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
}
#endif

s32 stepVerticalLimitAction(s32 arg0)
{
    ObjectController *p = &objectControllers[arg0];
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

void stepMissionBoundaryAction(s32 arg0)
{
    ObjectController *p = &objectControllers[arg0];
    if (p->actionPhase == 0) {
        p->actionPhase = 1;
        p->requestedSteeringId = 0x1F;
        return;
    }
    if (p->flags & 0x400000) {
        p->requestedActionId = 0xFF;
    }
}

void stepDyingObjectAction(s32 arg0)
{
    ObjectController *p = &objectControllers[arg0];
    Unk800BCE4C *o = sceneObjectSlots[arg0];
    if (p->actionPhase == 0) {
        s32 k = primaryObjectBindings[arg0].flightParams->flightMode;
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

void stepSpiralDescentAction(s32 arg0)
{
    ObjectController *p = &objectControllers[arg0];
    if (p->actionPhase == 0) {
        p->actionPhase = 1;
        p->requestedSteeringId = 0x19;
    }
    p->speedMode = 9;
}

void stepVerticalClimbAction(s32 arg0)
{
    ObjectController *p = &objectControllers[arg0];
    Unk800BCE4C *o = sceneObjectSlots[arg0];
    if (p->actionPhase == 0) {
        p->actionPhase = 1;
        o->position.vy -= 0x1000000;
        p->requestedSteeringId = 0x1A;
    }
    p->speedMode = 9;
}

s32 stepSpawnAndClimbAction(s32 arg0)
{
    ObjectController *p = &objectControllers[arg0];
    Unk800BCE4C *o = sceneObjectSlots[arg0];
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

void stepHeadingOscillation(s32 arg0)
{
    ObjectController *p = &objectControllers[arg0];
    Unk800BCE4C *o = sceneObjectSlots[arg0];
    Unk800BCE4C *t = sceneObjectSlots[p->actionTargetSlot];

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

void stepDelayedPoseAction(s32 arg0)
{
    ObjectController *p = &objectControllers[arg0];
    if (p->actionPhase == 0) {
        p->requestedSteeringId = 0x1B;
        p->speedMode = 9;
        p->actionPhase = 1;
    }
}

void stepLevelAndHoldAction(s32 arg0)
{
    ObjectController *p = &objectControllers[arg0];
    if (p->actionPhase == 0) {
        p->pendingTurn.vx = 0;
        p->pendingTurn.vy = 0;
        p->pendingTurn.vz = 0;
        p->actionPhase = 1;
    }
    p->speedMode = 8;
    p->requestedSteeringId = 0;
}

void stepDelayedPitchUpAction(s32 arg0)
{
    ObjectController *p = &objectControllers[arg0];
    s32 v = p->actionPhase;
    if (v == 0) {
        s32 m = CURRENT_MISSION;
        p->requestedSteeringId = 0x32;
        if (m == 7) {
            p->actionCounter = 0x96;
        } else if (m == 0x1F) {
            p->actionCounter = 0x168;
        } else if (m == 0x29) {
            if (arg0 == 2) {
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
        primaryObjectBindings[arg0].stepIndex = -1;
    }
    p->speedMode = 9;
    if (p->actionCounter > 0) {
        p->actionCounter--;
    }
}

void stepHudCueRollAndPitchAction(s32 arg0)
{
    ObjectController *p = &objectControllers[arg0];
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
        ObjectSlotState *e = objectSlotState[arg0];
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

void stepNegativeRollAndPitchAction(s32 arg0)
{
    ObjectController *p = &objectControllers[arg0];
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

void clampObjectGoal(s32 arg0, VECTOR *arg1)
{
    s32 v;
    clampObjectGoalY(arg0, arg1);
    v = missionParameters->minX + 0x4000000;
    if (arg1->vx < v) {
        arg1->vx = v;
    }
    v = missionParameters->maxX - 0x4000000;
    if (v < arg1->vx) {
        arg1->vx = v;
    }
    v = missionParameters->minZ + 0x4000000;
    if (arg1->vz < v) {
        arg1->vz = v;
    }
    v = missionParameters->maxZ - 0x4000000;
    if (v < arg1->vz) {
        arg1->vz = v;
    }
}

void clampObjectGoalY(s32 arg0, VECTOR *arg1)
{
    s32 v;
    v = primaryObjectBindings[arg0].behaviorParams->floorY;
    if (v < arg1->vy) {
        arg1->vy = v;
    }
    v = primaryObjectBindings[arg0].behaviorParams->ceilingY;
    if (arg1->vy < v) {
        arg1->vy = v;
    }
}

void resetActionAndSteeringRequests(s32 arg0)
{
    ObjectController *p = &objectControllers[arg0];
    p->requestedActionId = 0;
    p->requestedSteeringId = 0;
}

s32 updateDefaultPursuitTask(s32 arg0)
{
    ObjectController *p = &objectControllers[arg0];
    s32 k = p->pursuitTargetSlot;
    if (k == 0xFF) {
        p->requestedActionId = 0;
        p->actionTargetSlot = k;
        p->actionVector = p->stepTargetPoint;
        if (p->flags & 0x2000000) {
            return 1;
        }
        p->pursuitTargetSlot = chooseObjectParent(arg0);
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
            if (p->targetDistance < primaryObjectBindings[arg0].launcherParams->rangeLimit) {
                p->requestedActionId = 4;
            }
            return 1;
        }
    } else if (p->currentActionId == 4) {
        if (!(p->flags & 0x1000000)) {
            if (primaryObjectBindings[arg0].launcherParams->rangeLimit < p->targetDistance) {
                p->requestedActionId = 1;
            }
            return 1;
        }
    }
    p->pursuitTargetSlot = detachObjectLink(arg0);
    p->requestedActionId = 0;
    p->actionTargetSlot = 0xFF;
    p->actionVector = p->stepTargetPoint;
    return 1;
}

s32 updateSlotPursuitTask(s32 arg0)
{
    ObjectController *p = &objectControllers[arg0];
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
                p->pursuitTargetSlot = attachObjectLink(arg0, p->stepTargetSlot);
            }
            j = p->pursuitTargetSlot;
            if (j == k) {
                p->pursuitTargetSlot = chooseObjectParent(arg0);
                if (p->pursuitTargetSlot == j) {
                    requestTargetOffsetAction(arg0);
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
            if (p->targetDistance < primaryObjectBindings[arg0].launcherParams->rangeLimit) {
                p->requestedActionId = 4;
            }
            return 1;
        }
        if (p->currentActionId == 4) {
            if (primaryObjectBindings[arg0].launcherParams->rangeLimit < p->targetDistance) {
                p->requestedActionId = 1;
            }
            return 1;
        }
        if (p->currentActionId == 2) {
            return 1;
        }
    }
    p->pursuitTargetSlot = detachObjectLink(arg0);
    requestTargetOffsetAction(arg0);
    return 1;
}

void requestTargetOffsetAction(s32 arg0)
{
    ObjectController *p = &objectControllers[arg0];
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
            p->actionVector.vx = angleSinTable[((arg0 & 0xF) << 10) & 0x3FFF] << 7;
            y = (rand() & 0x1FF) - 0x100;
            z = angleSinTable[(((arg0 & 0xF) << 10) & 0x3FFF) + 0x1000];
            p->actionVector.vy = y << 7;
            p->actionVector.vz = z << 7;
        }
    }
}

s32 updateFixedTargetPursuitTask(s32 arg0)
{
    ObjectController *p = &objectControllers[arg0];
    s32 t = p->stepTargetSlot;
    s32 n;
    if (sceneObjectSlots[t]->hitPoints <= 0) {
        p->taskId = 0xFF;
        return 0;
    }
    p->actionTargetSlot = t;
    p->pursuitTargetSlot = p->stepTargetSlot;
    objectSlotFlags[arg0] |= 0x10000;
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
    if (n == primaryObjectBindings[arg0].behaviorParams->pursuitCounterLimit) {
        p->requestedActionId = 0;
        p->actionVector = sceneObjectSlots[0]->position;
        p->taskCounter++;
        return 1;
    }
    if (p->currentActionId == 1) {
        if (p->targetDistance < primaryObjectBindings[arg0].launcherParams->rangeLimit) {
            p->requestedActionId = 4;
        }
        p->taskCounter++;
        return 1;
    }
    if (p->currentActionId == 4) {
        if (primaryObjectBindings[arg0].launcherParams->rangeLimit < p->targetDistance) {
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

s32 updateScriptedSteeringTask(s32 arg0)
{
    ObjectController *p = &objectControllers[arg0];
    Unk80050FA8 *tbl = objectSteps[primaryObjectBindings[arg0].activeStep->tableIndex];
    Unk80050FA8 *e;
    Unk800BCE4C *o;
    Unk800BCE4C *pl;
    if (p->taskPhase == 0) {
        p->taskCounter = 0;
        p->taskPhase = 1;
        loadObjectSteeringStep(p, &tbl[p->taskCounter]);
        return 1;
    }
    o = sceneObjectSlots[arg0];
    pl = sceneObjectSlots[0];
    if (o->objectTypeId == STEERING_OBJECT && pl->hitPoints < 0) {
        p->requestedSteeringId = 0x32;
        p->speedMode = 9;
        return 0;
    }
    arg0 = p->flags; /* FAKE(var): the flags share the parameter's variable; a local of their own swaps two registers */
    e = &tbl[p->taskCounter];
    if (!(arg0 & 0x400000)) {
        switch (e->advanceCondition) {
        case 1:
            if (p->goalDistance < e->advanceThreshold) {
                p->flags = arg0 | 0x400000;
            }
            break;
        case 2:
            if (p->steeringTicks >= e->advanceThreshold) {
                p->flags = arg0 | 0x400000;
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

s32 loadObjectSteeringStep(ObjectController *arg0, Unk80050FA8 *arg1)
{
    arg0->requestedSteeringId = arg1->steeringId;
    arg0->steeringGoal = arg1->steeringGoal;
    if (arg0->requestedSteeringId == 0x32 || arg0->requestedSteeringId == 0x33) {
        arg0->speedMode = 9;
    } else {
        arg0->speedMode = 0;
    }
}

s32 updateScriptedPathTask(s32 arg0)
{
    VECTOR v;
    ObjectController *p = &objectControllers[arg0];
    Unk800BCE4C *o = sceneObjectSlots[arg0];
    Unk800C6E90 *tbl;
    Unk800C6E90 *a;
    Unk800C6E90 *b;
    s32 n;
    s32 f;
    s32 dx;
    s32 dy;
    s32 dz;
    if (CURRENT_MISSION == 3) {
        o->modelFlags |= 8;
    }
    tbl = objectPaths[primaryObjectBindings[arg0].activeStep->tableIndex];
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

s32 selectProfileAndStageAction(s32 arg0)
{
    ObjectController *p = &objectControllers[arg0];
    s32 k = primaryObjectBindings[arg0].flightParams->flightMode;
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

s32 finishTaskOnActionEnd(s32 arg0)
{
    ObjectController *p = &objectControllers[arg0];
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
        Unk800BCE4C *o = extendedSceneObjects[i];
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
        Unk800BCE4C *o = extendedSceneObjects[i];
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
            Unk800BCE4C *o = extendedSceneObjects[i];
            if ((~o->flags & 0x4000) == 0 && (~objectSlotFlags[i + 0x20] & 1) == 0 && objectSlotState[i + 0x20]->playerDistance <= 0x3000 && o->objectTypeId == SECONDARY_OBJECT_A) {
                emitPositionEffect(&o->position, gameDisplayState->frameCounter + i * 8, 0);
            }
        }
    }
    if (m == 0x30) {
        for (i = 0; i < 0x20; i++) {
            Unk800BCE4C *o = extendedSceneObjects[i];
            if ((~o->flags & 0x4000) == 0 && (~objectSlotFlags[i + 0x20] & 1) == 0 && objectSlotState[i + 0x20]->playerDistance <= 0x3000 && o->objectTypeId == SECONDARY_OBJECT_B) {
                emitPositionEffect(&o->position, gameDisplayState->frameCounter + i * 8, 1);
            }
        }
    }
}

void updateSecondaryObjects(void)
{
    refreshSecondaryUpdateFlags();
    updateSecondaryObjectBehavior();
    applySecondaryObjectMotion();
}

void resetSecondarySourceVoice(void)
{
    secondarySourceVoice = 255;
    nearestSecondarySlot = 255;
    nearestSecondaryDistance = 0x100000;
}

void updateNearestSecondaryVoice(void)
{
    s32 i;
    if (secondarySourceVoice != 0xFF && (~stageScene->sceneState & 4)) {
        requestGameVoiceKeyOff(secondarySourceVoice);
        secondarySourceVoice = 0xFF;
    }
    nearestSecondarySlot = 0xFF;
    nearestSecondaryDistance = 0x100000;
    for (i = 0; i < 0x20; i++) {
        Unk800BCE4C *o = extendedSceneObjects[i];
        if ((~o->flags & 0xC000) == 0 && (o->objectTypeId == VOICE_OBJECT_A || o->objectTypeId == VOICE_OBJECT_B || o->objectTypeId == VOICE_OBJECT_C)) {
            ObjectSlotState *e = objectSlotState[i + 0x20];
            if (e != 0 && nearestSecondaryDistance > e->playerDistance) {
                nearestSecondarySlot = i + 0x20;
                nearestSecondaryDistance = e->playerDistance;
            }
        }
    }
    if (secondarySourceVoice != 0xFF && (nearestSecondarySlot == 0xFF || nearestSecondaryDistance >= 0x2000)) {
        requestGameVoiceKeyOff(secondarySourceVoice);
        secondarySourceVoice = 0xFF;
        return;
    }
    if (nearestSecondarySlot != 0xFF) {
        s32 k = secondarySourceVoice;
        if (k == 0xFF) {
            if (nearestSecondaryDistance < 0x2000) {
                secondarySourceVoice = playGameSampleOnFreeVoice(SECONDARY_SAMPLE);
            }
            if (secondarySourceVoice == k) {
                return;
            }
        }
        updateSoundDirection(&sourceAudio, &stageScene->activeCamera->positionX, &sceneObjectSlots[nearestSecondarySlot]->position);
        restoreGameVoice(secondarySourceVoice);
        attenuateGameVoiceByDistance(secondarySourceVoice, &sourceAudio, 2);
        panGameVoiceByDirection(secondarySourceVoice, &sourceAudio);
        adjustVoiceNoteForDistanceChange(secondarySourceVoice, (s32 *)&sourceAudio);
    }
}

s32 updateSecondaryObjectSlot(s32 arg0)
{
    SecondaryObjectBinding *r = &secondaryObjectBindings[arg0];
    s32 i = arg0 + 0x20;
    SecondaryFrameSequence *q = r->sequenceParams;
    if (objectSlotFlags[i] & 0x20000) {
        advanceSecondaryFrameSequence(arg0);
    }
    if (~objectSlotFlags[i] & 1) {
        checkInactiveSecondaryRemoval(arg0);
        return 0;
    }
    if (q != 0 && q->startTrigger == 1 && q->frameCount != 0) {
        objectSlotFlags[i] |= 0x20000;
    }
    handleSecondaryObjectHpDepletion(arg0);
    if (~objectSlotFlags[i] & 1) {
        return 0;
    }
    updateSecondaryMovement(arg0);
    if (stageScene->sceneState == 4 && r->attackParams != 0) {
        updateSecondaryAttack(arg0);
    }
#ifdef REGION_INTERNATIONAL
    return 0;
#endif
}

SecondaryUpdateResult advanceSecondaryFrameSequence(s32 arg0)
{
    Unk800BCE4C *o = extendedSceneObjects[arg0];
    SecondaryObjectBinding *r = &secondaryObjectBindings[arg0];
    SecondaryFrameSequence *q = r->sequenceParams;
    s32 i = arg0 + 0x20;
    if (q == 0 && q->endMode == 0) {
#ifdef REGION_INTERNATIONAL
        return;
#else
        return 0;
#endif
    }
    o->modelFlags |= 4;
    o->modelFrameQ12 = (o->f60 << 12) / q->frameDurations[o->f59] + (o->f59 << 12);
    o->f60 += o->f68;
    if (q->frameDurations[o->f59] < o->f60) {
        o->f60 -= q->frameDurations[o->f59];
        o->f59++;
    } else if (o->f60 < 0) {
        o->f59--;
        if (o->f59 >= 0) {
            o->f60 = q->frameDurations[o->f59];
        }
    }
    if (o->f59 == q->frameCount - 1) {
        if (q->endMode == 1) {
            objectSlotFlags[i] &= ~0x20000;
        } else if (q->endMode == 2) {
            objectSlotFlags[i] &= ~0x20000;
            startSecondaryRemovalCountdown(arg0);
        } else if (q->endMode == 3) {
            o->f59 = 0;
            o->f60 = 0;
        } else {
            s8 n = q->frameCount - 2;
            o->f59 = n;
            o->f60 = q->frameDurations[n];
            o->f68 = -1;
        }
    }
    if (o->f59 < 0) {
        if (q->endMode == 4) {
            objectSlotFlags[i] &= ~0x20000;
        }
        if (q->endMode == 5) {
            objectSlotFlags[i] &= ~0x20000;
            startSecondaryRemovalCountdown(arg0);
        } else {
            o->f59 = 0;
            o->f60 = 0;
            o->f68 = 1;
        }
    }
}

SecondaryUpdateResult applySecondaryDestruction(s32 arg0)
{
    Unk800BCE4C *o = extendedSceneObjects[arg0];
    s32 i = arg0 + 0x20;
    SecondaryFrameSequence *q;
    objectSlotFlags[i] &= ~0x20000;
    o->modelFrameQ12 = 0;
    o->modelFlags &= ~4;
    o->motionAndHitFlags &= ~0x80000000;
    q = secondaryObjectBindings[arg0].sequenceParams;
    if (q == 0) {
#ifdef REGION_INTERNATIONAL
        return;
#else
        return 0;
#endif
    }
    if (q->replacementOrRemoval == 0xFE) {
        startSecondaryRemovalCountdown(arg0);
    } else if (q->replacementOrRemoval != 0xFF) {
        o->flags |= 0x10000;
        o->modelIndex = q->replacementOrRemoval;
    }
    if (q->terrainChangeIndex != 0xFF) {
        applyTerrainTileChanges(q->terrainChangeIndex);
    }
    if (q->startTrigger == 3 && q->frameCount != 0) {
        objectSlotFlags[i] |= 0x20000;
    }
    emitSecondaryDestructionEffect(arg0);
}

void startSecondaryRemovalCountdown(s32 arg0)
{
    Unk800BCE4C *o = extendedSceneObjects[arg0];
    s32 i;
    o->flags &= ~0x10000;
    i = arg0 + 0x20;
    o->flags &= ~0x8000;
    o->flags &= ~0x400;
    objectSlotFlags[i] = (objectSlotFlags[i] & 0xFF000000) | 4;
    objectCountdowns[i] = 0x96;
}

SecondaryUpdateResult emitSecondaryDestructionEffect(s32 arg0)
{
    Unk800BCE4C *o = extendedSceneObjects[arg0];
    SecondaryFrameSequence *q = secondaryObjectBindings[arg0].sequenceParams;
    if (q != 0) {
        VECTOR *v = &o->position;
        s32 n = q->destructionEffectCode;
        if (n != 0) {
#ifdef REGION_INTERNATIONAL
            recordAndDispatchCoordinateEffect(v, (n & 0x7F) - 1);
#else
            return recordAndDispatchCoordinateEffect(v, (n & 0x7F) - 1);
#endif
        }
    }
#ifndef REGION_INTERNATIONAL
    return 0;
#endif
}

void checkInactiveSecondaryRemoval(s32 arg0)
{
    SecondaryObjectBinding *r = &secondaryObjectBindings[arg0];
    Unk800BCE4C *o = extendedSceneObjects[arg0];
    if (r->movementParams->movementKind == 6 && o->f58 == 0) {
        startSecondaryRemovalCountdown(arg0);
    }
}

#ifdef REGION_INTERNATIONAL
INCLUDE_ASM(RESIDENT_ASM "/game_8004DC38", handleSecondaryObjectHpDepletion);
#else
s32 handleSecondaryObjectHpDepletion(s32 arg0)
{
    Unk800BCE4C *o = extendedSceneObjects[arg0];
    s32 i = arg0 + 0x20;
    if (~objectSlotFlags[i] & 1) {
        return 0;
    }
    if (o->hitPoints <= 0) {
        o->flags &= ~0x200;
        if (objectSlotFlags[i] & 0x100) {
            missionPhaseState->firstGoalCount++;
        }
        if (objectSlotFlags[i] & 0x200) {
            missionPhaseState->secondGoalCount++;
        }
        if ((objectSlotFlags[i] & 0x800) && !(o->hitSourceFlags & 0x3F) && (~o->flags & 0x40)) {
            if (gameDisplayState->f39D & 1) {
                tryStartTargetTrackingCamera(o->flags);
            }
            if (gameDisplayState->missionSlot == 0x16 && o->objectTypeId == 0x46) {
                selectDisplayMessage(0x2E);
            } else if (o->flags & 0x80) {
                selectDisplayMessage(7);
            }
        }
        recordDebriefEvent(i);
        objectSlotFlags[i] = (objectSlotFlags[i] & 0xFF000000) | 2;
        applySecondaryDestruction(arg0);
        if (secondaryObjectBindings[arg0].destructionScript != 0) {
            runMissionScript((u8 *)secondaryObjectBindings[arg0].destructionScript);
        }
    }
}
#endif

s32 formationBlendStrength;
s32 computeWaypointDirectionAndDistance(VECTOR *, VECTOR *, VECTOR *);
extern VECTOR actorFormationCenters[];
u_long *drawFrameBlend(u_long *ot, u_long *buf, int a);

/* What SecondaryObjectBinding.movementParams points to, as updateSecondaryMovement reads it: a movement kind and its parameters. */
typedef struct {
    u8 movementKind;
    char pad1;
    u16 heading;
    s32 verticalVelocity;
    s32 speed;
    s32 firstWaypointOrDepthThreshold[3];
    s32 secondWaypoint[3];
    s32 thirdWaypoint[3];
} Unk800522B0;

/* PROTO: Japanese builds return zero on early exit only. The caller ignores the result. */
SecondaryUpdateResult updateSecondaryMovement(s32 arg0)
{
    SecondaryObjectBinding *e = &secondaryObjectBindings[arg0];
    Unk800BCE4C *o = extendedSceneObjects[arg0];
    Unk800522B0 *q = (Unk800522B0 *)e->movementParams;
    VECTOR a;
    VECTOR b;
    VECTOR out;
    VECTOR b5;
    VECTOR out5;
    VECTOR b6;
    VECTOR out6;
    VECTOR v;
    s32 i;
    s32 r;
    s32 best;
    Unk800BCE4C *p;

    if (objectSlotFlags[arg0 + 0x20] & 0x400000) {
#ifdef REGION_INTERNATIONAL
        return;
#else
        return 0;
#endif
    }
    switch (q->movementKind) {
    case 0:
        o->velocity.vx = 0;
        o->velocity.vy = 0;
        o->velocity.vz = 0;
        break;
    case 1:
        o->velocity.vx = (q->speed * angleSinTable[q->heading & 0x3FFF]) >> 14;
        o->velocity.vy = 0;
        o->velocity.vz = (angleSinTable[(q->heading & 0x3FFF) + 0x1000] * q->speed) >> 14;
        break;
    case 2:
        o->velocity.vx = 0;
        o->velocity.vy = q->verticalVelocity;
        o->velocity.vz = 0;
        break;
    case 3:
        if (o->f58 == 0 || o->f58 == 3) {
            o->velocity.vy -= 0x100;
        } else {
            o->velocity.vy += 0x100;
        }
        o->f5C++;
        if (o->f5C == 0x40) {
            o->f58++;
            if (o->f58 == 4) {
                o->f58 = 0;
            }
            o->f5C = 0;
        }
        o->velocity.vx = 0;
        o->velocity.vz = 0;
        break;
    case 4:
        if (o->f58 == 0) {
            a = o->position;
            b.vx = q->firstWaypointOrDepthThreshold[0];
            b.vy = q->firstWaypointOrDepthThreshold[1];
            b.vz = q->firstWaypointOrDepthThreshold[2];
        } else if (o->f58 == 1) {
            a = o->position;
            b.vx = q->secondWaypoint[0];
            b.vy = q->secondWaypoint[1];
            b.vz = q->secondWaypoint[2];
        } else {
            if (o->f58 != 2 && CURRENT_MISSION == 0x2B) {
                a.vx = q->secondWaypoint[0];
                a.vy = q->secondWaypoint[1];
                a.vz = q->secondWaypoint[2];
            } else {
                a = o->position;
            }
            b.vx = q->thirdWaypoint[0];
            b.vy = q->thirdWaypoint[1];
            b.vz = q->thirdWaypoint[2];
        }
        {
        s32 r = computeWaypointDirectionAndDistance(&a, &b, &out);
        if (o->f58 < 3 && r < q->speed) {
            o->f58++;
        }
        if (CURRENT_MISSION == 0x2B && o->f58 == 3 && r == 0) {
            if ((o->flags & 0x40) && (~waypointEventFlags & 0x40)) {
                runMissionScript(missionScriptState->eventScripts[0]);
                waypointEventFlags |= 0x40;
            } else if ((o->flags & 0x80) && (~waypointEventFlags & 0x80)) {
                runMissionScript(missionScriptState->eventScripts[1]);
                waypointEventFlags |= 0x80;
            }
        }
        o->velocity.vx = (q->speed * out.vx) >> 14;
        o->velocity.vy = (q->speed * out.vy) >> 14;
        o->velocity.vz = (q->speed * out.vz) >> 14;
        }
        break;
    case 5:
        if (o->f58 == 0) {
            b5.vx = q->firstWaypointOrDepthThreshold[0];
            b5.vy = q->firstWaypointOrDepthThreshold[1];
            b5.vz = q->firstWaypointOrDepthThreshold[2];
        } else if (o->f58 == 1) {
            b5.vx = q->secondWaypoint[0];
            b5.vy = q->secondWaypoint[1];
            b5.vz = q->secondWaypoint[2];
        }
        if (computeWaypointDirectionAndDistance(&o->position, &b5, &out5) < q->speed) {
            if (o->f58 == 0) {
                o->f58 = 1;
            } else {
                o->f58 = 0;
            }
        }
        o->velocity.vx = (q->speed * out5.vx) >> 14;
        o->velocity.vy = (q->speed * out5.vy) >> 14;
        o->velocity.vz = (q->speed * out5.vz) >> 14;
        break;
    case 6:
        o->modelFlags |= 4;
        if (o->f58 == 0) {
            o->velocity.vx = 0;
            o->velocity.vy = q->verticalVelocity;
            o->velocity.vz = 0;
            if (o->position.vy - q->firstWaypointOrDepthThreshold[1] >= -0x100000) {
                o->modelFrameQ12 = 0x3000;
            }
            if (o->position.vy >= q->firstWaypointOrDepthThreshold[1]) {
                o->position.vy = q->firstWaypointOrDepthThreshold[1];
                o->modelFrameQ12 = 0x1000;
                o->f58 = 1;
                o->f60 = 0;
            }
        } else if (o->f58 == 1) {
            if (o->f60 < 0x20) {
                o->modelFrameQ12 = 0x2000;
            } else if (o->f60 < 0x40) {
                o->modelFrameQ12 = 0x3000;
            } else {
                o->f58 = 2;
                o->f68 = 0x200;
            }
            o->f60++;
        } else if (o->f58 == 2) {
            if (q->firstWaypointOrDepthThreshold[1] < o->position.vy) {
                o->position.vy = q->firstWaypointOrDepthThreshold[1];
            }
            b6.vx = q->firstWaypointOrDepthThreshold[0];
            b6.vy = q->firstWaypointOrDepthThreshold[1];
            b6.vz = q->firstWaypointOrDepthThreshold[2];
            r = computeWaypointDirectionAndDistance(&o->position, &b6, &out6);
            if ((~missionPhaseState->eventFlags & 0x40) && r == 0) {
                runMissionScript(missionScriptState->eventScripts[0]);
                missionPhaseState->eventFlags |= 0x40;
            }
            o->velocity.vx = (q->speed * out6.vx) >> 14;
            o->velocity.vy = (q->speed * out6.vy) >> 14;
            o->velocity.vz = (q->speed * out6.vz) >> 14;
            if ((s16)o->modelFrameQ12 == 0x4000) {
                o->f68 = -0x200;
            } else if ((s16)o->modelFrameQ12 == 0x2000) {
                o->f68 = 0x200;
            }
            o->modelFrameQ12 += o->f68;
        }
        break;
    case 7:
        v.vx = sceneObjectSlots[0]->position.vx >> 12;
        v.vy = sceneObjectSlots[0]->position.vy >> 12;
        v.vz = sceneObjectSlots[0]->position.vz >> 12;
        if (v.vx > -0x5000 && v.vx < -0x4800 && v.vy > -0x400 && v.vz < -0x1800 && v.vz > -0x5800) {
            if (~o->modelFlags & 4) {
                objectSlotFlags[arg0 + 0x20] |= 0x20000;
            }
        }
        break;
    case 8:
        if (o->position.vz - sceneObjectSlots[0]->position.vz < q->firstWaypointOrDepthThreshold[0]) {
            if (~o->modelFlags & 4) {
                objectSlotFlags[arg0 + 0x20] |= 0x20000;
            }
        }
        break;
    case 9:
        p = sceneObjectSlots[0];
        if (arg0 == 0) {
            best = 0x7FFFFFFF;
            for (i = 0; i < 3; i++) {
                s32 d = worldDistance(&actorFormationCenters[i], &p->position);
                if (d < best) {
                    best = d;
                    selectedFormation = i;
                }
                if (formationCounters[i] > 0 && (stageScene->sceneTicks & 1)) {
                    formationCounters[i]--;
                }
            }
            if (formationCounters[selectedFormation] > 0 && best < 0x4000) {
                formationCounters[selectedFormation] -= 0x10;
            }
            if (formationCounters[selectedFormation] < 0) {
                formationCounters[selectedFormation] = 0;
            }
            if (stageScene->sceneState == 4) {
#if defined(REGION_JPN) || defined(REGION_INTERNATIONAL)
                if (stageScene->sceneTicks == 0) {
                    formationBlendStrength = 0;
                }
#endif
                if (best < 0x3000) {
                    missionPhaseState->eventFlags |= 8;
                    stageScene->packetCursor = drawFrameBlend(stageScene->activeOrderingTable, stageScene->packetCursor, formationBlendStrength);
                    if (formationBlendStrength < 0x400) {
                        formationBlendStrength += 0x10;
                    }
                    if ((stageScene->sceneTicks & 0x1F) == 0) {
                        applyPlayerHazardDamage();
                    }
                } else {
                    missionPhaseState->eventFlags &= ~8;
                    formationBlendStrength -= 0x40;
                    if (formationBlendStrength < 0) {
                        formationBlendStrength = 0;
                    }
                    if (formationBlendStrength > 0) {
                        stageScene->packetCursor = drawFrameBlend(stageScene->activeOrderingTable, stageScene->packetCursor, formationBlendStrength);
                    }
                }
            }
        }
        o->modelFlags |= 4;
        o->modelIndex = secondaryObjectBindings[arg0].definition->modelIndex + (3 - (formationCounters[selectedFormation] >> 12)) * 2;
        o->modelFrameQ12 = formationCounters[selectedFormation] & 0xFFF;
        o->position.vx = actorFormationCenters[selectedFormation].vx + ((arg0 & 1) << 24) - 0x800000;
        o->position.vy = actorFormationCenters[selectedFormation].vy;
        o->position.vz = actorFormationCenters[selectedFormation].vz - ((arg0 >> 1) << 24) + 0x800000;
        break;
    }
}

s32 computeWaypointDirectionAndDistance(VECTOR *arg0, VECTOR *arg1, VECTOR *arg2)
{
    VECTOR d;
    VECTOR m;
    s32 sh = 0;
    s32 len;
    d.vx = arg1->vx - arg0->vx;
    d.vy = arg1->vy - arg0->vy;
    d.vz = arg1->vz - arg0->vz;
    m.vx = abs(d.vx);
    m.vy = abs(d.vy);
    m.vz = abs(d.vz);
    if (m.vx < 0x1000 && m.vy < 0x1000 && m.vz < 0x1000) {
        arg2->vx = 0;
        arg2->vy = 0;
        arg2->vz = 0;
        return 0;
    }
    while (1) {
        if (m.vx < 0x4000 && m.vy < 0x4000 && m.vz < 0x4000) {
            break;
        }
        sh++;
        m.vx >>= 1;
        m.vy >>= 1;
        m.vz >>= 1;
    }
    len = SquareRoot0(m.vx * m.vx + m.vy * m.vy + m.vz * m.vz);
    d.vx >>= sh;
    d.vy >>= sh;
    d.vz >>= sh;
    arg2->vx = (d.vx << 14) / len;
    arg2->vy = (d.vy << 14) / len;
    arg2->vz = (d.vz << 14) / len;
    return len << sh;
}

s32 updateSecondaryAttack(s32 arg0)
{
    SecondaryAttackProfile *c = secondaryObjectBindings[arg0].attackParams;
    Unk800BCE4C *o = extendedSceneObjects[arg0];
    s32 i;
    s32 k;
    u32 d;
    s32 r;
    if (c->weaponKind == 0) {
        return 0;
    }
    if (CURRENT_MISSION == 0xC && o->objectTypeId == ATTACK_OBJECT) {
        s32 x = o->position.vx;
        if (x >= -0x1B000000 && x <= -0x19000000) {
            return 0;
        }
        if (x >= -0x14000000 && x <= -0x10000000) {
            return 0;
        }
        if (x >= -0x7000000 && x <= -0x5000000) {
            return 0;
        }
        if (x >= 0x800000 && x <= 0x3800000) {
            return 0;
        }
    }
    k = o->f5B;
    i = arg0 + 0x20;
    if (k == 0xFF) {
        o->f5B = chooseObjectParent(i);
        if (o->f5B == k) {
            if (o->flags & 0x80) {
                o->f5B = 0;
            }
            if (o->f5B == k) {
                return 0;
            }
        }
    }
    if (o->f5B == 0) {
        d = objectSlotState[i]->playerDistance;
    } else {
        Unk800BCE4C *t = sceneObjectSlots[o->f5B];
        if (~objectSlotFlags[o->f5B] & 1) {
            o->f5B = 0xFF;
        }
        d = abs((o->position.vx - t->position.vx) >> 12) + abs((o->position.vy - t->position.vy) >> 12) + abs((o->position.vz - t->position.vz) >> 12);
    }
    if (c->maxAttackDistance < d) {
        o->f5B = detachObjectLink(i);
        return 0;
    }
    if (c->weaponKind & 0x10) {
        r = updateSecondaryLauncher(arg0, d);
    } else {
        r = updateSecondaryGun(arg0, d);
    }
    if (r != 0) {
        o->f5B = detachObjectLink(i);
    }
    return r;
}

s32 updateSecondaryGun(s32 arg0, s32 arg1)
{
    VECTOR d;
    SecondaryAttackProfile *c = secondaryObjectBindings[arg0].attackParams;
    Unk800BCE4C *o = extendedSceneObjects[arg0];
    Unk800BCE4C *t = sceneObjectSlots[o->f5B];
    s32 n;
    s32 spread;
    s32 a;
    o->f6C.position = o->position;
    o->f84 = t->position;
    n = arg1 / 144;
    o->f84.vx += t->velocity.vx * n;
    o->f84.vy += t->velocity.vy * n;
    o->f84.vz += t->velocity.vz * n;
    o->f84.vy -= (n * 0x29D * n) >> 1;
    d.vx = (o->f84.vx - o->position.vx) >> 12;
    d.vy = (o->f84.vy - o->position.vy) >> 12;
    d.vz = (o->f84.vz - o->position.vz) >> 12;
    vectorToPitchYaw(&d, &o->f6C.rotation);
    if (gameDisplayState->difficulty == 0 && (o->flags & 0x80)) {
        spread = 0x258;
    } else if (c->aimPreset == 0) {
        spread = 0;
    } else if (c->aimPreset == 1) {
        spread = 0xC8;
    } else {
        spread = 0x258;
    }
    if (spread * 2 != 0) {
        o->f6C.rotation.vx += rand() % (spread * 2) - spread;
        o->f6C.rotation.vy += rand() % (spread * 2) - spread;
    }
    a = o->f6C.rotation.vx - o->rotation.vx;
    if (a > 0x1000) {
        a = 0x2000 - a;
    } else if (a < -0x1000) {
        a = -0x2000 - a;
    }
    if (a < c->minRelativePitch) {
        return 1;
    }
    if (c->maxRelativePitch < a) {
        return 1;
    }
    a = (o->f6C.rotation.vy - o->rotation.vy) & 0x3FFF;
    if (a < c->yawWrapThreshold) {
        a += 0x4000;
    }
    if (c->maxRelativeYaw < a) {
        return 1;
    }
    if (o->f5A == 0) {
        if (o->f64 % c->gunIntervalTicks == 0) {
            queueParticleKind(o->flags, &o->f6C, &particleZeroVelocity, c->weaponKind - 1);
        }
        if (o->f64 >= c->attackPhaseTicks) {
            o->f5A = 1;
            o->f64 = 0;
        }
    } else if (o->f64 >= c->cooldownTicks) {
        o->f5A = 0;
        o->f64 = 0;
    }
    o->f64++;
    return 0;
}

extern ParticlePools *particlePools;
extern VECTOR effectZeroVelocity;

s32 updateSecondaryLauncher(s32 arg0, u32 arg1)
{
    VECTOR d;
    SecondaryAttackProfile *c = secondaryObjectBindings[arg0].attackParams;
    Unk800BCE4C *o = extendedSceneObjects[arg0];
    u32 id = o->f5B;
    Unk800BCE4C *t = sceneObjectSlots[id];
    s32 phase;
    s32 count;
    s32 a;
    s32 flags;

    if (id < 0x20) {
        u32 one = 1;

        if (particlePools->projectileTargetMaskLo & (one << id))
            return 1;
    } else {
        u32 mask = 1U << (id - 0x20);

        if (particlePools->projectileTargetMaskHi & mask)
            return 1;
    }
    phase = o->f5A;
    count = o->f64;
    o->f5A = 0;
    o->f64 = 0;
    o->f6C.position = o->position;
    o->f84 = t->position;
    d.vx = (o->f84.vx - o->position.vx) >> 12;
    d.vy = (o->f84.vy - o->position.vy) >> 12;
    d.vz = (o->f84.vz - o->position.vz) >> 12;
    vectorToPitchYaw(&d, &o->f6C.rotation);
    a = o->f6C.rotation.vx - o->rotation.vx;
    if (a > 0x1000) {
        a = 0x2000 - a;
    } else if (a < -0x1000) {
        a = -0x2000 - a;
    }
    if (a < c->minRelativePitch) {
        return 1;
    }
    if (c->maxRelativePitch < a) {
        return 1;
    }
    a = (o->f6C.rotation.vy - o->rotation.vy) & 0x3FFF;
    if (a < c->yawWrapThreshold) {
        a += 0x4000;
    }
    if (c->maxRelativeYaw < a) {
        return 1;
    }
    o->f5A = phase;
    o->f64 = count;
    flags = 0;
    if (c->weaponKind == 0x11) {
        flags = 0x100;
        if (gameDisplayState->difficulty != 0 || !(o->flags & 0x80)) {
            if (c->aimPreset == 0) {
                flags = 0x20100;
            } else if (c->aimPreset == 1) {
                flags = 0x10100;
            }
        }
    }
    if (o->f5A == 0) {
        a = c->attackPhaseTicks;
        if (o->flags & 0x80) {
            if (gameDisplayState->difficulty == 0) {
                a <<= 1;
            }
            if (gameDisplayState->difficulty >= 2) {
                a >>= 1;
            }
        }
        if (o->f64 == a >> 1) {
            objectViewState.warningFlags |= 1;
        }
        if (o->f64 >= a) {
            switch (c->weaponKind) {
            case 0x11:
            case 0x14:
                spawnPresetMissile(o->flags, &o->f6C, &effectZeroVelocity, t->flags, flags);
                break;
            case 0x12:
                spawnQuickLaunchMissile(o->flags, &o->f6C, &effectZeroVelocity, t->flags);
                break;
            case 0x13:
                spawnTerrainGuidedMissile(o->flags, &o->f6C, &effectZeroVelocity, t->flags);
                break;
            case 0x18:
                spawnUnguidedProjectile(o->flags, &o->f6C, &effectZeroVelocity, t->flags);
                break;
            case 0x19:
                spawnBallisticAreaProjectile(o->flags, &o->f6C, &effectZeroVelocity, t->flags);
                break;
            }
            o->f5A = 1;
            o->f64 = 0;
        }
    } else if (o->f64 >= c->cooldownTicks) {
        o->f5A = 0;
        o->f64 = 0;
    }
    o->f64++;
    return 0;
}

void shuffleSecondarySequenceRecords(void)
{
    int i;
    int s0, s1, s2;

    for (i = 0; i < 4; i++) {
        s0 = actorPairStarts[i];
        s1 = s0 + 1;
        if (rand() & 1) {
            swapSecondarySequenceRecords(s0, s1);
        }
    }
    for (i = 0; i < 6; i++) {
        s0 = actorTripleStarts[i];
        s1 = s0 + 1;
        s2 = s0 + 2;
        switch (rand() % 6) {
        case 0:
            break;
        case 1:
            swapSecondarySequenceRecords(s1, s2);
            break;
        case 2:
            swapSecondarySequenceRecords(s0, s1);
            break;
        case 3:
            swapSecondarySequenceRecords(s0, s1);
            swapSecondarySequenceRecords(s1, s2);
            break;
        case 4:
            swapSecondarySequenceRecords(s1, s2);
            swapSecondarySequenceRecords(s0, s1);
            break;
        case 5:
            swapSecondarySequenceRecords(s0, s2);
            break;
        }
    }
}

void swapSecondarySequenceRecords(s32 arg0, s32 arg1)
{
    SecondaryFrameSequence *t = secondaryObjectBindings[arg0].sequenceParams;
    secondaryObjectBindings[arg0].sequenceParams = secondaryObjectBindings[arg1].sequenceParams;
    secondaryObjectBindings[arg1].sequenceParams = t;
}

void resetFormationCounters(void)
{
    formationCounters[2] = 0x4000;
    formationCounters[1] = 0x4000;
    formationCounters[0] = 0x4000;
    selectedFormation = 0;
}

void runMissionEventScriptZero(void)
{
    runMissionScript(missionScriptState->eventScripts[0]);
}

void resetWaypointEventFlags(void)
{
    waypointEventFlags = 0;
}
