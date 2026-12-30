#include "common.h"
#include "ace3/object_groups.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "ace3/mission_tables.h"

ObjectController *objectControllers;
u8 *terrainTileChangeStarts;
TerrainTileChange *terrainTileChanges;
PrimaryObjectBinding *primaryObjectBindings;
StageScene *stageScene;
SceneObject **sceneObjectSlots;

s32 updatePrimaryGun(s32 i);
s32 updatePrimaryLauncher(s32 i);
s32 getRadioCueState(void);
int getGameVoiceState(int a0);
extern ParticlePools *particlePools;
s32 checkObjectFloorApproach(s32);
s32 checkObjectCeilingApproach(s32);
s32 checkMissionBoundary(s32);
s32 updateTaskBoundsFlags(s32);
s32 updateDefaultPursuitTask(s32);
s32 updateSlotPursuitTask(s32);
s32 updateFixedTargetPursuitTask(s32);
s32 updateScriptedSteeringTask(s32);
s32 updateScriptedPathTask(s32);
s32 selectProfileAndStageAction(s32);
s32 finishTaskOnActionEnd(s32);

void dispatchObjectTasks(void)
{
    s32 i;
    u32 one;
    SceneObject *obj;
    ObjectController *p;

    for (i = 2; i < 32; i++) {
        obj = sceneObjectSlots[i];
        p = &objectControllers[i];
        if (~obj->flags & 0xC000)
            continue;
        if (objectSlotFlags[i] & 2) {
            objectSlotFlags[i] &= ~0x100000;
            p->requestedActionId = 12;
            if (p->taskId == 6)
                p->taskId = 0;
            continue;
        }
        if (p->taskId == 5) {
            objectSlotFlags[i] &= ~0x100000;
            updateScriptedSteeringTask(i);
            continue;
        }
        if (p->taskId == 6) {
            objectSlotFlags[i] &= ~0x100000;
            updateScriptedPathTask(i);
            continue;
        }
        if (p->taskId == 7) {
            selectProfileAndStageAction(i);
            continue;
        }
        if (p->taskId == 8) {
            finishTaskOnActionEnd(i);
            continue;
        }
        if (objectSlotFlags[i] & 0x100000)
            continue;
        updateTaskBoundsFlags(i);
        if (p->currentActionId == 11)
            continue;
        if (checkMissionBoundary(i)) {
            p->requestedActionId = 11;
            p->pursuitTargetSlot = detachObjectLink(i);
            p->actionTargetSlot = p->stepTargetSlot;
            p->actionVector = p->stepTargetPoint;
            continue;
        }
        if (p->currentActionId == 10)
            continue;
        if (checkObjectCeilingApproach(i) || checkObjectFloorApproach(i)) {
            p->requestedActionId = 10;
            p->pursuitTargetSlot = detachObjectLink(i);
            p->actionTargetSlot = p->stepTargetSlot;
            continue;
        }
        if (p->currentActionId == 7)
            continue;
        one = 1;
        if (particlePools->projectileTargetMaskLo & (one << i)) {
            p->requestedActionId = 7;
            p->pursuitTargetSlot = detachObjectLink(i);
            continue;
        }
        if (p->currentActionId == 5)
            continue;
        if ((obj->flags & 0x1C0) != 0x40 && (objectSlotState[i]->trackingFlags & 0x2000000) &&
            gameDisplayState->difficulty != 3) {
            p->requestedActionId = 5;
            p->pursuitTargetSlot = detachObjectLink(i);
            continue;
        }
        switch (p->taskId) {
        case 2:
        case 4:
            updateSlotPursuitTask(i);
            break;
        case 9:
        case 10:
            updateFixedTargetPursuitTask(i);
            break;
        case 1:
        case 3:
        case 5:
        case 6:
        case 7:
        case 8:
        default:
            updateDefaultPursuitTask(i);
            break;
        }
        if (p->pursuitTargetSlot == 0xFF || (u32)(p->taskId - 9) < 2)
            continue;
        if (p->closeTargetCounter > primaryObjectBindings[i].behaviorParams->pursuitCounterLimit) {
            p->pursuitTargetSlot = detachObjectLink(i);
            continue;
        }
        if (p->pursuitTargetSlot && (~objectSlotFlags[p->pursuitTargetSlot] & 1)) {
            p->pursuitTargetSlot = 0xFF;
            continue;
        }
        if (objectLinks[i].b == 0xFF) {
            p->pursuitTargetSlot = 0xFF;
            continue;
        }
        objectSlotFlags[i] |= 0x10000;
    }
}

void stepPointAction(s32);
void stepPredictedTargetAction(s32);
void stepTargetOffsetAction(s32);
void stepFormationOffsetAction(s32);
void stepDirectTargetAction(s32);
s32 stepPlayerFollowAction(s32);
s32 stepVerticalLimitAction(s32);
void stepMissionBoundaryAction(s32);
void stepDyingObjectAction(s32);
void stepSpiralDescentAction(s32);
void stepVerticalClimbAction(s32);
s32 stepSpawnAndClimbAction(s32);
void stepHeadingOscillation(s32);
void stepDelayedPoseAction(s32);
void stepLevelAndHoldAction(s32);
void stepDelayedPitchUpAction(s32);
void stepHudCueRollAndPitchAction(s32);
void stepNegativeRollAndPitchAction(s32);

