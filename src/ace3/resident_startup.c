#include "common.h"
#include "ace3/game_frame.h"
#include "ace3/scenes.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/libspu.h"
#include "psyq/libgte.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libapi.h"
#include "psyq/stdio.h"

GamePadState *gamePadState;

/* Used by this file alone; defined in another. */
extern PadModeRecord padModeRecords[2];

typedef struct {
    DRAWENV draw[3];
    DISPENV display[3];
    DisplayControl control;
    GameFrame frames[2];
    GameDisplayState state;
    u8 beforeScene[0x54];
    DisplayScene scene;
#ifndef REGION_INTERNATIONAL
    u8 tailPadding[4];
#endif
} GameDisplay;

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(GameDisplayState, frameCounter) == 0x28, "frame counter");
_Static_assert(__builtin_offsetof(GameDisplayState, sceneIndex) == 0x2C, "scene index");
_Static_assert(__builtin_offsetof(GameDisplayState, padInput) == 0x50, "pad input");
_Static_assert(__builtin_offsetof(GameDisplayState, input) == 0x120, "axis input");
_Static_assert(sizeof(GameFrame) == 0x1014, "frame stride");
_Static_assert(__builtin_offsetof(GameDisplay, control) == 0x150, "control");
_Static_assert(__builtin_offsetof(GameDisplay, frames) == 0x1D8, "frames");
_Static_assert(__builtin_offsetof(GameDisplay, state) == 0x2200, "state");
#ifdef REGION_INTERNATIONAL
_Static_assert(__builtin_offsetof(GameDisplay, scene) == 0x3210, "scene");
_Static_assert(sizeof(GameDisplay) == 0x3288, "display extent");
#else
_Static_assert(__builtin_offsetof(GameDisplay, scene) == 0x32CC, "scene");
_Static_assert(__builtin_offsetof(GameDisplay, scene.pendingState) == 0x333C, "pending transition");
_Static_assert(__builtin_offsetof(GameDisplay, scene.pendingArgument) == 0x3340, "pending argument");
_Static_assert(sizeof(GameDisplay) == 0x3348, "display extent");
#endif
#endif

static GameDisplay gameDisplay;
GameFrame *gameFrames;

#ifndef REGION_INTERNATIONAL
const char residentExitMessage[] = "      bye bye..\n";
#endif

/* Resident scene load address. Only the address of the linker symbol is used. */
extern char ace3_VRAM;
extern struct PadVsync padPatchRecord;
DisplayControl *displayControl;
DisplayScene *displayScene;
void resetResidentArena(s32 address);

#ifdef REGION_EUR
#define RESIDENT_HEIGHT 256
#else
#define RESIDENT_HEIGHT 240
#endif

