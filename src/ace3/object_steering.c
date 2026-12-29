#include "common.h"
#include "ace3/object_groups.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "ace3/mission_tables.h"

typedef struct { u8 phase; u8 glyphIndex; s16 phaseTick; s16 x; s16 y; } Unk800BCFEC_8;
/* The primitives of one frame: 0x800BCFEC has one for each draw buffer. */
typedef struct {
    SPRT sprites[0x20];
    POLY_FT4 quads[0x20];
    DR_TPAGE drawTPage;
} MessagePacketBuffer;
typedef struct {
    MessagePacketBuffer *packetBuffers[2];
    Unk800BCFEC_8 glyphs[0x20];
    s32 quadCount;
    s32 spriteCount;
    s32 glyphCount;
    s32 holdTicks;
    s32 clutOffset;
    s32 messageId;
} DisplayMessageState;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(ObjectLinkDef) == 0x14, "object link stride");
_Static_assert(sizeof(MissionObjectStep) == 0x20, "object step parameters");
_Static_assert(__builtin_offsetof(PrimaryObjectBinding, stepIndex) == 0x24, "object step cursor");
_Static_assert(__builtin_offsetof(PrimaryObjectBinding, activeStep) == 0x30, "current step record");
_Static_assert(__builtin_offsetof(PrimaryObjectBinding, stepIds) == 0x28, "object step indices");
_Static_assert(sizeof(ObjectGroupDef) == 0xC, "group record stride");
_Static_assert(sizeof(GroupState) == 0xC, "group state stride");
#endif

static MessagePacketBuffer *messagePacketBuffer;
static DisplayMessageState *displayMessageState;

ObjectController *objectControllers;
u8 objectGroupCount;
GroupState *objectGroupStates;
s32 *missionObjectLinkFlags;
ObjectLinkDef *objectLinkDefs;
u8 *terrainTileChangeStarts;
TerrainTileChange *terrainTileChanges;
PrimaryObjectBinding *primaryObjectBindings;
SecondaryObjectBinding *secondaryObjectBindings;
ObjectGroupDef *objectGroupDefs;
StageScene *stageScene;
Unk800BCE4C **sceneObjectSlots;
u8 objectLinkCount;
u8 secondaryObjectCount;
u8 primaryObjectCount;
PrimaryObjectDef *primaryObjectDefs;
PrimaryFlightProfile *primaryFlightProfiles;
PrimaryBehaviorProfile *primaryBehaviorProfiles;
PrimaryLauncherProfile *primaryLauncherProfiles;
PrimaryGunProfile *primaryGunProfiles;
MissionObjectStep *missionObjectSteps;
SecondaryObjectDef *secondaryObjectDefs;
Unk800BCE4C **extendedSceneObjects;
ObjectKindProfile *objectKindProfiles;
SecondaryAttackProfile *secondaryAttackProfiles;
SecondaryMotionProfile *secondaryMotionProfiles;
SecondaryFrameSequence *secondaryFrameSequences;
SecondaryUpdateResult updateObjectGroup(s32 arg0);
void resetPlayerFlightAtPose(ObjectPose *arg0);
s32 requestLocalGoalTurn(s32 arg0, VECTOR *arg1, s16 arg2, SVECTOR *arg3);
s32 requestObjectLeveling(s32 arg0);
void buildAndStepMessageGlyphs(void);
void submitDisplayMessagePrimitives(void);
void clearDisplayMessage(void);
void beginDisplayMessageFrame(void);
void startObjectRemovalCountdown(s32 arg0);
s32 messageGlyphIndex(u8 c);
s32 stepDirectLeveling(s32 arg0);
s32 requestPitchForHeight(s32 arg0, VECTOR *arg1);
s32 stepBankedHeading(s32 arg0, VECTOR *arg1);
void appendMessageLine(MessageLine *arg0);
void activateSecondaryObject(s32 arg0);
void disableMissionObjectLink(s32 arg0);
extern ParticlePools *particlePools;

s32 initMissionTerrainTiles(void);

void steerToSampledGoal(s32 arg0)
{
    SVECTOR sp10;

    objectSlotFlags[arg0] |= 0x20;
    requestLocalGoalTurn(arg0, &objectControllers[arg0].localGoalDelta, objectControllers[arg0].goalAngle, &sp10);
}

