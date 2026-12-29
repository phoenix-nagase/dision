#include "common.h"
#include "ace3/game_frame.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "ace3/packets.h"
#include "ace3/chase_view.h"
#include "psyq/string.h"
#include "psyq/inline_c.h"
#include "ace3/viewport.h"

FadeState *stageFadePtr;
#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(FadeState) == 0x3C, "stage fade fields");
_Static_assert(__builtin_offsetof(FadeState, hudTimerFrames) == 0x34, "fade scale");
#endif
extern ParticlePools *particlePools;
int movieArenaMark;
u8 *movieSceneSnapshot;
DisplayScene *displayScene;
extern PlayerFlightOutput *playerFlightOutput;
extern PlayerFlightState *playerFlightState;
extern ChaseView *playerChaseView;
extern void drawMissionHud(Unk80063E4C *);
extern u8 stageMovieIndices[60][4];
extern u8 stageStreamIndices[60][2];
MissionBlock *missionBlock;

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
void configureStageBounds(int a0)
{
    int *r = (int *)stageScene->activeCamera;

    switch (a0) {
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
        r[0x7C/4] = 0x80000001;
        r[0x80/4] = 0xFF6E0000;
        r[0x84/4] = 0x80000001;
        r[0x8C/4] = 0x7FFFFFFF;
        r[0x90/4] = 0xFFEF8000;
        r[0x94/4] = 0x7FFFFFFF;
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
        r[0x7C/4] = 0xDE96E000;
        r[0x80/4] = 0xFF5D4000;
        r[0x84/4] = 0xEA906000;
        r[0x8C/4] = 0x56F0000;
        r[0x90/4] = 0xFFEF8000;
        r[0x94/4] = 0x11764000;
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
        r[0x7C/4] = 0x80000001;
        r[0x80/4] = 0xFF5D4000;
        r[0x84/4] = 0x80000001;
        r[0x8C/4] = 0x7FFFFFFF;
        r[0x90/4] = 0xFFEF8000;
        r[0x94/4] = 0x7FFFFFFF;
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
            r[0] |= 0x1000;
            r[0x7C/4] = 0x80000001;
            r[0x80/4] = 0x80000001;
            r[0x84/4] = 0x80000001;
            r[0x8C/4] = 0x7FFFFFFF;
            r[0x90/4] = 0x7FFFFFFF;
            r[0x94/4] = 0x7FFFFFFF;
            d->flags |= 0x300;
        }
        return;
    default:
        r[0x7C/4] = 0x80000001;
        r[0x80/4] = 0x80000001;
        r[0x84/4] = 0x80000001;
        r[0x8C/4] = 0x7FFFFFFF;
        r[0x90/4] = 0;
        r[0x94/4] = 0x7FFFFFFF;
        stageScene->bounds.minX = 0x80000001;
        stageScene->bounds.maxX = 0x7FFFFFFF;
        stageScene->bounds.minY = 0x80000001;
        stageScene->bounds.maxY = 0x7FFFFFFF;
        stageScene->bounds.minZ = 0x80000001;
        stageScene->bounds.maxZ = 0x7FFFFFFF;
        return;
    }
}

DisplayControl *displayControl;
int stepStageLoading(void);
void initDisplayMessageBuffers(void);
void initMissionRuntime(void);
void initMissionHud(void);
void initMessageChannels(void);
void initStageEffects(void);
void allocateParticlePools(void);
void initPlayerAircraft(Unk800BCE4C *arg0);
void allocateStageDrawBuffers(u32 arg0);
s32 handleMissionSceneChange(s32 next, s32 arg);
void configureStageBounds(int a0);

/* The stage header the stage block starts with, as far as the camera setup reads it. */
typedef struct {
    char pad0[0xC];
    s16 depthCueNear;
    s16 depthCueFar;
    char pad10[0x2C];
    s16 light0AngleX;
    s16 light0AngleY;
    s16 light0R;
    s16 light0G;
    s16 light0B;
    s16 backR;
    s16 backG;
    s16 backB;
    s16 light1AngleX;
    s16 light1AngleY;
    s16 light1R;
    s16 light1G;
    s16 light1B;
} Unk80032754_Head;

/* The 0x44-byte stage block displayScene holds at +0x18 and stageScene at +0x244. */
typedef struct {
    Unk80032754_Head *stageHeader;
    char pad4[8];
    u16 **nearModels;
    char pad10[4];
    s16 **farModels;
    char pad18[0x2C];
} Unk80032754_Stage;

typedef struct {
    char pad0[8];
    s32 secondaryRecords;
    char *secondaryEffects;
    char pad10[8];
    Unk80032754_Stage stageResources;
    u32 secondaryEnd;
    char pad60[0x10];
    s32 pendingState;
    s32 pendingArgument;
} Unk80032754_50;

typedef struct {
    s32 flags;
    s32 sceneState;
    s32 sceneArgument;
    s32 sceneTicks;
    char pad10[0x18];
    Unk800BCE54_28 *activeCamera;
    char pad2C[0x14];
    s32 cameraTranslationX;
    s32 cameraTranslationY;
    s32 cameraTranslationZ;
    char pad4C[0x14];
    s32 viewTranslationX;
    s32 viewTranslationY;
    s32 viewTranslationZ;
    s16 lightDirections[3][3];
    char pad7E[0xE];
    s16 lightColorMatrix[3][3];
    char pad9E[0xE];
    s32 backColor[3];
    Unk800BCE54_28 camera;
    Unk80032754_Stage stageResources;
    s16 *rangeThresholds;
    char pad28C[0x10];
    StageMenuRows menuRows;
    WorldBounds bounds;
    s32 savedArenaCursor;
} Unk80032754_54;

#define CAM ((Unk80032754_54 *)stageScene)
#define SYS ((Unk80032754_50 *)displayScene)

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
    Unk800BCE4C *pl;
    Unk80032754_Stage *st;
    s32 i;

    if (gameDisplayState->f3AC == 0) {
        stepStageLoading();
    }
    displayControl->requestFlags |= 5;
    displayControl->displayMode = 0;
    displayControl->vsyncMode = 2;
    gameDisplayState->flags |= 0x10000000;
    SYS->pendingState = gameDisplayState->f3B0;
    SYS->pendingArgument = gameDisplayState->f3B4;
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
        Unk800BCE4C *o = sceneObjectSlots[i];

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
        Unk800BCE4C *o = sceneObjectSlots[i];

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
        o->f4A = 0;
        o->f4C = 0;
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
    func_800A7138(CAM->activeCamera->projectionScale);
    setDepthCueRange(CAM->activeCamera->depthCueNear, CAM->activeCamera->depthCueFar, CAM->activeCamera->projectionScale);
    CAM->rangeThresholds = allocResidentBytes(0x24);
    buildRangeThresholds(CAM->stageResources.stageHeader->depthCueNear, CAM->stageResources.stageHeader->depthCueFar, CAM->rangeThresholds);
    {
        Unk80032754_54 *c = CAM;
        Unk80032754_Head *h;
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
        Unk800BCE4C *o = sceneObjectSlots[i];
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
            if (o->f4A <= 0) {
                o->f4A = n - o->f4A;
            }
            if (o->f4C <= 0) {
                o->f4C = n - o->f4C;
            }
        } else {
            o->f4A += n;
            o->f4C += n;
        }
    }
    for (i = 0; i < 2; i++) {
        Unk800BCE4C *o = sceneObjectSlots[i];

#ifdef REGION_INTERNATIONAL
        o->f4A = 1;
        o->f4C = 1;
#else
        o->f4A = 0x36;
        o->f4C = 0x36;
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

void requestSceneChange(s32 arg0, s32 arg1)
{
    DisplayScene *p = displayScene;
    StageScene *q = stageScene;

    p->pendingState = arg0;
    p->pendingArgument = arg1;
    q->flags |= 0x20000000;
}

void recordReplayTarget(int);
void recordReplayFrame(void);

void updateMissionFlightFrame(void)
{
    Unk8003A23C buf;
    Unk800BCE54_28 *p;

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
    buf.weaponAmmo = playerFlightOutput->weaponAmmo;
    buf.targetHalfAngle = playerFlightOutput->targetHalfAngle;
    buf.primaryTargetRange = playerFlightOutput->primaryTargetRange;
    buf.alternateTargetRange = playerFlightOutput->alternateTargetRange;
    updatePlayerTargeting(&buf);
    if (playerFlightOutput->lockedTargetSlot != buf.lockedTargetSlot) {
        if (stageScene->flags & 2)
            recordReplayTarget(buf.lockedTargetSlot);
    }
    p->fBC = buf.cameraTargetSlot;
    playerFlightOutput->lockedTargetSlot = buf.lockedTargetSlot;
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
    int buf[6];
    Unk800BCE54_28 *s;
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
            buf[0] = playerFlightOutput->weaponAmmo;
            updatePlayerTargeting((Unk8003A23C *)(&buf[0]));
            v = buf[4];
            p = playerFlightOutput;
            s->fBC = v;
            p->lockedTargetSlot = buf[5];
        }
    }
}