void initResidentDisplayState(void)
{
    GameDisplay *d = &gameDisplay;
    DisplayControl *control;
    GameDisplayState *state;

    displayControl = &d->control;
    gameDisplayState = &d->state;
    displayScene = &d->scene;
    SetDefDrawEnv(&d->draw[0], 0, 0, 320, RESIDENT_HEIGHT);
    SetDefDispEnv(&d->display[0], 0, 256, 320, RESIDENT_HEIGHT);
    SetDefDrawEnv(&d->draw[1], 0, 256, 320, RESIDENT_HEIGHT);
    SetDefDispEnv(&d->display[1], 0, 0, 320, RESIDENT_HEIGHT);
    SetDefDrawEnv(&d->draw[2], 0, 0, 320, RESIDENT_HEIGHT * 2);
    SetDefDispEnv(&d->display[2], 0, 0, 320, RESIDENT_HEIGHT * 2);
    d->display[2].isinter = 1;
    d->draw[0].r0 = 4;
    d->draw[0].g0 = 56;
    d->draw[0].b0 = 72;
    d->draw[1].r0 = 4;
    d->draw[1].g0 = 56;
    d->draw[1].b0 = 72;
    d->draw[2].r0 = 4;
    d->draw[2].g0 = 56;
    d->draw[2].b0 = 72;
    d->draw[0].isbg = 0;
    d->draw[1].isbg = 0;
    d->draw[2].isbg = 0;
    d->display[0].screen.x = -2;
#ifdef REGION_EUR
    d->display[0].screen.h = RESIDENT_HEIGHT;
    d->display[1].screen.h = RESIDENT_HEIGHT;
    d->display[2].screen.h = RESIDENT_HEIGHT;
    d->display[0].screen.y = 16;
#else
    d->display[0].screen.y = 0;
#endif

    control = displayControl;
    control->requestFlags = 0;
    control->displayMode = 0;
    control->screenX = d->display[0].screen.x;
    control->screenY = d->display[0].screen.y;
    gameFrames = d->frames;
    control->clearR = 0;
    control->vsyncMode = 0;
    displayControl->clearG = 0;
    displayControl->clearB = 0;

    {
        /* FAKE(asm): keep the state in v0 while v1 loads both arena addresses.
         * The full pad record exceeds the small-data threshold. */
        register GameDisplayState *display __asm__("$2") = gameDisplayState;
        display->flags = 0;
        /* Both International releases clear assetReadPending twice,
         * bracketing languageId. Europe does this after setting the heap. */
#ifdef REGION_USA
        display->assetReadPending = 0;
        display->languageId = 0;
        display->assetReadPending = 0;
#elif !defined(REGION_INTERNATIONAL)
        display->assetReadPending = 0;
        display->displayBufferIndex = 0;
        display->vsyncTick = 0;
#endif
        display->overlay = -1;
        display->loadedOverlay = -1;
        display->loadAddress = (s32)&ace3_VRAM;
#ifdef REGION_INTERNATIONAL
        display->heapStart = (s32)&padPatchRecord + 8;
#else
        display->heapStart = (s32)&padPatchRecord;
#endif
    }
#ifdef REGION_EUR
    gameDisplayState->assetReadPending = 0;
    gameDisplayState->languageId = 0;
    gameDisplayState->assetReadPending = 0;
#endif
#ifdef REGION_INTERNATIONAL
    gameDisplayState->displayBufferIndex = 0;
    gameDisplayState->vsyncTick = 0;
#endif
    gameDisplayState->presentationCount = 0;
    gameDisplayState->frameCounter = 0;
    gameDisplayState->sceneIndex = 0;
    gameDisplayState->sceneStep = 0;
    gameDisplayState->missionSlot = 1;
    gameDisplayState->stageEntryId = 1;
    gameDisplayState->savedMissionSlot = 1;
    gameDisplayState->savedStageEntryId = 1;
    gameDisplayState->difficulty = 1;

    gameDisplayState->voiceVolume = 0xD0;
    gameDisplayState->cdVolume = 0xD0;
    gameDisplayState->audioFlags = 0;
    gameDisplayState->inputPanelEnabled = 1;
    gameDisplayState->targetTrackingEnabled = 0;
    gameDisplayState->hideHud = 0;
    gameDisplayState->playerCameraChoice = 0;
    gameDisplayState->returnSceneIndex = 0;
    gameDisplayState->movieInputReadCount = 0;
    gameDisplayState->replayCycleMode = 0;
    gameDisplayState->stageCycleIndex = 0;
    gameDisplayState->screenEffectFlags = 0;
    gameDisplayState->streamInputEnabled = 1;
    gameDisplayState->menuStreamIndex = 0;
    gameDisplayState->gunId = 1;
    gameDisplayState->primaryWeaponId = 1;
    gameDisplayState->alternateWeaponId = 1;

    gameDisplayState->f3AC = 0;
    gameDisplayState->pendingState = 0;
    gameDisplayState->pendingArgument = 0;
    gameDisplayState->menuEntryMode = 0;
#ifdef REGION_INTERNATIONAL
    gameDisplayState->pictureListIndex = 0;
    gameDisplayState->menuModeFlags = 0;
#else
    gameDisplayState->menuRecordBlock.pictureListIndex = 0;

    gameDisplayState->menuRecordBlock.menuModeFlags = 0;
#endif
    gameDisplayState->stageIndex = 0;
    gameDisplayState->input.flags = 0;
    gameDisplayState->input.repeat = 0;

    state = gameDisplayState;
    state->input.holdC = 0;
    state->input.holdB = 0;
    state->input.holdA = 0;
    gameDisplayState->startupWords[0] = 0;
    gameDisplayState->startupWords[9] = 0;
    gameDisplayState->afterDrawSync = 0;
    gameDisplayState->beforeDrawSync = 0;
    gameDisplayState->startupWords[8] = 0;
    gameDisplayState->startupWords[7] = 0;
    gameDisplayState->startupWords[6] = 0;
    gameDisplayState->startupWords[5] = 0;
    gameDisplayState->startupWords[4] = 0;
    gameDisplayState->startupWords[3] = 0;
    gameDisplayState->startupWords[2] = 0;
    gameDisplayState->startupWords[1] = 0;
    gameDisplayState->startupWords[11] = 0;
    gameDisplayState->startupWords[10] = 0;
    displayScene->pendingState = 1;
    displayScene->pendingArgument = 0;
    resetResidentArena(gameDisplayState->heapStart);
}