void dispatchObjectActions(void)
{
    int i;
    ObjectController *p;
    unsigned inp;

    for (i = 2; i < 0x20; i++) {
        inp = sceneObjectSlots[i]->flags;
        p = &objectControllers[i];
        if ((~inp & 0xC000) != 0)
            continue;
        if (p->taskId == 6)
            continue;
        if (p->currentActionId != p->requestedActionId) {
            p->currentActionId = p->requestedActionId;
            p->actionPhase = 0;
        }
        switch (p->currentActionId) {
        case 0: stepPointAction(i); break;
        case 1: stepPredictedTargetAction(i); break;
        case 2: stepTargetOffsetAction(i); break;
        case 3: stepFormationOffsetAction(i); break;
        case 4: stepDirectTargetAction(i); break;
        case 5: stepPlayerFollowAction(i); break;
        case 7: stepThreatResponseAction(i); break;
        case 10: stepVerticalLimitAction(i); break;
        case 11: stepMissionBoundaryAction(i); break;
        case 12: stepDyingObjectAction(i); break;
        case 14: stepSpiralDescentAction(i); break;
        case 15: stepVerticalClimbAction(i); break;
        case 16: stepSpawnAndClimbAction(i); break;
        case 17: stepHeadingOscillation(i); break;
        case 18: stepDelayedPoseAction(i); break;
        case 19: stepLevelAndHoldAction(i); break;
        case 20: stepDelayedPitchUpAction(i); break;
        case 21: stepHudCueRollAndPitchAction(i); break;
        case 22: stepNegativeRollAndPitchAction(i); break;
        default: break;
        }
        if (p->requestedActionId == 0xFF) {
            p->currentActionId = p->requestedActionId;
            p->flags |= 0x200000;
        }
    }
}

s32 stepBankedGoalTracking(s32);
s32 stepAimThenAdjustHeight(s32);
void steerToSampledGoal(s32);
void stepGoalYawAndHeight(s32);
s32 stepPointSteering(s32);
void stepFormationAlignment(s32);
s32 stepLevelAndHold(s32);
s32 stepSteeringHold(s32);
s32 stepHighSpeedPointSteering(s32);
s32 stepFullPitchTurn(s32);
s32 stepHalfPitchTurn(s32);
s32 stepPositionBasedRoll(s32);
s32 stepRollWithLocalYSpeed(s32);
s32 stepRollAndPitch(s32);
s32 stepPitchAndSpeedRecovery(s32);
void stepSpiralDescent(s32);
s32 stepVerticalClimb(s32);
void updateDelayedPose(s32);
void stepVerticalLimitRecovery(s32);
void stepMissionBoundaryTurn(s32);
void stepImmediateDestruction(s32);
void stepDelayedDestruction(s32);
void stepSpinningDestruction(s32);
void stepBankingDestruction(s32);
s32 stepMotionReset(s32);
s32 stepTurnAndApproach(s32);
void stepAccelerationAndPitchUp(s32);
void applyPendingObjectTurn(s32);

void updateObjectSteering(void)
{
    s32 i;
    SceneObject *obj;
    ObjectController *p;

    for (i = 2; i < 32; i++) {
        obj = sceneObjectSlots[i];
        p = &objectControllers[i];
        if (~obj->flags & 0xC000)
            continue;
        if (p->taskId == 6)
            continue;
        if (p->currentSteeringId != p->requestedSteeringId) {
            p->flags &= ~0x400000;
            p->currentSteeringId = p->requestedSteeringId;
            p->steeringPhase = 0;
            p->steeringTicks = 0;
            obj->orientationDelta.vx = 0;
            obj->orientationDelta.vy = 0;
            obj->orientationDelta.vz = 0;
        }
        switch (p->currentSteeringId) {
        case 4:
            if (primaryObjectBindings[i].flightParams->flightMode == 1) {
                stepBankedGoalTracking(i);
            } else if ((p->currentActionId != 3 && primaryObjectBindings[i].behaviorParams->behaviorMode == 0) ||
                       CURRENT_MISSION == 32 || CURRENT_MISSION == 47 ||
                       CURRENT_MISSION == 53) {
                stepAimThenAdjustHeight(i);
            } else {
                steerToSampledGoal(i);
            }
            break;
        case 5:
            if (primaryObjectBindings[i].flightParams->flightMode == 1)
                stepBankedGoalTracking(i);
            else if (primaryObjectBindings[i].flightParams->flightMode == 3)
                stepGoalYawAndHeight(i);
            else
                stepPointSteering(i);
            break;
        case 6: stepBankedGoalTracking(i); break;
        case 7: stepFormationAlignment(i); break;
        case 0: stepLevelAndHold(i); break;
        case 8: stepSteeringHold(i); break;
        case 9: stepHighSpeedPointSteering(i); break;
        case 10: stepFullPitchTurn(i); break;
        case 11: stepHalfPitchTurn(i); break;
        case 13: stepPositionBasedRoll(i); break;
        case 14: stepRollWithLocalYSpeed(i); break;
        case 12: stepRollAndPitch(i); break;
        case 15:
        case 16:
        case 17: stepPitchAndSpeedRecovery(i); break;
        case 25: stepSpiralDescent(i); break;
        case 26: stepVerticalClimb(i); break;
        case 27: updateDelayedPose(i); break;
        case 30: stepVerticalLimitRecovery(i); break;
        case 31: stepMissionBoundaryTurn(i); break;
        case 40: stepImmediateDestruction(i); break;
        case 41: stepDelayedDestruction(i); break;
        case 42: stepSpinningDestruction(i); break;
        case 43: stepBankingDestruction(i); break;
        case 50: stepMotionReset(i); break;
        case 51: stepTurnAndApproach(i); break;
        case 52: stepAccelerationAndPitchUp(i); break;
        }
        p->steeringTicks++;
        if (p->requestedSteeringId == 0xFF) {
            p->flags |= 0x400000;
            p->currentSteeringId = p->requestedSteeringId;
            obj->orientationDelta.vx = 0;
            obj->orientationDelta.vy = 0;
            obj->orientationDelta.vz = 0;
        }
    }
    for (i = 2; i < 32; i++) {
        if ((~sceneObjectSlots[i]->flags & 0xC000) == 0 && objectControllers[i].taskId != 6)
            applyPendingObjectTurn(i);
    }
    for (i = 2; i < 32; i++) {
        if ((~sceneObjectSlots[i]->flags & 0xC000) == 0 && objectControllers[i].taskId != 6)
            updateObjectForwardSpeed(i);
    }
}