void updateMissionRadioFrame(void)
{
    Unk800BCE54_28 *p;
    int buf[6];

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
        buf[0] = playerFlightOutput->weaponAmmo;
        updatePlayerTargeting((Unk8003A23C *)buf);
        p->fBC = buf[4];
        playerFlightOutput->lockedTargetSlot = buf[5];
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

void buildStageCameraMatrices(SVECTOR *arg0, MATRIX *arg1, MATRIX *arg2) {
    buildYxzRotationQ12((SVECTOR *)((char *)arg0 + 0x14), arg1);
    TransposeMatrix(arg1, arg2);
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

/* gameDisplay in game_800257E8.c owns both frames. */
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
    Unk800BCE54_28 *cam = stageScene->activeCamera;

    rot.vx = cam->angleX >> 2;
    rot.vy = cam->angleY >> 2;
    rot.vz = cam->angleZ >> 2;
    if (~stageScene->flags & 0x100) {
        MATRIX *m;

        buildTerrainVisibilityGrid((VECTOR *)&cam->positionX, &rot, (RECT *)&cam->f1C, &grid);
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
        buildTerrainVisibilityGrid(&pos, &rot, (RECT *)&cam->f1C, &grid);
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
    Unk80063E4C hud;
    Unk80063E4C *args;
    SVECTOR zero;
    SVECTOR *offset;
    PlayerFlightOutput *state;
    Unk800BCE4C **objects;
    Unk800BCE54_28 *camera;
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
    args->lookAngles = (SVECTOR *)&camera->fB4;
    args->chaseView = playerChaseView;
    args->groundY = state->groundY;
    args->groundClearance = state->groundClearance;

    mode = camera->flagsAndSlot;
    if (mode & 0x100) {
        Unk800BCE4C *object;
        int idx;

        idx = mode & 0x3F;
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
    extern void updateCameraPose(Unk800BCE54_28 *arg0);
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
    addPrims(gameDisplayState->f8, stageScene->activeOrderingTable + 0xFFF, stageScene->activeOrderingTable);
    stageScene->drawOffsetX = 0;
    stageScene->drawOffsetY = 0;
    stageScene->centerOffsetX = 0;
    stageScene->centerOffsetY = 0;
    setup();
    updateCameraPose(stageScene->activeCamera);
    buildStageCameraMatrices((SVECTOR *)stageScene->activeCamera, &stageScene->cameraMatrix, &stageScene->viewMatrix);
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
        gameDisplayState->f957 = 1;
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
                return 0x60000000 | gameDisplayState->f3A0;
            }
            return 0x50000000;
        }
    } else {
        if (gameDisplayState->f39E == 0) {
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

#ifndef REGION_INTERNATIONAL
u_long *emitPauseSprite(s32 x, s32 y, u32 ot, u_long *prim, PauseSprite *uv, s32 shade)
{
    ((s16 *)prim)[4] = x;
    ((s16 *)prim)[5] = y;
    prim[1] = shade | (shade << 8) | (shade << 16) | 0x66000000;
    prim[3] = uv->packet.uv;
    prim[4] = uv->packet.wh;
    prim[0] = *(u32 *)ot | 0x04000000;
    *(u32 *)ot = ((u32)prim << 8) >> 8;
    return prim + 5;
}

/* Links a three-word packet in front of an ordering table entry. */
#endif

#define ADD_LEN3(ot, p) (*(u_long *)(p) = *(u_long *)(ot) | 0x03000000, *(u_long *)(ot) = (u_long)(p) << 8 >> 8)

u_long *emitPausePanel(u32 ot, u_long *prim, RECT *rect, s32 mode)
{
    s32 x = rect->x;
    s32 y = rect->y;
    s32 w = rect->w;
    s32 h = rect->h;
    s32 clut;
    u32 corner;
    u32 edge;
    u32 fill;
    SPRT_8 *sp;
    TILE *tl;

    switch (mode) {
    case 1:
        clut = PAUSE_CLUT + 0x80;
        corner = 0x76808080;
        edge = 0x62000000;
        fill = 0x62484848;
        break;
    case 2:
        clut = PAUSE_CLUT;
        corner = 0x76808080;
        edge = 0x62000098;
        fill = 0x620030F8;
        break;
    default:
        clut = PAUSE_CLUT;
        corner = 0x74808080;
        edge = 0x60000098;
        fill = 0x600030F8;
        break;
    }
    /* Four 8x8 corner sprites, then four edge tiles and three fill tiles.
     * Colour and code go in as one word, as do the texture corner and CLUT. */
    sp = (SPRT_8 *)prim;
    *(u_long *)&sp->r0 = corner;
    sp->x0 = x;
    sp->y0 = y;
    *(u_long *)&sp->u0 = (clut << 16) | 0x40E8;
    ADD_LEN3(ot, sp);
    sp++;
    *(u_long *)&sp->r0 = corner;
    sp->x0 = x + w - 8;
    sp->y0 = y;
    *(u_long *)&sp->u0 = (clut << 16) | 0x40F8;
    ADD_LEN3(ot, sp);
    sp++;
    *(u_long *)&sp->r0 = corner;
    sp->x0 = x;
    sp->y0 = y + h - 8;
    *(u_long *)&sp->u0 = (clut << 16) | 0x50E8;
    ADD_LEN3(ot, sp);
    sp++;
    *(u_long *)&sp->r0 = corner;
    sp->x0 = x + w - 8;
    sp->y0 = y + h - 8;
    *(u_long *)&sp->u0 = (clut << 16) | 0x50F8;
    ADD_LEN3(ot, sp);
    sp++;
    tl = (TILE *)sp;
    *(u_long *)&tl->r0 = edge;
    tl->x0 = x;
    tl->y0 = y + 8;
    tl->w = 2;
    tl->h = h - 16;
    ADD_LEN3(ot, tl);
    tl++;
    *(u_long *)&tl->r0 = edge;
    tl->x0 = x + w - 2;
    tl->y0 = y + 8;
    tl->w = 2;
    tl->h = h - 16;
    ADD_LEN3(ot, tl);
    tl++;
    *(u_long *)&tl->r0 = edge;
    tl->x0 = x + 8;
    tl->y0 = y;
    tl->w = w - 16;
    tl->h = 2;
    ADD_LEN3(ot, tl);
    tl++;
    *(u_long *)&tl->r0 = edge;
    tl->x0 = x + 8;
    tl->y0 = y + h - 2;
    tl->w = w - 16;
    tl->h = 2;
    ADD_LEN3(ot, tl);
    tl++;
    *(u_long *)&tl->r0 = fill;
    tl->x0 = x + 8;
    tl->y0 = y + 2;
    tl->w = w - 16;
    tl->h = 6;
    ADD_LEN3(ot, tl);
    tl++;
    *(u_long *)&tl->r0 = fill;
    tl->x0 = x + 2;
    tl->y0 = y + 8;
    tl->w = w - 4;
    tl->h = h - 16;
    ADD_LEN3(ot, tl);
    tl++;
    *(u_long *)&tl->r0 = fill;
    tl->x0 = x + 8;
    tl->y0 = y + h - 8;
    tl->w = w - 16;
    tl->h = 6;
    ADD_LEN3(ot, tl);
    tl++;
    return (u_long *)tl;
}

u32 *emitPauseDrawMode(u32 *a0, u32 *a1, int a2)
{
    ((u8 *)a1)[3] = 1;
    a1[1] = (a2 & 0x9FF) | 0xE1000000;
    a1[0] = (a1[0] & 0xFF000000) | (a0[0] & 0xFFFFFF);
    a0[0] = (a0[0] & 0xFF000000) | ((u32)a1 & 0xFFFFFF);
    return a1 + 2;
}

#define P ((PadX *)gameDisplayState)

void updatePauseMenuInput(void) {
    StageScene *a = stageScene;
    PadX *p;
    short *s;
    a->flags |= 0x40;
    s = (short *)((char *)a + 0x29C);
    if (P->pressedOrRepeat & 1) {
        *(u16 *)((char *)a + 0x29C) -= 1;
    }
    if (P->pressedOrRepeat & 2) {
        *(u16 *)((char *)a + 0x29C) += 1;
    }
    if (*(short *)((char *)a + 0x29C) < 0) {
        *(short *)((char *)a + 0x29C) = 4;
    }
    if (!(*(short *)((char *)a + 0x29C) < 5)) {
        *(short *)((char *)a + 0x29C) = 0;
    }
    if (*(short *)((char *)a + 0x29C) == 1) {
        PadX *q = P;
        if (q->pressedOrRepeat & 0xC) {
            q->targetTrackingCameraEnabled = q->targetTrackingCameraEnabled == 0;
        }
    }
    if (*s == 2) {
        PadX *r = P;
        if (r->pressedOrRepeat & 0xC) {
            r->hudHidden = r->hudHidden == 0;
            if (P->hudHidden) {
                setStageHudVisible(0);
            } else {
                setStageHudVisible(1);
            }
        }
    }
    if (P->pressed & 0x40) {
        *s = 0;
    }
    p = P;
    if (p->pressed & 0x10) {
        switch (*s) {
        case 0:
            p->flags |= 0x8000000;
            break;
        case 3:
            p->flags |= 0x8000000;
            stageScene->flags |= 0x40000000;
            break;
        case 4:
            p->flags |= 0x8000000;
            stageScene->flags |= 0x80000000;
            break;
        }
    }
}

extern PauseSprite pauseSprites[];
extern s32 pauseRows[];
/* Keep the frame and highlight references absolute. */
extern RECT pauseFrame[];
extern RECT pauseHighlight[];
u_long *emitPausePanel(u32 ot, u_long *prim, RECT *rect, s32 arg3);

#ifndef REGION_INTERNATIONAL
u_long *drawPauseMenu(u32 a0, u_long *a1)
{
    RECT frame = pauseFrame[0];
    RECT box = pauseHighlight[0];
    s16 *sel = &CAM->menuRows.pauseRow;

    if (*sel == 0) {
        a1 = emitPauseSprite(box.x + 6, box.y + 5 + pauseRows[0], a0, a1, &pauseSprites[1], 0x60);
        a1 = (u_long *)emitPauseDrawMode((u32 *)a0, (u32 *)a1, 0x35);
    } else {
        a1 = emitPauseSprite(box.x + 6, box.y + 5 + pauseRows[0], a0, a1, &pauseSprites[1], 0x40);
        a1 = (u_long *)emitPauseDrawMode((u32 *)a0, (u32 *)a1, 0x55);
    }
    if (*sel == 1) {
        a1 = emitPauseSprite(box.x + 6, box.y + 5 + pauseRows[1], a0, a1, &pauseSprites[8], 0x60);
        a1 = emitPauseSprite(box.x + 0x33, box.y + 5 + pauseRows[1], a0, a1, &pauseSprites[7], 0x60);
        a1 = emitPauseSprite(box.x + 0x71, box.y + 5 + pauseRows[1], a0, a1, &pauseSprites[3 + gameDisplayState->f39D], 0x60);
        a1 = (u_long *)emitPauseDrawMode((u32 *)a0, (u32 *)a1, 0x35);
    } else {
        a1 = emitPauseSprite(box.x + 6, box.y + 5 + pauseRows[1], a0, a1, &pauseSprites[8], 0x40);
        a1 = emitPauseSprite(box.x + 0x33, box.y + 5 + pauseRows[1], a0, a1, &pauseSprites[7], 0x40);
        a1 = emitPauseSprite(box.x + 0x71, box.y + 5 + pauseRows[1], a0, a1, &pauseSprites[3 + gameDisplayState->f39D], 0x40);
        a1 = (u_long *)emitPauseDrawMode((u32 *)a0, (u32 *)a1, 0x55);
    }
    if (*sel == 2) {
        a1 = emitPauseSprite(box.x + 6, box.y + 5 + pauseRows[2], a0, a1, &pauseSprites[2], 0x60);
        a1 = emitPauseSprite(box.x + 0x72, box.y + 5 + pauseRows[2], a0, a1, gameDisplayState->f39E == 0 ? &pauseSprites[4] : &pauseSprites[3], 0x60);
        a1 = (u_long *)emitPauseDrawMode((u32 *)a0, (u32 *)a1, 0x35);
    } else {
        a1 = emitPauseSprite(box.x + 6, box.y + 5 + pauseRows[2], a0, a1, &pauseSprites[2], 0x40);
        a1 = emitPauseSprite(box.x + 0x72, box.y + 5 + pauseRows[2], a0, a1, gameDisplayState->f39E == 0 ? &pauseSprites[4] : &pauseSprites[3], 0x40);
        a1 = (u_long *)emitPauseDrawMode((u32 *)a0, (u32 *)a1, 0x55);
    }
    if (*sel == 3) {
        a1 = emitPauseSprite(box.x + 6, box.y + 5 + pauseRows[3], a0, a1, &pauseSprites[9], 0x60);
        a1 = emitPauseSprite(box.x + 0x19, box.y + 5 + pauseRows[3], a0, a1, &pauseSprites[10], 0x60);
        a1 = emitPauseSprite(box.x + 0x50, box.y + 5 + pauseRows[3], a0, a1, &pauseSprites[6], 0x60);
        a1 = (u_long *)emitPauseDrawMode((u32 *)a0, (u32 *)a1, 0x35);
    } else {
        a1 = emitPauseSprite(box.x + 6, box.y + 5 + pauseRows[3], a0, a1, &pauseSprites[9], 0x40);
        a1 = emitPauseSprite(box.x + 0x19, box.y + 5 + pauseRows[3], a0, a1, &pauseSprites[10], 0x40);
        a1 = emitPauseSprite(box.x + 0x50, box.y + 5 + pauseRows[3], a0, a1, &pauseSprites[6], 0x40);
        a1 = (u_long *)emitPauseDrawMode((u32 *)a0, (u32 *)a1, 0x55);
    }
    if (*sel == 4) {
        a1 = emitPauseSprite(box.x + 6, box.y + 5 + pauseRows[4], a0, a1, &pauseSprites[5], 0x60);
        a1 = emitPauseSprite(box.x + 0x50, box.y + 5 + pauseRows[4], a0, a1, &pauseSprites[6], 0x60);
        a1 = (u_long *)emitPauseDrawMode((u32 *)a0, (u32 *)a1, 0x35);
    } else {
        a1 = emitPauseSprite(box.x + 6, box.y + 5 + pauseRows[4], a0, a1, &pauseSprites[5], 0x40);
        a1 = emitPauseSprite(box.x + 0x50, box.y + 5 + pauseRows[4], a0, a1, &pauseSprites[6], 0x40);
        a1 = (u_long *)emitPauseDrawMode((u32 *)a0, (u32 *)a1, 0x55);
    }
    box.y += pauseRows[*sel];
    a1 = emitPausePanel(a0, a1, &box, 1);
    a1 = (u_long *)emitPauseDrawMode((u32 *)a0, (u32 *)a1, 0x55);
    a1 = emitPausePanel(a0, a1, &frame, 2);
    a1 = emitPauseSprite(0x7D, 0x4A, a0, a1, &pauseSprites[0], 0xC0);
    return (u_long *)emitPauseDrawMode((u32 *)a0, (u32 *)a1, 0x15);
}
#else
extern const u8 **promptTranslations[];
int measureLocalizedPrompt(const u8 *);
u_long *drawLocalizedPrompt(u_long *, u_long *, int, int, int, int, int);

u_long *drawPauseMenu(u32 ot, u_long *p)
{
    RECT frame = pauseFrame[0];
    RECT box = pauseHighlight[0];
    s16 *sel = &stageScene->menuRows.pauseRow;
    int color;
    int id;

    p = drawLocalizedPrompt((u_long *)ot, p, box.x + 8, box.y + 2 + pauseRows[0], 0x808080, 0, 5);
    if (*sel == 0)
        p = (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)p, 0x35);
    else
        p = (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)p, 0x55);

    p = drawLocalizedPrompt((u_long *)ot, p, box.x + 8, box.y + 2 + pauseRows[1], 0x808080, 0, 6);
    id = gameDisplayState->f39D ? 7 : 8;
    p = drawLocalizedPrompt((u_long *)ot, p, box.x + box.w - 6, box.y + 2 + pauseRows[1], 0x808080, 2, id);
    if (*sel == 1)
        p = (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)p, 0x35);
    else
        p = (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)p, 0x55);

    p = drawLocalizedPrompt((u_long *)ot, p, box.x + 8, box.y + 2 + pauseRows[2], 0x808080, 0, 12);
    id = gameDisplayState->f39E ? 8 : 7;
    p = drawLocalizedPrompt((u_long *)ot, p, box.x + box.w - 6, box.y + 2 + pauseRows[2], 0x808080, 2, id);
    if (*sel == 2)
        p = (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)p, 0x35);
    else
        p = (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)p, 0x55);

    p = drawLocalizedPrompt((u_long *)ot, p, box.x + 8, box.y + 2 + pauseRows[3], 0x808080, 0, 9);
    if (*sel == 3)
        p = (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)p, 0x35);
    else
        p = (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)p, 0x55);

    p = drawLocalizedPrompt((u_long *)ot, p, box.x + 8, box.y + 2 + pauseRows[4], 0x808080, 0, 10);
    if (*sel == 4)
        p = (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)p, 0x35);
    else
        p = (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)p, 0x55);
    box.y += pauseRows[*sel];
    p = emitPausePanel(ot, p, &box, 1);
    p = (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)p, 0x55);
    p = emitPausePanel(ot, p, &frame, 2);
    color = (gameDisplayState->presentationCount << 3) & 511;
    if (color >= 256)
        color = 511 - color;
    color |= color << 8 | color << 16;
    p = drawLocalizedPrompt((u_long *)ot, p, 160, 72, color, 1, 1);
    color &= 0xFF0000;
    p = drawLocalizedPrompt((u_long *)ot, p, 161, 73, color, 1, 1);
    return (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)p, 0x15);
}
#endif

