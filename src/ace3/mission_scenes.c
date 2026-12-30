#include "ace3/scene_flow.h"

int movieArenaMark;
u8 *movieSceneSnapshot;
MissionBlock *missionBlock;

extern void setMissionTransitionCameraMode(void);
extern void selectStageMovie(int, int);
#ifdef REGION_INTERNATIONAL
extern u8 missionIdsBySlot[];
extern void selectStageStream(int, int);
#else
extern int selectStageStream(int, int);
#endif

/* jpn1 mission scripts supply routes 0..5. Initialization and resident
 * overrides also supply 0 and 9. When no low flag is set, this function
 * requires one of those routes. The original has no fallback. */
void dispatchNextMissionScene(void)
{
    s32 next;
    s32 argument;
    s32 route;
    MissionPhaseState *p;
    u8 flags;

    missionPhaseState->dispatchCount++;
    p = missionPhaseState;
    flags = p->pendingFlags;
    if (flags & 1) {
        next = 0x80;
        argument = 0;
        p->pendingFlags = flags & 0xFE;
    } else if (flags & 2) {
        next = 0x100000;
        argument = 0;
        p->pendingFlags = flags & 0xFD;
    } else if (flags & 4) {
        next = 0x200000;
        argument = 0;
        p->pendingFlags = flags & 0xFB;
        setMissionTransitionCameraMode();
    } else {
        route = p->route;
        if (route == 0) {
            next = 2;
            argument = p->nextPhase;
            p->currentPhase = argument;
        } else if (route == 1) {
            next = 0x10;
            argument = p->movieSlot;
            selectStageMovie(CURRENT_MISSION, argument);
        } else if (route == 2) {
            next = 0x4000;
            argument = p->streamSlot;
            selectStageStream(CURRENT_MISSION, argument);
        } else if (route == 3) {
            argument = p->guidanceVariant;
            next = 0x400;
        } else if (route == 4) {
            gameDisplayState->returnSceneIndex = 3;
            next = 0x1000000;
            selectStageStream(CURRENT_MISSION, p->streamSlot);
            argument = 0;
            finishDebriefReplay();
            resetFlightSounds();
        } else if (route == 5) {
            next = 0x2000000;
            finishDebriefReplay();
            gameDisplayState->missionSlot = gameDisplayState->replay.nextMissionSlot;
            resetFlightSounds();
            argument = 0;
#ifdef REGION_INTERNATIONAL
            if (missionPhaseState->route == route && missionIdsBySlot[gameDisplayState->missionSlot] == 0x36) {
                gameDisplayState->stageEntryId = 0x13;
#else
            if (missionPhaseState->route == route && gameDisplayState->missionSlot == 0x36) {
                gameDisplayState->stageEntryId = 0x19;
#endif
                gameDisplayState->gunId = route;
                gameDisplayState->primaryWeaponId = 1;
                gameDisplayState->alternateWeaponId = 1;
            }
        } else if (route == 9) {
            next = 0x800000;
            argument = 0;
            finishDebriefReplay();
            resetFlightSounds();
        }
    }
    requestSceneChange(next, argument);
}

void selectStageMovie(int idx, int off)
{
    gameDisplayState->stageIndex = stageMovieIndices[idx][off];
}

#ifndef REGION_INTERNATIONAL
int selectStageStream(int a0, int a1)
{
    GameDisplayState *ctx = gameDisplayState;
    int v = stageStreamIndices[a0][a1];
    ctx->menuStreamIndex = v;
    return v;
}
#else
void selectStageStream(int mission, int slot)
{
#ifndef REGION_EUR
    if (mission == 1)
        gameDisplayState->menuStreamIndex = 4;
    else if (mission == 9)
        gameDisplayState->menuStreamIndex = 5;
    else if (mission == 13)
        gameDisplayState->menuStreamIndex = 6;
    else if (mission == 14)
        gameDisplayState->menuStreamIndex = 7;
    else if (mission == 43)
        gameDisplayState->menuStreamIndex = 8;
    else if (mission == 45)
        gameDisplayState->menuStreamIndex = 9;
    else if (mission == 47)
        gameDisplayState->menuStreamIndex = 10;
    else
#endif
    if (mission == 46)
        gameDisplayState->menuStreamIndex = 1;
    else if (mission == 54 || mission == 59)
        gameDisplayState->menuStreamIndex = 2;
    else
        gameDisplayState->menuStreamIndex = 0;
}
#endif

void updatePrimaryObjectBehavior(void) {
    objectViewState.warningFlags &= ~1;
    handlePrimaryObjectHpDepletion();
    updateObjectSteps();
    dispatchObjectTasks();
    dispatchObjectActions();
    updateObjectSteering();
    updateNearestObjectVoices();
#ifndef REGION_INTERNATIONAL
    updatePanelCue();
#endif
}

void updateLinkedObjectFlags(void)
{
    int i;
    ObjectController *steps = objectControllers;
    SceneObject **objects = sceneObjectSlots;

    for (i = 2; i < 32; i++) {
        SceneObject *object = objects[i];
        u32 flags;
        u32 cleared;

        object->flags &= 0xFFFF7FFF;
        if ((~object->flags & 0x4000) == 0) {
            cleared = objectSlotFlags[i] & 0xFFFBFFFF;
            objectSlotFlags[i] = cleared;
#ifdef REGION_INTERNATIONAL
            if (object->hitPoints >= 10000 && (object->flags & 0x80)) {
#else
            if (object->hitPoints >= 10000 && (cleared & 0x800000) && (object->flags & 0x80)) {
#endif
                objectSlotFlags[i] = cleared | 0x40000;
            }
            flags = objectSlotFlags[i];
            if ((flags & 0x400000) == 0) {
                if (flags & 1) {
                    int child;

                    if (flags & 0x10)
                        object->flags |= 0x8000;
                    else if (objectSlotState[i]->trackingFlags & 0x80)
                        object->flags |= 0x8000;
                    else if (objects[i]->hitPoints <= 0)
                        object->flags |= 0x8000;
                    else if (steps[i].pursuitTargetSlot == 0)
                        object->flags |= 0x8000;

                    child = objectLinks[i].c;
                    if (child != 0xFF && (objects[child]->flags & 0x40))
                        object->flags |= 0x8000;
                    child = objectLinks[i].d;
                    if (child != 0xFF && (objects[child]->flags & 0x40))
                        object->flags |= 0x8000;
                } else if (flags & 2) {
                    object->flags |= 0x8000;
                }
            }
        }
    }
}

int markObjectDying(int index)
{
    int mask;
    int v;

    mask = 0xFFEFFFFF;
    v = objectSlotFlags[index];
    v = v & ~1;
    v = v & ~0x2000;
    v = v & ~0x1000;
    v = v & ~0x4000;
    v = v & mask;
    v = v | 2;
    objectSlotFlags[index] = v;
    return v;
}

void startObjectRemovalCountdown(int idx)
{
    SceneObject *p;
    int *q;

    p = sceneObjectSlots[idx];
    p->flags &= ~0x200;
    p->flags &= ~0x400;
    p->flags &= 0xFFFF7FFF;
    q = &objectSlotFlags[idx];
    *q &= 0xFF000000;
    p->flags &= ~0x10000;
    *q |= 4;
    objectCountdowns[idx] = 0x96;
}

s32 processPrimaryAttackRequests(void);
void rotateVectorByAngles(VECTOR *m, SVECTOR *r, VECTOR *v);
void recordAndEmitPresetTrailParticle(void *a0, void *a1, int a2);
void recordAndEmitReverseTrailParticle(void *a0, void *a1);

void applyPrimaryObjectMotion(void)
{
    SceneObject *o;
    s32 i;
    s32 m;
#ifdef REGION_INTERNATIONAL
    enum { GROUP_TYPE = 0x3F, DAMAGE_TYPE = 0x14, OPPONENT_TYPE = 0x15,
           TRAIL_TYPE = 0x13, FLAGGED_TYPE = 0x3C };
#else
    enum { GROUP_TYPE = 0x2D, DAMAGE_TYPE = 0x1A, OPPONENT_TYPE = 0x1B,
           TRAIL_TYPE = 0x19, FLAGGED_TYPE = 0x27 };
#endif

    for (i = 2; i < 0x20; i++) {
        o = sceneObjectSlots[i];
        if (~o->flags & 0xC000) {
            continue;
        }
        if (o->motionAndHitFlags & 0x800000) {
            applyOrientationDelta(&o->rotation, &o->orientationDelta);
        }
        if (o->motionAndHitFlags & 0x400000) {
            rotateVectorByAngles(&o->localVelocity, &o->orientationDelta, &o->velocity);
        }
        if (o->motionAndHitFlags & 0x200000) {
            rotateVectorByAngles(&o->localVelocity, &o->rotation, &o->velocity);
        }
        if (o->motionAndHitFlags < 0) {
            o->position.vx += o->velocity.vx;
            o->position.vy += o->velocity.vy;
            o->position.vz += o->velocity.vz;
        }
        o->motionAndHitFlags &= 0xFF000000;
    }
    if (stageScene->sceneState == 4) {
        processPrimaryAttackRequests();
    }
    m = CURRENT_MISSION;
    if (m == 0x20 || m == 0x2F || m == 0x35) {
        for (i = 2; i < 0x20; i++) {
            SceneObject *q = sceneObjectSlots[i];

            if (~q->flags & 0xC000) {
                continue;
            }
            if (q->position.vy < (s32)0xFF4AC000) {
                q->position.vy = 0xFF4AC000;
            }
            if (q->position.vy > (s32)0xFFF9C000) {
                q->position.vy = 0xFFF9C000;
            }
        }
    }
    if (m == 6) {
        for (i = 2; i < 0x20; i++) {
            SceneObject *q = sceneObjectSlots[i];

            if (~q->flags & 0xC000) {
                continue;
            }
            emitSpeedBasedSurfaceTrail(&q->position, &q->velocity, -missionParameters->altitudeOffset);
        }
    }
    if ((m == 0x11 || m == 0x1F || m == 0x26 || m == 0x2E) && missionPhaseState->type2DEventCount >= 3) {
        for (i = 2; i < 0x20; i++) {
            SceneObject *q = sceneObjectSlots[i];

            if (~q->flags & 0xC000) {
                continue;
            }
            if (q->objectTypeId == GROUP_TYPE && (objectSlotFlags[i] & 0x200000)) {
                emitTimedVelocityEffect(&q->position, &q->velocity, stageScene->sceneTicks + i, 3);
                break;
            }
        }
    }
    if (m == 0x1F || m == 0x20 || m == 0x21 || m == 0x26 || m == 0x2E || m == 0x2F || m == 0x30 || m == 0x35) {
        for (i = 2; i < 0x20; i++) {
            o = sceneObjectSlots[i];
            if (~o->flags & 0xC000) {
                continue;
            }
            if (o->objectTypeId == DAMAGE_TYPE) {
                if (((m == 0x21 || m == 0x30 || m == 0x35) && o->hitPoints <= 200 && o->hitPoints > 0) || (m == 0x26 && stageScene->sceneArgument == 1)) {
                    emitTimedVelocityEffect(&o->position, &o->velocity, stageScene->sceneTicks + i, 2);
                    o->modelFlags &= ~8;
                } else if (~missionPhaseState->eventFlags & 2) {
                    if (!(m == 0x26 && stageScene->sceneArgument > 0) && !(m == 0x30 && stageScene->sceneArgument >= 2) && (o->modelFlags & 8)) {
                        recordAndEmitPresetTrailParticle(&o->position, &o->velocity, 2);
                        o->modelFlags &= ~8;
                    }
                }
            }
            if (o->objectTypeId == OPPONENT_TYPE) {
                if ((m == 0x21 || m == 0x2E || m == 0x35) && o->hitPoints <= 200 && o->hitPoints > 0) {
                    emitTimedVelocityEffect(&o->position, &o->velocity, stageScene->sceneTicks + i, 2);
                    o->modelFlags &= ~8;
                }
            }
        }
    }
    if (m == 0x22 || m == 0x36) {
        for (i = 2; i < 0x20; i++) {
            o = sceneObjectSlots[i];
            if (~o->flags & 0xC000) {
                continue;
            }
            if (o->objectTypeId == TRAIL_TYPE && (o->modelFlags & 8)) {
                recordAndEmitPresetTrailParticle(&o->position, &o->velocity, 3);
                o->modelFlags &= ~8;
            }
        }
    }
    if (m == 0x1B) {
        for (i = 2; i < 0x20; i++) {
            SceneObject *q = sceneObjectSlots[i];
            s32 flags;

            if (~q->flags & 0xC000) {
                continue;
            }
            flags = objectSlotFlags[i];
            if (~flags & 1) {
                continue;
            }
            if (q->objectTypeId == FLAGGED_TYPE && (flags & 0x200000)) {
                recordAndEmitReverseTrailParticle(&q->position, &q->velocity);
            }
        }
    }
    if (m == 0x3A) {
        for (i = 2; i < 0x20; i++) {
            SceneObject *q = sceneObjectSlots[i];

            if (~q->flags & 0xC000) {
                continue;
            }
            recordAndEmitPresetTrailParticle(&q->position, &q->velocity, 4);
        }
    }
}

void updatePrimaryObjects(void)
{
    updateLinkedObjectFlags();
    updatePrimaryObjectBehavior();
    applyPrimaryObjectMotion();
}

void initPrimarySceneObjects(void)
{
    SceneObject *p;
    SceneObject **q;

    initPrimaryObjectSlots();
    p = *sceneObjectSlots;
    p->modelIndex = 0;
    q = sceneObjectSlots;
    p->flags = 0x1C240;
    p->position.vx = 0;
    p->position.vy = 0xFFB50000;
    p->position.vz = 0;
    p->rotation.vx = 0;
    p->rotation.vy = 0;
    p->rotation.vz = 0;
    q[1]->flags = 1;
}

void initExtendedSceneObjects(void)
{
    initSecondaryObjectSlots();
}

void bindCameraToPlayerPose(char *a0)
{
    SceneObject **p;
    int v;

    p = sceneObjectSlots;
    *(int *)a0 |= 0x100;
    v = (int)&(*p)->position;
    ((StageCamera *)a0)->positionOffsetX = 0;
    ((StageCamera *)a0)->positionOffsetY = 0;
    ((StageCamera *)a0)->positionOffsetZ = 0;
    ((StageCamera *)a0)->angleOffsetX = 0;
    ((StageCamera *)a0)->angleOffsetY = 0;
    ((StageCamera *)a0)->angleOffsetZ = 0;
    *(int *)(a0 + 0x34) = v;
}

void initMissionRuntime(void)
{
    char *p;

    p = stageScene->missionData;
#ifdef REGION_INTERNATIONAL
    activeMissionId = missionIdsBySlot[gameDisplayState->missionSlot];
#endif
    missionBlock = (MissionBlock *)p;
    if (*(int *)p == 3) {
        missionBlock = (MissionBlock *)((char *)missionBlock +
            ((s32 *)missionBlock)[1 + rand() % 3]);
    }
    initMissionObjects();
    resolveMissionScripts();
    initMissionScriptState();
    initInputSprites();
    initRadioCueQueue();
#ifdef REGION_INTERNATIONAL
    initCaptionStyle();
#endif
    clearDisplayMessage();
    resetSavedPose();
    initDebriefReplay();
    initPrimarySceneObjects();
    initExtendedSceneObjects();
    resetObjectLinks();
    bindCameraToPlayerPose((char *)stageScene->activeCamera);
#ifndef REGION_INTERNATIONAL
    resetPanelCue();
#endif
    resetSecondarySourceVoice();
}

void initMissionPhaseState(void)
{
    resetMissionPhaseClock();
    applyPrimaryObjectEvents();
    applySecondaryObjectEvents();
    initFlightSounds();
    *(u32 *)gameDisplayState |= 0x10000000;
}

void saveSceneForMovie(void) {
    int off;
    int i = 0;
    u_long *p = (u_long *)gameDisplayState;

    off = 0x18C;
    *p = *p | 0x10000000;
    resetParticlePools();
    movieArenaMark = peekResidentArena(i);
    movieSceneSnapshot = allocResidentBytes(0x98C);
    copyWordsForward((int *)movieSceneSnapshot, (int *)stageScene->activeCamera, 0x63);
    do {
        copyWordsForward((int *)(movieSceneSnapshot + off), (int *)sceneObjectSlots[i], 8);
        i++;
        off += 0x20;
    } while (i < 0x40);
}

extern void resetEffectPools(void);

void restoreSceneAfterMovie(int restoreObjects)
{
    StageCamera *p;
    s32 temp[8];
    int i;
    int off;

    p = stageScene->activeCamera;
    copyWordsForward((int *)p, (int *)movieSceneSnapshot, 0x63);
    setCameraRange(p, p->depthCueNear, p->depthCueFar, p->projectionScale, stageScene->rangeThresholds);

    if (restoreObjects != 0) {
        i = 0;
        off = 0x18C;
        for (; i < 0x40; i++, off += 0x20) {
            copyWordsForward(temp, (int *)(movieSceneSnapshot + off), 8);
            {
                SceneObject *q = sceneObjectSlots[i];
                q->flags = temp[0];
                if (i == 0) {
                    resetPlayerFlightAtPose((ObjectPose *)&q->position);
                }
            }
        }
    } else {
        i = 0;
        off = 0x18C;
        for (; i < 0x40; i++, off += 0x20) {
            copyWordsForward((int *)sceneObjectSlots[i],
                          (int *)(movieSceneSnapshot + off), 8);
        }
    }

    setResidentArenaCursor(movieArenaMark);
    resetEffectPools();
    {
        u32 *p60 = (u32 *)gameDisplayState;
        *p60 &= 0xEFFFFFFF;
        resetParticlePools();
    }
    dispatchNextMissionScene();
}

void clearActiveEffectMask(void)
{
    particlePools->weaponProjectileMask = 0;
}

void clearObjectDrawFlags(void) {
    int i;
    for (i = 0; i < 0x40; i++) {
        sceneObjectSlots[i]->flags &= 0xFFFEFFFF;
    }
}

void *readMovieCameraPose(void *a0)
{
    StageCamera *dst = stageScene->activeCamera;

    dst->angleX = ((u16 *)a0)[2];
    dst->angleY = ((u16 *)a0)[3];
    dst->angleZ = ((u16 *)a0)[4];
    dst->positionX = *(s32 *)((char *)a0 + 0xC) << 12;
    dst->positionY = *(s32 *)((char *)a0 + 0x10) << 12;
    dst->positionZ = *(s32 *)((char *)a0 + 0x14) << 12;
    return (char *)a0 + 0x18;
}

void *readCameraCommand(void *command)
{
    StageCamera *view;
    SceneObject **slots;
    SceneObject *target;
    int value, scale, lower, upper, changed, flags, mode;
    union {
        u32 word;
        struct { unsigned op:8, mode:2, slot:6, param:16; } bits;
    } cmd;

    view = stageScene->activeCamera;
    value = *(s16 *)((char *)command + 2);
    scale = view->projectionScale;
    lower = view->depthCueNear;
    upper = view->depthCueFar;
    changed = 0;
    if (value != 0 && scale != value) {
        scale = value;
        changed = 1;
    }
    value = *(s16 *)((char *)command + 4);
    if (value != 0 && lower != value) {
        lower = value;
        changed = 2;
    }
    value = *(s16 *)((char *)command + 6);
    if (value != 0 && upper != value) {
        upper = value;
        changed = 2;
    }
    if (changed == 1) {
        setCameraScale(view, scale);
    } else if (changed == 2) {
        setCameraRange(view, lower, upper, scale, stageScene->rangeThresholds);
    }
    flags = 0x2000;
    cmd.word = *(u32 *)command;
    mode = cmd.bits.mode;
    slots = sceneObjectSlots;
    target = slots[0];
    if (mode != 0) {
        target = slots[cmd.bits.slot];
        if (mode == 1) {
            flags = 1;
        } else if (mode == 2) {
            flags = 2;
        }
    }
    setCameraMode(view, flags, target);
    return (void *)((char *)command + 8);
}

typedef struct {
    u32 commandHeader;
    u16 rotationX;
    u16 rotationY;
    u16 rotationZ;
    u16 fA;
    s32 positionX;
    s32 positionY;
    s32 positionZ;
} Src80039028;

typedef struct {
    s32 flags;
    u8 f4;
    u8 f5;
    u16 f6;
    s32 positionX;
    s32 positionY;
    s32 positionZ;
    s32 f14;
    s16 rotationX;
    s16 rotationY;
    s16 rotationZ;
    s16 f1E;
} Dst80039028;

void *readMovieSlotPoseAndFlag(void *command)
{
    Src80039028 *a0 = command;
    Dst80039028 *a1;

    a1 = (Dst80039028 *)sceneObjectSlots[(a0->commandHeader >> 8) & 0x3F];
    a1->flags |= 0x14000;
    a1->rotationX = a0->rotationX;
    a1->rotationY = a0->rotationY;
    a1->rotationZ = a0->rotationZ;
    a1->positionX = a0->positionX << 12;
    a1->positionY = a0->positionY << 12;
    a1->positionZ = a0->positionZ << 12;
    if ((a0->commandHeader >> 14) & 1)
        a1->f5 |= 8;
    else
        a1->f5 &= 0xF7;
    return a0 + 1;
}

void *readSlotPose(void *command)
{
    u32 *cmd = command;
    SceneObject *p;
    s16 *angles = (s16 *)cmd;

    p = sceneObjectSlots[(cmd[0] >> 8) & 0x3F];
    p->flags |= 0x14000;
    p->rotation.vx = angles[2];
    p->rotation.vy = angles[3];
    p->rotation.vz = angles[4];
    p->position.vx = cmd[3] << 12;
    p->position.vy = cmd[4] << 12;
    p->position.vz = cmd[5] << 12;
    return cmd + 6;
}

void *readMovieEffectCommand(void *p)
{
    ObjectPose loc;
    unsigned int *wp = (unsigned int *)p;
    unsigned short *hp = (unsigned short *)p;
    unsigned int w;

    loc.position.vx = wp[3] << 12;
    loc.position.vy = wp[4] << 12;
    loc.position.vz = wp[5] << 12;
    loc.rotation.vx = hp[2];
    loc.rotation.vy = hp[3];
    loc.rotation.vz = hp[4];

    w = wp[0];
    if (((w >> 8) & 7) == 0) {
        if ((w >> 21) & 1) {
            setPlaybackProjectilePose((w >> 11) & 0x1F, 0x1801, &loc);
        } else {
            clearPlaybackProjectile((w >> 11) & 0x1F);
        }
    }
    return (int *)wp + 6;
}

#ifdef REGION_INTERNATIONAL
extern const char stageTitleText[];
extern const char shortStageTitles[];

const char *stageTitles[41] = {
    stageTitleText + 0x1C8, stageTitleText + 0x1BC, stageTitleText + 0x1AC,
    stageTitleText + 0x19C, stageTitleText + 0x190, stageTitleText + 0x184,
    stageTitleText + 0x170, stageTitleText + 0x160, stageTitleText + 0x14C,
    stageTitleText + 0x138, shortStageTitles + 0x2C, shortStageTitles + 0x24,
    stageTitleText + 0x128, stageTitleText + 0x118, stageTitleText + 0x104,
    stageTitleText + 0xF4, stageTitleText + 0xE4, stageTitleText + 0xE4,
    stageTitleText + 0xD4, stageTitleText + 0xC8, stageTitleText + 0xBC,
    shortStageTitles + 0x1C, stageTitleText + 0xA8, shortStageTitles + 0x18,
    shortStageTitles + 0x10, stageTitleText + 0x98, stageTitleText + 0x8C,
    stageTitleText + 0x80, shortStageTitles + 0x8, stageTitleText + 0x74,
    stageTitleText + 0x68, stageTitleText + 0x54, stageTitleText + 0x44,
    stageTitleText + 0x38, stageTitleText + 0x28, shortStageTitles,
    stageTitleText + 0x18, stageTitleText + 0x18, stageTitleText + 0x18,
    stageTitleText + 0xC, stageTitleText + 0xC,
};
#else
/* The five short titles share small data with the blinking prompt marker. */
extern const char stageLabel52[];
extern const char stageLabel47[];
extern const char stageLabel29[];
extern const char stageLabel17[];
extern const char stageLabel2[];

const char *stageTitles[] = {
    stageLabel0, stageLabel1, stageLabel2, stageLabel3,
    stageLabel4, stageLabel5, stageLabel6, stageLabel7,
    stageLabel8, stageLabel9, stageLabel10, stageLabel11,
    stageLabel12, stageLabel13, stageLabel14, stageLabel15,
    stageLabel16, stageLabel17, stageLabel18, stageLabel19,
    stageLabel20, stageLabel21, stageLabel22, stageLabel23,
    stageLabel24, stageLabel25, stageLabel26, stageLabel27,
    stageLabel28, stageLabel29, stageLabel30, stageLabel31,
    stageLabel32, stageLabel33, stageLabel34, stageLabel35,
    stageLabel36, stageLabel37, stageLabel38, stageLabel39,
    stageLabel40, stageLabel41, stageLabel42, stageLabel43,
    stageLabel44, stageLabel45, stageLabel46, stageLabel47,
    stageLabel48, stageLabel49, stageLabel50, stageLabel51,
    stageLabel52, stageLabel53, stageLabel34, stageLabel55,
    stageLabel42, stageLabel37, stageLabel39, stageLabel49,
};

const char *levelTitles[] = {
    levelLabel0, levelLabel1, levelLabel2, levelLabel3,
};
#endif

extern FadeState stageFade;
FadeState *stageFadePtr = &stageFade;
