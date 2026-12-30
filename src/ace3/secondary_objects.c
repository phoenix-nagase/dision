#include "ace3/secondary_control.h"

unsigned char secondarySourceVoice;
unsigned char nearestSecondarySlot;
s32 waypointEventFlags;
int nearestSecondaryDistance;
short formationCounters[3];
short selectedFormation;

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
        SceneObject *o = extendedSceneObjects[i];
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

s32 updateSecondaryObjectSlot(s32 secondaryIndex)
{
    SecondaryObjectBinding *r = &secondaryObjectBindings[secondaryIndex];
    s32 i = secondaryIndex + 0x20;
    SecondaryFrameSequence *q = r->sequenceParams;
    if (objectSlotFlags[i] & 0x20000) {
        advanceSecondaryFrameSequence(secondaryIndex);
    }
    if (~objectSlotFlags[i] & 1) {
        checkInactiveSecondaryRemoval(secondaryIndex);
        return 0;
    }
    if (q != 0 && q->startTrigger == 1 && q->frameCount != 0) {
        objectSlotFlags[i] |= 0x20000;
    }
    handleSecondaryObjectHpDepletion(secondaryIndex);
    if (~objectSlotFlags[i] & 1) {
        return 0;
    }
    updateSecondaryMovement(secondaryIndex);
    if (stageScene->sceneState == 4 && r->attackParams != 0) {
        updateSecondaryAttack(secondaryIndex);
    }
#ifdef REGION_INTERNATIONAL
    return 0;
#endif
}

SecondaryUpdateResult advanceSecondaryFrameSequence(s32 secondaryIndex)
{
    SceneObject *o = extendedSceneObjects[secondaryIndex];
    SecondaryObjectBinding *r = &secondaryObjectBindings[secondaryIndex];
    SecondaryFrameSequence *q = r->sequenceParams;
    s32 i = secondaryIndex + 0x20;
    if (q == 0 && q->endMode == 0) {
#ifdef REGION_INTERNATIONAL
        return;
#else
        return 0;
#endif
    }
    o->modelFlags |= 4;
    o->modelFrameQ12 = (o->frameTicks << 12) / q->frameDurations[o->sequenceFrame] + (o->sequenceFrame << 12);
    o->frameTicks += o->frameStep;
    if (q->frameDurations[o->sequenceFrame] < o->frameTicks) {
        o->frameTicks -= q->frameDurations[o->sequenceFrame];
        o->sequenceFrame++;
    } else if (o->frameTicks < 0) {
        o->sequenceFrame--;
        if (o->sequenceFrame >= 0) {
            o->frameTicks = q->frameDurations[o->sequenceFrame];
        }
    }
    if (o->sequenceFrame == q->frameCount - 1) {
        if (q->endMode == 1) {
            objectSlotFlags[i] &= ~0x20000;
        } else if (q->endMode == 2) {
            objectSlotFlags[i] &= ~0x20000;
            startSecondaryRemovalCountdown(secondaryIndex);
        } else if (q->endMode == 3) {
            o->sequenceFrame = 0;
            o->frameTicks = 0;
        } else {
            s8 n = q->frameCount - 2;
            o->sequenceFrame = n;
            o->frameTicks = q->frameDurations[n];
            o->frameStep = -1;
        }
    }
    if (o->sequenceFrame < 0) {
        if (q->endMode == 4) {
            objectSlotFlags[i] &= ~0x20000;
        }
        if (q->endMode == 5) {
            objectSlotFlags[i] &= ~0x20000;
            startSecondaryRemovalCountdown(secondaryIndex);
        } else {
            o->sequenceFrame = 0;
            o->frameTicks = 0;
            o->frameStep = 1;
        }
    }
}

