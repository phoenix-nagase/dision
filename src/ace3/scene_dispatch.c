#include "ace3/scene_flow.h"

DisplayScene *displayScene;
DisplayControl *displayControl;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(FadeState) == 0x3C, "stage fade fields");
_Static_assert(__builtin_offsetof(FadeState, hudTimerFrames) == 0x34, "fade scale");
#endif
extern PlayerFlightOutput *playerFlightOutput;
extern PlayerFlightState *playerFlightState;
extern ChaseView *playerChaseView;
extern void drawMissionHud(MissionHudFrame *);

#ifndef REGION_INTERNATIONAL
typedef struct {
    u8 id[38];
} PlayerAircraftIds;

/* Map the second stage file index (f38E) to the player's aircraft ID. */
static const PlayerAircraftIds playerAircraftIds = {{
     0,  1,  2,  3,  4,  5,  6,  7,  8,  9,
    10, 11, 12, 13, 14, 15, 16, 17, 18, 19,
    20, 21, 22, 23, 24, 25, 26, 27, 28, 29,
    30,  4,  6, 16, 20, 22, 23,  0
}};

#endif
#ifdef REGION_INTERNATIONAL
typedef struct {
    u8 id[24];
} InternationalAircraftIds;

static const InternationalAircraftIds playerAircraftIds = {{
     0,  1,  2,  3,  4,  5,  6,  7,  8,  9,
    10, 11, 12, 13, 14, 15, 16, 17, 18, 19,
    20, 21,  0,  0
}};
#endif
void configureStageBounds(int stageIndex)
{
    StageCamera *camera = stageScene->activeCamera;

    switch (stageIndex) {
#ifdef REGION_INTERNATIONAL
    case 10:
#else
    case 6:
#endif
        stageScene->bounds.minX = 0x80000001;
        stageScene->bounds.maxX = 0x7FFFFFFF;
        stageScene->bounds.minY = 0x80000001;
        stageScene->bounds.maxY = 0;
        stageScene->bounds.minZ = 0x80000001;
        stageScene->bounds.maxZ = 0x7FFFFFFF;
        stageScene->flags |= 0x18;
        camera->positionMin[0] = 0x80000001;
        camera->positionMin[1] = 0xFF6E0000;
        camera->positionMin[2] = 0x80000001;
        camera->positionMax[0] = 0x7FFFFFFF;
        camera->positionMax[1] = 0xFFEF8000;
        camera->positionMax[2] = 0x7FFFFFFF;
        return;
#ifdef REGION_INTERNATIONAL
    case 33:
    case 34:
#else
    case 32:
    case 47:
    case 53:
#endif
        stageScene->bounds.minX = 0x80000001;
        stageScene->bounds.maxX = 0x7FFFFFFF;
        stageScene->bounds.minY = 0xFF48A000;
        stageScene->bounds.maxY = 0x1770000;
        stageScene->bounds.minZ = 0x80000001;
        stageScene->bounds.maxZ = 0x7FFFFFFF;
        stageScene->flags |= 0x10;
        camera->positionMin[0] = 0xDE96E000;
        camera->positionMin[1] = 0xFF5D4000;
        camera->positionMin[2] = 0xEA906000;
        camera->positionMax[0] = 0x56F0000;
        camera->positionMax[1] = 0xFFEF8000;
        camera->positionMax[2] = 0x11764000;
        return;
#ifdef REGION_INTERNATIONAL
    case 32:
#else
    case 55:
#endif
        stageScene->bounds.minX = 0x80000001;
        stageScene->bounds.maxX = 0x7FFFFFFF;
        stageScene->bounds.minY = 0xFF48A000;
        stageScene->bounds.maxY = 0x1770000;
        stageScene->bounds.minZ = 0x80000001;
        stageScene->bounds.maxZ = 0x7FFFFFFF;
        stageScene->flags |= 0x10;
        camera->positionMin[0] = 0x80000001;
        camera->positionMin[1] = 0xFF5D4000;
        camera->positionMin[2] = 0x80000001;
        camera->positionMax[0] = 0x7FFFFFFF;
        camera->positionMax[1] = 0xFFEF8000;
        camera->positionMax[2] = 0x7FFFFFFF;
        return;
#ifdef REGION_INTERNATIONAL
    case 17:
    case 37:
#else
    case 42:
    case 58:
#endif
        {
            StageScene *d = stageScene;
            d->bounds.minX = 0x80000001;
            d->bounds.maxX = 0x7FFFFFFF;
            d->bounds.minY = 0x80000001;
            d->bounds.maxY = 0x7FFFFFFF;
            d->bounds.minZ = 0x80000001;
            d->bounds.maxZ = 0x7FFFFFFF;
            camera->flagsAndSlot |= CAMERA_DEFER_CORRECTION;
            camera->positionMin[0] = 0x80000001;
            camera->positionMin[1] = 0x80000001;
            camera->positionMin[2] = 0x80000001;
            camera->positionMax[0] = 0x7FFFFFFF;
            camera->positionMax[1] = 0x7FFFFFFF;
            camera->positionMax[2] = 0x7FFFFFFF;
            d->flags |= 0x300;
        }
        return;
    default:
        camera->positionMin[0] = 0x80000001;
        camera->positionMin[1] = 0x80000001;
        camera->positionMin[2] = 0x80000001;
        camera->positionMax[0] = 0x7FFFFFFF;
        camera->positionMax[1] = 0;
        camera->positionMax[2] = 0x7FFFFFFF;
        stageScene->bounds.minX = 0x80000001;
        stageScene->bounds.maxX = 0x7FFFFFFF;
        stageScene->bounds.minY = 0x80000001;
        stageScene->bounds.maxY = 0x7FFFFFFF;
        stageScene->bounds.minZ = 0x80000001;
        stageScene->bounds.maxZ = 0x7FFFFFFF;
        return;
    }
}