s32 checkObjectFloorApproach(s32 objectSlot)
{
    SceneObject *e = sceneObjectSlots[objectSlot];
    PrimaryFlightProfile *q = primaryObjectBindings[objectSlot].flightParams;
    s32 lim = primaryObjectBindings[objectSlot].behaviorParams->floorY;
    s32 y = e->position.vy;
    s32 t;
    s32 a;
    s32 b;

    if (lim < y) {
        return 2;
    }
    if (e->velocity.vy <= 0) {
        return 0;
    }
    t = (lim - y) / e->velocity.vy;
    if (t < 0) {
        return 2;
    }
    a = e->rotation.vz / ((s16)q->baseRollRate >> 1);
    if (a < 0) {
        a = -a;
    }
    b = -e->rotation.vx / ((s16)q->maxPitchRate >> 1);
    if (b < 0) {
        b = 0;
    }
    a += b + 2;
    return a >= t;
}

s32 checkObjectCeilingApproach(s32 objectSlot)
{
    SceneObject *e = sceneObjectSlots[objectSlot];
    PrimaryFlightProfile *q = primaryObjectBindings[objectSlot].flightParams;
    s32 lim = primaryObjectBindings[objectSlot].behaviorParams->ceilingY;
    s32 y = e->position.vy;
    s32 t;
    s32 a;
    s32 b;

    if (y < lim) {
        return 2;
    }
    if (e->velocity.vy >= 0) {
        return 0;
    }
    t = (lim - y) / e->velocity.vy;
    if (t < 0) {
        return 2;
    }
    a = e->rotation.vz / ((s16)q->baseRollRate >> 1);
    if (a < 0) {
        a = -a;
    }
    b = -e->rotation.vx / ((s16)q->minPitchRate >> 1);
    if (b < 0) {
        b = 0;
    }
    a += b + 2;
    return a >= t;
}

s32 checkMissionBoundary(s32 objectSlot)
{
    SceneObject *e = sceneObjectSlots[objectSlot];
    s32 x;
    s32 y;
    s32 z;
    s32 z2;

    x = e->position.vx;
    if (x < missionParameters->minX || x > missionParameters->maxX || (z = e->position.vz) < missionParameters->minZ || z > missionParameters->maxZ) {
        return 2;
    }
    x += e->velocity.vx << 8;
    z2 = z + (e->velocity.vz << 8);
    if (x < missionParameters->minX || x > missionParameters->maxX || z2 < missionParameters->minZ || z2 > missionParameters->maxZ) {
        return 1;
    }
    y = e->position.vy + (e->velocity.vy << 8);
    if (CURRENT_MISSION == 0x2A) {
        if (y > 0x3A98000) {
            return 1;
        }
        if (y < (s32)0xF15A0000) {
            return 1;
        }
    }
    if (CURRENT_MISSION == 0x3A && y > (s32)0xFFD00000) {
        return 1;
    }
    return 0;
}