void updateMissionConfirmInput(void *arg0, void *arg1)
{
    StageMenuRows *p;

    stageScene->flags |= 0x40;
    p = &stageScene->menuRows;
    if (gameDisplayState->input.pressedOrRepeat & 1) {
        p->confirmRow--;
    }
    if (gameDisplayState->input.pressedOrRepeat & 2) {
        p->confirmRow++;
    }
    if (p->confirmRow < 0) {
        p->confirmRow = 1;
    }
    if (p->confirmRow >= 2) {
        p->confirmRow = 0;
    }
    if (gameDisplayState->input.pressed & 0x10) {
        switch (p->confirmRow) {
        case 0:
            stageScene->flags |= 0x40000000;
            break;
        case 1:
            stageScene->flags |= 0x80000000;
            break;
        }
    }
}

void updateRetryPromptInput(void)
{
    StageScene *p;
    int v;

    p = stageScene;
    v = p->flags;
    p->flags = v | 0x40;
    if (gameDisplayState->input.pressed & 0x40) {
        p->flags = v | 0x60;
    }
}

/* The frame and the highlight bar of the two-choice prompt: this function's two local
 * initialisers, declared without a size like the pair above. */
extern RECT confirmFrame[];
extern RECT confirmHighlight[];
/* The two rows' vertical offsets; retail indexes them from their own address. */
extern s32 confirmRows[];

#ifndef REGION_INTERNATIONAL
u_long *drawMissionConfirmPrompt(int a0, u_long *a1)
{
    RECT frame = confirmFrame[0];
    RECT box = confirmHighlight[0];
    StageMenuRows *sel = &CAM->menuRows;

    if (sel->confirmRow == 0) {
        a1 = emitPauseSprite(box.x + 0x3A, box.y + 5 + confirmRows[0], a0, a1, &pauseSprites[12], 0x60);
        a1 = (u_long *)emitPauseDrawMode((u32 *)a0, (u32 *)a1, 0x35);
    } else {
        a1 = emitPauseSprite(box.x + 0x3A, box.y + 5 + confirmRows[0], a0, a1, &pauseSprites[12], 0x40);
        a1 = (u_long *)emitPauseDrawMode((u32 *)a0, (u32 *)a1, 0x55);
    }
    if (sel->confirmRow == 1) {
        a1 = emitPauseSprite(box.x + 0x40, box.y + 5 + confirmRows[1], a0, a1, &pauseSprites[13], 0x60);
        a1 = (u_long *)emitPauseDrawMode((u32 *)a0, (u32 *)a1, 0x35);
    } else {
        a1 = emitPauseSprite(box.x + 0x40, box.y + 5 + confirmRows[1], a0, a1, &pauseSprites[13], 0x40);
        a1 = (u_long *)emitPauseDrawMode((u32 *)a0, (u32 *)a1, 0x55);
    }
    box.y += confirmRows[sel->confirmRow];
    a1 = emitPausePanel(a0, a1, &box, 1);
    a1 = (u_long *)emitPauseDrawMode((u32 *)a0, (u32 *)a1, 0x55);
    a1 = emitPausePanel(a0, a1, &frame, 2);
    a1 = emitPauseSprite(0x7D, 0x5A, a0, a1, &pauseSprites[14], 0xC0);
    return (u_long *)emitPauseDrawMode((u32 *)a0, (u32 *)a1, 0x15);
}
#else
u_long *drawMissionConfirmPrompt(int ot, u_long *p)
{
    RECT frame = confirmFrame[0];
    RECT box = confirmHighlight[0];
    StageMenuRows *sel = &stageScene->menuRows;
    int color;

    p = drawLocalizedPrompt((u_long *)ot, p, 160, box.y + 2 + confirmRows[0], 0x808080, 1, 3);
    if (sel->confirmRow == 0)
        p = (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)p, 0x35);
    else
        p = (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)p, 0x55);
    p = drawLocalizedPrompt((u_long *)ot, p, 160, box.y + 2 + confirmRows[1], 0x808080, 1, 4);
    if (sel->confirmRow == 1)
        p = (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)p, 0x35);
    else
        p = (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)p, 0x55);
    box.y += confirmRows[sel->confirmRow];
    p = emitPausePanel(ot, p, &box, 1);
    p = (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)p, 0x55);
    p = emitPausePanel(ot, p, &frame, 2);
    color = (gameDisplayState->presentationCount << 3) & 511;
    if (color >= 256)
        color = 511 - color;
    color |= color << 8 | color << 16;
    p = drawLocalizedPrompt((u_long *)ot, p, 160, 90, color, 1, 0);
    color &= 0xFF0000;
    p = drawLocalizedPrompt((u_long *)ot, p, 161, 91, color, 1, 0);
    return (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)p, 0x15);
}
#endif