void initDisplayMessageBuffers(void);
void initMissionRuntime(void);
void initMissionHud(void);
void initMessageChannels(void);
void initStageEffects(void);
void allocateParticlePools(void);
void initPlayerAircraft(SceneObject *p);
void allocateStageDrawBuffers(u32 arenaCursor);
void configureStageBounds(int a0);

#define SYS ((StageSetupResources *)displayScene)

int initStageScene(void)
{
    SVECTOR v;
    SVECTOR ang;
    MATRIX m;
#ifdef REGION_INTERNATIONAL
    InternationalAircraftIds aircraftIds;
#else
    PlayerAircraftIds aircraftIds;
#endif
    SceneObject *pl;
    StageModelResources *st;
    s32 i;

    if (gameDisplayState->f3AC == 0) {
        stepStageLoading();
    }
    displayControl->requestFlags |= 5;
    displayControl->displayMode = 0;
    displayControl->vsyncMode = 2;
    gameDisplayState->flags |= 0x10000000;
    SYS->pendingState = gameDisplayState->pendingState;
    SYS->pendingArgument = gameDisplayState->pendingArgument;
    DrawSync(0);
    setResidentArenaCursor(SYS->secondaryEnd);
    stageScene = allocResidentBytes(0x2BC);
    CAM->flags = 0;
    CAM->sceneState = 0;
    CAM->sceneArgument = 0;
    CAM->sceneTicks = 0;
    CAM->menuRows.pauseRow = 0;
    CAM->menuRows.confirmRow = 0;
    CAM->bounds.minX = 0x80000001;
    CAM->bounds.maxX = 0x7FFFFFFF;
    CAM->bounds.minY = 0x80000001;
    CAM->bounds.maxY = 0x7FFFFFFF;
    CAM->bounds.minZ = 0x80000001;
    CAM->bounds.maxZ = 0x7FFFFFFF;
    CAM->stageResources = SYS->stageResources;
    CAM->stageResources.nearModels[3] = (u16 *)SYS->secondaryRecords;
    sceneObjectSlots = allocResidentBytes(0x100);
    extendedSceneObjects = sceneObjectSlots + 0x20;
    for (i = 0; i < 2; i++) {
        sceneObjectSlots[i] = allocResidentBytes(0x58);
    }
    for (i = 2; i < 0x20; i++) {
        sceneObjectSlots[i] = allocResidentBytes(0x5C);
    }
    for (i = 0; i < 0x20; i++) {
        extendedSceneObjects[i] = allocResidentBytes(0x94);
    }
    for (i = 0; i < 0x40; i++) {
        SceneObject *o = sceneObjectSlots[i];

        o->flags = 0;
        o->modelIndex = 0;
        o->modelFlags = 0;
        o->modelFrameQ12 = 0;
        o->position.vx = 0;
        o->position.vy = 0;
        o->position.vz = 0;
        o->rotation.vx = 0;
        o->rotation.vy = 0;
        o->rotation.vz = 0;
    }
    for (i = 0; i < 0x40; i++) {
        SceneObject *o = sceneObjectSlots[i];

        o->localVelocity.vx = 0;
        o->localVelocity.vy = 0;
        o->localVelocity.vz = 0;
        o->orientationDelta.vx = 0;
        o->orientationDelta.vy = 0;
        o->orientationDelta.vz = 0;
        o->velocity.vx = 0;
        o->velocity.vy = 0;
        o->velocity.vz = 0;
        o->objectTypeId = 0;
        o->weaponHitRadius = 0;
        o->playerContactRadius = 0;
        o->hitPoints = 0;
        o->hitSourceFlags = 0;
        o->motionAndHitFlags = 0;
    }
    sceneObjectSlots[0]->modelFlags |= 1;
    CAM->activeCamera = &CAM->camera;
    initCamera(CAM->activeCamera, 0x128, CAM->stageResources.stageHeader->depthCueNear, CAM->stageResources.stageHeader->depthCueFar, (SVECTOR *)(SYS->secondaryEffects + 4));
    CAM->cameraTranslationX = CAM->cameraTranslationY = CAM->cameraTranslationZ = 0;
    CAM->viewTranslationX = CAM->viewTranslationY = CAM->viewTranslationZ = 0;
    SetGeomOffset(0, 0);
    SetGeomScreen(CAM->activeCamera->projectionScale);
    setDepthCueRange(CAM->activeCamera->depthCueNear, CAM->activeCamera->depthCueFar, CAM->activeCamera->projectionScale);
    CAM->rangeThresholds = allocResidentBytes(0x24);
    buildRangeThresholds(CAM->stageResources.stageHeader->depthCueNear, CAM->stageResources.stageHeader->depthCueFar, CAM->rangeThresholds);
    {
        StageSetupView *c = CAM;
        StageLightingHeader *h;
        s16 (*a)[3];
        s16 (*b)[3];
        s32 *t;

        v.vx = 0;
        v.vy = 0;
        v.vz = 0x1000;
        h = c->stageResources.stageHeader;
        a = c->lightColorMatrix;
        a[0][0] = h->light0R;
        a[1][0] = h->light0G;
        a[2][0] = h->light0B;
        a[0][1] = h->light1R;
        a[1][1] = h->light1G;
        a[2][1] = h->light1B;
        a[0][2] = 0;
        a[1][2] = 0;
        a[2][2] = 0;
        b = c->lightDirections;
        b[0][0] = 0;
        b[0][1] = 0;
        b[0][2] = 0;
        b[1][0] = 0;
        b[1][1] = 0;
        b[1][2] = 0;
        b[2][0] = 0;
        b[2][1] = 0;
        b[2][2] = 0;
        t = c->backColor;
        t[0] = h->backR;
        t[1] = h->backG;
        t[2] = h->backB;
        ang.vx = h->light0AngleX;
        ang.vy = h->light0AngleY;
        ang.vz = 0;
        RotMatrixYXZ(&ang, &m);
        ApplyMatrixSV(&m, &v, (SVECTOR *)b[0]);
        ang.vx = h->light1AngleX;
        ang.vy = h->light1AngleY;
        ang.vz = 0;
        RotMatrixYXZ(&ang, &m);
        ApplyMatrixSV(&m, &v, (SVECTOR *)c->lightDirections[1]);
    }
    initDisplayMessageBuffers();
    initMissionRuntime();
    aircraftIds = playerAircraftIds;
    pl = sceneObjectSlots[0];
    pl->modelIndex = 0;
    pl->objectTypeId = aircraftIds.id[gameDisplayState->stageEntryId];
    initMissionHud();
    initMessageChannels();
    initStageEffects();
    allocateParticlePools();
    initPlayerAircraft(sceneObjectSlots[0]);
    resetPlayerFlightFromMissionPose(0);
    st = &CAM->stageResources;
    for (i = 2; i < 0x40; i++) {
        SceneObject *o = sceneObjectSlots[i];
        s32 n;

        if (~o->flags & 0x4000) {
            continue;
        }
        n = o->modelIndex;
        if ((o->flags & 0x20) && (~o->modelFlags & 2)) {
            if (n >= gameDisplayState->stageCountB) {
                continue;
            }
            n = st->farModels[n][1];
        } else {
            if (n * 4 >= gameDisplayState->stageCountA) {
                continue;
            }
            n = (s16)st->nearModels[n * 4][1] >> 2;
            if (n < 0xF) {
                n = 0xF;
            }
        }
        if (o->flags & 0x20) {
            if (o->weaponHitRadius <= 0) {
                o->weaponHitRadius = n - o->weaponHitRadius;
            }
            if (o->playerContactRadius <= 0) {
                o->playerContactRadius = n - o->playerContactRadius;
            }
        } else {
            o->weaponHitRadius += n;
            o->playerContactRadius += n;
        }
    }
    for (i = 0; i < 2; i++) {
        SceneObject *o = sceneObjectSlots[i];

#ifdef REGION_INTERNATIONAL
        o->weaponHitRadius = 1;
        o->playerContactRadius = 1;
#else
        o->weaponHitRadius = 0x36;
        o->playerContactRadius = 0x36;
#endif
    }
    setStageHudVisible(1);
    configureStageBounds(gameDisplayState->missionSlot);
    CAM->savedArenaCursor = peekResidentArena(0);
    if (gameDisplayState->replayCycleMode != 0) {
        allocateStageDrawBuffers(CAM->savedArenaCursor);
        SYS->pendingState = 0x4000000;
        SYS->pendingArgument = 0;
    } else {
        initStageDrawBuffersAndReplay(CAM->savedArenaCursor);
    }
    CAM->sceneState = SYS->pendingState;
    CAM->sceneArgument = SYS->pendingArgument;
    return handleMissionSceneChange(0, 0);
}