s32 updateTaskBoundsFlags(s32 objectSlot)
{
    SceneObject *e = sceneObjectSlots[objectSlot];
    ObjectController *p = &objectControllers[objectSlot];
    VECTOR tgt;

    p->flags |= 0x3000000;
    if (p->taskId == 2 || p->taskId == 4 || p->taskId == 9 || p->taskId == 0xA) {
        tgt = sceneObjectSlots[p->stepTargetSlot]->position;
    } else {
        tgt = p->stepTargetPoint;
    }
    if (tgt.vx + p->outerHalfWidth >= e->position.vx && tgt.vx - p->outerHalfWidth <= e->position.vx && tgt.vz + p->outerHalfWidth >= e->position.vz && tgt.vz - p->outerHalfWidth <= e->position.vz) {
        p->flags &= ~0x1000000;
    }
    if (p->taskId == 2 || p->taskId == 4 || p->taskId == 9 || p->taskId == 0xA) {
        if (tgt.vx + p->innerHalfWidth >= e->position.vx && tgt.vx - p->innerHalfWidth <= e->position.vx && tgt.vz + p->innerHalfWidth >= e->position.vz && tgt.vz - p->innerHalfWidth <= e->position.vz
            && tgt.vy + 0x800000 >= e->position.vy && tgt.vy - 0x800000 <= e->position.vy) {
            p->flags &= ~0x2000000;
        }
    } else {
        if (tgt.vx + p->innerHalfWidth >= e->position.vx && tgt.vx - p->innerHalfWidth <= e->position.vx && tgt.vz + p->innerHalfWidth >= e->position.vz && tgt.vz - p->innerHalfWidth <= e->position.vz) {
            p->flags &= ~0x2000000;
        }
    }
    return 0;
}

s32 processPrimaryAttackRequests(void)
{
    ObjectController *p;
    s32 i;

    for (i = 2; i < 0x20; i++) {
        p = &objectControllers[i];
        if (!(~objectSlotFlags[i] & 0x10000)) {
            objectSlotFlags[i] &= ~0x10000;
            if (p->pursuitTargetSlot == 0xFF) {
                return 0;
            }
            if (updatePrimaryGun(i) == 1) {
                updatePrimaryLauncher(i);
            }
        }
    }
#ifdef REGION_INTERNATIONAL
    return 0;
#endif
}

void emitTerrainClippedForwardLine(VECTOR *, SVECTOR *, s32, s32);

s32 updatePrimaryGun(s32 i)
{
    s32 score = 0;
    ObjectController *p = &objectControllers[i];
    SceneObject *obj = sceneObjectSlots[i];
    PrimaryGunProfile *rule = primaryObjectBindings[i].gunParams;
    VECTOR *pos;

    if (!rule)
        return 1;
    if (p->targetDistance < rule->rangeLimit) {
        switch (primaryObjectBindings[i].behaviorParams->behaviorMode) {
        case 0:
            if (p->targetAngle > 0x800 && p->targetAngle < 0x2000)
                score++;
            break;
        case 1:
            if (p->targetAngle > 0x100 && p->targetAngle < 0x1000)
                score++;
            break;
        case 2:
            if (p->targetAngle < 0x1000)
                score++;
            break;
        case 3:
            if (p->targetAngle < 0x1000)
                score++;
            break;
        }
        switch (rule->gunKind) {
        case 1:
            if ((p->weaponCounters.word & 0x41) == 0x40)
                score++;
            break;
        case 2:
            if ((p->weaponCounters.word & 0x43) == 0x40)
                score++;
            break;
        case 3:
            if ((p->weaponCounters.word & 0x27) == 0x20)
                score++;
            break;
        case 4:
            if ((p->weaponCounters.word & 0x41) == 0x40)
                score++;
            break;
        case 6:
            if ((p->weaponCounters.word & 0x13) == 0x10)
                score++;
            break;
        case 5:
            if ((p->weaponCounters.word & 0x50) == 0x50) {
                u32 count = p->weaponCounters.parts.count;
                pos = &obj->position;
                if (count & 1)
                    score++;
                emitTerrainClippedForwardLine(pos, &obj->rotation, (count & 0xF) << 6, 0);
                if ((p->weaponCounters.parts.count & 0xF) == 0)
                    playGameSampleAtPosition(0xD, pos, 0);
            }
            break;
        default:
            break;
        }
        if (score == 2) {
            queueParticleKind(obj->flags, (ObjectPose *)&obj->position, &obj->velocity, rule->gunKind - 1);
        }
    } else {
        p->weaponCounters.parts.count = 0;
        return 1;
    }
    p->weaponCounters.parts.count++;
    return 0;
}

WeaponProjectile *spawnPresetMissile(s32, void *, void *, s32, s32);
WeaponProjectile *spawnBallisticAreaProjectile(s32, void *, void *, s32);
WeaponProjectile *spawnUnguidedProjectile(s32, void *, void *, s32);
WeaponProjectile *spawnQuickLaunchMissile(s32, void *, void *, s32);
s32 spawnTerrainGuidedMissile(s32, void *, void *, s32);