extern char stageRetryPrompt[];
extern char stageExitPrompt[];
extern char stageTitleText[];

#ifdef REGION_INTERNATIONAL
INCLUDE_RODATA(RESIDENT_ASM "/game_80032518", stageLabelData);
INCLUDE_RODATA(RESIDENT_ASM "/game_80032518", stageTitleText);
#else
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageRetryPrompt);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageExitPrompt);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageTitleText);
#endif

#ifdef REGION_INTERNATIONAL
u_long *drawLocalizedPrompt(u_long *, u_long *, int, int, int, int, int);
#endif

u_long *drawRetryPrompt(u_long *a0, u_long *a1)
{
    int x;
    int y;

    x = (u16)angleSinTable[((u32)stageScene->sceneTicks << 8) & 0x3F00];
    x = (short)x >> 2;
    if (x < 0) x = -x;
    y = (x >> 6) << 8;
#ifdef REGION_INTERNATIONAL
    a1 = drawLocalizedPrompt(a0, a1, 160, 212, y, 1, 11);
    return (u_long *)emitPauseDrawMode((u32 *)a0, (u32 *)a1, 0x35);
#else
    return drawPromptText(a0, a1, 0x28, 0xD4, y, stageRetryPrompt);
#endif
}

extern PauseSprite exitSprites[];

u_long *drawExitPrompt(u_long *ot, u_long *prim)
{
    s32 fade;
#ifdef REGION_INTERNATIONAL
    prim = (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)prim, 0x35);
    prim = drawLocalizedPrompt(ot, prim, 16, 28, 0x808080, 0, 2);
    prim = drawLocalizedPrompt(ot, prim, 17, 29, 0x800000, 0, 2);
    prim = (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)prim, 0x15);
#else
    s16 shade;

    shade = angleSinTable[((u32)gameDisplayState->frameCounter << 9) & 0x3E00];
    shade = (((shade >> 3) + 0x800) * 9) >> 8;
    prim = (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)prim, 0x35);
    prim = emitPauseSprite(0x10, 0x1C, (u32)ot, prim, &exitSprites[0], shade);
    prim = emitPauseSprite(0x2D, 0x1C, (u32)ot, prim, &exitSprites[1], shade);
    prim = (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)prim, 0x35);
#endif
    fade = stageScene->sceneTicks;
    if (fade >= 91) {
        fade = (fade - 90) << 2;
        if (fade >= 65) {
            fade = 64;
        }
#ifdef REGION_INTERNATIONAL
        prim = drawLocalizedPrompt(ot, prim, 160, RENDER_HEIGHT - 28, fade << 8, 1, 11);
    }
    return (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)prim, 0x35);
#else
        prim = drawPromptText(ot, prim, 0x30, 0xD4, fade << 8, stageExitPrompt);
    }
    return prim;
#endif
}

#ifdef REGION_INTERNATIONAL
u_long *drawLocalizedLabelPair(u_long *ot, u_long *p, int x, int y, int difficulty)
{
    int color = 0x8000;
    u8 labels[] = {14, 15, 16, 16};
    const u8 *title = promptTranslations[13][gameDisplayState->languageId];

    p = (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)p, 0x35);
    p = drawLocalizedPrompt(ot, p, x, y, color, 0, 13);
    x += measureLocalizedPrompt(title);
    p = drawLocalizedPrompt(ot, p, x, y, color, 0, labels[difficulty]);
    return (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)p, 0x15);
}
#endif

u_long *drawTitleRule(u_long *ot, u_long *prim, int fade)
{
    int scaled, color;

    if (fade >= 0x1001)
        fade = 0x1000;
    if (fade < 0)
        fade = 0;

    scaled = fade * 124;
    color = (scaled / 4096) >> 1;

    color <<= 8;
    prim[1] = 0x62000000 | color;
    ((short *)prim)[5] = RENDER_HEIGHT - 24;
    ((short *)prim)[6] = 0x140;
    ((short *)prim)[4] = 0;
    ((short *)prim)[7] = 2;

    *prim = *ot | 0x3000000;
    *ot = ((u32)prim << 8) >> 8;
    prim += 4;

    color = fade / 64;
    color >>= 1;
    color <<= 8;
    return drawPromptText(ot, prim, 0xE0, RENDER_HEIGHT - 32, color, stageTitleText);
}

u_long *drawPromptText(u_long *ot, u_long *p, int x, int y, int color, char *text)
{
    int c;
    u_long *q;

    c = (u8)*text++;
    while (c != 0) {
        c -= 0x20;
        if (c != 0) {
            q = p;
            q[1] = color | 0x76000000;
            q[3] = ((c & 0xF) * 8 + 0x80) | ((c >> 4) * 0x800 + 0x4700) | 0x7F980000;
            ((short *)q)[4] = x;
            ((short *)q)[5] = y;
            *p = *ot | 0x3000000;
            *ot = ((unsigned)p << 8) >> 8;
            p += 4;
            if (c == 0x2D)
                x++;
            else if (c == 0x37)
                x++;
            if (c == 0x3B || c == 0x3D)
                x -= 4;
            if ((unsigned)(c - 0x1A) < 2)
                x -= 5;
        }
        x += 8;
        c = (u8)*text++;
    }
    return (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)p, 0x36);
}

void setStageHudVisible(s32 arg0)
{
    if (arg0 == 0 ||
        ((PadX *)gameDisplayState)->hudHidden != 0 ||
        (stageScene->activeCamera->mode & 0x800)) {
        stageScene->flags |= 1;
    } else {
        stageScene->flags &= -2;
    }
}

#ifdef REGION_INTERNATIONAL
typedef struct {
    s16 clut;
    u16 uv;
    u8 width, height;
    s16 yOffset;
} PromptGlyph;

extern PromptGlyph promptGlyphs[];

u_long *drawLocalizedGlyphs(u_long *ot, u_long *p, int x, int y, int color, const u8 *text);
INCLUDE_ASM(RESIDENT_ASM "/game_80032518", drawLocalizedGlyphs);

int measureLocalizedPrompt(const u8 *text)
{
    int w = 0;
    int c;
    while ((c = *text++) != 0) {
        c -= ' ';
        if (c != 0)
            w += promptGlyphs[c].width;
        else
            w += 6;
    }
    return w;
}

u_long *drawLocalizedPrompt(u_long *ot, u_long *p, int x, int y, int color, int align, int id)
{
    const u8 *text = promptTranslations[id][gameDisplayState->languageId];

    switch (align) {
    case 1:
        x -= measureLocalizedPrompt(text) >> 1;
        break;
    case 2:
        x -= measureLocalizedPrompt(text);
        break;
    }
    p = drawLocalizedGlyphs(ot, p, x, y, color, text);
    return p;
}
#endif

void clearStageReadPending(s32 result)
{
    stageFadePtr->readPending = 0;
}

extern short firstStageFiles[];
extern short secondStageFiles[];
extern void initStageLoadDisplay(void);
extern u_long *queueFadeTile(u_long *, u_long *, int);

int stepStageLoading(void)
{
    int r;
    GameDisplayState *p;
    FadeState *t;
    int z;

    r = getActiveStreamId();
    p = gameDisplayState;
    if (r == firstStageFiles[p->missionSlot]) {
        stageFadePtr->readPhase = 1;
        stageFadePtr->readProgress = getStreamReadProgress(0);
    } else if (r == secondStageFiles[p->stageEntryId]) {
        stageFadePtr->readPhase = 2;
        stageFadePtr->readProgress = getStreamReadProgress(0);
    }
    if (stageFadePtr->loadTicks <= 0) {
        initStageLoadDisplay();
    }
    if ((unsigned short)(stageFadePtr->loadTicks - 1) < 2) {
        gameDisplayState->f14 =
            queueFadeTile(gameDisplayState->frameOrderingTable,
                          gameDisplayState->f14, 0);
    }
    if (stageFadePtr->loadTicks >= 3) {
        drawStageLoadDisplay();
    }
    t = stageFadePtr;
    z = t->readPending == 0;
    t->loadTicks = t->loadTicks + 1;
    return z << 26;
}

extern u8 stageFadeModes[60];
void disableGameVoiceReverb(void);
void advanceStageEntry(void);

int loadFirstStageFile(void)
{
    int stage;
    void *t;

    requestStreamReset(0, 0);
    disableGameVoiceReverb();
    if (gameDisplayState->replayCycleMode)
        advanceStageEntry();
    gameDisplayState->f957 = 0;
    stage = gameDisplayState->missionSlot;
    gameDisplayState->stageCrashCount = 0;
    gameDisplayState->f3AC = 0;
    displayScene->streamReadSlot = firstStageFiles[stage];
    t = allocResidentBytes(streamReadListSize(&displayScene->streamReadSlot, 1));
    stageFadePtr->readPending = 1;
    enqueueStreamReadList(&displayScene->streamReadSlot, 1, (int)t, clearStageReadPending);
    displayControl->displayMode = 0;
    displayControl->vsyncMode = 0;
    displayControl->requestFlags |= 1;
    stageFadePtr->loadTicks = 0;
    stageFadePtr->loadDisplayMode = stageFadeModes[stage];
    if (gameDisplayState->replayCycleMode)
        stageFadePtr->loadDisplayMode = 1;
    stageFadePtr->readPhase = 0;
    stageFadePtr->readProgress = 0;
    stepStageLoading();
    return 0x4000000;
}