void requestSceneChange(s32 pendingState, s32 sceneArgument)
{
    DisplayScene *p = displayScene;
    StageScene *q = stageScene;

    p->pendingState = pendingState;
    p->pendingArgument = sceneArgument;
    q->flags |= 0x20000000;
}

void recordReplayTarget(int);
void recordReplayFrame(void);

void updateMissionFlightFrame(void)
{
    TargetingFrame targeting;
    StageCamera *p;

    if ((~gameDisplayState->flags & 0x20000000) == 0)
        return;
    p = stageScene->activeCamera;
    updatePlayerFlight();
    processObjectRemovalsHitsAndLinks();
    updatePrimaryObjects();
    updateSecondaryObjects();
    updateObjectLinksAndRangesAfterMotion();
    updateMissionProjectiles();
    updateMessageChannels();
    updateStageEffects();
    targeting.weaponAmmo = playerFlightOutput->weaponAmmo;
    targeting.targetHalfAngle = playerFlightOutput->targetHalfAngle;
    targeting.primaryTargetRange = playerFlightOutput->primaryTargetRange;
    targeting.alternateTargetRange = playerFlightOutput->alternateTargetRange;
    updatePlayerTargeting(&targeting);
    if (playerFlightOutput->lockedTargetSlot != targeting.lockedTargetSlot) {
        if (stageScene->flags & 2)
            recordReplayTarget(targeting.lockedTargetSlot);
    }
    p->cameraTargetSlot = targeting.cameraTargetSlot;
    playerFlightOutput->lockedTargetSlot = targeting.lockedTargetSlot;
    if (stageScene->flags & 2)
        recordReplayFrame();
}