/* The caller ignores v0. Japanese builds leave it unspecified on some paths. */
s32 updatePrimaryLauncher(s32 i)
{
    ObjectController *p = &objectControllers[i];
    SceneObject *obj = sceneObjectSlots[i];
    SceneObject *target = sceneObjectSlots[p->pursuitTargetSlot];
    PrimaryLauncherProfile *cfg = primaryObjectBindings[i].launcherParams;
    PrimaryBehaviorProfile *params = primaryObjectBindings[i].behaviorParams;
    s32 delay;
    s32 kind;
    s32 mode;
    s32 flags;

    if (!cfg || !cfg->launcherKind)
        return 0;
    if (CURRENT_MISSION == 0x17 && stageScene->sceneArgument == 0) {
        if (obj->position.vy > -0x3C00000)
            return 0;
        if (abs(obj->position.vx) < 0x9470000)
            return 0;
        if (abs(obj->position.vz) < 0x9470000)
            return 0;
    }
    if (p->pursuitTargetSlot < 32) {
        u32 one = 1;
        if (particlePools->projectileTargetMaskLo & (one << p->pursuitTargetSlot)) {
            p->weaponCounters.parts.timer = 0;
            return 0;
        }
    } else {
        u32 mask = 1U << (p->pursuitTargetSlot - 32);
        if (particlePools->projectileTargetMaskHi & mask) {
            p->weaponCounters.parts.timer = 0;
            return 0;
        }
    }
    if (p->targetAngle < cfg->targetAngleLimit && p->targetDistance <= cfg->rangeLimit) {
        p->weaponCounters.parts.timer++;
    } else {
        p->weaponCounters.parts.timer = 0;
        return 0;
    }
    delay = params->launchDelayTicks;
    if (obj->flags & 0x80) {
        if (gameDisplayState->difficulty == 0)
            delay *= 2;
        if (gameDisplayState->difficulty >= 2) {
            delay >>= 1;
            if (delay < 60)
                delay = 60;
        }
    }
    if (p->weaponCounters.parts.timer >= delay || (p->pursuitTargetSlot && (~objectSlotFlags[p->pursuitTargetSlot] & 0x400))) {
        kind = cfg->launcherKind;
        if (kind == 3 && (objectSlotFlags[p->pursuitTargetSlot] & 0x400))
            kind = 1;
        switch (kind) {
        case 1:
        case 4:
            if (gameDisplayState->difficulty == 0 && (obj->flags & 0x80))
                mode = 0;
            else
                mode = primaryObjectBindings[i].behaviorParams->behaviorMode;
            switch (mode) {
            case 0:
                flags = 0x8000002;
                break;
            case 1:
                flags = 0x102;
                break;
            case 2:
                flags = 0x10102;
                break;
            case 3:
                if (obj->flags & 0x40)
                    flags = 0x20202;
                else if (gameDisplayState->difficulty == 3)
                    flags = 0x20202;
                else
                    flags = 0x10202;
                break;
            default:
                flags = 0x10202;
                break;
            }
            spawnPresetMissile(obj->flags, &obj->position, &obj->velocity, target->flags, flags);
            break;
        case 2:
            spawnQuickLaunchMissile(obj->flags, &obj->position, &obj->velocity, target->flags);
            break;
        case 3:
            spawnTerrainGuidedMissile(obj->flags, &obj->position, &obj->velocity, target->flags);
            break;
        case 8:
            spawnUnguidedProjectile(obj->flags, &obj->position, &obj->velocity, target->flags);
            break;
        case 9:
            spawnBallisticAreaProjectile(obj->flags, &obj->position, &obj->velocity, target->flags);
            break;
        }
        p->weaponCounters.parts.timer = 0;
#ifndef REGION_INTERNATIONAL
        if (objectSlotFlags[i] & 0x800000) {
            if ((sceneObjectSlots[i]->flags & 0x40) && p->pursuitTargetSlot < 32)
                requestPanelCue(3, 0, primaryObjectBindings[i].kindParams->panelCueSelector);
            if (sceneObjectSlots[i]->flags & 0x80)
                requestPanelCue(7, 0, primaryObjectBindings[i].kindParams->panelCueSelector);
        }
#endif
    }
    if (p->pursuitTargetSlot)
        return 0;
    if (p->weaponCounters.parts.timer > (delay >> 1) && p->weaponCounters.parts.timer < params->launchDelayTicks)
        objectViewState.warningFlags |= 1;
#ifdef REGION_INTERNATIONAL
    return 0;
#else
    if (p->weaponCounters.parts.timer == (delay >> 2)) {
        if ((objectSlotFlags[i] & 0x800000) && (obj->flags & 0x80))
            requestPanelCue(6, 0, primaryObjectBindings[i].kindParams->panelCueSelector);
        else
            requestPanelCue(0, 0, 0);
    }
#endif
}

void updateNearestObjectVoices(void)
{
    s32 id[2] = { -1, -1 };
    s32 out[2];
    s32 dist[2] = { 0x8000, 0x8000 };
    s32 i;
    s32 d;

    for (i = 2; i < 0x20; i++) {
        if (!(~objectSlotFlags[i] & 1) && !(objectSlotFlags[i] & 0x400000)) {
            if (objectSlotState[i]->projectionFlags & 0x10000) {
                d = worldDistance(&stageScene->activeCamera->positionX, &sceneObjectSlots[i]->position);
            } else {
                d = 0x8000;
            }
            if (d < dist[0]) {
                dist[1] = dist[0];
                dist[0] = d;
                id[1] = id[0];
                id[0] = i;
            } else if (d < dist[1]) {
                dist[1] = d;
                id[1] = i;
            }
            if (dist[0] == 0x8000) {
                id[0] = -1;
            }
            if (dist[1] == 0x8000) {
                id[1] = -1;
            }
        }
    }
    assignTrackedSlots(id, out);
    if (trackedSlots[0].objectIndex != -1) {
        trackedSlots[0].pose = *(ObjectPose *)&sceneObjectSlots[trackedSlots[0].objectIndex]->position;
    }
    if (trackedSlots[1].objectIndex != -1) {
        trackedSlots[1].pose = *(ObjectPose *)&sceneObjectSlots[trackedSlots[1].objectIndex]->position;
    }
    updateTrackedVoices(&stageScene->activeCamera->positionX);
}