s32 unpackStageBlock(void)
{
    DisplayScene *sys = displayScene;
    s32 **st;
    s32 **h;
    s32 **dst;
    s32 *p;
    s32 n;
    s32 wordDelta;
    s32 i;

    h = relocateOffsetList((void *)sys->streamReadSlot);
    loadSampleBank(h[16]);
    unpackAndUploadTimList((s32)h[15], h[16]);
    DrawSync(0);
    unpackAndUploadTimList((s32)h[14], h[15]);
    DrawSync(0);
    unpackAndUploadTimList((s32)h[13], h[14]);
    DrawSync(0);
    unpackAndUploadTimList((s32)h[12], h[13]);
    DrawSync(0);
    unpackAndUploadTimList((s32)h[11], h[12]);
    DrawSync(0);
    /* Move the packed prefix out of the way before expanding it in place. */
    n = (s32)((u32)h[11] - (u32)h) >> 2;
    dst = (s32 **)((u32)0x801FB700 - ((u32)n << 2));
    wordDelta = (s32)((u32)dst - (u32)h);
    wordDelta >>= 2;
    copyWordsForward((int *)dst, (int *)h, n);
    /* Only the eleven packed table pointers move with the prefix. */
    dst[0] += wordDelta;
    dst[1] += wordDelta;
    dst[2] += wordDelta;
    dst[3] += wordDelta;
    dst[4] += wordDelta;
    dst[5] += wordDelta;
    dst[6] += wordDelta;
    dst[7] += wordDelta;
    dst[8] += wordDelta;
    dst[9] += wordDelta;
    dst[10] += wordDelta;
    p = (s32 *)(h + 17);
    h[0] = p;
    p = (s32 *)func_800AFD08((s32)dst[0], p);
    h[1] = p;
    p = (s32 *)func_800AFD08((s32)dst[1], p);
    h[2] = p;
    p = (s32 *)func_800AFD08((s32)dst[2], p);
    h[3] = p;
    p = (s32 *)func_800AFD08((s32)dst[3], p);
    h[4] = p;
    p = (s32 *)func_800AFD08((s32)dst[4], p);
    h[5] = p;
    p = (s32 *)func_800AFD08((s32)dst[5], p);
    h[6] = p;
    p = (s32 *)func_800AFD08((s32)dst[6], p);
    h[7] = p;
    p = (s32 *)func_800AFD08((s32)dst[7], p);
    h[8] = p;
    p = (s32 *)func_800AFD08((s32)dst[8], p);
    h[9] = p;
    p = (s32 *)func_800AFD08((s32)dst[9], p);
    h[10] = p;
    h[11] = (s32 *)func_800AFD08((s32)dst[10], p);
    sys->stageTables[0] = h[0];
    gameDisplayState->stageCountA = *h[3];
    gameDisplayState->stageCountB = *h[5];
    st = sys->stageTables;
    st[1] = h[1];
    st[8] = h[8];
    st[6] = h[6];
    st[7] = h[7];
    /* Table 2 keeps the count word and is indexed from one. */
    st[2] = (s32 *)(relocateOffsetList(h[2]) - 1);
    st[3] = (s32 *)relocateOffsetList(h[3]);
    st[4] = (s32 *)relocateOffsetList(h[4]);
    st[5] = (s32 *)relocateOffsetList(h[5]);
    st[9] = (s32 *)relocateOffsetList(h[9]);
    st[10] = (s32 *)relocateOffsetList(h[10]);
    for (i = 1; i <= *h[2]; i++) {
        relocateOffsets(st[2][i], (int *)(st[2][i] + 4), 4);
    }
    for (i = 0; i < *h[3]; i++) {
        relocateOffsets(st[3][i], (int *)(st[3][i] + 4), 6);
    }
    for (i = 0; i < *h[4]; i++) {
        relocateOffsets(st[4][i], (int *)(st[4][i] + 4), 6);
    }
    for (i = 0; i < *h[5]; i++) {
        relocateOffsets(st[5][i], (int *)(st[5][i] + 4), 4);
    }
    for (i = 0; i < *h[4]; i++) {
        st[3][i + 0x60] = st[4][i];
    }
    initStageDepthPalettes((s32)st[0] + 8, (short *)((s32)st[0] + 0x78), st[0][0x1D]);
    setResidentArenaCursor((u32)h[11]);
    stepStageLoading();
    return 0x4000000;
}


int loadSecondStageFile(void)
{
    void *t;

    displayScene->streamReadSlot = secondStageFiles[gameDisplayState->stageEntryId];
    t = allocResidentBytes(streamReadListSize(&displayScene->streamReadSlot, 1));
    stageFadePtr->readPending = 1;
    enqueueStreamReadList(&displayScene->streamReadSlot, 1, (int)t, clearStageReadPending);
    stepStageLoading();
    return 0x4000000;
}

int unpackSecondaryStageBlock(void)
{
    DisplayScene *state = displayScene;
    s32 **block;
    s32 **copy;
    s32 *end;
    int delta;
    int words;
    int i;
    SecondaryStageTables *tables;
    s32 **list;

    block = relocateOffsetList((void *)state->streamReadSlot);
    loadSampleBank(block[3]);
    unpackAndUploadTimList((int)block[2], block[3]);
    DrawSync(0);
    words = (s32)((u32)block[2] - (u32)block) >> 2;
    copy = (s32 **)((u32)0x801FB700 - ((u32)words << 2));
    delta = (s32)((u32)copy - (u32)block);
    delta >>= 2;
    copyWordsForward((s32 *)copy, (s32 *)block, words);
    copy[0] += delta;
    copy[1] += delta;
    end = (s32 *)(block + 4);
    block[0] = end;
    end = (s32 *)func_800AFD08((int)copy[0], end);
    block[1] = end;
    block[2] = (s32 *)func_800AFD08((int)copy[1], end);
    tables = &state->secondary;
    tables->records = relocateOffsetList(block[0]);
    for (i = 0; i < *block[0]; i++) {
        list = tables->records;
        relocateOffsets((int)list[i], list[i] + 1, 6);
    }
    gameDisplayState->secondaryRecordCount = *block[0];
    tables->effects = (Unk800BCE50_C *)block[1];
    setResidentArenaCursor((u32)block[2]);
    displayScene->secondaryEnd = peekResidentArena(0);
    stepStageLoading();
    displayControl->displayMode = 0;
    displayControl->vsyncMode = 0;
    displayControl->requestFlags |= 5;
    return 0x4000000;
}

extern StageEntry stageEntries[];

void advanceStageEntry(void)
{
    int i;

#ifdef REGION_INTERNATIONAL
    if (gameDisplayState->stageCycleIndex >= 16)
        gameDisplayState->stageCycleIndex = 1;
#else
    gameDisplayState->stageCycleIndex++;
    gameDisplayState->stageCycleIndex %= 37U;
#endif
    i = gameDisplayState->stageCycleIndex;
    gameDisplayState->missionSlot = stageEntries[i].first;
    gameDisplayState->stageEntryId = stageEntries[i].second;
}

int loadStageEntry(void)
{
    void *t;

    displayScene->streamReadSlot = stageEntries[gameDisplayState->stageCycleIndex].file;
    t = allocResidentBytes(streamReadListSize(&displayScene->streamReadSlot, 1));
    stageFadePtr->readPending = 1;
    enqueueStreamReadList(&displayScene->streamReadSlot, 1, (int)t, clearStageReadPending);
    stepStageLoading();
    return 0x4000000;
}

void bindReplayRing(s32 **);

int startStageEntryReplay(void)
{
    stepStageLoading();
    bindReplayRing(relocateOffsetList(*relocateOffsetList((void *)displayScene->streamReadSlot)));
    stageScene->sceneState = 0x80;
    stageScene->sceneArgument = 0;
    return handleMissionSceneChange(0, 0);
}

u_long *queueFadeTile(u_long *ot, u_long *buf, int v)
{
    DR_TPAGE *page = (DR_TPAGE *)(buf + 3);
    TILE *tile = (TILE *)(buf + 5);
    u_long *restore;

    buf[0] = ((u32)page << 8 >> 8) | 0x02000000;
    buf[1] = 0xE6000001;
    buf[2] = 0;
    if (v < 0) {
        v = -(u32)v;
        page->tag = ((u32)tile << 8 >> 8) | 0x01000000;
        page->code[0] = 0xE1000240;
    } else {
        page->tag = ((u32)tile << 8 >> 8) | 0x01000000;
        page->code[0] = 0xE1000220;
    }
    tile->tag = 0x03000000;
    ((u_long *)tile)[1] = (v | ((u32)v << 8) | ((u32)v << 16)) | 0x62000000;
    tile->w = 0x140;
    tile->h = RENDER_HEIGHT;
    restore = (u_long *)(tile + 1);
    restore[0] = 0x02000000;
    tile->x0 = 0;
    tile->y0 = 0;
    restore[1] = 0xE6000000;
    restore[2] = 0;
    addPrim(ot, restore);
    addPrims_lu(ot, buf, tile);
    return restore + 3;
}

u_long *queueVramCopy(u_long *ot, u_long *buf, int sx, int sy, int dx, int dy, int width, int height)
{
    DR_MOVE *p = (DR_MOVE *)buf;
    p->tag = 0x05000000;
    p->code[0] = 0x01000000;
    p->code[1] = 0x80000000;
    p->code[2] = (sx & 0xFFFF) | ((u32)sy << 16);
    p->code[3] = (dx & 0xFFFF) | ((u32)dy << 16);
    p->code[4] = (width & 0xFFFF) | ((u32)height << 16);
    p->tag = (p->tag & 0xFF000000) | (ot[0] & 0xFFFFFF);
    ot[0] = (ot[0] & 0xFF000000) | ((u_long)buf & 0xFFFFFF);
    return buf + 6;
}