typedef struct { u8 bytes[8]; } StartupBytes;
extern u8 residentStartupCopySource[];
PadMainModeEntry padMainModeMap[2];

int exchangeVideoMode(int mode);
void initGamePadSlots(PadSample *input, PadMainModeEntry *map, int count, int mode);
int PadInitDirect(u8 *, u8 *);
void PadStartCom(void);
int PadEnableCom(int);

void initResidentDevices(void)
{
    StartupBytes initial;
#ifdef REGION_INTERNATIONAL
    DISPENV startup;
#endif

    /* FAKE(dead): The original copies this block even though it never reads the local. */
    initial = *(StartupBytes *)residentStartupCopySource;
    ResetCallback();
#ifdef REGION_EUR
    exchangeVideoMode(1);
#else
    exchangeVideoMode(0);
#endif
    while (!CdInit())
        ;
    CdSetDebug(0);
    VSync(3);
    ResetGraph(0);
#ifdef REGION_INTERNATIONAL
    SetDefDispEnv(&startup, 0, 0, 256, RESIDENT_HEIGHT);
    startup.screen.x = -2;
#ifdef REGION_EUR
    startup.screen.y = 16;
    startup.screen.h = RESIDENT_HEIGHT;
#else
    startup.screen.y = 0;
#endif
    PutDispEnv(&startup);
#endif
    SetDispMask(1);
    InitGeom();
    SsUtReverbOff();
    InitCARD(0);
    StartCARD();
    _bu_init();
    initGamePadSlots(gameDisplayState->padInput, padMainModeMap, 2, 3);
    ExitCriticalSection();
}

void applyDisplayRequests(void)
{
    DisplayControl *p = displayControl;
    GameDisplay *d;
    GameFrame *q;
    u8 r, g, b;

    if (!p->requestFlags)
        return;
    d = &gameDisplay;
    q = gameFrames;
    if (p->requestFlags & 0x40) {
        p->requestFlags &= ~0x40;
        switch (p->displayMode) {
        case 0:
            q[0].display = &d->display[0];
            q[1].display = &d->display[1];
            break;
        case 1:
            q[1].display = q[0].display = &d->display[2];
            break;
        }
    }
    if (p->requestFlags & 1) {
        p->requestFlags = (p->requestFlags & ~1) | 0x40;
        switch (p->displayMode) {
        case 0:
            q[0].draw = &d->draw[0];
            q[1].draw = &d->draw[1];
            break;
        case 1:
            q[1].draw = q[0].draw = &d->draw[2];
            break;
        }
    }
    if (p->requestFlags & 0x10) {
        p->requestFlags &= ~0x10;
        q[1].display = q[0].display = &p->movieDisplay;
        p->requestFlags |= 1;
    }
    if (p->requestFlags & 0x20) {
        p->requestFlags &= ~0x20;
        q[1].draw = q[0].draw = &p->movieDraw;
        p->requestFlags |= 1;
    }
    if (p->requestFlags & 2) {
        p->requestFlags &= ~2;
        d->display[0].screen.x = p->screenX;
        d->display[0].screen.y = p->screenY;
        d->display[1].screen.x = p->screenX;
        d->display[1].screen.y = p->screenY;
        d->display[2].screen.x = p->screenX;
        d->display[2].screen.y = p->screenY;
    }
    if (p->requestFlags & 4) {
        p->requestFlags &= ~4;
        d->draw[0].isbg = d->draw[1].isbg = d->draw[2].isbg = 0;
    }
    if (p->requestFlags & 8) {
        p->requestFlags &= ~8;
        r = p->clearR;
        g = p->clearG;
        b = p->clearB;
        d->draw[0].isbg = d->draw[1].isbg = d->draw[2].isbg = 1;
        d->draw[0].r0 = r;
        d->draw[0].g0 = g;
        d->draw[0].b0 = b;
        d->draw[1].r0 = r;
        d->draw[1].g0 = g;
        d->draw[1].b0 = b;
        d->draw[2].r0 = r;
        d->draw[2].g0 = g;
        d->draw[2].b0 = b;
    }
}