#ifdef REGION_INTERNATIONAL
/* Later parts of a mission keep the path and events in place. */
static struct {
    u16 ticks;
    s16 samples;
    u8 count;
} savedDebrief;
#endif

void initDebriefReplay(void)
{
    ReplayData *p = &gameDisplayState->replay;
    VECTOR *pos;
    s32 x;
    s32 z;

    p->f0 = 0;
    p->f1 = 0;
#ifndef REGION_INTERNATIONAL
    p->frames.ticks = 0;
#endif
    p->mission = gameDisplayState->missionSlot;
    p->nextMissionSlot = gameDisplayState->missionSlot;
    p->rank = 4;
#ifdef REGION_INTERNATIONAL
    gameDisplayState->resultTextGroup = 0;
    p->frames.ticks = 0;
    p->samples = 0;
    p->count = 0;
    if (activeMissionId == 58 || activeMissionId == 59 || activeMissionId == 54) {
        p->frames.ticks = savedDebrief.ticks;
        missionPhaseState->frames.word = savedDebrief.ticks;
        p->samples = savedDebrief.samples;
        p->count = savedDebrief.count;
        return;
    }
#else
    p->count = 0;
    p->samples = 0;
    *((u8 *)gameDisplayState + 0x956) = 0;
#endif
    pos = &sceneObjectSlots[0]->position;
    x = ((pos->vx >> 12) + 0x40000) >> 11;
    if (x < 0) {
        x = 0;
    }
    if (x >= 0x100) {
        x = 0xFF;
    }
    p->path[p->samples][0] = x;
    z = ((pos->vz >> 12) + 0x40000) >> 11;
    if (z < 0) {
        z = 0;
    }
    if (z >= 0x100) {
        z = 0xFF;
    }
    p->path[p->samples][1] = z;
}

void sampleDebriefPath(void)
{
    ReplayData *p = &gameDisplayState->replay;
    VECTOR *pos = &sceneObjectSlots[0]->position;
    s32 v;

    if (*(s32 *)&stageScene->sceneTicks % 120 == 0 && p->samples < 450) {
        v = ((pos->vx >> 12) + 0x40000) >> 11;
        if (v < 0) {
            v = 0;
        }
        if (v >= 0x100) {
            v = 0xFF;
        }
        p->path[p->samples][0] = v;
        v = ((pos->vz >> 12) + 0x40000) >> 11;
        if (v < 0) {
            v = 0;
        }
        if (v >= 0x100) {
            v = 0xFF;
        }
        p->path[p->samples][1] = v;
        p->samples++;
    }
    p->frames.ticks++;
}

void recordDebriefEvent(s32 objectSlot)
{
    ReplayData *p = &gameDisplayState->replay;
    SceneObject *obj = sceneObjectSlots[objectSlot];
    ReplayEvent *e = &gameDisplayState->replay.events[p->count];
    s32 v;
#ifdef REGION_INTERNATIONAL
    enum { GROUP_TYPE = 0x3F, FIRST_ICON = 0x40, SECOND_ICON = 0x41, OPPONENT_TYPE = 0x15 };
#else
    enum { GROUP_TYPE = 0x2D, FIRST_ICON = 0x30, SECOND_ICON = 0x31, OPPONENT_TYPE = 0x1B };
#endif

    e->id = obj->objectTypeId;
    if (~objectSlotFlags[objectSlot] & 0x800) {
        return;
    }
    if (obj->objectTypeId == GROUP_TYPE) {
        s32 mission = CURRENT_MISSION;

        missionPhaseState->type2DEventCount++;
        if (missionPhaseState->type2DEventCount < 4) {
            return;
        }
        if (mission != 0x11 && mission != 0x1F && mission != 0x26 && mission != 0x2E && mission != 0x34) {
            return;
        }
    }
    if (~obj->flags & 0x80) {
        e->id = 0x74;
    } else if (e->id == FIRST_ICON) {
        e->id = 0x72;
    } else if (e->id == SECOND_ICON) {
        e->id = 0x73;
    } else if (e->id >= SECOND_ICON) {
        if (objectSlotFlags[objectSlot] & 0x400) {
            e->id = 0x70;
        } else {
            e->id = 0x71;
        }
    }
    if (CURRENT_MISSION == 0x21 && obj->objectTypeId == OPPONENT_TYPE) {
        e->color = 1;
        missionPhaseState->opponentScore++;
    } else if (objectSlotFlags[objectSlot] & 0x100) {
        if (!(obj->hitSourceFlags & 0x3F)) {
            e->color = 4;
            missionPhaseState->playerScore++;
        } else {
            e->color = 1;
            missionPhaseState->opponentScore++;
        }
    } else if (obj->flags & 0x100) {
        e->color = 3;
        if (!(obj->hitSourceFlags & 0x3F)) {
            missionPhaseState->color3PenaltyCount++;
        }
    } else if (!(obj->hitSourceFlags & 0x3F)) {
        e->color = 0;
        missionPhaseState->playerScore++;
    } else if (obj->flags & 0x40) {
        e->color = 2;
    } else {
        e->color = 1;
        missionPhaseState->opponentScore++;
    }
    e->slot = objectSlot;
    v = ((obj->position.vx >> 12) + 0x40000) >> 11;
    if (v < 0) {
        v = 0;
    }
    if (v > 0xFF) {
        v = 0xFF;
    }
    e->x = v;
    v = ((obj->position.vz >> 12) + 0x40000) >> 11;
    if (v < 0) {
        v = 0;
    }
    if (v > 0xFF) {
        v = 0xFF;
    }
    e->y = v;
    e->time = p->frames.ticks / 30;
    p->count++;
}