void updateMovieCommandFrame(void)
{
    stepMovieCommandPlayback();

    if (0x20000000 & ~*(u32 *)gameDisplayState)
    {
        updatePlaybackProjectiles();
        updateMessageChannels();
    }
}

void updateMissionReplayFrame(void)
{
    updateReplayScene();
    updatePlaybackProjectiles();
    updateMessageChannels();
    updateStageEffects();
}

void updateMissionGuidanceFrame(void)
{
    TargetingFrame targeting;
    StageCamera *s;
    int v;
    PlayerFlightOutput *p;

    tickMissionGuidance();
    if ((~*(u32 *)gameDisplayState) & 0x20000000) {
        if ((~stageScene->sceneState) & 0x1000) {
            s = stageScene->activeCamera;
            updatePlayerFlight();
            processObjectRemovalsHitsAndLinks();
            updatePrimaryObjects();
            updateSecondaryObjects();
            updateObjectLinksAndRangesAfterMotion();
            updateMissionProjectiles();
            updateMessageChannels();
            updateStageEffects();
            /* Retail leaves the angle and both range inputs on the stack unchanged. */
            targeting.weaponAmmo = playerFlightOutput->weaponAmmo;
            updatePlayerTargeting(&targeting);
            v = targeting.cameraTargetSlot;
            p = playerFlightOutput;
            s->cameraTargetSlot = v;
            p->lockedTargetSlot = targeting.lockedTargetSlot;
        }
    }
}