/* The caller ignores v0. Some paths leave it unspecified. */
s32 stepAimThenAdjustHeight(s32 i)
{
    Unk800BCE4C *obj = sceneObjectSlots[i];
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

void stepFormationAlignment(s32 arg0)
{
#ifdef REGION_INTERNATIONAL
    enum { FORMATION_TURN_DIVISOR = 64 };
#else
    enum { FORMATION_TURN_DIVISOR = 4 };
#endif
    ObjectController *p = &objectControllers[arg0];
    Unk800BCE4C *e = sceneObjectSlots[arg0];
    Unk800BCE4C *t = sceneObjectSlots[p->actionTargetSlot];
    s32 d;

    objectSlotFlags[arg0] |= 0x20;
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

s32 stepPointSteering(s32 arg0)
{
    ObjectController *p;
    SVECTOR sp10;

    objectSlotFlags[arg0] |= 0x20;
    p = &objectControllers[arg0];
    switch (p->steeringPhase) {
    case 0:
        p->steeringPhase = 1;
        break;
    case 1:
        requestLocalGoalTurn(arg0, &p->localGoalDelta, p->goalAngle, &sp10);
        break;
    case 2:
        if (requestObjectLeveling(arg0) == 0) {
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
    Unk800BCE4C *obj = sceneObjectSlots[i];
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

void stepGoalYawAndHeight(s32 arg0)
{
    Unk800BCE4C *e = sceneObjectSlots[arg0];
    PrimaryFlightProfile *q = primaryObjectBindings[arg0].flightParams;
    ObjectController *p;
    s32 dy;
    s16 d;

    objectSlotFlags[arg0] |= 0x20;
    p = &objectControllers[arg0];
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
        if (requestObjectLeveling(arg0) == 0) {
            p->steeringPhase = 0;
        }
        break;
    case 3:
        if (requestObjectLeveling(arg0) == 0) {
            p->requestedSteeringId = 0xFF;
        }
        p->steeringPhase = 0;
        break;
    default:
        p->steeringPhase = 0;
        break;
    }
}

s32 stepLevelAndHold(s32 arg0)
{
    ObjectController *p = &objectControllers[arg0];

    switch (p->steeringPhase) {
    case 0:
        if (requestObjectLeveling(arg0) == 0) {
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

s32 stepSteeringHold(s32 arg0)
{
    ObjectController *p = &objectControllers[arg0];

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

s32 stepHighSpeedPointSteering(s32 arg0)
{
    ObjectController *p;
    SVECTOR sp10;

    objectSlotFlags[arg0] |= 0x20;
    p = &objectControllers[arg0];
    p->speedMode = 1;
    switch (p->steeringPhase) {
    case 0:
        p->steeringPhase = 1;
        break;
    case 1:
        requestLocalGoalTurn(arg0, &p->localGoalDelta, p->goalAngle, &sp10);
        break;
    case 2:
        if (requestObjectLeveling(arg0) == 0) {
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

s32 stepMotionReset(s32 arg0)
{
    ObjectController *p = &objectControllers[arg0];
    Unk800BCE4C *e = sceneObjectSlots[arg0];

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
    Unk800BCE4C *e = sceneObjectSlots[a];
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

s32 stepFullPitchTurn(s32 arg0)
{
    ObjectController *p = &objectControllers[arg0];

    switch (p->steeringPhase) {
    case 0:
        if (requestObjectLeveling(arg0) == 0) {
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

s32 stepHalfPitchTurn(s32 arg0)
{
    ObjectController *p = &objectControllers[arg0];

    switch (p->steeringPhase) {
    case 0:
        if (requestObjectLeveling(arg0) == 0) {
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
        if (requestObjectLeveling(arg0) == 0) {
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

s32 stepPositionBasedRoll(s32 arg0)
{
    Unk800BCE4C *e = sceneObjectSlots[arg0];
    ObjectController *p = &objectControllers[arg0];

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

s32 stepRollWithLocalYSpeed(s32 arg0)
{
    Unk800BCE4C *e = sceneObjectSlots[arg0];
    ObjectController *p = &objectControllers[arg0];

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

s32 stepRollAndPitch(s32 arg0)
{
    ObjectController *p = &objectControllers[arg0];

#ifdef REGION_INTERNATIONAL
    if (primaryObjectBindings[arg0].behaviorParams->behaviorMode < 2 || activeMissionId == 0x20 || activeMissionId == 0x2F || activeMissionId == 0x35) {
#else
    if (primaryObjectBindings[arg0].behaviorParams->behaviorMode < 2 || gameDisplayState->missionSlot == 0x20 || gameDisplayState->missionSlot == 0x2F || gameDisplayState->missionSlot == 0x35) {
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
    Unk800BCE4C *obj = sceneObjectSlots[a];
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

void stepSpiralDescent(s32 arg0)
{
    Unk800BCE4C *obj = sceneObjectSlots[arg0];
    ObjectController *c = &objectControllers[arg0];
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

s32 stepVerticalClimb(s32 arg0)
{
    Unk800BCE4C *e = sceneObjectSlots[arg0];
    ObjectController *p = &objectControllers[arg0];
    PrimaryFlightProfile *q = primaryObjectBindings[arg0].flightParams;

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

void updateDelayedPose(s32 arg0)
{
    Unk800BCE4C *e = sceneObjectSlots[arg0];
    Unk800BCE4C *lead = sceneObjectSlots[0];
    ObjectController *p = &objectControllers[arg0];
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

void stepVerticalLimitRecovery(s32 arg0)
{
    Unk800BCE4C *e = sceneObjectSlots[arg0];
    ObjectController *p = &objectControllers[arg0];
    PrimaryBehaviorProfile *h = primaryObjectBindings[arg0].behaviorParams;
    s32 hi = h->floorY;
    s32 lo = h->ceilingY;
    VECTOR v;

    switch (p->steeringPhase) {
    case 0:
        if (stepDirectLeveling(arg0) == 0) {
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
            requestPitchForHeight(arg0, &v);
        } else if (e->position.vy < lo) {
            v.vz = 0;
            v.vx = 0;
            v.vy = hi;
            requestPitchForHeight(arg0, &v);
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

void stepMissionBoundaryTurn(s32 arg0)
{
    Unk800BCE4C *e = sceneObjectSlots[arg0];
    ObjectController *p = &objectControllers[arg0];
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

void stepImmediateDestruction(s32 arg0)
{
    Unk800BCE4C *e = sceneObjectSlots[arg0];
    ObjectController *p = &objectControllers[arg0];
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
        startObjectRemovalCountdown(arg0);
        break;
    default:
        p->steeringPhase = 0;
        break;
    }
}

void stepDelayedDestruction(s32 arg0)
{
    Unk800BCE4C *e = sceneObjectSlots[arg0];
    ObjectController *p = &objectControllers[arg0];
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
        startObjectRemovalCountdown(arg0);
        break;
    default:
        p->steeringPhase = 0;
        break;
    }
}

void stepSpinningDestruction(s32 arg0)
{
    Unk800BCE4C *e = sceneObjectSlots[arg0];
    ObjectController *p = &objectControllers[arg0];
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
        startObjectRemovalCountdown(arg0);
        break;
    default:
        p->steeringPhase = 0;
        break;
    }
}

void stepBankingDestruction(s32 arg0)
{
    Unk800BCE4C *e = sceneObjectSlots[arg0];
    ObjectController *p = &objectControllers[arg0];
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
        startObjectRemovalCountdown(arg0);
        break;
    default:
        p->steeringPhase = 0;
        break;
    }
}

void stepAccelerationAndPitchUp(s32 arg0)
{
    Unk800BCE4C *e = sceneObjectSlots[arg0];
    ObjectController *p = &objectControllers[arg0];
    PrimaryFlightProfile *q = primaryObjectBindings[arg0].flightParams;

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
        if (e->position.vy < primaryObjectBindings[arg0].behaviorParams->floorY) {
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

SecondaryUpdateResult updateObjectGroup(s32 arg0)
{
    void getGroupMemberOffset(s32 arg0, s32 arg1, VECTOR *arg2);
    void releaseObjectGroup(s32 arg0);
    u8 members[8];
    ObjectGroupDef *group = &objectGroupDefs[arg0];
    GroupState *state = &objectGroupStates[arg0];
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
        releaseObjectGroup(arg0);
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
                releaseObjectGroup(arg0);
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

void getGroupMemberOffset(s32 arg0, s32 arg1, VECTOR *arg2)
{
    *arg2 = groupOffsets[groupOffsetIndices[arg0 - 2][arg1]];
}

void getGroupMemberRoll(s32 arg0, s32 arg1, SVECTOR *arg2)
{
    arg2->vx = 0;
    arg2->vy = 0;
    arg2->vz = groupRolls[groupRollIndices[arg0 - 2][arg1]];
}

void releaseObjectGroup(s32 arg0)
{
    GroupState *q = &objectGroupStates[arg0];
    ObjectGroupDef *p;
    s32 i;

    q->flags &= ~1;
    p = &objectGroupDefs[arg0];
    for (i = 0; i < p->memberCount; i++) {
        objectSlotFlags[p->memberSlots[i]] &= ~0x100000;
    }
}

void markActiveMissionLinks(void)
{
    ObjectLinkDef *p;
    s32 i;

    for (i = 0; i < objectLinkCount; i++) {
        if (missionObjectLinkFlags[i] & 1) {
            p = &objectLinkDefs[i];
            objectSlotFlags[p->sourceSlot] |= 0x200000;
            objectSlotFlags[p->destinationSlot] |= 0x400000;
        }
    }
}

void applyMissionObjectLinks(void)
{
    Unk800BCE4C *src;
    Unk800BCE4C *dst;
    s32 i;
    s32 angle, heading, pitch, cosPitch;
    s32 x, z, productX, productZ;
    s32 target;
    extern PlayerFlightState *playerFlightState;

    for (i = 0; i < objectLinkCount; i++) {
        if (!(missionObjectLinkFlags[i] & 1)) {
            continue;
        }
        src = sceneObjectSlots[objectLinkDefs[i].sourceSlot];
        dst = sceneObjectSlots[objectLinkDefs[i].destinationSlot];
        if (objectLinkDefs[i].linkType == 3) {
            if (objectLinkDefs[i].sourceSlot == 0) {
                dst->modelIndex = 0;
                dst->modelFlags |= 1;
            }
            dst->position.vx = src->position.vx;
            dst->position.vy = -0x42000 - (u32)src->position.vy;
            dst->position.vz = src->position.vz;
            dst->rotation.vx = -src->rotation.vx;
            dst->rotation.vy = src->rotation.vy;
            dst->rotation.vz = 0x2000 - src->rotation.vz;
            if (~src->flags & 0x10000) {
                dst->flags &= ~0x10000;
            }
        } else if (objectLinkDefs[i].linkType == 4) {
            transformLocalPoint((ObjectPose *)&src->position, &objectLinkDefs[i].offset,
                                &dst->position);
            dst->rotation.vx = src->rotation.vx;
            dst->rotation.vy = src->rotation.vy;
            dst->rotation.vz = src->rotation.vz + 0x1FFF;
            dst->velocity = src->velocity;
            dst->motionAndHitFlags &= 0x7FFFFFFF;
        } else if (objectLinkDefs[i].linkType == 5) {
            angle = (dst->rotation.vy - src->rotation.vy) & 0x3FFF;
            if (angle > 0x1C00 && angle < 0x2400) {
                missionObjectLinkFlags[i] ^= 0x10;
            }
            /* Use the new side immediately, before copying the source yaw. */
            angle = (src->rotation.vy + 0x1000) & 0x3FFF;
            if (missionObjectLinkFlags[i] & 0x10) {
                angle = (angle + 0x2000) & 0x3FFF;
            }

            heading = angle & 0x3FFF;
            x = angleSinTable[heading];
            angle = src->rotation.vx;
            pitch = angle & 0x3FFF;
            cosPitch = angleSinTable[pitch + 0x1000];
            z = angleSinTable[heading + 0x1000];
            productX = x * cosPitch;
            productZ = z * cosPitch;
            x = productX >> 9;
            z = productZ >> 9;
            dst->position.vx = (u32)src->position.vx + x;
            dst->position.vy = (u32)src->position.vy + angleSinTable[pitch] * 32;
            dst->position.vz = (u32)src->position.vz + z;
            dst->rotation = src->rotation;
            if (src->modelFlags & 8) {
                dst->modelFlags |= 8;
            } else {
                dst->modelFlags &= ~8;
            }

            if (playerFlightState->flightEventFlags & 0x4000) {
                /* The lock gates the shot target. The selection supplies the slot. */
                target = -1;
                if (sharedHudState.lockedTargetSlot != 0xFF) {
                    target = sceneObjectSlots[sharedHudState.targetSlot]->flags;
                }
                spawnPresetMissile(src->flags, &dst->position, &src->velocity, target, 0x102);
            }
        } else if (objectLinkDefs[i].linkType == 6) {
            transformLocalPoint((ObjectPose *)&src->position, &objectLinkDefs[i].offset,
                                &dst->position);
            dst->rotation = src->rotation;
            dst->rotation.vz = (stageScene->sceneTicks & 0x3F) << 8;
        } else {
            transformLocalPoint((ObjectPose *)&src->position, &objectLinkDefs[i].offset,
                                &dst->position);
            dst->rotation = src->rotation;
        }
    }
}

void enableMissionObjectLink(s32 arg0)
{
    ObjectLinkDef *p;
    s32 *t = objectSlotFlags;
    /* FAKE(expr): both addresses are summed as integers, index first; as
       pointer arithmetic the sums come out base first. */
    s32 *q = (s32 *)(arg0 * 4 + (s32)missionObjectLinkFlags);

    *q |= 1;
    p = (ObjectLinkDef *)(arg0 * 0x14 + (s32)objectLinkDefs);
    t[p->sourceSlot] |= 0x200000;
    t[p->destinationSlot] |= 0x400000;
}

void disableMissionObjectLink(s32 arg0)
{
    /* FAKE(expr): both addresses are summed as integers, index first, as
       in enableMissionObjectLink. */
    s32 *q = (s32 *)(arg0 * 4 + (s32)missionObjectLinkFlags);

    if (*q & 1) {
        ObjectLinkDef *p;
        s32 *t = objectSlotFlags;

        *q &= ~1;
        p = (ObjectLinkDef *)(arg0 * 0x14 + (s32)objectLinkDefs);
        t[p->sourceSlot] &= ~0x200000;
        t[p->destinationSlot] &= ~0x400000;
    }
}

void propagateLinkedObjectDestruction(void)
{
    Unk800BCE4C *ea;
    Unk800BCE4C *eb;
    s32 i;
    s32 a;
    s32 b;

    for (i = 0; i < objectLinkCount; i++) {
        if (missionObjectLinkFlags[i] & 1) {
            a = objectLinkDefs[i].sourceSlot;
            b = objectLinkDefs[i].destinationSlot;
            ea = sceneObjectSlots[a];
            eb = sceneObjectSlots[b];
            if (ea->hitPoints <= 0 && eb->hitPoints > 0) {
                if ((~objectSlotFlags[b] & 1) && (eb->flags & 0x10000)) {
                    if (b < 0x20) {
                        startObjectRemovalCountdown(b);
                    } else {
                        activateSecondaryObject(b - 0x20);
                    }
                }
                eb->hitPoints = 0;
                if (objectLinkDefs[i].linkType == 5) {
                    disableMissionObjectLink(i);
                }
            }
            if ((stageScene->sceneState & 0xE) && b < 0x20) {
                if ((objectSlotFlags[a] & 4) && (~objectSlotFlags[b] & 4)) {
                    startObjectRemovalCountdown(b);
                }
                if ((~ea->flags & 0x4000) && (eb->flags & 0x4000)) {
                    eb->flags &= ~0x4000;
                }
            }
        }
    }
}

void copyLinkedTargetRanges(void)
{
    Unk800BCE4C *ea;
    Unk800BCE4C *eb;
    ObjectSlotState *dst;
    s32 i;
    s32 a;
    s32 b;

    for (i = 0; i < objectLinkCount; i++) {
        if (missionObjectLinkFlags[i] & 1) {
            b = objectLinkDefs[i].destinationSlot;
            a = objectLinkDefs[i].sourceSlot;
            dst = objectSlotState[b];
            if (a == 0) {
                dst->playerDistance = 1;
            } else {
                *dst = *objectSlotState[a];
            }
            ea = sceneObjectSlots[a];
            if (!(~ea->flags & 0x4000)) {
                eb = sceneObjectSlots[b];
                if (!(~eb->flags & 0x4000) && (ea->flags & 0x2000)) {
                    eb->flags |= 0x2000;
                }
            }
        }
    }
}

void initDisplayMessageBuffers(void)
{
    s32 i;
    s32 j;

    displayMessageState = (DisplayMessageState *)allocResidentBytes(sizeof(DisplayMessageState));
    for (i = 0; i < 2; i++) {
        messagePacketBuffer = (MessagePacketBuffer *)allocResidentBytes(sizeof(MessagePacketBuffer));
        displayMessageState->packetBuffers[i] = messagePacketBuffer;
        for (j = 0; j < 0x20; j++) {
            setPolyFT4(&messagePacketBuffer->quads[j]);
        }
        for (j = 0; j < 0x20; j++) {
            setSprt(&messagePacketBuffer->sprites[j]);
        }
        setlen(&messagePacketBuffer->drawTPage, 1);
        messagePacketBuffer->drawTPage.code[0] = 0xE1000656;
    }
    for (j = 0; j < 0x20; j++) {
        displayMessageState->glyphs[j].phase = 0;
    }
    displayMessageState->spriteCount = 0;
    displayMessageState->quadCount = 0;
    displayMessageState->glyphCount = 0;
    displayMessageState->holdTicks = 0;
    displayMessageState->clutOffset = 0;
    displayMessageState->messageId = 0xFF;
}

void beginDisplayMessageFrame(void)
{
    displayMessageState->spriteCount = 0;
    displayMessageState->quadCount = 0;
    messagePacketBuffer = displayMessageState->packetBuffers[gameDisplayState->displayBufferIndex];
}

s32 getDisplayMessageId(void)
{
    return displayMessageState->messageId;
}

void submitDisplayMessagePrimitives(void)
{
    u_long *ot = stageScene->activeOrderingTable;
    s32 i;

    for (i = 0; i < displayMessageState->quadCount; i++) {
        addPrim(ot, &messagePacketBuffer->quads[i]);
    }
    for (i = 0; i < displayMessageState->spriteCount; i++) {
        addPrim(ot, &messagePacketBuffer->sprites[i]);
    }
    addPrim(ot, &messagePacketBuffer->drawTPage);
}

void updateAndDrawDisplayMessage(void)
{
    if (!(stageScene->sceneState & 0x2C0E)) {
        if (displayMessageState->messageId != 0xFF) {
            clearDisplayMessage();
        }
    } else {
        beginDisplayMessageFrame();
        buildAndStepMessageGlyphs();
        if (~gameDisplayState->flags & 0x20000000) {
            submitDisplayMessagePrimitives();
        }
    }
}

void buildAndStepMessageGlyphs(void)
{
    Unk800BCFEC_8 *e;
    u8 *g;
    SPRT *sprt;
    POLY_FT4 *poly;
    s32 i;
    s32 active = 0;
    u16 clut = displayMessageState->clutOffset + 0x7F58;
    s32 w, h;

    for (i = 0; i < displayMessageState->glyphCount; i++) {
        e = &displayMessageState->glyphs[i];
        g = messageGlyphRects[e->glyphIndex];
        if (e->phase == 0) {
            continue;
        }
        if (e->phase == 1) {
            sprt = &messagePacketBuffer->sprites[displayMessageState->spriteCount];
            sprt->r0 = 0x80;
            sprt->g0 = 0x80;
            sprt->b0 = 0x80;
            setSemiTrans(sprt, 1);
            sprt->x0 = e->x;
            sprt->y0 = e->y;
            sprt->u0 = g[0];
            sprt->v0 = g[1];
            sprt->clut = clut;
            sprt->w = g[2];
            sprt->h = g[3];
            displayMessageState->spriteCount++;
            if (~gameDisplayState->flags & 0x20000000) {
                e->phaseTick++;
            }
            if (e->phaseTick >= displayMessageState->holdTicks) {
                e->phase = 3;
                e->phaseTick = 0;
            }
        } else if (e->phase == 2) {
            s32 x = e->x;
            s32 y = e->y;
            s32 pw = g[2];
            s32 ph = g[3];
            s32 c;

            poly = &messagePacketBuffer->quads[displayMessageState->quadCount];
            setXYWH(poly, x, y, pw, ph);
            setSemiTrans(poly, 1);
            setUVWH(poly, g[0], g[1], g[2], g[3]);
            poly->clut = clut;
            poly->tpage = 0x56;
            c = e->phaseTick << 5;
            poly->r0 = c;
            poly->g0 = c;
            poly->b0 = c;
            displayMessageState->quadCount++;
            if (~gameDisplayState->flags & 0x20000000) {
                e->phaseTick++;
            }
            if (e->phaseTick >= 8) {
                e->phase = 1;
                e->phaseTick = 0;
            }
        } else if (e->phase == 3) {
            s32 x, y;
            w = g[2] >> e->phaseTick;
            h = g[3] >> e->phaseTick;
            x = e->x + ((g[2] - w) >> 1);
            y = e->y + ((g[3] - h) >> 1);
            poly = &messagePacketBuffer->quads[displayMessageState->quadCount];
            poly->r0 = 0x80;
            poly->g0 = 0x80;
            poly->b0 = 0x80;
            setXYWH(poly, x, y, w, h);
            setSemiTrans(poly, 1);
            setUVWH(poly, g[0], g[1], g[2], g[3]);
            poly->clut = clut;
            poly->tpage = 0x56;
            displayMessageState->quadCount++;
            if (~gameDisplayState->flags & 0x20000000) {
                e->phaseTick++;
            }
            if (w == 0 && h == 0) {
                e->phase = 0;
                e->phaseTick = 0;
            }
        }
        if (e->phase != 0) {
            active++;
        }
    }
    if (active == 0) {
        displayMessageState->glyphCount = 0;
        displayMessageState->messageId = 0xFF;
    }
}

void clearDisplayMessage(void)
{
    displayMessageState->glyphCount = 0;
    displayMessageState->messageId = 0xFF;
}

#ifdef REGION_EUR
typedef struct {
    u8 x, y;
    s16 offset;
} LocalizedLine;

typedef struct {
    s32 lineCount;
    LocalizedLine lines[2];
} LocalizedMessage;

typedef struct {
    u8 flags, holdTicks, clutOffset, pad;
} MessageTiming;

extern MessageLine localizedMessageLines[2];

#endif

void selectDisplayMessage(s32 id)
{
    s32 i;
#ifdef REGION_EUR
    u8 *base;
    MessageTiming *timing;
    LocalizedMessage *messages, *r;
    u8 *text;
#else
    DisplayMessage *r;
#endif

    if (id == 0xFF)
        return;
    if (displayMessageState->messageId == id)
        return;
#ifdef REGION_EUR
    displayMessageState->messageId = id;
    base = (u8 *)missionBlock + missionBlock->displayMessagesOffset;
    timing = (MessageTiming *)(base + *(s32 *)base);
    messages = (LocalizedMessage *)(base + ((s32 *)base)[gameDisplayState->languageId + 1]);
    displayMessageState->holdTicks = timing[id].holdTicks;
    displayMessageState->clutOffset = timing[id].clutOffset;
    displayMessageState->glyphCount = 0;
    text = (u8 *)(messages + 55);
    if (id == 6 || id == 7)
        playGameSample(id == 7 ? 0x67 : 0x66);
    /* GCC 2.8.1 places the scaled index first in the PSX address add. */
    r = (LocalizedMessage *)(id * 12 + (s32)messages);
    localizedMessageLines[0].x = r->lines[0].x;
    localizedMessageLines[0].y = r->lines[0].y;
    localizedMessageLines[0].text = text + r->lines[0].offset;
    appendMessageLine(&localizedMessageLines[0]);
    if (r->lineCount == 2) {
        localizedMessageLines[1].x = r->lines[1].x;
        localizedMessageLines[1].y = r->lines[1].y;
        localizedMessageLines[1].text = text + r->lines[1].offset;
        appendMessageLine(&localizedMessageLines[1]);
    }
#else
    r = &displayMessages[id];
    displayMessageState->messageId = id;
    displayMessageState->holdTicks = r->holdTicks;
    displayMessageState->clutOffset = r->clutOffset;
    displayMessageState->glyphCount = 0;
    if (r->flags & 1) {
        scheduleGameSample((u8)r->selector, 0x1E);
    } else if (r->flags & 2) {
        requestStreamFadeOut(0);
        enqueueStreamTrackList(&messageStreamCommands[r->selector], 0, 0);
    }
    for (i = 0; i < r->lineCount; i++) {
        appendMessageLine(&r->lines[i]);
    }
#endif
    for (i = displayMessageState->glyphCount; i < 0x20; i++) {
        displayMessageState->glyphs[i].phase = 0;
    }
    for (i = 0; i < displayMessageState->glyphCount; i++) {
        displayMessageState->glyphs[i].phase = 2;
    }
}

void appendMessageLine(MessageLine *line)
{
    Unk800BCFEC_8 *q;
    s32 x = line->x;
    s32 y = line->y;
    s32 i = 0;
    s32 g;
#ifdef REGION_INTERNATIONAL
    enum { SPACE = 0x80 };
#else
    enum { SPACE = 0x50 };
    s32 n;
#endif

    while (1) {
        if (line->text[i] == 0) {
            break;
        }
        g = messageGlyphIndex(line->text[i++]);
        if (g == SPACE) {
            x += 10;
            continue;
        }
        if (g == -1) {
            break;
        }
#ifdef REGION_INTERNATIONAL
        /* A composite code emits the accent first, centered over the base glyph. */
        if (g & 0xFF00) {
            int accent;

            q = &displayMessageState->glyphs[displayMessageState->glyphCount++];
            accent = g >> 8;
            q->glyphIndex = accent;
            g &= 255;
            q->phase = 0;
            q->phaseTick = 0;
            q->x = x + ((messageGlyphRects[g][2] - messageGlyphRects[(u8)accent][2]) >> 1);
            q->y = y - messageGlyphRects[(u8)accent][3] + 4;
        }
        q = &displayMessageState->glyphs[displayMessageState->glyphCount++];
#else
        n = displayMessageState->glyphCount;
        displayMessageState->glyphCount = n + 1;
        q = &displayMessageState->glyphs[n];
#endif
        q->phase = 0;
        q->glyphIndex = g;
        q->phaseTick = 0;
        q->x = x;
        q->y = y;
        x = messageGlyphRects[g][2] + x - 1;
    }
}

s32 messageGlyphIndex(u8 c)
{
    if ((u8)(c - 'A') < 26) {
        return c - 'A';
    }
#ifdef REGION_INTERNATIONAL
    if (c == '.')
        return 0x1A;
    if (c == '!')
        return 0x1B;
    if (c == '?')
        return 0x1C;
    if (c == '\'')
        return 0x1D;
    if (c == ' ')
        return 0x80;
    if (c == '-')
        return 0x1E;
    /* High byte selects an accent, low byte the base letter. */
    if (c == 0xC0)
        return 0x1F00;
    if (c == 0xC1)
        return 0x2000;
    if (c == 0xC2)
        return 0x2100;
    if (c == 0xC4)
        return 0x2200;
    if (c == 0xC8)
        return 0x1F04;
    if (c == 0xC9)
        return 0x2004;
    if (c == 0xCA)
        return 0x2104;
    if (c == 0xD3)
        return 0x200E;
    if (c == 0xD6)
        return 0x220E;
    if (c == 0xDC)
        return 0x2214;
#else
    if ((u8)(c - '0') < 10) {
        return c - 0x13;
    }
    if (c == '.') {
        return 0x1A;
    }
    if (c == '!') {
        return 0x1B;
    }
    if (c == '?') {
        return 0x1C;
    }
    if (c == ' ') {
        return 0x50;
    }
#endif
    return -1;
}

typedef struct {
    s32 groupCount, linkCount, primaryCount, secondaryCount;
    /* Remaining offsets are in words from the start of this section. */
    s32 groups, links, primaryDefsOffset, kindProfilesOffset, missionStepsOffset, primaryBehaviorOffset, primaryLauncherOffset, primaryGunOffset, secondaryDefsOffset, secondaryAttackOffset, secondaryMotionOffset, secondarySequencesOffset;
    s32 stepTable, pathTable;
} ObjectSectionHeader;

void initPrimaryObjectBindings(void);
void initSecondaryObjectBindings(void);

void initMissionObjects(void)
{
    MissionBlock *base = missionBlock;
    s32 *p = (s32 *)((u8 *)base + base->objectOffset);
    ObjectSectionHeader *hdr = (ObjectSectionHeader *)p;
    s32 *q;
    Unk80050FA8 *steps;
    s32 i;

    objectGroupCount = hdr->groupCount;
    objectLinkCount = hdr->linkCount;
    primaryObjectCount = hdr->primaryCount;
    secondaryObjectCount = hdr->secondaryCount;
    objectGroupDefs = (ObjectGroupDef *)(p + hdr->groups);
    objectLinkDefs = (ObjectLinkDef *)(p + hdr->links);
    primaryObjectDefs = (PrimaryObjectDef *)(p + hdr->primaryDefsOffset);
    objectKindProfiles = (ObjectKindProfile *)(p + hdr->kindProfilesOffset);
    missionObjectSteps = (MissionObjectStep *)(p + hdr->missionStepsOffset);
    primaryBehaviorProfiles = (PrimaryBehaviorProfile *)(p + hdr->primaryBehaviorOffset);
    primaryLauncherProfiles = (PrimaryLauncherProfile *)(p + hdr->primaryLauncherOffset);
    primaryGunProfiles = (PrimaryGunProfile *)(p + hdr->primaryGunOffset);
    secondaryObjectDefs = (SecondaryObjectDef *)(p + hdr->secondaryDefsOffset);
    secondaryAttackProfiles = (SecondaryAttackProfile *)(p + hdr->secondaryAttackOffset);
    secondaryMotionProfiles = (SecondaryMotionProfile *)(p + hdr->secondaryMotionOffset);
    secondaryFrameSequences = (SecondaryFrameSequence *)(p + hdr->secondarySequencesOffset);

    q = p + hdr->stepTable;
    steps = (Unk80050FA8 *)(q + 0x10);
    for (i = 0; i < 0x10; i++) {
        if (q[i] != -1) {
            objectSteps[i] = &steps[q[i]];
        } else {
            objectSteps[i] = 0;
        }
    }

    p += hdr->pathTable;
    for (i = 0; i < 4; i++) {
        if (p[i] != -1) {
            objectPaths[i] = (Unk800C6E90 *)((u8 *)p + p[i]);
        } else {
            objectPaths[i] = 0;
        }
    }

    objectGroupStates = (GroupState *)allocResidentBytes(objectGroupCount * sizeof(GroupState));
    for (i = 0; i < objectGroupCount; i++) {
        objectGroupStates[i].flags = 1;
        objectGroupStates[i].memberCount = objectGroupDefs[i].memberCount;
        objectGroupStates[i].leaderSlot = objectGroupDefs[i].memberSlots[0];
        objectGroupStates[i].breakawayMode = 0;
        objectGroupStates[i].modeTicks = 0;
    }

    missionObjectLinkFlags = (s32 *)allocResidentBytes(objectLinkCount * sizeof(s32));
    for (i = 0; i < objectLinkCount; i++) {
        if (objectLinkDefs[i].linkType == 4) {
            missionObjectLinkFlags[i] = 0;
        } else {
            missionObjectLinkFlags[i] |= 1;
        }
    }

    primaryFlightProfiles = (PrimaryFlightProfile *)((u8 *)base + base->primaryFlightProfilesOffset);
    initPrimaryObjectBindings();
    initSecondaryObjectBindings();
    for (i = 0; i < 0x40; i++) {
        targetMarkerSlots[i] = 0;
        objectSlotState[i] = 0;
    }

    terrainTileChangeStarts = stageScene->objectIndices;
    terrainTileChanges = (TerrainTileChange *)(stageScene->objectIndices + 0x20);
    initMissionTerrainTiles();
}

void initPrimaryObjectBindings(void)
{
    s32 i;

    primaryObjectBindings = (PrimaryObjectBinding *)allocResidentBytes(primaryObjectCount * sizeof(PrimaryObjectBinding));
    objectControllers = (ObjectController *)allocResidentBytes(0x20 * sizeof(ObjectController));
    for (i = 0; i < primaryObjectCount; i++) {
        primaryObjectBindings[i].sceneObject = sceneObjectSlots[i];
        primaryObjectBindings[i].controller = &objectControllers[i];
        primaryObjectBindings[i].definition = &primaryObjectDefs[i];
        primaryObjectBindings[i].kindParams = &objectKindProfiles[primaryObjectDefs[i].kindProfileIndex];
        primaryObjectBindings[i].flightParams = &primaryFlightProfiles[primaryObjectDefs[i].flightProfileIndex];
        primaryObjectBindings[i].behaviorParams = &primaryBehaviorProfiles[primaryObjectDefs[i].behaviorProfileIndex];
        if (primaryObjectDefs[i].launcherProfileIndex == 0xFF) {
            primaryObjectBindings[i].launcherParams = 0;
        } else {
            primaryObjectBindings[i].launcherParams = &primaryLauncherProfiles[primaryObjectDefs[i].launcherProfileIndex];
        }
        if (primaryObjectDefs[i].gunProfileIndex == 0xFF) {
            primaryObjectBindings[i].gunParams = 0;
        } else {
            primaryObjectBindings[i].gunParams = &primaryGunProfiles[primaryObjectDefs[i].gunProfileIndex];
        }
        primaryObjectBindings[i].stepIndex = 0;
        /* Two words copied into bytes: the stores are through a cast, which
           is why every global is loaded again after them. */
        *(s32 *)&primaryObjectBindings[i].stepIds[0] = primaryObjectDefs[i].stepIds0To3;
        *(s32 *)&primaryObjectBindings[i].stepIds[4] = primaryObjectDefs[i].stepIds4To7;
        primaryObjectBindings[i].positiveArgOnScreenScript = 0;
        primaryObjectBindings[i].onScreenScript = 0;
        primaryObjectBindings[i].destructionScript = 0;
        primaryObjectBindings[i].activeStep = &missionObjectSteps[primaryObjectBindings[i].stepIds[0]];
    }
}

void initSecondaryObjectBindings(void)
{
    s32 i;

    secondaryObjectBindings = (SecondaryObjectBinding *)allocResidentBytes(secondaryObjectCount * sizeof(SecondaryObjectBinding));
    for (i = 0; i < secondaryObjectCount; i++) {
        secondaryObjectBindings[i].sceneObject = extendedSceneObjects[i];
        secondaryObjectBindings[i].definition = &secondaryObjectDefs[i];
        secondaryObjectBindings[i].kindParams = &objectKindProfiles[secondaryObjectDefs[i].kindProfileIndex];
        if (secondaryObjectDefs[i].attackProfileIndex == 0xFF) {
            secondaryObjectBindings[i].attackParams = 0;
        } else {
            secondaryObjectBindings[i].attackParams = &secondaryAttackProfiles[secondaryObjectDefs[i].attackProfileIndex];
        }
        secondaryObjectBindings[i].movementParams = &secondaryMotionProfiles[secondaryObjectDefs[i].motionProfileIndex];
        if (secondaryObjectDefs[i].frameSequenceIndex == 0xFF) {
            secondaryObjectBindings[i].sequenceParams = 0;
        } else {
            secondaryObjectBindings[i].sequenceParams = &secondaryFrameSequences[secondaryObjectDefs[i].frameSequenceIndex];
        }
        secondaryObjectBindings[i].positiveArgOnScreenScript = 0;
        secondaryObjectBindings[i].onScreenScript = 0;
        secondaryObjectBindings[i].destructionScript = 0;
    }
}

void resetPlayerFlightFromMissionPose(s32 unused)
{
    PrimaryObjectDef *p = primaryObjectBindings->definition;
    ObjectPose v;

    v.position = p->position;
    v.rotation = p->rotation;
    resetPlayerFlightAtPose(&v);
}

s32 resetObjectSlotState(s32 arg0)
{
    ObjectSlotState *p = objectSlotState[arg0];

    p->trackingFlags = 0;
    p->playerDistance = 0x100000;
    p->playerLocalZ = 0;
    p->playerLocalY = 0;
    p->playerLocalX = 0;
    p->angleFromForward = 0;
    p->tracking04Ticks = 0;
    p->tracking08Ticks = 0;
    p->tracking40Ticks = 0;
    p->projectionFlags = 0;
    p->onScreenTicks = 0;
    return 0;
}

void initPrimaryObjectSlots(void)
{
    /* Members the shared structs leave as padding: the first three bytes of a
       primaryObjectDefs record and the two words before f14 of a objectControllers record. */
    typedef struct { u8 targetGroup; u8 objectTypeId; u8 modelIndex; u8 f3; VECTOR position; SVECTOR rotation; } Unk800BCF00_x;
    typedef struct { s32 f0; s16 f4; s16 f6; s16 f8; s32 fC; s32 f10; s32 f14; } Unk800BCEC0_x;
    Unk800BCE4C *obj;
    Unk800BCF00_x *rec;
    ObjectKindProfile *kind;
    MissionObjectStep *init;
    ObjectController *c;
    s32 i;

    for (i = 2; i < 0x20; i++) {
        obj = sceneObjectSlots[i];
        obj->flags = i;
        objectSlotFlags[i] = 0;
    }
    for (i = 2; i < primaryObjectCount; i++) {
        obj = sceneObjectSlots[i];
        rec = (Unk800BCF00_x *)primaryObjectBindings[i].definition;
        kind = primaryObjectBindings[i].kindParams;
        init = primaryObjectBindings[i].activeStep;
        obj->flags |= 0x4000;
        targetMarkerSlots[i] = (TargetMarkerSlot *)allocResidentBytes(sizeof(TargetMarkerSlot));
        objectSlotState[i] = (ObjectSlotState *)allocResidentBytes(sizeof(ObjectSlotState));
        resetObjectSlotState(i);
        if (rec->targetGroup == 0) {
            obj->flags |= 0x40;
        } else if (rec->targetGroup == 1) {
            obj->flags |= 0x80;
        } else if (rec->targetGroup == 2) {
            obj->flags |= 0x100;
        }
        obj->modelIndex = rec->modelIndex;
        obj->hitPoints = kind->initialHitPoints;
        obj->objectTypeId = rec->objectTypeId;
        obj->position = rec->position;
        obj->rotation = rec->rotation;
        objectSlotState[i]->playerDistance = worldDistance(&obj->position, &sceneObjectSlots[0]->position);
        obj->localVelocity.vx = 0;
        obj->localVelocity.vy = 0;
        obj->localVelocity.vz = primaryObjectBindings[i].flightParams->cruiseSpeed;
        obj->orientationDelta.vx = 0;
        obj->orientationDelta.vy = 0;
        obj->orientationDelta.vz = 0;
        obj->velocity.vx = 0;
        obj->velocity.vy = 0;
        obj->velocity.vz = 0;
        obj->motionAndHitFlags = 0x80200000;
        c = &objectControllers[i];
        c->flags = 0;
        c->taskId = init->task;
        c->taskPhase = 0;
        c->f1E = 0;
        c->taskCounter = 0;
        c->stepTargetSlot = init->targetSlot;
        c->stepTargetPoint = init->targetPoint;
        c->outerHalfWidth = init->outerHalfWidth;
        c->innerHalfWidth = init->innerHalfWidth;
        c->currentActionId = 0xFF;
        c->requestedActionId = 0xFF;
        c->actionPhase = 0;
        c->actionCounter = 0;
        c->currentSteeringId = 0xFF;
        c->requestedSteeringId = 0xFF;
        c->steeringPhase = 0;
        c->actionTargetSlot = 0xFF;
        c->pursuitTargetSlot = 0xFF;
        c->speedMode = 0;
        c->steeringTicks = 0;
        c->closeTargetCounter = 0;
        c->pitchRate = 0;
        c->yawRate = 0;
        c->rollRate = 0;
        ((Unk800BCEC0_x *)c)->fC = 0;
        ((Unk800BCEC0_x *)c)->f10 = 0;
        c->forwardAcceleration = 0;
        c->pendingTurn.vx = 0;
        c->pendingTurn.vy = 0;
        c->pendingTurn.vz = 0;
    }
}

void applyPrimaryObjectEvents(void)
{
    PrimaryObjectDef *q;
    Unk800BCE4C *e;
    s32 i;
    u8 b = objectEventMasks[stageScene->sceneArgument];

    for (i = 2; i < 0x20; i++) {
        e = sceneObjectSlots[i];
        if (!(~e->flags & 0x4000) && e->hitPoints > 0) {
            q = primaryObjectBindings[i].definition;
            if (q->modelEnableEvent == b || q->modelEnableEvent == (b & 0xF0)) {
                enablePrimaryObjectModel(i);
            }
            if (q->activationEvent == b || q->activationEvent == (b & 0xF0)) {
                activatePrimaryObject(i);
            }
        }
    }
}