void finishDebriefReplay(void)
{
    ReplayData *p = &gameDisplayState->replay;

    p->rank = calculateMissionRank();
    p->frames.ticks = missionPhaseState->frames.low;
#ifdef REGION_INTERNATIONAL
    if (activeMissionId == 39 || activeMissionId == 58 || activeMissionId == 34) {
        savedDebrief.ticks = p->frames.ticks;
        savedDebrief.samples = p->samples;
        savedDebrief.count = p->count;
    }
#endif
}

s32 findLastColorZeroSlot(void)
{
    ReplayEvent *e;
    s32 i;

    for (i = gameDisplayState->replay.count - 1; i >= 0; i--) {
        e = &gameDisplayState->replay.events[i];
        if (e->color == 0) {
            return e->slot;
        }
    }
    return -1;
}

s32 applyTerrainTileChanges(s32 changeSet)
{
    TerrainTileChange *p = &terrainTileChanges[terrainTileChangeStarts[changeSet]];

    while (p->present != 0) {
        updateTerrainCellModel(p->column, p->row, p->replacementModel);
        p++;
    }
    return 0;
}

s32 initMissionTerrainTiles(void)
{
    TerrainTileChange *p;
    s32 i;

    for (i = 0; i < 0x20; i++) {
        p = &terrainTileChanges[terrainTileChangeStarts[i]];
        while (p->present != 0) {
            updateTerrainCellModel(p->column, p->row, p->initialModel);
            p++;
        }
    }
    return 0;
}

#ifndef REGION_INTERNATIONAL
void resetPanelCue(void)
{
    panelCue.state = 1;
    panelCue.flags = 0;
    panelCue.sampleId = 0xFF;
    panelCue.delayTicks = -1;
    panelCue.voiceId = 0xFF;
    panelCue.portraitSelector = 0;
}

s32 getPanelCueMaskBit(s32 selector, s32 mission, s32 cue);

/* All callers supply events 0 through 9. */
s32 requestPanelCue(s32 event, s32 delay, u8 selector)
{
    s32 mission = gameDisplayState->missionSlot;
    u8 cue;
    s32 index;
    u32 mask;

    if (~stageScene->sceneState & 4)
        return 0;
    if (panelCue.state != 1)
        return 0;
    switch (event) {
    case 0:
        if (stageScene->sceneTicks & 7)
            return 0;
        if (~panelCue.flags & 0x10) {
            selector = missionCueSelectors[mission * 11 + 0];
            if (!selector)
                return 0;
            cue = 0x68;
            panelCue.flags |= 0x10;
        } else if (~panelCue.flags & 0x20) {
            selector = missionCueSelectors[mission * 11 + 1];
            if (!selector)
                return 0;
            cue = 0x69;
            panelCue.flags |= 0x20;
        } else {
            return 0;
        }
        break;
    case 1:
        if (stageScene->sceneTicks & 3)
            return 0;
        if (~panelCue.flags & 0x40) {
            selector = missionCueSelectors[mission * 11 + 2];
            if (!selector)
                return 0;
            cue = 0x6A;
            panelCue.flags |= 0x40;
        } else if (~panelCue.flags & 0x80) {
            selector = missionCueSelectors[mission * 11 + 3];
            if (!selector)
                return 0;
            cue = 0x6B;
            panelCue.flags |= 0x80;
        } else {
            return 0;
        }
        break;
    case 2:
        if (stageScene->sceneTicks & 3)
            return 0;
        if (panelCue.flags & 0x100)
            return 0;
        selector = missionCueSelectors[mission * 11 + 4];
        if (!selector)
            return 0;
        cue = 0x6C;
        panelCue.flags |= 0x100;
        break;
    case 3:
        if (stageScene->sceneTicks & 3)
            return 0;
        if (selector >= 7)
            return 0;
        index = panelCueSlots[selector];
        if (selector != missionCueSelectors[index + mission * 11])
            return 0;
        if (index == 0xFF)
            return 0;
        mask = 1U << index;
        if (panelCue.flags & mask)
            return 0;
        cue = panelCueIds[index];
        panelCue.flags |= mask;
        break;
    case 4:
        if (stageScene->sceneTicks & 7)
            return 0;
        if (panelCue.flags & 0x200)
            return 0;
        if (selector != missionCueSelectors[mission * 11 + 9])
            return 0;
        panelCue.flags |= 0x200;
        cue = 0x75;
        break;
    case 5:
        if (stageScene->sceneTicks & 7)
            return 0;
        if (panelCue.flags & 0x400)
            return 0;
        if (selector != missionCueSelectors[mission * 11 + 10])
            return 0;
        panelCue.flags |= 0x400;
        cue = 0x76;
        break;
    case 6:
        if (stageScene->sceneTicks & 7)
            return 0;
        if (!getPanelCueMaskBit(selector, mission, 6))
            return 0;
        if (selector == 1 && (~panelCue.flags & 0x800)) {
            cue = 0x78;
            panelCue.flags |= 0x800;
        } else if (selector == 4 && (~panelCue.flags & 0x1000)) {
            cue = 0x79;
            panelCue.flags |= 0x1000;
        } else {
            return 0;
        }
        break;
    case 7:
        if (stageScene->sceneTicks & 3)
            return 0;
        if (!getPanelCueMaskBit(selector, mission, 7))
            return 0;
        if (selector == 1 && (~panelCue.flags & 0x2000)) {
            cue = 0x7A;
            panelCue.flags |= 0x2000;
        } else if (selector == 4 && (~panelCue.flags & 0x4000)) {
            cue = 0x7B;
            panelCue.flags |= 0x4000;
        } else {
            return 0;
        }
        break;
    case 8:
        if (stageScene->sceneTicks & 15)
            return 0;
        if (!getPanelCueMaskBit(selector, mission, 8))
            return 0;
        if (selector == 1 && (~panelCue.flags & 0x8000)) {
            cue = 0x7C;
            panelCue.flags |= 0x8000;
        } else if (selector == 4 && (~panelCue.flags & 0x10000)) {
            cue = 0x7D;
            panelCue.flags |= 0x10000;
        } else {
            return 0;
        }
        break;
    case 9:
        if (stageScene->sceneTicks & 7)
            return 0;
        if (!getPanelCueMaskBit(selector, mission, 9))
            return 0;
        if (selector == 1 && (~panelCue.flags & 0x20000)) {
            cue = 0x7E;
            panelCue.flags |= 0x20000;
        } else if (selector == 4 && (~panelCue.flags & 0x40000)) {
            cue = 0x7F;
            panelCue.flags |= 0x40000;
        } else {
            return 0;
        }
        break;
    }
    panelCue.sampleId = cue;
    panelCue.delayTicks = delay;
    panelCue.portraitSelector = selector;
    return 1;
}