void updateMissionRadioFrame(void)
{
    StageCamera *p;
    TargetingFrame targeting;

    if ((~gameDisplayState->flags & 0x20000000) != 0) {
        p = stageScene->activeCamera;
        updatePlayerFlight();
        processObjectRemovalsHitsAndLinks();
        updatePrimaryObjects();
        updateSecondaryObjects();
        updateObjectLinksAndRangesAfterMotion();
        updateMissionProjectiles();
        updateMessageChannels();
        updateStageEffects();
        /* Retail leaves the angle and both range inputs on the stack unchanged. */
        targeting.weaponAmmo = playerFlightOutput->weaponAmmo;
        updatePlayerTargeting(&targeting);
        p->cameraTargetSlot = targeting.cameraTargetSlot;
        playerFlightOutput->lockedTargetSlot = targeting.lockedTargetSlot;
    }
}

void skipMissionConfirmUpdate(void) {
}

void updateStageMoviePlayback(void) {
    stepStageMovieScene();
}

void updateStageStreamPlayback(void)
{
    tickStageStream();
}

void buildStageCameraMatrices(StageCamera *camera, MATRIX *rotation, MATRIX *transpose) {
    buildYxzRotationQ12((SVECTOR *)&camera->angleX, rotation);
    TransposeMatrix(rotation, transpose);
}

extern u_long *drawMessageChannelTrails(u_long *, u_long *);

void drawStageTrailsAndEffects(void)
{
    SetRotMatrix(&stageScene->viewMatrix);
    SetTransMatrix(&stageScene->viewMatrix);
    SetBackColor(stageScene->backColor[0],
                 stageScene->backColor[1],
                 stageScene->backColor[2]);
    SetColorMatrix(&stageScene->lightColorMatrix);
    stageScene->packetCursor = drawMessageChannelTrails(stageScene->activeOrderingTable + 1, stageScene->packetCursor);
    SetRotMatrix(&stageScene->viewMatrix);
    SetTransMatrix(&stageScene->viewMatrix);
    stageScene->packetCursor = drawStageEffects(stageScene->activeOrderingTable + 1, stageScene->packetCursor);
}

extern MATRIX stageIdentityMatrix;
extern u_long *drawGunShots(u_long *, u_long *);

void drawStageParticles(void)
{
    SetRotMatrix(&stageScene->viewMatrix);
    SetTransMatrix(&stageIdentityMatrix);
    stageScene->packetCursor = drawGunShots(stageScene->activeOrderingTable + 1, stageScene->packetCursor);
}

extern u_long *drawSceneObjects(s32, u_long *, u_long *, s32 *);

void drawStageObjectModels(void)
{
    s32 work[130];
    StageScene *p;
    u_long *r;

    p = stageScene;
    r = drawSceneObjects((s32)&p->terrain, p->activeOrderingTable + 1, p->packetCursor, work);
    stageScene->packetCursor = r;
}

#include "psyq/inline_c.h"

/* gameDisplay in resident_startup.c owns both frames. */
GameFrame *gameFrames;

void drawStageEnvironment(void)
{
    extern u_long *queueAnimatedPaletteUpdates(u_long *, u_long *, char *, int);
    extern u_long *drawGradientSky(u_long *ot, u_long *prim);
    extern u_long *drawRingSky(u_long *ot, u_long *prim);
    extern u_long *drawTunnelSky(u_long *ot, u_long *prim);
    TerrainGrid grid;
    SVECTOR rot;
    VECTOR pos;
    StageCamera *cam = stageScene->activeCamera;

    rot.vx = cam->angleX >> 2;
    rot.vy = cam->angleY >> 2;
    rot.vz = cam->angleZ >> 2;
    if (~stageScene->flags & 0x100) {
        MATRIX *m;

        buildTerrainVisibilityGrid((VECTOR *)&cam->positionX, &rot, (RECT *)&cam->viewportLeft, &grid);
        m = &stageScene->viewMatrix;
        gte_SetRotMatrix(m);
        gte_SetTransMatrix(m);
        stageScene->packetCursor = drawTerrainGrid(&stageScene->terrain, &grid, stageScene->activeOrderingTable + 1, stageScene->packetCursor);
    }
    if (stageScene->flags & 8) {
        MATRIX *m;

        pos.vx = cam->positionX + 0x40000000;
        pos.vy = cam->positionY - 0xC00000;
        pos.vz = cam->positionZ;
        buildTerrainVisibilityGrid(&pos, &rot, (RECT *)&cam->viewportLeft, &grid);
        m = &stageScene->viewMatrix;
        gte_SetRotMatrix(m);
        gte_SetTransMatrix(m);
        stageScene->packetCursor = drawTerrainGrid(&stageScene->terrain, &grid, stageScene->activeOrderingTable + 1, stageScene->packetCursor);
    }
    if (stageScene->flags & 4) {
        stageScene->packetCursor = queueStripMoves(stageScene->activeOrderingTable + 1, stageScene->packetCursor);
    }
    {
        char *h = (char *)stageScene->terrain.environment;
        s32 n = *(s32 *)(h + 0x74);

        if (n != 0) {
            stageScene->packetCursor = queueAnimatedPaletteUpdates(stageScene->activeOrderingTable + 1, stageScene->packetCursor, h + 0x78, n);
        }
    }
    if (~stageScene->flags & 0x200) {
        GameFrame *f = &gameFrames[gameDisplayState->displayBufferIndex];

        stageScene->packetCursor = queueRangeCopies(stageScene->activeOrderingTable + 1, stageScene->packetCursor, f->draw, &stageScene->centerX);
    }
    {
        u_long *ot = stageScene->activeOrderingTable + 0xFFF;

        switch (stageScene->terrain.environment->skyFlags & 7) {
        case 1:
            stageScene->packetCursor = drawGradientSky(ot, stageScene->packetCursor);
            break;
        case 2:
            stageScene->packetCursor = drawCellSky(&grid, ot, stageScene->packetCursor);
            break;
        case 3:
            stageScene->packetCursor = drawRingSky(ot, stageScene->packetCursor);
            break;
        case 4:
            stageScene->packetCursor = drawTunnelSky(ot, stageScene->packetCursor);
            break;
        }
    }
}