u_long *copyDisplayBuffer(u_long *ot, u_long *buf)
{
    int height = RENDER_HEIGHT;
    displayControl->requestFlags |= 4;
    if (!gameDisplayState->displayBufferIndex)
        return queueVramCopy(ot, buf, 0, 0, 0, 256, 320, height);
    return queueVramCopy(ot, buf, 0, 256, 0, 0, 320, height);
}

u_long *drawStageLoadDotField(u_long *ot, u_long *cursor)
{
    SVECTOR rotation;
    MATRIX matrix;
    u32 tick;
    s16 angle;
    s32 distance;

    tick = gameDisplayState->vsyncTick;
    angle = angleSinTable[(tick << 1) & 0x3FFF];
    rotation.vx = angle;
    rotation.vy = angle;
    rotation.vz = angle;
    buildYxzRotationQ12(&rotation, &matrix);
    gte_SetRotMatrix(&matrix);

    rotation.vx = angleSinTable[(tick << 3) & 0x3FFF] >> 1;
    rotation.vy = angle >> 1;
    rotation.vz = angleSinTable[(tick << 4) & 0x3FFF] >> 1;
    gte_ctc2(rotation.vx, 5);
    gte_ctc2(rotation.vy, 6);
    gte_ctc2(rotation.vz, 7);
    distance = (rcos(tick << 4) >> 6) + 300;
    gte_ctc2(distance, 26);
    SetGeomOffset(160, RENDER_CENTER_Y);
    /* FAKE(asm): keep cursor in s4 and ot in s5 across the setup calls. */
    __asm__ volatile("" : : "r"(cursor));
    return drawProjectedDotField(ot, cursor);
}

/* Four gradient quads that close in from the screen edges: n = 0 covers
 * nothing, n = 0x1000 meets in the centre. */
u_long *emitStageEdgeGradients(u_long *ot, u_long *prim, s32 n, u32 inner, u32 outer)
{
    s32 x = (n * 160) / 4096;
    s32 rx = 320 - x;
    s32 y = (n * RENDER_CENTER_Y) / 4096;
    s32 ry = RENDER_HEIGHT - y;
    POLY_G4 *q = (POLY_G4 *)prim;

    setPolyG4(q);
    *(u_long *)&q->r0 = inner | 0x38000000;
    *(u_long *)&q->r1 = inner;
    *(u_long *)&q->r2 = outer;
    *(u_long *)&q->r3 = outer;
    q->x0 = 0;
    q->y0 = 0;
    q->x1 = 320;
    q->y1 = 0;
    q->x2 = x;
    q->y2 = y;
    q->x3 = rx;
    q->y3 = y;
    addPrim(ot, q);
    q++;
    setPolyG4(q);
    *(u_long *)&q->r0 = inner | 0x38000000;
    *(u_long *)&q->r1 = inner;
    *(u_long *)&q->r2 = outer;
    *(u_long *)&q->r3 = outer;
    q->x0 = 320;
    q->y0 = RENDER_HEIGHT;
    q->x1 = 0;
    q->y1 = RENDER_HEIGHT;
    q->x2 = rx;
    q->y2 = ry;
    q->x3 = x;
    q->y3 = ry;
    addPrim(ot, q);
    q++;
    setPolyG4(q);
    *(u_long *)&q->r0 = inner | 0x38000000;
    *(u_long *)&q->r1 = inner;
    *(u_long *)&q->r2 = outer;
    *(u_long *)&q->r3 = outer;
    q->x0 = 0;
    q->y0 = RENDER_HEIGHT;
    q->x1 = 0;
    q->y1 = 0;
    q->x2 = x;
    q->y2 = ry;
    q->x3 = x;
    q->y3 = y;
    addPrim(ot, q);
    q++;
    setPolyG4(q);
    *(u_long *)&q->r0 = inner | 0x38000000;
    *(u_long *)&q->r1 = inner;
    *(u_long *)&q->r2 = outer;
    *(u_long *)&q->r3 = outer;
    q->x0 = 320;
    q->y0 = 0;
    q->x1 = 320;
    q->y1 = RENDER_HEIGHT;
    q->x2 = rx;
    q->y2 = y;
    q->x3 = rx;
    q->y3 = ry;
    addPrim(ot, q);
    q++;
    return (u_long *)q;
}

extern const char *levelTitles[];
extern const char *stageTitles[];
extern char stageTitleMarker[];

u_long *drawStageTitle(u_long *ot, u_long *prim)
{
    int len;
    int x;
    u16 shade;
    int color;
    char *str;
    char *p;
    unsigned char phase;

#ifdef REGION_INTERNATIONAL
    if (stageFadePtr->loadTicks < 40 && !gameDisplayState->replayCycleMode)
        prim = drawLocalizedLabelPair(ot, prim, 170, 18, gameDisplayState->difficulty & 3);
#else
    if (stageFadePtr->loadTicks < 40) {
        int difficulty = gameDisplayState->difficulty & 3;
        prim = drawPromptText(ot, prim, 0xBE, 0x12, 0x4000,
                           (char *)levelTitles[difficulty]);
    }
#endif
    phase = stageFadePtr->readPhase;
    if ((phase == 1 && stageFadePtr->readProgress > 0) || phase == 2) {
        str = (char *)stageTitles[gameDisplayState->missionSlot];
        len = 0;
        p = str + 1;
        if (*str) {
            do {
                len++;
            } while (*p++);
        }
        x = (0x140 - len * 8) >> 1;
        if (stageFadePtr->readPhase == 1) {
            shade = (stageFadePtr->readProgress / 32) & 255;
        } else {
            shade = ((0x1000 - stageFadePtr->readProgress) / 32) & 255;
        }
        color = shade << 8;
        prim = drawPromptText(ot, prim, x, 0x76, color, str);
        if (gameDisplayState->vsyncTick & 0x10) {
            prim = drawPromptText(ot, prim, x - 12, 0x76, color, stageTitleMarker);
        }
    }
    return prim;
}

void initStageFade(void)
{
    FadeState *p;
    displayControl->requestFlags |= 8;
    displayControl->clearR = 0;
    displayControl->clearG = 12;
    displayControl->clearB = 0;

    p = stageFadePtr;
    p->drawFrames = 0;
    p->hudFlags = 0;
    p->hudAltitude = 0xF8000000;
    p->hudSpeed = 0xA00000;
    p->hudDamageGauge = 0;
    p->hudAmmoCount = 0xC7;
    p->hudAmmoMarks = 4;
    p->hudDimMarks = 0;
    p->hudLineRed = 0;
    p->hudTimerFrames = 0x2C3B2;
    p->hudTimerMode = 0;
    stageFadePtr->hudLineGreen = 255;
    stageFadePtr->hudLineBlue = 0;
    stageFadePtr->hudSpriteRed = 0;
    stageFadePtr->hudSpriteGreen = 131;
    stageFadePtr->hudSpriteBlue = 0;
    stageFadePtr->hudDigitColor = 0;
}

u_long *drawStageHudFade(u_long *ot, u_long *prim)
{
    RECT rect;
    s32 s;
    s32 inv;
    /* FAKE(var): t holds the angle, then its sine; k is the fourth argument
     * of both calls. Separate variables change the sign extensions and the
     * registers. */
    s32 t;
    s32 u;
    s32 k;

    if (stageFadePtr->readPhase == 1) {
        s = stageFadePtr->readProgress;
    } else {
        s = (stageFadePtr->readPhase == 2) << 12;
    }
    prim = drawStageTitle(ot, prim);
    if (s > 0x1000) {
        s = 0x1000;
    }
    inv = 0x1000 - s;
    stageFadePtr->hudLineGreen = (s * 255) / 4096;
    stageFadePtr->hudSpriteGreen = (s * 131) / 4096;
    if (stageFadePtr->drawFrames < 0xA00) {
        stageFadePtr->hudFlags = 0;
    }
    if (s > 0x400) {
        stageFadePtr->hudFlags |= 0x80;
    }
    if (s > 0x500) {
        stageFadePtr->hudSpeed = inv * 0xA00;
        stageFadePtr->hudFlags |= 1;
    }
    if (s > 0x600) {
        s32 d = -(inv << 15);

        stageFadePtr->hudAltitude = d;
        stageFadePtr->hudFlags |= 2;
        if (d > 0) {
            stageFadePtr->hudAltitude = 0;
        }
    }
    if (s > 0x700) {
        stageFadePtr->hudFlags |= 4;
        stageFadePtr->hudTimerFrames = (inv * 0x2C3B2) / 4096;
    }
    if (s > 0x800) {
        stageFadePtr->hudFlags |= 0x40;
    }
    if (s > 0x900) {
        stageFadePtr->hudDamageGauge = s;
        stageFadePtr->hudFlags |= 0x18;
        stageFadePtr->hudAmmoCount = (inv * 199) / 4096;
        stageFadePtr->hudAmmoMarks = inv / 1024;
        stageFadePtr->hudDimMarks = s % 5;
        if (stageFadePtr->hudAmmoMarks < stageFadePtr->hudDimMarks) {
            stageFadePtr->hudDimMarks = stageFadePtr->hudAmmoMarks;
        }
    }
    if (gameDisplayState->f39E == 0) {
        prim = appendHudInstruments(&stageFadePtr->hudFlags, ot, prim);
    }
    t = (s << 12) / 768;
    if (t > 0x1000) {
        t = 0x1000;
    }
    t = angleSinTable[t & 0x3FFF] >> 2;
    {
        s32 x = t << 2;

        rect.w = (x * 0x140) / 4096;
    }
    if (rect.w > 0x140) {
        rect.w = 0x140;
    }
    rect.h = (t * RENDER_HEIGHT) / 4096;
    rect.y = (RENDER_HEIGHT - rect.h) >> 1;
    rect.x = (0x140 - rect.w) >> 1;
    k = inv << 1;
    prim = drawStageNoiseRect(ot, prim, &rect, k);
    u = stageFadePtr->loadTicks << 6;
    if (u > 0x1000) {
        u = 0x1000;
    }
    k = (u32)((0x1000 - u) * 131) >> 4;
    k &= 0xFF00;
    prim = emitStageEdgeGradients(ot, prim, u, k, (k >> 1) & 0xFF00);
    stageFadePtr->drawFrames++;
    return prim;
}