void initDisplayAndRootCounter(void)
{
    SetGeomOffset(0, 0);
    SetGeomScreen(0x115);
    displayControl->requestFlags = 11;
    applyDisplayRequests();
    SetRCnt(0xF2000001, 0x1E00, 0x2000);
    StartRCnt(0xF2000001);
}

void initResidentAudioMix(void)
{
    SpuCommonAttr attr;
    CdlATV mix;

    attr.mask = 0x3C3;
    attr.mvol.left = 0x3FFF;
    attr.mvol.right = 0x3FFF;
    attr.cd.volume.left = 0x7FFF;
    attr.cd.volume.right = 0x7FFF;
    attr.cd.reverb = 1;
    attr.cd.mix = 1;
    SpuSetCommonAttr(&attr);

    mix.val0 = 0xFF;
    mix.val1 = 0;
    mix.val2 = 0xFF;
    mix.val3 = 0;
    CdMix(&mix);
}

void loadResidentStartupResources(void)
{
    int *a;
    int b;

    b = peekResidentArena(streamReadSize(0));
    enqueueStreamRead(0, (void *)b, 0);
    syncStreamQueue(0);
    a = (int *)relocateOffsetList((void *)b);
    loadSampleBank((void *)a[4]);
    uploadTimList(relocateOffsetList((void *)a[0]), *(s32 *)a[0]);
    uploadTim((void *)a[1]);
    uploadTim((void *)a[2]);
    uploadTimList(relocateOffsetList((void *)a[3]), *(s32 *)a[3]);
    DrawSync(0);
    initTextQueue();
}

void initResidentRuntime(void)
{
    initResidentDisplayState();
    resetPadProfiles(gameDisplayState->profiles);
    gameDisplayState->input.flags |= 1;
    initResidentDevices();
    initDisplayAndRootCounter();
    initResidentAudioMix();
    initStreamQueue();
    loadResidentStartupResources();
    initGameSound();
    initInputSprites();
    setGameCdMix(1);
}

void shutdownResidentDevices(void)
{
    DrawSync(0);
    VSyncCallback(0);
#ifdef REGION_INTERNATIONAL
    SpuQuit();
    StopRCnt(0xF2000001);
#endif
    CdFlush();
    stopGamePadCommunication();
    StopCARD();
    ResetGraph(3);
    StopCallback();
#ifndef REGION_INTERNATIONAL
    printf(residentExitMessage);
#endif
}

s32 selectStartupMenuScene(void)
{
    return 0x60000004;
}

void beginGameFrame(void)
{
    int *s = (int *)gameDisplayState;
    int x = s[1] ^ 1;
    GameFrame *p = &gameFrames[x];
    int *q;

    s[1] = x;
    q = (int *)p->ot;
    s[3] = (int)q;
    s[2] = (int)&p->ot[1];
    s[4] = (int)&p->ot[2];
    s[5] = (int)p->packets;
    ClearOTagR((u_long *)q, 3);
}

void presentGameFrame(void)
{
    GameFrame *frame;
    int f0;
    GameDisplayState *p;

    frame = &gameFrames[gameDisplayState->displayBufferIndex];
    PutDispEnv(frame->display);
    PutDrawEnv(frame->draw);
    if (~gameDisplayState->flags & 4) {
        DrawOTag(&frame->ot[2]);
    }
    p = gameDisplayState;
    f0 = p->flags;
    if (~f0 & 0x20000000) {
        if (~f0 & 0x2000000) {
            p->frameCounter = p->frameCounter + 1;
        } else {
            p->flags = f0 & 0xFDFFFFFF;
        }
        p = gameDisplayState;
    }
    p->presentationCount = p->presentationCount + 1;
}

void pollGamePads(void);
void updateGameVoices(void);
int dispatchSceneStep(void);
u32 *emitTextSprites(u32 *, u32 *);