void updateAndDrawStageMessages(void)
{
    updateAndDrawDisplayMessage();
}

void updateAndDrawStageInputSprites(void)
{
    stageScene->packetCursor = updateAndDrawInputSprites(stageScene->activeOrderingTable, stageScene->packetCursor);
}

void submitStageHud(void)
{
    MissionHudFrame hud;
    MissionHudFrame *args;
    SVECTOR zero;
    SVECTOR *offset;
    PlayerFlightOutput *state;
    SceneObject **objects;
    StageCamera *camera;
    s32 ratio;
    s32 marks;
    s32 dim;
    s32 mode;

    args = &hud;
    offset = &zero;
    memset(offset, 0, sizeof(zero));
    objects = sceneObjectSlots;
    state = playerFlightOutput;
    ratio = (objects[0]->hitPoints * 0x1000) / state->maxHealth;
    camera = stageScene->activeCamera;
    args->healthRatio = ratio;
    if (ratio > 0x1000)
        args->healthRatio = 0x1000;
    if (args->healthRatio < 0)
        args->healthRatio = 0;
    hud.damageAndAuthorityFlags = state->damageAndAuthorityFlags;
    marks = state->weaponSlotCount;
    args->marks = marks;
    dim = state->busyWeaponSlots;
    args->dim = dim;
    if (marks > 6)
        args->marks = 6;
    if (dim > 6)
        args->dim = 6;
    args->count = state->weaponAmmo;
    args->targetHalfAngle = state->targetHalfAngle;
    args->activeCamera = camera;
    args->lookAngles = (SVECTOR *)&camera->lookAngleX;
    args->chaseView = playerChaseView;
    args->groundY = state->groundY;
    args->groundClearance = state->groundClearance;

    mode = camera->flagsAndSlot;
    if (mode & CAMERA_USE_SOURCE_POSE) {
        SceneObject *object;
        int idx;

        idx = mode & CAMERA_SLOT_MASK;
        object = objects[idx];
        args->position = &object->position;
        args->angles = &object->rotation;
        if (idx < 2) {
            PlayerFlightState *control = playerFlightState;
            int pitch = control->speed;

            args->sightOffset = (SVECTOR *)&control->relativeAimPitch;
            args->speed = pitch;
        } else {
            int pitch = objects[idx]->localVelocity.vz;

            args->sightOffset = offset;
            args->speed = pitch;
        }
    } else {
        args->position = (VECTOR *)&camera->positionX;
        args->angles = (SVECTOR *)&camera->angleX;
        args->sightOffset = offset;
        args->speed = 0;
    }
    drawMissionHud(args);
}

/* Links a two-word mode packet in front of an ordering table entry. */
#define ADD_MODE(ot, p) (*(u_long *)(p) = *(ot) | 0x02000000, *(ot) = (u_long)(p) << 8 >> 8)

typedef void (*StageSetup)(void);