/* Display strings in link order. Several stage IDs share a title. */
#ifndef REGION_INTERNATIONAL
extern const char stageLabel55[], stageLabel53[], stageLabel51[];
extern const char stageLabel50[], stageLabel49[], stageLabel48[];
extern const char stageLabel46[], stageLabel45[], stageLabel44[];
extern const char stageLabel43[], stageLabel42[], stageLabel41[];
extern const char stageLabel40[], stageLabel39[], stageLabel38[];
extern const char stageLabel37[], stageLabel36[], stageLabel35[];
extern const char stageLabel34[], stageLabel33[], stageLabel32[];
extern const char stageLabel31[], stageLabel30[], stageLabel28[];
extern const char stageLabel27[], stageLabel26[], stageLabel25[];
extern const char stageLabel24[], stageLabel23[], stageLabel22[];
extern const char stageLabel21[], stageLabel20[], stageLabel19[];
extern const char stageLabel18[], stageLabel16[], stageLabel15[];
extern const char stageLabel14[], stageLabel13[], stageLabel12[];
extern const char stageLabel11[], stageLabel10[], stageLabel9[];
extern const char stageLabel8[], stageLabel7[], stageLabel6[];
extern const char stageLabel5[], stageLabel4[], stageLabel3[];
extern const char stageLabel1[], stageLabel0[];

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageLabel55);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageLabel53);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageLabel51);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageLabel50);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageLabel49);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageLabel48);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageLabel46);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageLabel45);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageLabel44);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageLabel43);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageLabel42);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageLabel41);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageLabel40);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageLabel39);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageLabel38);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageLabel37);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageLabel36);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageLabel35);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageLabel34);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageLabel33);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageLabel32);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageLabel31);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageLabel30);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageLabel28);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageLabel27);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageLabel26);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageLabel25);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageLabel24);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageLabel23);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageLabel22);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageLabel21);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageLabel20);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageLabel19);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageLabel18);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageLabel16);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageLabel15);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageLabel14);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageLabel13);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageLabel12);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageLabel11);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageLabel10);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageLabel9);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageLabel8);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageLabel7);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageLabel6);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageLabel5);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageLabel4);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageLabel3);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageLabel1);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", stageLabel0);

extern const char levelLabel0[];
extern const char levelLabel1[];
extern const char levelLabel2[];
extern const char levelLabel3[];
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", levelLabel3);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", levelLabel2);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", levelLabel1);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", levelLabel0);

#endif
typedef struct {
    DVECTOR steps[17];
} StageZoom;

static const StageZoom stageZoom = {{
    {0x2000, 0x0028}, {0x1DEB, 0x0028}, {0x1C00, 0x0051},
    {0x19EB, 0x0051}, {0x1800, 0x007A}, {0x15EB, 0x007A},
    {0x1400, 0x007A}, {0x11EB, 0x00A3}, {0x1000, 0x00A3},
    {0x0E66, 0x0547}, {0x0CCC, 0x09EB}, {0x0B33, 0x0E8F},
    {0x0999, 0x1333}, {0x0B33, 0x1266}, {0x0CCC, 0x1199},
    {0x0E66, 0x10CC}, {0x1000, 0x1000}
}};

u_long *drawStageZoom(u_long *ot, u_long *prim)
{
    RECT rect;
    StageZoom zoom;
    int fade, remaining, idx;
    int w, h;
    DVECTOR *scale;

    zoom = stageZoom;
    if (stageFadePtr->readPhase == 1)
        fade = stageFadePtr->readProgress;
    else
        fade = (stageFadePtr->readPhase == 2) << 12;
    if (fade > 0x1000)
        fade = 0x1000;
    remaining = 0x1000 - fade;
    prim = drawStageTitle(ot, prim);
    idx = stageFadePtr->drawFrames;
    if (idx < 0)
        idx = 0;
    if (idx > 16)
        idx = 16;
    scale = &zoom.steps[idx];
    w = scale->vx * 320 / 4096;
    rect.w = w;
    h = scale->vy * RENDER_HEIGHT / 4096;
    rect.h = h;
    rect.x = (320 - w) >> 1;
    rect.y = (RENDER_HEIGHT - h) >> 1;
    prim = drawStageNoiseRect(ot, prim, &rect, remaining * 2);
    stageFadePtr->drawFrames = stageFadePtr->drawFrames + 1;
    return prim;
}


void initStageLoadDisplay(void)
{
    int c;

    stageFadePtr->f5 = 0;
    c = stageFadePtr->loadDisplayMode;
    switch (c) {
    case 0:
        initStageFade();
        break;
    case 1:
        initStageFade();
        break;
    case 2:
        gameDisplayState->f14 =
            copyDisplayBuffer(gameDisplayState->frameOrderingTable,
                          gameDisplayState->f14);
        break;
    }
}

void drawStageLoadDisplay(void)
{
    switch (stageFadePtr->loadDisplayMode) {
    case 0:
        gameDisplayState->f14 = drawStageHudFade(gameDisplayState->f8, gameDisplayState->f14);
        break;
    case 1:
        gameDisplayState->f14 = drawStageZoom(gameDisplayState->f8, gameDisplayState->f14);
        break;
    case 2:
        gameDisplayState->f14 = drawStageLoadDotField(gameDisplayState->f8, gameDisplayState->f14);
        break;
    }
}

static s32 missionExitTick;
static s32 missionBlendTick;
static s32 displayMessageFrame;
u8 missionBlendStarted;
u8 transitionBlendStep;
void resetPlayerFlightAtPose(ObjectPose *);
void updateMissionEvents(void);
void setZeroGravityFlightControl(void);
void setZeroGravityTransitionControl(void);
void setNeutralOrLevelFlightControl(int arg);
int resetTrackedSounds(void);
void resetPanelSelection(void);
void flushPendingObjectRemovals(void);
void queueRadioCue(s32 arg0, s32 arg1);

#ifdef REGION_EUR
void queueSinglePlayTrack(void);
#endif