SecondaryUpdateResult applySecondaryDestruction(s32 secondaryIndex)
{
    SceneObject *o = extendedSceneObjects[secondaryIndex];
    s32 i = secondaryIndex + 0x20;
    SecondaryFrameSequence *q;
    objectSlotFlags[i] &= ~0x20000;
    o->modelFrameQ12 = 0;
    o->modelFlags &= ~4;
    o->motionAndHitFlags &= ~0x80000000;
    q = secondaryObjectBindings[secondaryIndex].sequenceParams;
    if (q == 0) {
#ifdef REGION_INTERNATIONAL
        return;
#else
        return 0;
#endif
    }
    if (q->replacementOrRemoval == 0xFE) {
        startSecondaryRemovalCountdown(secondaryIndex);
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
    emitSecondaryDestructionEffect(secondaryIndex);
}

void startSecondaryRemovalCountdown(s32 secondaryIndex)
{
    SceneObject *o = extendedSceneObjects[secondaryIndex];
    s32 i;
    o->flags &= ~0x10000;
    i = secondaryIndex + 0x20;
    o->flags &= ~0x8000;
    o->flags &= ~0x400;
    objectSlotFlags[i] = (objectSlotFlags[i] & 0xFF000000) | 4;
    objectCountdowns[i] = 0x96;
}

SecondaryUpdateResult emitSecondaryDestructionEffect(s32 secondaryIndex)
{
    SceneObject *o = extendedSceneObjects[secondaryIndex];
    SecondaryFrameSequence *q = secondaryObjectBindings[secondaryIndex].sequenceParams;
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

void checkInactiveSecondaryRemoval(s32 secondaryIndex)
{
    SecondaryObjectBinding *r = &secondaryObjectBindings[secondaryIndex];
    SceneObject *o = extendedSceneObjects[secondaryIndex];
    if (r->movementParams->movementKind == 6 && o->movementPhase == 0) {
        startSecondaryRemovalCountdown(secondaryIndex);
    }
}

SecondaryUpdateResult handleSecondaryObjectHpDepletion(s32 secondaryIndex)
{
    SceneObject *o = extendedSceneObjects[secondaryIndex];
    s32 i = secondaryIndex + 0x20;
    if (~objectSlotFlags[i] & 1) {
#ifdef REGION_INTERNATIONAL
        return;
#else
        return 0;
#endif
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
            if (gameDisplayState->targetTrackingEnabled & 1) {
                tryStartTargetTrackingCamera(o->flags);
            }
#ifdef REGION_INTERNATIONAL
            if (CURRENT_MISSION == 0x16 && (o->objectTypeId == 0x56 || o->objectTypeId == 0x57)) {
#else
            if (CURRENT_MISSION == 0x16 && o->objectTypeId == 0x46) {
#endif
                selectDisplayMessage(0x2E);
            } else if (o->flags & 0x80) {
                selectDisplayMessage(7);
            }
        }
        recordDebriefEvent(i);
        objectSlotFlags[i] = (objectSlotFlags[i] & 0xFF000000) | 2;
        applySecondaryDestruction(secondaryIndex);
        if (secondaryObjectBindings[secondaryIndex].destructionScript != 0) {
            runMissionScript((u8 *)secondaryObjectBindings[secondaryIndex].destructionScript);
        }
    }
}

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
} SecondaryMovementParams;

/* PROTO: Japanese builds return zero on early exit only. The caller ignores the result. */
SecondaryUpdateResult updateSecondaryMovement(s32 secondaryIndex)
{
    SecondaryObjectBinding *e = &secondaryObjectBindings[secondaryIndex];
    SceneObject *o = extendedSceneObjects[secondaryIndex];
    SecondaryMovementParams *q = (SecondaryMovementParams *)e->movementParams;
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
    SceneObject *p;

    if (objectSlotFlags[secondaryIndex + 0x20] & 0x400000) {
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
        if (o->movementPhase == 0 || o->movementPhase == 3) {
            o->velocity.vy -= 0x100;
        } else {
            o->velocity.vy += 0x100;
        }
        o->movementTicks++;
        if (o->movementTicks == 0x40) {
            o->movementPhase++;
            if (o->movementPhase == 4) {
                o->movementPhase = 0;
            }
            o->movementTicks = 0;
        }
        o->velocity.vx = 0;
        o->velocity.vz = 0;
        break;
    case 4:
        if (o->movementPhase == 0) {
            a = o->position;
            b.vx = q->firstWaypointOrDepthThreshold[0];
            b.vy = q->firstWaypointOrDepthThreshold[1];
            b.vz = q->firstWaypointOrDepthThreshold[2];
        } else if (o->movementPhase == 1) {
            a = o->position;
            b.vx = q->secondWaypoint[0];
            b.vy = q->secondWaypoint[1];
            b.vz = q->secondWaypoint[2];
        } else {
            if (o->movementPhase != 2 && CURRENT_MISSION == 0x2B) {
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
        if (o->movementPhase < 3 && r < q->speed) {
            o->movementPhase++;
        }
        if (CURRENT_MISSION == 0x2B && o->movementPhase == 3 && r == 0) {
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
        if (o->movementPhase == 0) {
            b5.vx = q->firstWaypointOrDepthThreshold[0];
            b5.vy = q->firstWaypointOrDepthThreshold[1];
            b5.vz = q->firstWaypointOrDepthThreshold[2];
        } else if (o->movementPhase == 1) {
            b5.vx = q->secondWaypoint[0];
            b5.vy = q->secondWaypoint[1];
            b5.vz = q->secondWaypoint[2];
        }
        if (computeWaypointDirectionAndDistance(&o->position, &b5, &out5) < q->speed) {
            if (o->movementPhase == 0) {
                o->movementPhase = 1;
            } else {
                o->movementPhase = 0;
            }
        }
        o->velocity.vx = (q->speed * out5.vx) >> 14;
        o->velocity.vy = (q->speed * out5.vy) >> 14;
        o->velocity.vz = (q->speed * out5.vz) >> 14;
        break;
    case 6:
        o->modelFlags |= 4;
        if (o->movementPhase == 0) {
            o->velocity.vx = 0;
            o->velocity.vy = q->verticalVelocity;
            o->velocity.vz = 0;
            if (o->position.vy - q->firstWaypointOrDepthThreshold[1] >= -0x100000) {
                o->modelFrameQ12 = 0x3000;
            }
            if (o->position.vy >= q->firstWaypointOrDepthThreshold[1]) {
                o->position.vy = q->firstWaypointOrDepthThreshold[1];
                o->modelFrameQ12 = 0x1000;
                o->movementPhase = 1;
                o->frameTicks = 0;
            }
        } else if (o->movementPhase == 1) {
            if (o->frameTicks < 0x20) {
                o->modelFrameQ12 = 0x2000;
            } else if (o->frameTicks < 0x40) {
                o->modelFrameQ12 = 0x3000;
            } else {
                o->movementPhase = 2;
                o->frameStep = 0x200;
            }
            o->frameTicks++;
        } else if (o->movementPhase == 2) {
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
                o->frameStep = -0x200;
            } else if ((s16)o->modelFrameQ12 == 0x2000) {
                o->frameStep = 0x200;
            }
            o->modelFrameQ12 += o->frameStep;
        }
        break;
    case 7:
        v.vx = sceneObjectSlots[0]->position.vx >> 12;
        v.vy = sceneObjectSlots[0]->position.vy >> 12;
        v.vz = sceneObjectSlots[0]->position.vz >> 12;
        if (v.vx > -0x5000 && v.vx < -0x4800 && v.vy > -0x400 && v.vz < -0x1800 && v.vz > -0x5800) {
            if (~o->modelFlags & 4) {
                objectSlotFlags[secondaryIndex + 0x20] |= 0x20000;
            }
        }
        break;
    case 8:
        if (o->position.vz - sceneObjectSlots[0]->position.vz < q->firstWaypointOrDepthThreshold[0]) {
            if (~o->modelFlags & 4) {
                objectSlotFlags[secondaryIndex + 0x20] |= 0x20000;
            }
        }
        break;
    case 9:
        p = sceneObjectSlots[0];
        if (secondaryIndex == 0) {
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
        o->modelIndex = secondaryObjectBindings[secondaryIndex].definition->modelIndex + (3 - (formationCounters[selectedFormation] >> 12)) * 2;
        o->modelFrameQ12 = formationCounters[selectedFormation] & 0xFFF;
        o->position.vx = actorFormationCenters[selectedFormation].vx + ((secondaryIndex & 1) << 24) - 0x800000;
        o->position.vy = actorFormationCenters[selectedFormation].vy;
        o->position.vz = actorFormationCenters[selectedFormation].vz - ((secondaryIndex >> 1) << 24) + 0x800000;
        break;
    }
}

s32 computeWaypointDirectionAndDistance(VECTOR *origin, VECTOR *destination, VECTOR *direction)
{
    VECTOR d;
    VECTOR m;
    s32 sh = 0;
    s32 len;
    d.vx = destination->vx - origin->vx;
    d.vy = destination->vy - origin->vy;
    d.vz = destination->vz - origin->vz;
    m.vx = abs(d.vx);
    m.vy = abs(d.vy);
    m.vz = abs(d.vz);
    if (m.vx < 0x1000 && m.vy < 0x1000 && m.vz < 0x1000) {
        direction->vx = 0;
        direction->vy = 0;
        direction->vz = 0;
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
    direction->vx = (d.vx << 14) / len;
    direction->vy = (d.vy << 14) / len;
    direction->vz = (d.vz << 14) / len;
    return len << sh;
}

s32 updateSecondaryAttack(s32 secondaryIndex)
{
    SecondaryAttackProfile *c = secondaryObjectBindings[secondaryIndex].attackParams;
    SceneObject *o = extendedSceneObjects[secondaryIndex];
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
    k = o->attackTargetSlot;
    i = secondaryIndex + 0x20;
    if (k == 0xFF) {
        o->attackTargetSlot = chooseObjectParent(i);
        if (o->attackTargetSlot == k) {
            if (o->flags & 0x80) {
                o->attackTargetSlot = 0;
            }
            if (o->attackTargetSlot == k) {
                return 0;
            }
        }
    }
    if (o->attackTargetSlot == 0) {
        d = objectSlotState[i]->playerDistance;
    } else {
        SceneObject *t = sceneObjectSlots[o->attackTargetSlot];
        if (~objectSlotFlags[o->attackTargetSlot] & 1) {
            o->attackTargetSlot = 0xFF;
        }
        d = abs((o->position.vx - t->position.vx) >> 12) + abs((o->position.vy - t->position.vy) >> 12) + abs((o->position.vz - t->position.vz) >> 12);
    }
    if (c->maxAttackDistance < d) {
        o->attackTargetSlot = detachObjectLink(i);
        return 0;
    }
    if (c->weaponKind & 0x10) {
        r = updateSecondaryLauncher(secondaryIndex, d);
    } else {
        r = updateSecondaryGun(secondaryIndex, d);
    }
    if (r != 0) {
        o->attackTargetSlot = detachObjectLink(i);
    }
    return r;
}

s32 updateSecondaryGun(s32 secondaryIndex, s32 distance)
{
    VECTOR d;
    SecondaryAttackProfile *c = secondaryObjectBindings[secondaryIndex].attackParams;
    SceneObject *o = extendedSceneObjects[secondaryIndex];
    SceneObject *t = sceneObjectSlots[o->attackTargetSlot];
    s32 n;
    s32 spread;
    s32 a;
    o->aimPose.position = o->position;
    o->predictedTarget = t->position;
    n = distance / 144;
    o->predictedTarget.vx += t->velocity.vx * n;
    o->predictedTarget.vy += t->velocity.vy * n;
    o->predictedTarget.vz += t->velocity.vz * n;
    o->predictedTarget.vy -= (n * 0x29D * n) >> 1;
    d.vx = (o->predictedTarget.vx - o->position.vx) >> 12;
    d.vy = (o->predictedTarget.vy - o->position.vy) >> 12;
    d.vz = (o->predictedTarget.vz - o->position.vz) >> 12;
    vectorToPitchYaw(&d, &o->aimPose.rotation);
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
        o->aimPose.rotation.vx += rand() % (spread * 2) - spread;
        o->aimPose.rotation.vy += rand() % (spread * 2) - spread;
    }
    a = o->aimPose.rotation.vx - o->rotation.vx;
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
    a = (o->aimPose.rotation.vy - o->rotation.vy) & 0x3FFF;
    if (a < c->yawWrapThreshold) {
        a += 0x4000;
    }
    if (c->maxRelativeYaw < a) {
        return 1;
    }
    if (o->attackPhase == 0) {
        if (o->attackTicks % c->gunIntervalTicks == 0) {
            queueParticleKind(o->flags, &o->aimPose, &particleZeroVelocity, c->weaponKind - 1);
        }
        if (o->attackTicks >= c->attackPhaseTicks) {
            o->attackPhase = 1;
            o->attackTicks = 0;
        }
    } else if (o->attackTicks >= c->cooldownTicks) {
        o->attackPhase = 0;
        o->attackTicks = 0;
    }
    o->attackTicks++;
    return 0;
}

extern ParticlePools *particlePools;
extern VECTOR effectZeroVelocity;

s32 updateSecondaryLauncher(s32 secondaryIndex, u32 distance)
{
    VECTOR d;
    SecondaryAttackProfile *c = secondaryObjectBindings[secondaryIndex].attackParams;
    SceneObject *o = extendedSceneObjects[secondaryIndex];
    u32 id = o->attackTargetSlot;
    SceneObject *t = sceneObjectSlots[id];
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
    phase = o->attackPhase;
    count = o->attackTicks;
    o->attackPhase = 0;
    o->attackTicks = 0;
    o->aimPose.position = o->position;
    o->predictedTarget = t->position;
    d.vx = (o->predictedTarget.vx - o->position.vx) >> 12;
    d.vy = (o->predictedTarget.vy - o->position.vy) >> 12;
    d.vz = (o->predictedTarget.vz - o->position.vz) >> 12;
    vectorToPitchYaw(&d, &o->aimPose.rotation);
    a = o->aimPose.rotation.vx - o->rotation.vx;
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
    a = (o->aimPose.rotation.vy - o->rotation.vy) & 0x3FFF;
    if (a < c->yawWrapThreshold) {
        a += 0x4000;
    }
    if (c->maxRelativeYaw < a) {
        return 1;
    }
    o->attackPhase = phase;
    o->attackTicks = count;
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
    if (o->attackPhase == 0) {
        a = c->attackPhaseTicks;
        if (o->flags & 0x80) {
            if (gameDisplayState->difficulty == 0) {
                a <<= 1;
            }
            if (gameDisplayState->difficulty >= 2) {
                a >>= 1;
            }
        }
        if (o->attackTicks == a >> 1) {
            objectViewState.warningFlags |= 1;
        }
        if (o->attackTicks >= a) {
            switch (c->weaponKind) {
            case 0x11:
            case 0x14:
                spawnPresetMissile(o->flags, &o->aimPose, &effectZeroVelocity, t->flags, flags);
                break;
            case 0x12:
                spawnQuickLaunchMissile(o->flags, &o->aimPose, &effectZeroVelocity, t->flags);
                break;
            case 0x13:
                spawnTerrainGuidedMissile(o->flags, &o->aimPose, &effectZeroVelocity, t->flags);
                break;
            case 0x18:
                spawnUnguidedProjectile(o->flags, &o->aimPose, &effectZeroVelocity, t->flags);
                break;
            case 0x19:
                spawnBallisticAreaProjectile(o->flags, &o->aimPose, &effectZeroVelocity, t->flags);
                break;
            }
            o->attackPhase = 1;
            o->attackTicks = 0;
        }
    } else if (o->attackTicks >= c->cooldownTicks) {
        o->attackPhase = 0;
        o->attackTicks = 0;
    }
    o->attackTicks++;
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

void swapSecondarySequenceRecords(s32 firstIndex, s32 secondIndex)
{
    SecondaryFrameSequence *t = secondaryObjectBindings[firstIndex].sequenceParams;
    secondaryObjectBindings[firstIndex].sequenceParams = secondaryObjectBindings[secondIndex].sequenceParams;
    secondaryObjectBindings[secondIndex].sequenceParams = t;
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