void renderStageFrame(StageSetup setup)
{
    extern void updateCameraPose(StageCamera *camera);
    DRAWENV *env;
    u_long *p;
    s32 ox, oy;
    s32 w, h;

    {
        s32 i = gameDisplayState->displayBufferIndex;

        stageScene->activeOrderingTable = stageScene->orderingTables[i];
        stageScene->packetCursor = stageScene->packetBuffers[i];
    }
    ClearOTagR(stageScene->activeOrderingTable, 0x1000);
    addPrims(gameDisplayState->sceneOrderingTableSlot, stageScene->activeOrderingTable + 0xFFF, stageScene->activeOrderingTable);
    stageScene->drawOffsetX = 0;
    stageScene->drawOffsetY = 0;
    stageScene->centerOffsetX = 0;
    stageScene->centerOffsetY = 0;
    setup();
    updateCameraPose(stageScene->activeCamera);
    buildStageCameraMatrices(stageScene->activeCamera, &stageScene->cameraMatrix, &stageScene->viewMatrix);
    {
        GameFrame *f = &gameFrames[gameDisplayState->displayBufferIndex]; /* FAKE(var): the frame pointer is its own value */

        env = f->draw;
    }
    p = stageScene->packetCursor;
    ox = env->ofs[0];
    oy = env->ofs[1];
    w = env->clip.w;
    h = env->clip.h;
    stageScene->drawX = stageScene->drawOffsetX + ox;
    stageScene->drawY = stageScene->drawOffsetY + oy;
    stageScene->centerX = stageScene->centerOffsetX + (ox + (w >> 1));
    stageScene->centerY = stageScene->centerOffsetY + (oy + (h >> 1));
    if (stageScene->centerOffsetX != 0) {
        setTile((TILE *)p);
        ((TILE *)p)->r0 = 0;
        ((TILE *)p)->g0 = 0;
        ((TILE *)p)->b0 = 0;
        ((TILE *)p)->x0 = 0;
        ((TILE *)p)->y0 = 0;
        ((TILE *)p)->w = stageScene->centerOffsetX;
        ((TILE *)p)->h = RENDER_HEIGHT;
        addPrim(stageScene->activeOrderingTable, p);
        p += 4;
    }
    if (stageScene->centerOffsetY != 0) {
        setTile((TILE *)p);
        ((TILE *)p)->r0 = 0;
        ((TILE *)p)->g0 = 0;
        ((TILE *)p)->b0 = 0;
        ((TILE *)p)->x0 = 0;
        ((TILE *)p)->y0 = 0;
        ((TILE *)p)->w = w;
        ((TILE *)p)->h = stageScene->centerOffsetY;
        addPrim(stageScene->activeOrderingTable, p);
        p += 4;
    }
    {
        StageScene *s = stageScene;

        s->packetCursor = p;
        p[1] = ((oy << 11) | ox) | 0xE5000000;
        p[2] = 0;
        ADD_MODE(s->activeOrderingTable, p);
    }
    {
        StageScene *s = stageScene;
        u_long *q = p + 3;
        s32 x = s->drawX;
        s32 y = s->drawY;

        s->packetCursor = q;
        q[1] = ((y << 11) | x) | 0xE5000000;
        q[2] = 0;
        ADD_MODE(s->activeOrderingTable + 1, q);
        s->packetCursor = p + 6;
    }
    SetGeomOffset(0, 0);
    drawStageTrailsAndEffects();
    drawStageParticles();
    drawStageObjectModels();
    drawStageEnvironment();
    {
        StageScene *s = stageScene;
        u_long *q = s->packetCursor;

        q[1] = ((s->centerY << 11) | s->centerX) | 0xE5000000;
        q[2] = 0;
        ADD_MODE(s->activeOrderingTable + 0xFFF, q);
        q += 3;
        s->packetCursor = q;
    }
    SetGeomOffset(0xA0, RENDER_CENTER_Y);
    updateFrameBlend();
    updateAndDrawStageMessages();
    updateAndDrawStageInputSprites();
    if (~stageScene->flags & 1) {
        submitStageHud();
    }
}

s32 updateMissionScene(void);

int updateSceneTransition(void)
{
    if (gameDisplayState->replayCycleMode == 0) {
        updateMissionScene();
    }
    if ((~gameDisplayState->flags) & 0x20000000) {
        stageScene->sceneTicks++;
    }
    if (stageScene->flags & 0x40000000) {
        stageScene->flags = stageScene->flags & 0xBFFFFFFF;
        requestSceneChange(0x10000000, 0);
    } else if (stageScene->flags < 0) {
        gameDisplayState->transitionFlag = 1;
        stageScene->flags = stageScene->flags & 0x7FFFFFFF;
        requestSceneChange(0x800000, 0);
    }
    {
        StageScene *q = stageScene;
        if (q->flags & 0x20000000) {
            s32 previous = q->sceneState;
            s32 argument = q->sceneArgument;
            q->flags = q->flags & 0xDFFFFFFF;
            q->sceneState = displayScene->pendingState;
            q->sceneArgument = displayScene->pendingArgument;
            q->sceneTicks = 0;
            return handleMissionSceneChange(previous, argument);
        }
    }
    return 0;
}