s32 getPanelCueMaskBit(s32 selector, s32 mission, s32 cue)
{
    if (mission < 0x1F) {
        return 0;
    }
    if (mission == 0x1F) {
        mission = 0;
    } else if (mission == 0x20) {
        mission = 1;
    } else if (mission == 0x21) {
        mission = 2;
    } else if (mission == 0x26) {
        mission = 3;
    } else if (mission == 0x27) {
        mission = 4;
    } else if (mission == 0x2F) {
        mission = 5;
    } else if (mission == 0x30) {
        mission = 6;
    } else if (mission == 0x35) {
        mission = 7;
    } else if (mission == 0x3A) {
        mission = 8;
    } else {
        return 0;
    }
    if (selector == 1) {
        if (cue == 6) {
            return panelCueMasks[mission] & 0x10000000;
        }
        if (cue == 7) {
            return panelCueMasks[mission] & 0x100000;
        }
        if (cue == 8) {
            return panelCueMasks[mission] & 0x1000;
        }
        if (cue == 9) {
            return panelCueMasks[mission] & 0x10;
        }
    } else if (selector == 4) {
        if (cue == 6) {
            return panelCueMasks[mission] & 0x1000000;
        }
        if (cue == 7) {
            return panelCueMasks[mission] & 0x10000;
        }
        if (cue == 8) {
            return panelCueMasks[mission] & 0x100;
        }
        if (cue == 9) {
            return panelCueMasks[mission] & 1;
        }
    }
    return 0;
}

s32 updatePanelCue(void)
{
    if (panelCue.state == 1 && panelCue.delayTicks >= 0) {
        if (getRadioCueState() != 0 || (getPlayerControlFlags() & 0x7000)) {
            panelCue.delayTicks = -1;
        }
    }
    if (panelCue.state == 2) {
        if (getRadioCueState() != 0) {
            requestGameVoiceKeyOff(panelCue.voiceId);
            hidePanelPortrait(0);
            panelCue.state = 1;
            panelCue.delayTicks = -1;
            panelCue.voiceId = 0xFF;
        } else if (getGameVoiceState(panelCue.voiceId) == 0 || panelCue.voiceId == 0xFF) {
            hidePanelPortrait(1);
            panelCue.state = 1;
            panelCue.delayTicks = -1;
            panelCue.voiceId = 0xFF;
        }
    }
    if (panelCue.delayTicks == 0 && (stageScene->sceneState & 4) && panelCue.state == 1) {
        panelCue.voiceId = playGameSample(panelCue.sampleId);
        setPanelPortrait(panelCueLabels[panelCue.portraitSelector], 0x10C, 0x1E);
        panelCue.state = 2;
        panelCue.delayTicks = -1;
    }
    if (panelCue.delayTicks == 0xC) {
        if (panelCue.state == 1 && getRadioCueState() == 0) {
            playGameSample(0x35);
        }
    }
    if (panelCue.delayTicks >= 0) {
        panelCue.delayTicks--;
    }
}
#endif