s32 updateMissionScene(void)
{
    Unk800BCE4C *o = sceneObjectSlots[0];
    s32 ret = 0;
    s32 mode;
    s32 n;
    ObjectPose pose;

    updateMissionEvents();
    mode = stageScene->sceneState;
    if (mode & 2) {
        gameDisplayState->flags |= 0x10000000;
        if (missionPhaseState->dispatchCount == 1 && stageScene->sceneArgument == 0 && stageScene->sceneTicks < 0x10) {
            stageScene->packetCursor = drawScreenNoiseFade(stageScene->activeOrderingTable + 1, stageScene->packetCursor, 0x1000 - (stageScene->sceneTicks << 8));
        }
        if (stageScene->sceneTicks == 0) {
            if (CURRENT_MISSION == 0x2A) {
                setZeroGravityTransitionControl();
            } else if (stageScene->sceneArgument == 0 && (CURRENT_MISSION == 6 || CURRENT_MISSION == 0xE || CURRENT_MISSION == 0x2C)) {
                setNeutralOrLevelFlightControl(0);
            } else {
                enterWeaponInhibitedFlight();
            }
            restorePlayerCameraMode();
        }
        if (getPlayerControlFlags() & 0x7000) {
            missionPhaseState->route = 9;
            missionPhaseState->pendingFlags = 5;
            requestSceneChange(8, 1);
            gameDisplayState->flags |= 0x10000000;
            cancelRadioCues();
            requestStreamFadeOut(0);
        } else if (stageScene->sceneTicks > 0x3C && getRadioCueState() == 0) {
            if (CURRENT_MISSION == 0x2A) {
                setZeroGravityFlightControl();
            } else {
                enterArmedFlight();
            }
            setPlayerCameraMode(gameDisplayState->playerCameraChoice);
            requestSceneChange(4, stageScene->sceneArgument);
            gameDisplayState->flags &= ~0x10000000;
            selectDisplayMessage(missionParameters->phaseMessageIds[stageScene->sceneArgument]);
        }
    } else if (mode & 4) {
        if (getPlayerControlFlags() & 0x7000) {
            missionPhaseState->pendingFlags = 5;
            missionPhaseState->route = 9;
            requestSceneChange(8, 1);
            gameDisplayState->flags |= 0x10000000;
            cancelRadioCues();
            requestStreamFadeOut(0);
        } else if (missionPhaseState->phaseFrame == missionParameters->phaseFrameLimits[stageScene->sceneArgument]) {
            missionPhaseState->pendingFlags = 5;
            missionPhaseState->route = 9;
            requestSceneChange(8, 4);
            gameDisplayState->flags |= 0x10000000;
            cancelRadioCues();
            requestStreamFadeOut(0);
        } else if (o->position.vx < missionParameters->minX || missionParameters->maxX < o->position.vx || o->position.vz < missionParameters->minZ || missionParameters->maxZ < o->position.vz
                   || (CURRENT_MISSION == 0x3A && o->position.vy > -0x300000)
                   || (CURRENT_MISSION == 0x2A && (o->position.vy < -0xEA60000 || o->position.vy > 0x3A98000))) {
            if (CURRENT_MISSION != 0x20 && CURRENT_MISSION != 0x2F && CURRENT_MISSION != 0x35) {
                missionPhaseState->pendingFlags = 5;
                missionPhaseState->route = 9;
                requestSceneChange(8, 8);
                gameDisplayState->flags |= 0x10000000;
                cancelRadioCues();
                requestStreamFadeOut(0);
            }
        } else if (missionPhaseState->route == 9) {
            requestSceneChange(8, missionPhaseState->interludeArg);
            gameDisplayState->flags |= 0x10000000;
            if (CURRENT_MISSION == 6) {
                cancelRadioCues();
            }
            requestStreamFadeOut(0);
        }
        n = missionParameters->phaseFrameLimits[stageScene->sceneArgument] - missionPhaseState->phaseFrame;
        if (n == 0x708) {
            selectDisplayMessage(0xA);
            missionPhaseState->timerMode = 1;
            missionPhaseState->timerFrames = n;
        }
        if (n >= 0x708) {
            if (missionPhaseState->timerMode == 1 && missionPhaseState->timerFrames < 0x708) {
                n = missionPhaseState->timerFrames;
            }
            if (n >= 0x708) {
                return ret;
            }
        }
        if (n % 30 == 0) {
            if (n > 300) {
                playGameSample(0x38);
            } else {
                playGameSample(0x39);
            }
        }
    } else if (mode & 8) {
        gameDisplayState->flags |= 0x10000000;
        if ((stageScene->sceneArgument & 0x62) || stageScene->sceneArgument == 0) {
            if (getPlayerControlFlags() & 0x7000) {
                missionPhaseState->route = 9;
                requestSceneChange(8, 1);
                gameDisplayState->flags |= 0x10000000;
#if defined(REGION_JPN) || defined(REGION_INTERNATIONAL)
                requestStreamFadeOut(0);
#endif
                missionPhaseState->blendActive = 0;
                cancelRadioCues();
                missionPhaseState->pendingFlags = 5;
                return 0;
            }
        }
        if (stageScene->sceneArgument != 0) {
            if (stageScene->sceneArgument & 2) {
                n = 0;
            } else if (stageScene->sceneArgument & 0x20) {
                n = 1;
            } else if (stageScene->sceneArgument & 0x40) {
                n = 0x32;
            } else {
                n = 2;
            }
            if (stageScene->sceneTicks == 0) {
                if (CURRENT_MISSION == 0x3A && (stageScene->sceneArgument & 8)) {
                    setNeutralOrLevelFlightControl(0);
                } else if (~stageScene->sceneArgument & 1) {
                    if (CURRENT_MISSION == 0x2A) {
                        setZeroGravityTransitionControl();
                    } else {
                        enterWeaponInhibitedFlight();
                    }
                }
                missionBlendStarted = 0;
            }
            if (CURRENT_MISSION == 6) {
                missionBlendTick = 0x3C;
                displayMessageFrame = 0;
                missionExitTick = 0x5A;
#ifdef REGION_EUR
            } else if (CURRENT_MISSION == 55) {
                displayMessageFrame = 60;
                missionBlendTick = 180;
                missionExitTick = 210;
            } else {
                displayMessageFrame = 50;
                missionBlendTick = 280;
                missionExitTick = 310;
            }
            if (stageScene->sceneTicks == displayMessageFrame / 2 && (stageScene->sceneArgument & 0x22))
                queueSinglePlayTrack();
#else
            } else {
                displayMessageFrame = 0x3C;
                missionBlendTick = 0xB4;
                missionExitTick = 0xD2;
            }
#endif
            if (stageScene->sceneTicks == displayMessageFrame) {
                selectDisplayMessage(n);
            }
            if (stageScene->sceneTicks >= missionBlendTick && missionBlendStarted == 0 && getRadioCueState() == 0) {
                missionPhaseState->blendMode = 2;
                missionPhaseState->blendActive = 1;
                missionBlendStarted = 1;
                missionPhaseState->blendDuration = 0x1E;
                missionPhaseState->blendFrame = 0;
            }
            if (stageScene->sceneTicks >= missionExitTick && missionBlendStarted == 1 && getRadioCueState() == 0 && missionPhaseState->blendActive == 0) {
                if (missionPhaseState->route == 0) {
                    resetTrackedSounds();
                } else {
                    resetFlightSounds();
                }
                cancelRadioCues();
                resetPanelSelection();
                dispatchNextMissionScene();
            }
        } else {
            if (stageScene->sceneTicks == 0) {
                if (missionPhaseState->route != 0) {
                    n = CURRENT_MISSION;
                    enterWeaponInhibitedFlight();
                    if (n == 6 && (missionPhaseState->pendingFlags & 2)) {
                        missionBlendTick = 0;
                        missionExitTick = 0x1E;
                    } else if (n == 0x17) {
                        missionBlendTick = 0x78;
                        missionExitTick = 0x96;
                    } else {
                        missionBlendTick = 0x3C;
                        missionExitTick = 0x5A;
                    }
                } else {
                    missionBlendTick = -1;
                    missionExitTick = 0x5A;
                }
            }
            if (stageScene->sceneTicks == missionBlendTick) {
                missionPhaseState->blendMode = 2;
                missionPhaseState->blendActive = 1;
                missionPhaseState->blendDuration = 0x1E;
                missionPhaseState->blendFrame = 0;
            }
            if (stageScene->sceneTicks >= missionExitTick && getRadioCueState() == 0 && missionPhaseState->blendActive == 0) {
                if (missionPhaseState->route == 0) {
                    resetTrackedSounds();
                } else {
                    resetFlightSounds();
                    resetEffectPools();
                    flushPendingObjectRemovals();
                }
                resetPanelSelection();
                cancelRadioCues();
                dispatchNextMissionScene();
            }
        }
    } else if (mode & 0x10) {
        if (stageScene->sceneTicks == 0 && CURRENT_MISSION == 0x2E && stageScene->sceneArgument == 2) {
            applyTerrainTileChanges(0);
        }
    } else if (mode & 0x20) {
    } else if (mode & 0x40) {
    } else if (mode & 0x400) {
    } else if (mode & 0x800) {
    } else if (mode & 0x2000) {
    } else if (mode & 0x1000) {
    } else if (mode & 0x80) {
    } else if (mode & 0x100) {
    } else if (mode & 0x200) {
    } else if (mode & 0x4000) {
    } else if (mode & 0x8000) {
    } else if (mode & 0x10000) {
    } else if (mode & 0x200000) {
    } else if (mode & 0x100000) {
        if (stageScene->sceneTicks == 0) {
            transitionBlendStep = 0;
            if (CURRENT_MISSION == 6) {
                pose.position.vx = 0xC7C00000;
                pose.position.vy = 0xFF448000;
                pose.position.vz = 0xD7C00000;
                pose.rotation.vx = 0;
                pose.rotation.vy = -0x2000;
                pose.rotation.vz = 0;
                resetPlayerFlightAtPose(&pose);
            } else if (CURRENT_MISSION == 9) {
                pose.position.vx = 0;
                pose.position.vy = 0xFE2B4000;
                pose.position.vz = 0;
                pose.rotation.vx = 0;
                pose.rotation.vy = 0;
                pose.rotation.vz = 0;
                resetPlayerFlightAtPose(&pose);
            }
            setNeutralOrLevelFlightControl(0);
            setPlayerCameraMode(gameDisplayState->playerCameraChoice);
            initFlightSounds();
        }
        if (stageScene->sceneTicks == 0x1E) {
            queueRadioCue(missionPhaseState->transitionCue, 0);
        }
        if (transitionBlendStep == 0 && stageScene->sceneTicks > 0x96 && getRadioCueState() == 0) {
            transitionBlendStep = 1;
        }
        if (transitionBlendStep == 1) {
            missionPhaseState->blendMode = 2;
            missionPhaseState->blendActive = 1;
            transitionBlendStep = 2;
            missionPhaseState->blendDuration = 0x1E;
            missionPhaseState->blendFrame = 0;
        }
        if (transitionBlendStep == 2 && missionPhaseState->blendActive == 0) {
            dispatchNextMissionScene();
            resetFlightSounds();
        }
    }
    return ret;
}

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
            gameDisplayState->f3A0 = 3;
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
    Unk800BCE4C **objects = sceneObjectSlots;

    for (i = 2; i < 32; i++) {
        Unk800BCE4C *object = objects[i];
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
    Unk800BCE4C *p;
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
    Unk800BCE4C *o;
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
            Unk800BCE4C *q = sceneObjectSlots[i];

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
            Unk800BCE4C *q = sceneObjectSlots[i];

            if (~q->flags & 0xC000) {
                continue;
            }
            emitSpeedBasedSurfaceTrail(&q->position, &q->velocity, -missionParameters->altitudeOffset);
        }
    }
    if ((m == 0x11 || m == 0x1F || m == 0x26 || m == 0x2E) && missionPhaseState->type2DEventCount >= 3) {
        for (i = 2; i < 0x20; i++) {
            Unk800BCE4C *q = sceneObjectSlots[i];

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
            Unk800BCE4C *q = sceneObjectSlots[i];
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
            Unk800BCE4C *q = sceneObjectSlots[i];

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
    Unk800BCE4C *p;
    Unk800BCE4C **q;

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
    Unk800BCE4C **p;
    int v;

    p = sceneObjectSlots;
    *(int *)a0 |= 0x100;
    v = (int)&(*p)->position;
    ((Unk800BCE54_28 *)a0)->positionOffsetX = 0;
    ((Unk800BCE54_28 *)a0)->positionOffsetY = 0;
    ((Unk800BCE54_28 *)a0)->positionOffsetZ = 0;
    ((Unk800BCE54_28 *)a0)->angleOffsetX = 0;
    ((Unk800BCE54_28 *)a0)->angleOffsetY = 0;
    ((Unk800BCE54_28 *)a0)->angleOffsetZ = 0;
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

void restoreSceneAfterMovie(int arg0)
{
    Unk800BCE54_28 *p;
    s32 temp[8];
    int i;
    int off;

    p = stageScene->activeCamera;
    copyWordsForward((int *)p, (int *)movieSceneSnapshot, 0x63);
    setCameraRange(p, p->depthCueNear, p->depthCueFar, p->projectionScale, stageScene->rangeThresholds);

    if (arg0 != 0) {
        i = 0;
        off = 0x18C;
        for (; i < 0x40; i++, off += 0x20) {
            copyWordsForward(temp, (int *)(movieSceneSnapshot + off), 8);
            {
                Unk800BCE4C *q = sceneObjectSlots[i];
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
    Unk800BCE54_28 *dst = stageScene->activeCamera;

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
    Unk800BCE54_28 *view;
    Unk800BCE4C **slots;
    Unk800BCE4C *target;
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
    Unk800BCE4C *p;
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

/* The five short titles share small data with the blinking prompt marker. */
extern const char stageLabel52[];
extern const char stageLabel47[];
extern const char stageLabel29[];
extern const char stageLabel17[];
extern const char stageLabel2[];

#ifndef REGION_INTERNATIONAL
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