int stepMissionFlightScene(void)
{
    stageScene->flags |= 2;
    renderStageFrame(updateMissionFlightFrame);

    if (*(u32 *)gameDisplayState & 0x20000000) {
        updatePauseMenuInput();
        stageScene->packetCursor = drawPauseMenu(*(u32 *)((char *)gameDisplayState + 0xC), stageScene->packetCursor);
        if (*(u32 *)gameDisplayState & 0x08000000) {
            requestStreamMode(0);
        }
    } else if (~*(u32 *)gameDisplayState & 0x10000000) {
        int flag = 0;

        if (gameDisplayState->input.status & 1) {
            gameDisplayState->input.status &= ~1;
            flag = 1;
        }
        if (*(u32 *)((char *)gameDisplayState + 0x12C) & 0x40) {
            flag = 1;
        }
        if (flag) {
            *(u32 *)gameDisplayState |= 0x04000000;
            requestStreamMode(1);
        }
    }

    return updateSceneTransition();
}

int stepMovieCommandScene(void)
{
    stageScene->flags &= -3;
    renderStageFrame(updateMovieCommandFrame);
    return updateSceneTransition();
}

extern u_long *drawTitleRule(u_long *, u_long *, int);
extern u_long *drawExitPrompt(u_long *, u_long *);

int stepMissionReplayScene(void)
{
    stageScene->flags &= ~2;
    renderStageFrame(updateMissionReplayFrame);

    if (gameDisplayState->replayCycleMode != 0) {
#ifdef REGION_INTERNATIONAL
        if (gameDisplayState->replayCycleMode < 3)
#endif
            stageScene->packetCursor = drawTitleRule(gameDisplayState->frameOrderingTable, stageScene->packetCursor, 0x1000);
        if (stageScene->flags & 0x10000000) {
            resetFlightSounds();
            requestStreamReset(0, 0);
            if (gameDisplayState->replayCycleMode == 1 ||
                (gameDisplayState->input.held & 0x10)) {
                gameDisplayState->replayCycleMode = 0;
                return 0x60000000 | gameDisplayState->returnSceneIndex;
            }
            return 0x50000000;
        }
    } else {
        if (gameDisplayState->hideHud == 0) {
            stageScene->packetCursor = drawExitPrompt(gameDisplayState->frameOrderingTable, stageScene->packetCursor);
        }
    }
    return updateSceneTransition();
}

int stepMissionGuidanceScene(void)
{
    StageScene *p;
    u_long *tmp;

    stageScene->flags &= ~2;
    renderStageFrame(updateMissionGuidanceFrame);

    if (stageScene->sceneState & 0x1000)
    {
        updateRetryPromptInput();
        tmp = drawRetryPrompt(gameDisplayState->frameOrderingTable, stageScene->packetCursor);
        p = stageScene;
        p->packetCursor = tmp;
        gameDisplayState->flags |= 0x2000000;

        if (p->flags & 0x20)
        {
            p->flags &= ~0x20;
            stopAllGameVoices();
            clearPadEffects();
            requestSceneChange(0x400, stageScene->sceneArgument);
            restorePlayerHealthForRetry();
        }
    }

    return updateSceneTransition();
}

int stepMissionVideoScene(void)
{
    stageScene->flags &= -3;
    updateStageMoviePlayback();
    return updateSceneTransition();
}

int stepStageStreamScene(void)
{
    stageScene->flags &= -3;
    updateStageStreamPlayback();
    return updateSceneTransition();
}

int stepMissionRadioScene(void)
{
    stageScene->flags &= ~2;
    renderStageFrame(updateMissionRadioFrame);
    return updateSceneTransition();
}

int stepMissionConfirmScene(void)
{
    GameDisplayState *p;
    StageScene *q;

    p = gameDisplayState;
    q = stageScene;
    *(int *)p |= 0x2000000;
    q->flags &= -3;
    updateMissionConfirmInput(p, q);
    renderStageFrame(skipMissionConfirmUpdate);
    stageScene->packetCursor = drawMissionConfirmPrompt(*(int *)((char *)gameDisplayState + 0xC), stageScene->packetCursor);
    return updateSceneTransition();
}