int main(void)
{
    int *flags;
    int v;

    initResidentRuntime();
    VSync(0);
    SetDispMask(1);
    for (;;) {
        applyDisplayRequests();
        beginGameFrame();
        pollGamePads();
        mapPadInput(gameDisplayState->padInput, &gameDisplayState->input, gameDisplayState->profiles);
        updateGameVoices();
        dispatchSceneStep();
        pumpStreamQueue();
        gameDisplayState->framePacketCursor = (u_long *)emitTextSprites(
            (u32 *)gameDisplayState->frameOrderingTable,
            (u32 *)gameDisplayState->framePacketCursor);
        gameDisplayState->beforeDrawSync = GetRCnt(0xF2000001);
        DrawSync(0);
        gameDisplayState->afterDrawSync = GetRCnt(0xF2000001);
        VSync(displayControl->vsyncMode);
        gameDisplayState->vsyncTick = VSync(-1);
        ResetRCnt(0xF2000001);
        presentGameFrame();
        if (gameDisplayState->flags & 8) {
            gameDisplayState->flags &= ~8;
            DrawSync(0);
        }
        flags = &gameDisplayState->flags;
        v = *flags;
        if (v & 0x10000000) {
            *flags = v & 0xD3FFFFFF;
            continue;
        }
        if (v & 0x4000000) {
            *flags = (v & 0xFBFFFFFF) | 0x20000000;
        }
        flags = &gameDisplayState->flags;
        v = *flags;
        if (v & 0x8000000) {
            *flags &= 0xF7FFFFFF;
            *flags &= 0xDFFFFFFF;
        }
    }
}

extern int (*overlayLoadSteps[])(int, int);

int dispatchSceneStep(void)
{
    int result;

    if (gameDisplayState->overlay == gameDisplayState->loadedOverlay) {
        result = gameScenes[gameDisplayState->sceneIndex].steps[gameDisplayState->sceneStep]();
    } else {
        result = overlayLoadSteps[gameDisplayState->sceneStep](gameDisplayState->overlay, gameDisplayState->loadAddress);
        if (result & 0x02000000) {
            gameDisplayState->sceneStep = 0;
            gameDisplayState->loadedOverlay = gameDisplayState->overlay;
        }
    }
    if (result != 0) {
        if (result & 0x20000000) {
            gameDisplayState->sceneIndex = result & 0xFF;
            gameDisplayState->sceneStep = 0;
        } else if (result & 0x08000000) {
            gameDisplayState->sceneStep = 0;
            gameDisplayState->sceneIndex++;
        } else if (result & 0x10000000) {
            gameDisplayState->sceneStep = result & 0xFF;
        } else if (result & 0x04000000) {
            gameDisplayState->sceneStep++;
        }
        if (result & 0x28000000) {
            gameDisplayState->overlay = gameScenes[gameDisplayState->sceneIndex].overlay;
            gameDisplayState->loadAddress = gameScenes[gameDisplayState->sceneIndex].loadAddress;
            gameDisplayState->heapStart = gameScenes[gameDisplayState->sceneIndex].heapStart;
            if (gameDisplayState->overlay < 0) {
                gameDisplayState->loadedOverlay = -1;
            }
        }
        if (result & 0x40000000) {
            resetResidentArena(gameDisplayState->heapStart);
            gameDisplayState->flags |= 8;
        }
    }
    return 0;
}

void initGamePadSlots(PadSample *input, PadMainModeEntry *map, int count, int mode)
{
    int i;
    u8 *bytes = (u8 *)gamePadState;
    for (i = 0; i < sizeof(GamePadState); i++)
        *bytes++ = 0;
    gamePadState->modeMap = map;
    gamePadState->modeMapCount = count;
    gamePadState->mode = mode;
    for (i = 0; i < 8; i++) {
        GamePadSlot *p = &gamePadState->slots[i];
        s16 id;
        id = i < 4 ? 0 : 12;
        id += i;
        p->id = id;
        p->input = input;
        input++;
    }
    PadInitDirect(gamePadState->raw[0], gamePadState->raw[1]);
    PadStartCom();
    PadEnableCom(3);
}

int comparePadModeLists(short *a0, short *a1)
{
    while (*a0 == *a1)
    {
        if (*(unsigned short *)a0 == 0)
            return 0;
        a0++;
        a1++;
    }
    return *a0 - *a1;
}

int findDeviceByPadModes(short *modes)
{
    unsigned i;
    PadModeRecord *p;

    i = 0;
    p = padModeRecords;
    for (;;)
    {
        if (comparePadModeLists(modes, p->modes) == 0)
            return p->device;
        i = i + 1;
        if (i < 2)
        {
            p++;
            continue;
        }
        return -2;
    }
}
