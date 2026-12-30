#include "ace3/stream_hud.h"

static s32 missionGuidanceFlags;

extern MenuStreamRecord *menuStreamTable;
/* One RECT. Declared without a size: retail reaches it with a split lui, which
 * the compiler emits only for an object it does not take for small data. */
extern RECT streamCaptureRect[];

/* Set up the screen: flags, the context movieDisplayState with its two packet
 * buffers, two saved screen areas, then clear the frame buffers and start
 * the stream. */
void beginStageStream(void)
{
    RECT rect;
    RECT screen;

    gameDisplayState->flags |= 0x10000000;
    displayControl->vsyncMode = 0;
    setResidentArenaCursor(stageScene->savedArenaCursor);
    displayControl->displayMode = 1;
    displayControl->clearR = 0;
    displayControl->clearG = 0;
    displayControl->clearB = 0;
    displayControl->requestFlags |= 9;
    movieDisplayState = allocResidentBytes(sizeof(StreamDisplay));
    streamDisplay->packets[0] = allocResidentBytes(0x2000);
    streamDisplay->packets[1] = allocResidentBytes(0x2000);
    streamDisplay->height = 0x1E0;
    streamDisplay->state = 0;
    streamDisplay->width = 0x140;
    streamDisplay->countdown = 0x78;
    streamDisplay->streamId = menuStreamTable[gameDisplayState->menuStreamIndex].streamId;
    streamDisplay->mode = 0;
    rect = streamCaptureRect[0];
    streamDisplay->strip = allocResidentBytes(0x2800);
    StoreImage(&rect, streamDisplay->strip);
    rect.x = 0x300;
    rect.y = 0;
    rect.w = 0x100;
    rect.h = 0x11C;
    streamDisplay->texture = allocResidentBytes(0x23800);
    StoreImage(&rect, streamDisplay->texture);
    screen.x = 0;
    screen.y = 0;
    screen.w = 0x140;
    screen.h = 0x1F0;
    ClearImage(&screen, 0, 0, 0);
    DrawSync(0);
    if (gameDisplayState->inputPanelEnabled & gameDisplayState->streamInputEnabled) {
        movieInputState->showInput = menuStreamTable[gameDisplayState->menuStreamIndex].inputMode == 1;
    } else {
        movieInputState->showInput = 0;
    }
    if (movieInputState->showInput != 0) {
        setInputSpriteLayout(10, 0, 0);
    }
#ifdef REGION_INTERNATIONAL
    requestSceneChange(0x40000, stageScene->sceneArgument);
#else
    if (gameDisplayState->f3AC != 0 && (gameDisplayState->menuStreamIndex == 0xC || gameDisplayState->menuStreamIndex == 0x1B)) {
        displayControl->vsyncMode = 2;
        displayControl->displayMode = 0;
        displayControl->requestFlags |= 5;
        requestSceneChange(0x80000, stageScene->sceneArgument);
    } else {
        requestSceneChange(0x40000, stageScene->sceneArgument);
    }
#endif
}

void tickStageStream(void)
{
    if (stageScene->sceneState == 0x20000) {
        beginStageStream();
    } else if (stageScene->sceneState == 0x80000) {
        restoreStreamScreen();
    } else {
        s32 i = gameDisplayState->displayBufferIndex;
        StreamDisplay *p = movieDisplayState;

        p->curOt = p->ot[i];
        p->cursor = p->packets[i];
        ClearOTagR(p->curOt, 5);
        if (stepPictureStream() != 0) {
            requestSceneChange(0x80000, stageScene->sceneArgument);
        } else {
            if (movieInputState->showInput != 0) {
                streamDisplay->cursor = updateAndDrawInputSprites(streamDisplay->curOt, streamDisplay->cursor);
            }
            DrawOTag(streamDisplay->curOt + 4);
        }
    }
}

/* The two stream paths restore distinct copies of the strip rectangle. */
RECT streamFadeRect[1] = {{32, 100, 256, 280}};
RECT streamCaptureRect[1] = {{0, 240, 320, 16}};
RECT streamRestoreRect = {0, 240, 320, 16};
RECT streamTextureRect = {768, 0, 256, 284};
RECT menuStreamRestoreRect = {0, 240, 320, 16};

void restoreStreamScreen(void)
{
    RECT rect;

    requestStreamReset(0, 0);
    setResidentArenaCursor(stageScene->savedArenaCursor);
    initStageDrawBuffersAndReplay(stageScene->savedArenaCursor);
    rect.x = 0;
    rect.y = 0;
    rect.w = 0x140;
    rect.h = 0x1E0;
    ClearImage(&rect, 0, 0, 0);
    LoadImage(&streamRestoreRect, streamDisplay->strip);
    LoadImage(&streamTextureRect, streamDisplay->texture);
    if (movieInputState->showInput != 0) {
        setInputSpriteLayout(0xFF, 0, 0);
    }
    dispatchNextMissionScene();
}

int beginMenuStream(void)
{
    RECT rect;
    RECT screen;

    if (gameDisplayState->displayBufferIndex == 0) {
        return 0;
    }
    gameDisplayState->flags |= 0x10000000;
    displayControl->vsyncMode = 0;
    displayControl->displayMode = 1;
    displayControl->clearR = 0;
    displayControl->clearG = 0;
    displayControl->clearB = 0;
    displayControl->requestFlags |= 9;
    movieDisplayState = allocResidentBytes(sizeof(StreamDisplay));
    streamDisplay->packets[0] = allocResidentBytes(0x2000);
    streamDisplay->packets[1] = allocResidentBytes(0x2000);
    streamDisplay->state = 0;
    streamDisplay->width = 0x140;
    streamDisplay->height = 0x1E0;
    streamDisplay->streamId = menuStreamTable[gameDisplayState->menuStreamIndex].streamId;
    streamDisplay->mode = 0;
    rect = streamCaptureRect[0];
    streamDisplay->strip = allocResidentBytes(0x2800);
    StoreImage(&rect, streamDisplay->strip);
    screen.x = 0;
    screen.y = 0;
    screen.w = 0x140;
    screen.h = 0x1E0;
    ClearImage(&screen, 0, 0, 0);
    DrawSync(0);
    if (gameDisplayState->inputPanelEnabled & gameDisplayState->streamInputEnabled) {
        movieInputState->showInput = menuStreamTable[gameDisplayState->menuStreamIndex].inputMode == 1;
    } else {
        movieInputState->showInput = 0;
    }
    if (movieInputState->showInput != 0) {
        setInputSpriteLayout(10, 0, 0);
    }
    return 0x4000000;
}

int restoreMenuStreamStrip(void);

int tickMenuStream(void)
{
    s32 i = gameDisplayState->displayBufferIndex;
    StreamDisplay *p = movieDisplayState;

    p->curOt = p->ot[i];
    p->cursor = p->packets[i];
    ClearOTagR(p->curOt, 5);
    if (stepPictureStream() != 0) {
        restoreMenuStreamStrip();
        return gameDisplayState->returnSceneIndex | 0x60000000;
    }
    if (movieInputState->showInput != 0)
        streamDisplay->cursor = updateAndDrawInputSprites(streamDisplay->curOt, streamDisplay->cursor);
    DrawOTag(streamDisplay->curOt + 4);
    return 0;
}

int restoreMenuStreamStrip(void)
{
    RECT rect;

    requestStreamReset(0, 0);
    rect.x = 0;
    rect.y = 0;
    rect.w = 0x140;
    rect.h = 0x1E0;
    ClearImage(&rect, 0, 0, 0);
    LoadImage(&menuStreamRestoreRect, streamDisplay->strip);
    if (movieInputState->showInput != 0) {
        setInputSpriteLayout(0xFF, 0, 0);
    }
    return 1;
}

static u8 savedPoseUses;

void resetSavedPose(void)
{
    savedPoseUses = 0;
}

extern ObjectPose savedPose;
void clearHudCueMessage(void);
void resetEffectPools(void);
void selectMissionFlightControl(s32);
void setInitialFlightCamera(s32);
void setZeroGravityTransitionControl(void);
void resetPlayerFlightAtPose(ObjectPose *);
void prepareMissionGuidanceActors(void);
s32 enableGuidanceSecondaryModels(void);
void resetHudWarningColors(void);

void initMissionGuidance(void)
{
    ObjectPose pose;
    s32 mission = CURRENT_MISSION;
    s32 variant = stageScene->sceneArgument;
    s32 flags = 0;
    s32 special = 0;
    TargetSite *entry;
    s32 radius;
    s16 angle;
    s32 x, z;
    s32 offset;

    missionPhaseState->savedGuidanceVariant = missionPhaseState->guidanceVariant;
    if (mission == 4 && variant == 0) {
        flags = 0x207;
        missionActorGroupIndex = 0;
    } else if (mission == 4 && variant == 1) {
        flags = 0x100;
        missionActorGroupIndex = 1;
    } else if (mission == 4 && variant == 2) {
        flags = 0x8000;
        missionActorGroupIndex = 2;
    } else if (mission == 7 && variant == 0) {
        flags = 0x2001;
        special = 1;
        missionActorGroupIndex = 3;
    } else if (mission == 7 && variant == 1) {
        flags = 0x8000;
        missionActorGroupIndex = 4;
    } else if (mission == 7 && variant == 2) {
        flags = 0x101;
        missionActorGroupIndex = 5;
    } else if (mission == 9 && variant == 0) {
        flags = 0x400;
        missionActorGroupIndex = 6;
    } else if (mission == 9 && variant == 1) {
        flags = 0x401;
        missionActorGroupIndex = 7;
    } else if (mission == 14) {
        flags = 0x101;
        missionActorGroupIndex = 8;
    } else if (mission == 24) {
        flags = 0x402;
        missionActorGroupIndex = 9;
    } else if (mission == 25) {
        flags = 0x102;
        missionActorGroupIndex = 10;
    } else if (mission == 29 && variant == 0) {
        flags = 0x208;
        missionActorGroupIndex = 11;
    } else if (mission == 29 && variant == 1) {
        flags = 0x803;
        missionActorGroupIndex = 12;
    } else if (mission == 29 && variant == 2) {
        flags = 0x8000;
        missionActorGroupIndex = 13;
    } else if (mission == 31) {
        flags = 0x4009;
        special = 1;
        missionActorGroupIndex = 14;
    } else if (mission == 33) {
        flags = 0x104;
        missionActorGroupIndex = 15;
    } else if (mission == 34) {
        flags = 0x2003;
        special = 1;
        missionActorGroupIndex = 16;
    } else if (mission == 41 && variant == 0) {
        flags = 0x2006;
        special = 1;
        missionActorGroupIndex = 17;
    } else if (mission == 41 && variant == 1) {
        flags = 0x105;
        missionActorGroupIndex = 18;
    } else if (mission == 42) {
        flags = 0x1000;
        missionActorGroupIndex = 19;
    } else if (mission == 44 && variant == 0) {
        flags = 0x803;
        missionActorGroupIndex = 20;
    } else if (mission == 44 && variant == 1) {
        flags = 0x20B;
        missionActorGroupIndex = 21;
    } else if (mission == 44 && variant == 2) {
        flags = 0x8000;
        missionActorGroupIndex = 22;
    } else if (mission == 50) {
        flags = 0x2003;
        special = 1;
        missionActorGroupIndex = 23;
    }
    missionGuidanceFlags = flags;
    clearHudCueMessage();
    if (flags & 0x6000) {
        missionPhaseState->timerMode = 0xFF;
        missionPhaseState->timerFrames = 0;
    } else if (flags & 0x8000) {
        missionPhaseState->timerMode = 0;
    } else {
        missionPhaseState->timerMode = 1;
        missionPhaseState->timerFrames = 5400;
    }
    resetEffectPools();
    clearDisplayMessage();
    if (~flags & 0x8000)
        selectMissionFlightControl(flags);
    setInitialFlightCamera(flags);
    if (special) {
        setTakeoffHoldControl();
    } else if (flags & 0x8000) {
        enterWeaponInhibitedFlight();
        missionPhaseState->guidanceCounter = 0;
    } else if (flags & 0x1000) {
        setZeroGravityTransitionControl();
    } else {
        enterWeaponInhibitedFlight();
    }
    gameDisplayState->flags |= 0x10000000;
    initFlightSounds();
    setInputSpriteLayout(0, 0, 0);
    if (flags & 0x300) {
        entry = &targetSites[flags & 0xFF];
        pose.position.vx = entry->position.vx;
        pose.position.vy = entry->position.vy - 0x1000000;
        pose.position.vz = entry->position.vz;
        pose.rotation.vx = 0;
        pose.rotation.vy = entry->rotation.vy;
        pose.rotation.vz = 0;
        radius = 0x6000;
        if (CURRENT_MISSION == 33)
            radius = 0x9000;
        if (gameDisplayState->difficulty == 0) {
            angle = entry->rotation.vy + 0x2000;
        } else if (gameDisplayState->difficulty == 1) {
            angle = (rand() & 0x3FF) + 0x1E00;
            angle = entry->rotation.vy + angle;
        } else if (gameDisplayState->difficulty >= 2) {
            offset = (rand() & 0xFFF) + 0x1800;
            angle = entry->rotation.vy + offset;
            pose.rotation.vy = angle - 0x2000;
#ifdef REGION_INTERNATIONAL
        } else {
            angle = entry->rotation.vy + 0x2000;
#endif
        }
        x = radius * angleSinTable[angle & 0x3FFF];
        z = radius * angleSinTable[(angle & 0x3FFF) + 0x1000];
        pose.position.vx += x >> 2;
        pose.position.vz += z >> 2;
    } else if (flags & 0xC00) {
        pose.position.vx = 0;
        pose.position.vy = -0x2710000;
        pose.position.vz = 0;
        pose.rotation.vx = 0;
        pose.rotation.vy = 0;
        pose.rotation.vz = 0;
    } else if (flags & 0x1000) {
        pose.position.vx = 0;
        pose.position.vy = -0x2710000;
        pose.position.vz = 0;
        pose.rotation.vx = 0;
        pose.rotation.vy = 0;
        pose.rotation.vz = 0;
    } else {
        if (!savedPoseUses) {
            pose.position = sceneObjectSlots[0]->position;
            pose.position.vy = -0x2710000;
            pose.rotation.vx = 0;
            pose.rotation.vy = sceneObjectSlots[0]->rotation.vy;
            pose.rotation.vz = 0;
            savedPose = pose;
        } else {
            pose = savedPose;
        }
        savedPoseUses++;
    }
    if (!(flags & 0x6000))
        resetPlayerFlightAtPose(&pose);
    prepareMissionGuidanceActors();
    enableGuidanceSecondaryModels();
    resetHudWarningColors();
}

void tickMissionGuidanceIntro(void)
{
    s32 pad = missionGuidanceFlags;
    s32 id;
    if (missionPhaseState->dispatchCount == 1 && (pad & 0x6000)) {
        if (*(s32 *)&stageScene->sceneTicks < 0x10) {
            stageScene->packetCursor = drawScreenNoiseFade((u_long *)((char *)stageScene->activeOrderingTable + 8), stageScene->packetCursor, 0x1000 - (*(s32 *)&stageScene->sceneTicks << 8));
        }
    }
    if (*(s32 *)&stageScene->sceneTicks > 0x3C) {
        if (getRadioCueState() == 0) {
            if (pad & 0x8000)
                enterWeaponInhibitedFlight();
            else
                startSelectedFlightControl();
            if (pad & 0x300)
                id = 0xB;
            else if (pad & 0x400)
                id = 0x13;
            else if (pad & 0x800)
                id = 0x1D;
            else if (pad & 0x2000)
                id = 0xF;
            else if (pad & 0x4000)
                id = 0x1B;
            else if (pad & 0x1000)
                id = 0x27;
            else if (pad & 0x8000)
                id = 0x2D;
            selectDisplayMessage(id);
            requestSceneChange(0x800, stageScene->sceneArgument);
        }
    }
    if (getPlayerControlFlags() & 0x7000) {
        cancelRadioCues();
        missionPhaseState->guidanceVariant = missionPhaseState->savedGuidanceVariant;
        requestSceneChange(0x2000, 1);
        gameDisplayState->flags |= 0x10000000;
    }
}

s32 setGameVoiceLevelTarget(u32, s32, s32);
s32 missionSoundTransitionNoOp(void);
s32 restoreMissionActorTasks(void);
void setMissionTransitionCameraMode(void);

void tickMissionGuidanceExit(void)
{
    s32 id = 0xFF;
    s32 state = getPlayerControlFlags();
    s32 end;
    s32 trigger;
    s32 flags;

    if (stageScene->sceneArgument & 2) {
        if (state & 0x7000) {
            cancelRadioCues();
            missionPhaseState->guidanceVariant = missionPhaseState->savedGuidanceVariant;
            stageScene->sceneArgument = missionPhaseState->savedGuidanceVariant;
            requestSceneChange(0x2000, 1);
            gameDisplayState->flags |= 0x10000000;
            return;
        }
        flags = missionGuidanceFlags;
        if (flags & 0x300) {
            id = 0xC;
            trigger = end = 270;
            if (stageScene->sceneTicks == 0) {
                setGameVoiceLevelTarget(0, 0, 150);
                setGameVoiceLevelTarget(1, 30, 150);
                setGameVoiceLevelTarget(2, 20, 150);
            }
        } else if (flags & 0x400) {
            id = 0x14;
            trigger = end = 360;
        } else if (flags & 0x800) {
            id = 0x2B;
            trigger = end = 360;
        } else if (flags & 0x6000) {
            id = 0x31;
            end = 120;
            trigger = -1;
        } else if (flags & 0x1000) {
            id = 0x2F;
            trigger = end = 180;
        } else if (flags & 0x8000) {
            trigger = end = 90;
            state = 0x200;
        }
        if (stageScene->sceneTicks == trigger) {
            missionPhaseState->blendMode = 2;
            missionPhaseState->blendActive = 1;
            missionPhaseState->blendDuration = 30;
            missionPhaseState->blendFrame = 0;
        }
        if ((state & 0x200) && stageScene->sceneTicks > end && !getRadioCueState() && !missionPhaseState->blendActive) {
            restoreMissionActorTasks();
            if (!missionPhaseState->route)
                missionSoundTransitionNoOp();
            else
                resetFlightSounds();
            dispatchNextMissionScene();
        }
    } else if (stageScene->sceneArgument & 0x20) {
        if (state & 0x7000) {
            cancelRadioCues();
            missionPhaseState->guidanceVariant = missionPhaseState->savedGuidanceVariant;
            stageScene->sceneArgument = missionPhaseState->savedGuidanceVariant;
            requestSceneChange(0x2000, 1);
            gameDisplayState->flags |= 0x10000000;
        }
        if (stageScene->sceneTicks == 120) {
            missionPhaseState->blendMode = 2;
            missionPhaseState->blendActive = 1;
            missionPhaseState->blendDuration = 30;
            missionPhaseState->blendFrame = 0;
        }
        if (stageScene->sceneTicks >= 120 && !getRadioCueState() && !missionPhaseState->blendActive) {
            restoreMissionActorTasks();
            if (!missionPhaseState->route)
                missionSoundTransitionNoOp();
            else
                resetFlightSounds();
            dispatchNextMissionScene();
        }
    } else if (stageScene->sceneArgument) {
        flags = missionGuidanceFlags;
        if (flags & 0x300)
            id = 0x29;
        else if (flags & 0x400)
            id = 0x2A;
        else if (flags & 0x800)
            id = 0x2C;
        else if (flags & 0x1000)
            id = 0x30;
        if (!stageScene->sceneTicks)
            cancelRadioCues();
        if (stageScene->sceneTicks >= 120) {
            restoreMissionActorTasks();
            resetFlightSounds();
            cancelRadioCues();
            missionPhaseState->guidanceVariant = missionPhaseState->savedGuidanceVariant;
            requestSceneChange(0x1000, missionPhaseState->savedGuidanceVariant);
            setMissionTransitionCameraMode();
        }
    } else if (stageScene->sceneTicks >= 150 && !getRadioCueState()) {
        restoreMissionActorTasks();
        if (!missionPhaseState->route)
            missionSoundTransitionNoOp();
        else
            resetFlightSounds();
        dispatchNextMissionScene();
    }
    if (!stageScene->sceneTicks && id != 0xFF)
        selectDisplayMessage(id);
}

#ifdef REGION_INTERNATIONAL
extern u8 *autopilotStartText[5], *autopilotModeText[5];
extern u8 autopilotStartX[], autopilotModeX[];
INCLUDE_RODATA(RESIDENT_ASM "/mission_hud", autopilotPrompts);
#else
extern char autopilotStartPrompt[];
extern char autopilotModePrompt[];

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/mission_hud", autopilotStartPrompt);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/mission_hud", autopilotModePrompt);
#endif

void tickMissionGuidance(void)
{
    MissionActorGroup *entry = &missionActorGroups[missionActorGroupIndex];
    s32 state;
    u8 mode;

    if (stageScene->sceneState == 0x400) {
        tickMissionGuidanceIntro();
        return;
    }
    if (stageScene->sceneState == 0x2000) {
        tickMissionGuidanceExit();
        return;
    }
    if (stageScene->sceneState == 0x1000)
        return;
    state = getPlayerControlFlags();
    mode = entry->mode;
    if (mode != 7 && (~state & 0x200)) {
        if (mode == 2 || mode == 3 ||
            ((mode == 0 || mode == 1 || mode == 5 || mode == 6 || mode == 4) &&
             stageScene->sceneTicks < 300)) {
            if (~state & 0x40) {
                if (gameDisplayState->input.pressed & 0x40) {
                    engageFlightAutopilot();
                    startHudCueMessage(9);
                    clearPadEffects();
                    missionPhaseState->timerFrames = 0;
                    missionPhaseState->timerMode = 0xFF;
                }
                if (stageScene->sceneTicks & 0x10) {
#ifdef REGION_INTERNATIONAL
                    u8 *start = autopilotStartText[gameDisplayState->languageId];
                    u8 *modeText = autopilotModeText[gameDisplayState->languageId];

                    setCaptionColor(0, 0x83, 0);
                    setCaptionPosition(autopilotStartX[gameDisplayState->languageId], RENDER_HEIGHT - 42);
                    stageScene->packetCursor = emitCaptionText(stageScene->activeOrderingTable, stageScene->packetCursor, start);
                    setCaptionPosition(autopilotModeX[gameDisplayState->languageId], RENDER_HEIGHT - 28);
                    stageScene->packetCursor = emitCaptionText(stageScene->activeOrderingTable, stageScene->packetCursor, modeText);
#else
                    stageScene->packetCursor = drawPromptText(stageScene->activeOrderingTable, stageScene->packetCursor,
                                                    0x50, 0xD0, 0x8300, autopilotStartPrompt);
                    stageScene->packetCursor = drawPromptText(stageScene->activeOrderingTable, stageScene->packetCursor,
                                                    0x60, 0xD8, 0x8300, autopilotModePrompt);
#endif
                }
            }
        }
    }
    if (stageScene->sceneTicks == 3600)
        selectDisplayMessage(10);
    if (state & 0x7000)
        requestSceneChange(0x2000, 1);
    else if (stageScene->sceneTicks >= 5400)
        requestSceneChange(0x2000, 4);
    else if (state & 0x80)
        requestSceneChange(0x2000, 2);
    else if (state & 0x100)
        requestSceneChange(0x2000, 0x10);
    else if (state & 0x200)
        requestSceneChange(0x2000, 0);
    else if (entry->mode == 7) {
        if (missionPhaseState->guidanceCounter >= 390) {
            requestSceneChange(0x2000, 2);
            missionPhaseState->mode7Result = 1;
        }
        if (missionPhaseState->guidanceCounter < 0) {
            requestSceneChange(0x2000, 0x20);
            missionPhaseState->mode7Result = 0;
        }
        if (stageScene->sceneTicks == 900) {
            if (missionPhaseState->guidanceCounterUp == 1) {
                requestSceneChange(0x2000, 2);
                missionPhaseState->mode7Result = 1;
            } else {
                requestSceneChange(0x2000, 0x20);
                missionPhaseState->mode7Result = 0;
            }
        }
    }
}

#ifdef REGION_INTERNATIONAL
#include "ace3/caption_types.h"

extern CaptionStyle captionStyle;

void initCaptionStyle(void)
{
    captionStyle.f4 = 0x3A;
    captionStyle.f6 = 0x1E16;
    captionStyle.x = 0;
    captionStyle.y = 0;
    captionStyle.r = 0x83;
    captionStyle.g = 0x83;
    captionStyle.b = 0x83;
    captionStyle.fC = 0;
}

void setCaptionPosition(int x, int y)
{
    captionStyle.x = x;
    captionStyle.y = y;
}

void setCaptionColor(int r, int g, int b)
{
    captionStyle.r = r;
    captionStyle.g = g;
    captionStyle.b = b;
}

extern u8 captionGlyphs[][4];

u_long *emitCaptionText(u_long *ot, u_long *p, u8 *text)
{
    SPRT *sprite = (SPRT *)p;
    DR_TPAGE *page;
    int count = 0;
    CaptionStyle *style = &captionStyle;
    u8 (*table)[4] = captionGlyphs;
    s16 x = style->x;
    s16 y = style->y;
    u8 c;
    u8 *rect;

    while ((c = *text) != 0) {
        if (c == '\n') {
            x = style->x;
            y += (s8)table[0][3];
        } else if (c == '\t') {
            int tab = table[0][2] * 4;
            x = (x / tab + 1) * tab;
        } else if (c == ' ') {
            x += table[0][2];
        } else if (c > ' ') {
            c -= ' ';
            /* PSX GCC adds the byte index to the table address in this order. */
            rect = (u8 *)(c * sizeof(*table) + (u_long)table);
            setSprt(sprite);
            sprite->r0 = style->r;
            sprite->g0 = style->g;
            sprite->b0 = style->b;
            sprite->x0 = x;
            sprite->y0 = y + (s8)rect[3];
            sprite->u0 = rect[0];
            sprite->v0 = rect[1];
            sprite->w = rect[2];
            sprite->h = (s8)table[0][3];
            sprite->clut = style->f6;
            setSemiTrans(sprite, 1);
            addPrim(ot, sprite);
            sprite++;
            x += rect[2];
            count++;
        }
        text++;
    }
    if (count > 0) {
        page = (DR_TPAGE *)sprite;
        setlen(page, 1);
        page->code[0] = 0xE1000200 | (style->f4 & 0x9FF);
        addPrim(ot, page);
        p = (u_long *)(page + 1);
    }
    return p;
}
#endif

void initHudPackets(HudPackets *p)
{
    POLY_F4 *quad = p->quads;
    SPRT *sprite;
    int i;

    for (i = 0; i < 2; i++) {
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad++;
    }
    sprite = p->sprites;
    for (i = 0; i < 5; i++) {
        setSprt(sprite);
        sprite->clut = 0x7F98;
        setSemiTrans(sprite, 1);
        sprite++;
    }
    p->sprites[0].u0 = 0;
    p->sprites[0].v0 = 25;
    p->sprites[0].w = 68;
    p->sprites[0].h = 20;
    p->sprites[0].x0 = 10;
    p->sprites[0].y0 = (RENDER_CENTER_Y + 8);
    setaddr(&p->quads[0], &p->quads[1]);
    setaddr(&p->quads[1], &p->sprites[0]);
}

void drawHudSpeed(HudState *h, u_long *ot, HudPackets *p)
{
    SPRT *sprite;
    POLY_F4 *a, *b;
    s32 value;
    s32 x;
    s32 i;
    s32 angle;
    s32 y;

    sprite = p->sprites + 1;
    x = 64;
    value = (h->speed * 28) >> 12;
    for (i = 0; i < 4; i++) {
        setHudDigitSprite(value % 10, x, (RENDER_CENTER_Y + 17), 1, sprite, h->color);
        value /= 10;
        addPrim(ot, sprite);
        if (!value)
            break;
        x -= 10;
        sprite++;
    }
    y = (RENDER_CENTER_Y + 17);
    x = 20;
    b = &p->quads[1];
    p->sprites[0].r0 = h->r;
    p->sprites[0].g0 = h->g;
    p->sprites[0].b0 = h->b;
    a = &p->quads[0];
    angle = (h->speed << 2) & 0x3FFF;
    a->r0 = b->r0 = h->lineR;
    a->g0 = b->g0 = h->lineG;
    a->b0 = b->b0 = h->lineB;

    value = (angleSinTable[(angle - 0x600) & 0x3FFF] * 37) >> 16;
    a->x0 = value + x;
    b->x0 = x - value;
    value = -(angleSinTable[((angle - 0x600) & 0x3FFF) + 0x1000] * 37) >> 16;
    a->y0 = value + y;
    b->y0 = y - value;
    value = (angleSinTable[angle] * 37) >> 16;
    a->x1 = value + x;
    b->x1 = x - value;
    value = -(angleSinTable[angle + 0x1000] * 37) >> 16;
    a->y1 = value + y;
    b->y1 = y - value;
    a->x2 = b->x2 = x;
    a->y2 = b->y2 = y;
    value = (angleSinTable[(angle + 0x600) & 0x3FFF] * 37) >> 16;
    a->x3 = value + x;
    b->x3 = x - value;
    value = -(angleSinTable[((angle + 0x600) & 0x3FFF) + 0x1000] * 37) >> 16;
    a->y3 = value + y;
    b->y3 = y - value;
    addPrims(ot, a, p->sprites);
}

void initAltitudePackets(AltitudePackets *packets)
{
    SPRT *p = packets->sprites;
    int i;

    setSprt(p);
    p->clut = 0x7F98;
    setSemiTrans(p, 1);
    p->u0 = 0x82;
    p->v0 = 0xF;
    p->w = 0x36;
    p->h = 0x10;
    p->x0 = 0xEF;
    p->y0 = (RENDER_CENTER_Y - 24);
    CatPrim(p, p + 1);
    p++;
    setSprt(p);
    p->clut = 0x7F98;
    setSemiTrans(p, 1);
    p->u0 = 0xB8;
    p->v0 = 0xF;
    p->w = 0x13;
    p->h = 0x29;
    p->x0 = 0x125;
    p->y0 = (RENDER_CENTER_Y - 24);
    p++;

    for (i = 2; i < 7; i++) {
        setSprt(p);
        p->clut = 0x7F98;
        setSemiTrans(p, 1);
        p->u0 = 0x24;
        p->v0 = 0x2D;
        p->w = 6;
        p->h = 0xA;
        p->x0 = 0x12E;
        if (i < 6)
            setaddr(p, p + 1);
        p++;
    }

    for (i = 7; i < 13; i++) {
        setSprt(p);
        p->clut = 0x7F98;
        setSemiTrans(p, 1);
        p++;
    }
}

void drawHudAltitude(HudState *h, u_long *ot, AltitudePackets *p)
{
    SPRT *sprite;
    DR_AREA *clip, *restore;
    s32 value;
    s32 scroll;
    s32 x;
    s32 i;
    s32 y;
    RECT rect;

    value = (-(h->altitude >> 12) * 2) / 3;
    scroll = (value / 10) % 10;
    if (value > 99999)
        value = 99999;
    else if (value < -9999)
        value = -9999;
    if (value < 0) {
        sprite = p->sprites + 12;
        setHudDigitSprite(11, 243, (RENDER_CENTER_Y - 17), 0, sprite, h->color);
        value = -value;
        addPrim(ot, p->sprites + 12);
    }
    sprite = p->sprites + 7;
    x = 283;
    for (i = 0; i < 5; i++) {
        setHudDigitSprite(value % 10, x, (RENDER_CENTER_Y - 18), 1, sprite, h->color);
        value /= 10;
        addPrim(ot, sprite);
        if (!value)
            break;
        x -= 10;
        sprite++;
    }
    sprite = p->sprites;
    sprite->r0 = h->r;
    sprite->g0 = h->g;
    sprite->b0 = h->b;
    sprite++;
    sprite->r0 = h->r;
    sprite->g0 = h->g;
    sprite->b0 = h->b;
    sprite++;
    if (scroll < 0)
        scroll += 10;
    i = 2;
    y = scroll + (RENDER_CENTER_Y - 24);
    for (; i < 7; i++) {
        sprite->r0 = h->r;
        sprite->g0 = h->g;
        sprite->b0 = h->b;
        sprite->y0 = (i - 3) * 10 + y;
        sprite++;
    }
    rect.x = 302;
    rect.y = (RENDER_CENTER_Y - 24);
    rect.w = 6;
    rect.h = 40;
    if (gameDisplayState->displayBufferIndex == 1)
        rect.y += 256;
    clip = &p->area[0];
    SetDrawArea(clip, &rect);
    rect.x = 0;
    rect.y = 0;
    rect.w = 320;
    rect.h = RENDER_HEIGHT;
    if (gameDisplayState->displayBufferIndex == 1)
        rect.y += 256;
    restore = &p->area[1];
    SetDrawArea(restore, &rect);
    CatPrim(p->sprites + 1, clip);
    CatPrim(clip, p->sprites + 2);
    CatPrim(p->sprites + 6, restore);
    addPrims(ot, p->sprites, restore);
}

void initHudTimerPackets(SPRT *sprites)
{
    SPRT *p = sprites;
    s32 i = 2;

    setSprt(p);
    p->clut = 0x7F98;
    setSemiTrans(p, 1);
    p->u0 = 0x44;
    p->v0 = 0x19;
    p->w = 0x3C;
    p->h = 0xE;
    p->x0 = 0xC;
    p->y0 = 0xCE + HUD_BOTTOM_OFFSET;
    p++;
    setSprt(p);
    p->clut = 0x7F98;
    setSemiTrans(p, 1);
    p->u0 = 0x32;
    p->v0 = 0x31;
    p->w = 5;
    p->h = 6;
    p->x0 = 0xE;
    p->y0 = 0xD2 + HUD_BOTTOM_OFFSET;
    p++;
    for (; i < 7; i++) {
        setSprt(p);
        p->clut = 0x7F98;
        setSemiTrans(p, 1);
        p++;
    }
    p = sprites;
    for (i = 0; i < 6; i++) {
        setaddr(p, p + 1);
        p++;
    }
}

void drawHudTimer(HudState *h, u_long *ot, SPRT *p)
{
#ifdef REGION_EUR
    enum { HUD_HZ = 25, TIMER_Y = 231, BLINK_SCALE = 4, BLINK_DIVISOR = 25 };
#else
    enum { HUD_HZ = 30, TIMER_Y = 211, BLINK_SCALE = 2, BLINK_DIVISOR = 15 };
#endif
    s32 left, right;
    s32 color;
    SPRT *marker;

    if (h->mode == 1 && h->frames < (60 * HUD_HZ)) {
        left = h->frames / HUD_HZ;
        right = (h->frames % HUD_HZ) * 100 / HUD_HZ;
    } else {
        left = h->frames / (60 * HUD_HZ);
        right = (h->frames / HUD_HZ) % 60;
    }
    if (h->mode == 1 || h->r)
        color = 1;
    else
        color = 0;
    marker = p + 2;
    setHudDigitSprite(left / 10, 24, TIMER_Y, 1, marker, color);
    marker = p + 3;
    setHudDigitSprite(left % 10, 34, TIMER_Y, 1, marker, color);
    marker = p + 4;
    setHudDigitSprite(10, 44, TIMER_Y, 1, marker, color);
    marker = p + 5;
    setHudDigitSprite(right / 10, 49, TIMER_Y, 1, marker, color);
    marker = p + 6;
    setHudDigitSprite(right % 10, 59, TIMER_Y, 1, marker, color);
    if (h->mode == 1) {
        p->r0 = 0x83;
        p->g0 = 0;
        p->b0 = 0;
    } else {
        p->r0 = h->r;
        p->g0 = h->g;
        p->b0 = h->b;
    }
    marker = p + 1;
    if (h->mode == 1) {
        if (h->frames & 4)
            marker->r0 = 0;
        else
            marker->r0 = 0x83;
        marker->g0 = 0;
        marker->b0 = 0;
    } else if ((h->frames * BLINK_SCALE / BLINK_DIVISOR) & 1) {
        marker->r0 = 0;
        marker->g0 = 0;
        marker->b0 = 0;
    } else {
        marker->r0 = h->r;
        marker->g0 = h->g;
        marker->b0 = h->b;
    }
    addPrims(ot, p, &p[6]);
}

void initHudDamagePackets(SPRT *sprites)
{
    s32 i;

    setSprt(sprites);
    setSemiTrans(sprites, 1);
    sprites->clut = 0x7F98;
    sprites->u0 = 0xDC;
    sprites->v0 = 0;
    sprites->w = 0x24;
    sprites->h = 0x11;
    sprites->x0 = 0xEE;
    sprites->y0 = 0xD2 + HUD_BOTTOM_OFFSET;
    setaddr(sprites, sprites + 1);
    sprites++;
    setSprt(sprites);
    setSemiTrans(sprites, 1);
    sprites->clut = 0x7E18;
    sprites->u0 = 0xD8;
    sprites->v0 = 0xA0;
    sprites->w = 0x25;
    sprites->h = 0x30;
    sprites->x0 = 0x112;
    sprites->y0 = 0xB6 + HUD_BOTTOM_OFFSET;
    sprites++;
    setSprt(sprites);
    setSemiTrans(sprites, 1);
    sprites->clut = 0x7F5B;
    sprites->u0 = 0xD8;
    sprites->v0 = 0xD0;
    sprites->w = 0x28;
    sprites->h = 0x28;
    sprites->x0 = 0x107;
    sprites->y0 = 0xAC + HUD_BOTTOM_OFFSET;
    sprites++;
    for (i = 3; i < 6; i++) {
        setSprt(sprites);
        setSemiTrans(sprites, 1);
        sprites->clut = 0x7F98;
        sprites++;
    }
}

void drawHudDamage(HudState *h, u_long *ot, SPRT *p)
{
    SPRT *sprite;
    s32 level;
    s32 percent;
    s32 row;
    u8 red, green;

    if (h->gauge > 4096)
        level = 4096;
    else if (h->gauge < 0)
        level = 0;
    else
        level = h->gauge;
    percent = (level * 100) >> 12;
    sprite = p;
    sprite->r0 = h->r;
    sprite->g0 = h->g;
    sprite->b0 = h->b;
#ifdef REGION_INTERNATIONAL
    green = (percent * 0x83) / 100;
    red = 0x83 - green;
    if (percent < 20 && (h->frames & 1))
        red >>= 2;
    sprite = p + 1;
#else
    sprite++;
#endif
    if (sharedHudState.warningState && (h->flags & 0x20)) {
        sprite->r0 = h->r;
        sprite->g0 = h->g;
        sprite->b0 = h->b;
    } else {
#ifndef REGION_INTERNATIONAL
        green = (percent * 0x83) / 100;
        red = 0x83 - green;
        if (percent < 20 && (h->frames & 1))
            red >>= 2;
#endif
        sprite->r0 = red;
        sprite->g0 = green;
        sprite->b0 = 0;
    }
    row = 15 - (level >> 8);
    if (row < 0)
        row = 0;
    row = (row & 3) + (row & 12) * 16;
    sprite->clut = row + 0x7E18;
    addPrims(ot, p, p + 1);
    if (h->flags & 0x20) {
        sprite = p + 2;
        if (sharedHudState.warningState) {
            sprite->r0 = h->r;
            sprite->g0 = h->g;
            sprite->b0 = h->b;
        } else {
            sprite->r0 = red;
            sprite->g0 = green;
            sprite->b0 = 0;
        }
        addPrim(ot, p + 2);
    }
    percent = 100 - percent;
    sprite = p + 3;
    if (percent >= 100) {
        setHudDigitSprite(1, 238, 219 + HUD_BOTTOM_OFFSET, 1, sprite, h->color);
        addPrim(ot, sprite);
        sprite++;
    }
    if (percent >= 10) {
        setHudDigitSprite((percent / 10) % 10, 244, 219 + HUD_BOTTOM_OFFSET, 1, sprite, h->color);
        addPrim(ot, sprite);
        sprite++;
    }
    setHudDigitSprite(percent % 10, 252, 219 + HUD_BOTTOM_OFFSET, 1, sprite, h->color);
    addPrim(ot, sprite);
}

void initHudAmmoPackets(AmmoSpritePacket *p)
{
    int i;

    p->packetLength = 4;
    p->code = 0x66;
    p->clut = 0x7F98;
    p->u0 = 0x9E;
    p->v0 = 0x21;
    p->w = 0x19;
    p->h = 0x14;
    p->x0 = 0xEE;
    p->y0 = 0xBE + HUD_BOTTOM_OFFSET;
    p++;
    for (i = 1; i < 5; i++) {
        p->packetLength = 4;
        p->code = 0x66;
        p->clut = 0x7F98;
        p->u0 = 0x38;
        p->v0 = 0x30;
        p->w = 5;
        p->h = 7;
        p->x0 = 0xED + i * 5;
        p->y0 = 0xB6 + HUD_BOTTOM_OFFSET;
        p++;
    }
    for (i = 5; i < 7; i++) {
        p->packetLength = 4;
        p->code = 0x66;
        p->clut = 0x7F98;
        p->u0 = 0x38;
        p->v0 = 0x30;
        p->w = 5;
        p->h = 7;
        p->x0 = 0xE3 + i * 5;
        p->y0 = 0xAD + HUD_BOTTOM_OFFSET;
        p++;
    }
    for (i = 7; i < 10; i++) {
        p->packetLength = 4;
        p->code = 0x66;
        p->clut = 0x7F98;
        p++;
    }
}

/* The marks row and the count under it: the base sprite, one sprite per
 * mark (dimmed below dim or below marks - count), then up to three digits. */
void drawHudAmmo(HudState *h, u_long *ot, void *packets)
{
    SPRT *base = packets;
    SPRT *sprite = packets;
    s32 i;
    s32 used;

    sprite->r0 = h->r;
    sprite->g0 = h->g;
    sprite->b0 = h->b;
    addPrim(ot, sprite);
    sprite++;
    used = h->marks - h->count;
    for (i = 0; i < h->marks; i++) {
        if (i < h->dim || i < used) {
            sprite->r0 = h->r >> 2;
            sprite->g0 = h->g >> 2;
            sprite->b0 = h->b >> 2;
        } else {
            sprite->r0 = h->r;
            sprite->g0 = h->g;
            sprite->b0 = h->b;
        }
        addPrim(ot, sprite);
        sprite++;
    }
    if (h->count >= 100) {
        sprite = base + 7;
        setHudDigitSprite(1, 237, 200 + HUD_BOTTOM_OFFSET, 1, sprite, h->color);
        addPrim(ot, sprite);
    }
    sprite = base + 8;
    if (h->count >= 10) {
        setHudDigitSprite(h->count / 10 % 10, 243, 200 + HUD_BOTTOM_OFFSET, 1, sprite, h->color);
        addPrim(ot, sprite);
    }
    sprite = base + 9;
    setHudDigitSprite(h->count % 10, 251, 200 + HUD_BOTTOM_OFFSET, 1, sprite, h->color);
    addPrim(ot, sprite);
}

void initHudLowerRightFrame(LowerRightHudFrame *frame)
{
    LINE_F2 *line;
    SPRT *sprt;

    setSprt(&frame->frameSprite);
    frame->frameSprite.clut = 0x7F18;
    frame->frameSprite.u0 = 0xDA;
    frame->frameSprite.v0 = 0x11;
    frame->frameSprite.w = 0x26;
    frame->frameSprite.h = 0x27;
    frame->frameSprite.x0 = 0xE6;
    frame->frameSprite.y0 = 0xA4;
    setSemiTrans(&frame->frameSprite, 1);
    sprt = &frame->cornerSprite;
    sprt->u0 = 0x2A;
    sprt->v0 = 0x2F;
    sprt->w = 8;
    sprt->h = 8;
    setSprt(sprt);
    sprt->clut = 0x7F18;
    sprt->x0 = 0xDF;
    sprt->y0 = 0xDB + HUD_BOTTOM_OFFSET;
    setSemiTrans(sprt, 1);
    line = &frame->bottomLine;
    setLineF2(line);
    line->x0 = 0;
    line->y0 = 0xE2 + HUD_BOTTOM_OFFSET;
    line->x1 = 0xDE;
    line->y1 = 0xE2 + HUD_BOTTOM_OFFSET;
    setSemiTrans(line, 1);
    line = &frame->verticalLine;
    setLineF2(line);
    line->x0 = 0xE6;
    line->y0 = 0xDA + HUD_BOTTOM_OFFSET;
    line->x1 = 0xE6;
    line->y1 = 0xCB;
    setSemiTrans(line, 1);
    line = &frame->rightLine;
    setLineF2(line);
    line->x0 = 0x10C;
    line->y0 = 0xA4;
    line->x1 = 0x140;
    line->y1 = 0xA4;
    setSemiTrans(line, 1);
    CatPrim(&frame->frameSprite, sprt);
    CatPrim(sprt, &frame->bottomLine);
    CatPrim(&frame->bottomLine, &frame->verticalLine);
    CatPrim(&frame->verticalLine, line);
}

void drawHudLowerRightFrame(HudState *hud, u_long *orderingTable, void *packets)
{
    u_long *ot;
    char *d;
    int i;

    ot = orderingTable;
    i = 0;
    d = (char *)packets + 6;
loop1:
    d[-2] = hud->r;
    d[-1] = hud->g;
    d[0] = hud->b;
    i = i + 1;
    d += 0x14;
    if (i < 2) goto loop1; /* FAKE(goto): closes the first copy loop; a do-while here does not match */

    i = 0;
    d = (char *)packets + 0x2E;
loop2:
    d[-2] = hud->lineR >> 1;
    d[-1] = hud->lineG >> 1;
    d[0] = hud->lineB >> 1;
    i = i + 1;
    d += 0x10;
    if (i < 3) goto loop2;

    *(u32 *)((char *)packets + 0x48) = (*(u32 *)((char *)packets + 0x48) & 0xFF000000) | (*ot & 0xFFFFFF);
    *ot = (*ot & 0xFF000000) | ((u32)packets & 0xFFFFFF);
}

void initHudUpperLeftFrame(UpperLeftHudFrame *frame)
{
    LINE_F2 *line;
    SPRT *sprt;

    line = &frame->leftLine;
    setLineF2(line);
    setSemiTrans(line, 1);
    line->x0 = 0;
    line->y0 = RADAR_CENTER_Y - 1;
    line->x1 = 4;
    line->y1 = RADAR_CENTER_Y - 1;
    line = &frame->topLine;
    setLineF2(line);
    setSemiTrans(line, 1);
    line->x0 = 0x55;
    line->y0 = PANEL_TOP_Y;
    line->x1 = 0x140;
    line->y1 = PANEL_TOP_Y;
    setSprt(&frame->frameSprite);
    setSemiTrans(&frame->frameSprite, 1);
    frame->frameSprite.clut = 0x7F98;
    frame->frameSprite.x0 = 5;
    frame->frameSprite.y0 = PANEL_TOP_Y - 2;
    frame->frameSprite.u0 = 0;
    frame->frameSprite.v0 = 0x37;
    frame->frameSprite.w = 0x50;
    frame->frameSprite.h = 0x49;
    sprt = &frame->overlaySprite;
    setSprt(sprt);
    setSemiTrans(sprt, 1);
    sprt->clut = 0x7F98;
    sprt->x0 = 9;
    sprt->y0 = PANEL_TOP_Y - 2;
    sprt->u0 = 0x18;
    sprt->v0 = 0x2D;
    sprt->w = 0xC;
    sprt->h = 0xA;
    CatPrim(&frame->leftLine, line);
    CatPrim(line, &frame->frameSprite);
    CatPrim(&frame->frameSprite, sprt);
}

void drawHudUpperLeftFrame(HudState *hud, u_long *orderingTable, void *packets)
{
    u8 *d = (u8 *)packets;
    u8 *p;

    p = d + 0x28;
    p[4] = hud->lineR >> 1;
    p[5] = hud->lineG >> 1;
    p[6] = hud->lineB >> 1;

    p = d + 0x38;
    p[4] = hud->lineR >> 1;
    p[5] = hud->lineG >> 1;
    p[6] = hud->lineB >> 1;

    d[4] = hud->r >> 1;
    d[5] = hud->g >> 1;
    d[6] = hud->b >> 1;

    p = d + 0x14;
    p[4] = hud->r >> 1;
    p[5] = hud->g >> 1;
    p[6] = hud->b >> 1;

    *(u32 *)p = (*(u32 *)p & 0xFF000000) | (*(u32 *)orderingTable & 0xFFFFFF);

    d += 0x28;
    *(u32 *)orderingTable = (*(u32 *)orderingTable & 0xFF000000) | ((u32)d & 0xFFFFFF);
}

void initHudInstrumentPackets(void *arg)
{
    HudInstrumentPackets *p = arg;
    initHudPackets(&p->speed);
    initAltitudePackets(&p->altitude);
    initHudTimerPackets(p->timer);
    initHudDamagePackets(p->damage);
    initHudAmmoPackets(p->ammo);
    initHudLowerRightFrame(&p->lowerRightFrame);
    initHudUpperLeftFrame(&p->upperLeftFrame);
    SetDrawTPage(&p->page, 0, 1, 0x36);
}

void drawHudInstruments(HudState *hud, u_long *orderingTable, HudInstrumentPackets *packets)
{
    if (hud->flags & 1) {
        drawHudSpeed(hud, orderingTable, &packets->speed);
    }
    if (hud->flags & 2) {
        drawHudAltitude(hud, orderingTable, &packets->altitude);
    }
    if (hud->flags & 4) {
        drawHudTimer(hud, orderingTable, packets->timer);
    }
    if (hud->flags & 0x10) {
        drawHudDamage(hud, orderingTable, packets->damage);
    }
    if (hud->flags & 8) {
        drawHudAmmo(hud, orderingTable, packets->ammo);
    }
    if (hud->flags & 0x40) {
        drawHudLowerRightFrame(hud, orderingTable, &packets->lowerRightFrame);
    }
    if (hud->flags & 0x80) {
        drawHudUpperLeftFrame(hud, orderingTable, &packets->upperLeftFrame);
    }
    addPrim(orderingTable, &packets->page);
}

static HudInstrumentPackets **flightHudSlots;

void allocateFlightHudPackets(void)
{
    int i;
    HudInstrumentPackets *packets;
    HudInstrumentPackets **slot;

    flightHudSlots = allocResidentBytes(2 * sizeof(*flightHudSlots));
    for (i = 0; i < 2; i++) {
        packets = allocResidentBytes(sizeof(*packets));
        slot = flightHudSlots + i;
        *slot = packets;
        initHudInstrumentPackets(packets);
    }
}

void drawFlightHud(MissionHudFrame *p)
{
    HudState h;
    HudInstrumentPackets **slot;

    h.flags = 0x7F;
    h.altitude = p->position->vy + missionParameters->altitudeOffset + 0x42000;
    h.speed = p->speed;
    h.gauge = p->healthRatio;
    h.count = p->count;
    h.marks = p->marks;
    h.dim = p->dim;
    h.mode = sharedHudState.timerMode;
    h.frames = sharedHudState.timerFrames;
    h.color = sharedHudState.digitColor;
    h.lineR = sharedHudState.brightRed;
    h.lineG = sharedHudState.brightGreen;
    h.lineB = sharedHudState.brightBlue;
    h.r = sharedHudState.dimRed;
    h.g = sharedHudState.dimGreen;
    h.b = sharedHudState.dimBlue;
    slot = flightHudSlots;
    slot += gameDisplayState->displayBufferIndex;
    drawHudInstruments(&h, stageScene->activeOrderingTable, *slot);
}

void *appendHudInstruments(void *a0, void *a1, void *a2)
{
    void *s0 = a0;
    void *s2 = a1;
    void *s1 = a2;

    initHudInstrumentPackets(s1);
    drawHudInstruments(s0, s2, s1);
    return (char *)s1 + sizeof(HudInstrumentPackets);
}

int updateTerrainCellModel(int a0, int a1, int a2)
{
    StageScene *g;
    unsigned short *p;
    unsigned s0;

    g = stageScene;
    p = (u16 *)((a1 << 9) + ((a0 << 1) + (s32)g->terrain.tileMap));
    s0 = *p;
    if (a2) {
        *p = a2 | (s0 & 0xFE00);
        if (g->flags & 2) {
            recordReplayTerrainCellChange(a0, a1, a2, s0 & 0x1FF);
        }
    }
    return s0 & 0x1FF;
}

extern s32 terrainFootprintMinX, terrainFootprintMinZ;
TerrainEntry *buildTerrainCellList(u16 *data, TerrainGrid *grid, TerrainEntry *entry)
{
    u32 previous = 0, current = 0;
    int row = 0, col, first;
    int originX = grid->offsetX, originZ = grid->offsetZ;
    int z = grid->startZ;
    int height = grid->position.vy;
    int tileX = grid->tileX, tileZ = grid->tileZ;

    originX -= 1024;
    originZ -= 1024;
    while (row < grid->height) {
        int x = grid->startX;
        int depth = z * 2048;

        depth -= originZ;
        first = -1;
        col = 0;
        while (col < grid->width) {
            u32 bit = 1u << col;
            if (grid->masks[row] & bit) {
                s16 rawX = tileX + x;
                s16 mapX = rawX;
                s16 rawZ = tileZ + z;
                s16 mapZ = rawZ;
                int flags;

                if (rawX < 0)
                    mapX = rawX & 7;
                if (rawZ < 0)
                    mapZ = rawZ & 7;
                if (mapX >= 0x100)
                    mapX = (mapX & 7) | 0xF8;
                if (mapZ >= 0x100)
                    mapZ = (mapZ & 7) | 0xF8;
                flags = (s16)(data + mapX)[mapZ << 8];
                if (flags & 0x1FF) {
                    flags |= col << 16;
                    current |= bit;
                    if (first >= 0) {
                        if (((previous >> (col - 1)) & 3) == 3)
                            flags |= 0xE000000;
                        else
                            flags |= 0x8000000;
                    } else {
                        first = col;
                        flags |= 0x400000;
                    }
                    entry->pos.vx = (x * 2048) - originX;
                    entry->pos.vy = -height;
                    entry->pos.vz = depth;
                    entry->flags = flags;
                    entry++;
                }
            }
            x++;
            col++;
        }
        previous = current;
        current = 0;
        z++;
        row++;
    }
    entry->flags = 0x200000;
    return entry + 1;
}

u_long *drawTerrainGrid(StageTerrain *terrain, TerrainGrid *grid, u_long *ot, u_long *p)
{
    TerrainDraw *s;
    s32 rowA[32], rowB[32];
    TerrainEntry *cell = (TerrainEntry *)p;

    p = (u_long *)buildTerrainCellList(terrain->tileMap, grid, cell);
    s = (TerrainDraw *)0x1F800000;
    s->ot = ot;
    s->prim = (POLY_GT3 *)p;
    s->rowA = rowA;
    s->rowB = rowB;
    s->trans[0] = terrainFootprintMinX + 0x7C00;
    s->trans[2] = terrainFootprintMinZ + 0x7C00;
    s->trans[1] = stageScene->viewMatrix.t[1];
    ApplyRotMatrixLV((VECTOR *)s->trans, (VECTOR *)s->trans);
    drawTerrainCellList(cell, terrain->cellModels, s);
    setlen(s->prim, 1);
    ((u_long *)s->prim)[1] = 0xE1000228;
    *(u_long *)s->prim = ot[0xFFE] | 0x01000000;
    ot[0xFFE] = (u32)s->prim << 8 >> 8;
    s->prim = (POLY_GT3 *)((u_long *)s->prim + 2);
    return (u_long *)s->prim;
}

/* Set the GTE depth cue slope and offset for the near and far distances. */
void setDepthCueRange(int nearZ, int farZ, int scale)
{
    long long offset, farTerm;
    int slope;
    int bias;

    offset = (long long)(nearZ - farZ) * 0x1000000 / nearZ * scale / farZ;
    slope = 0x100000000LL / offset;
    if ((unsigned)slope + 0x8000 > 0xFFFF) {
        if (slope > 0) {
            slope = 0x7FFF;
        } else {
            slope = -0x8000;
        }
        offset = (long long)((unsigned long long)-slope << 16) * scale / nearZ;
        farTerm = (long long)((unsigned long long)slope << 16) * scale / farZ;
        /* With the slope clipped, shift the ramp so the far end still reaches full fog. */
        offset += 0x1000000 - (offset + farTerm);
    } else {
        offset = (long long)((unsigned long long)-slope << 16) * scale / nearZ;
    }
    if (offset > 0x7FFFFFFFLL) {
        bias = 0x7FFFFFFF;
    } else if (offset < -0x7FFFFFFFLL) {
        bias = -0x7FFFFFFF;
    } else {
        bias = offset;
    }
    gte_ctc2(slope, 27);
    gte_ctc2(bias, 28);
}

void buildRangeThresholds(int a0, int a1, s16 *a2) {
    short *p;
    int d;
    int i;
    int n;
    int v;

    p = a2;
    d = a1 - a0;
    i = 0;
    do {
        n = i + 1;
        v = ((n * d) / 16 + a0) >> 3;
        if (v >= 0xFFE) {
            v = 0xFFD;
        }
        if (v < 0) {
            v = 0;
        }
        *p = v;
        i = n;
        p++;
    } while (i < 16);
    *p = 0xFFE;
}

/* Fades `count` 15-bit colours from src into dst towards the far colour (the
   three bytes at farColorAddress, scaled by 16) by the factor val, keeping bit 15. A
   zero colour stays zero. */
void fadePaletteToFarColor(unsigned short *dst, unsigned short *src, int count, int farColorAddress, int val)
{
    int i;
    unsigned int v;
    unsigned int r;
    unsigned char *p = (unsigned char *)farColorAddress;
    unsigned int a, b, c;

    a = p[0] << 4;
    b = p[1] << 4;
    c = p[2] << 4;
    gte_ctc2(a, 21);
    gte_ctc2(b, 22);
    gte_ctc2(c, 23);
    gte_mtc2(val, 8);

    for (i = 0; i < count; i++)
    {
        v = *src++;
        if (v != 0)
        {
            gte_mtc2(v, 28);
            gte_nop();
            gte_intpl();
            gte_mfc2(r, 29);
            if (v & 0x8000)
            {
                r |= 0x8000;
            }
        }
        else
        {
            r = 0;
        }
        *dst++ = r;
    }
}

const char storeImageError[] = "StoreImage is -1\n";

extern RECT stripSourceRect[];
extern int printf(const char *fmt, ...);

void initStageDepthPalettes(int farColorAddress, short *p, int n)
{
    unsigned short a[0x400];
    unsigned short b[0x400];
    RECT st;
    RECT rect;
    int s2, s6, i, k;
#ifndef REGION_EUR
    int s1, s7;
#endif

    st = stripSourceRect[0];
    DrawSync(0);
    if (StoreImage(&st, (u_long *)a) == -1)
        printf(storeImageError);
    DrawSync(0);
    s2 = 0x140;
    s6 = 0x180;
#ifndef REGION_EUR
    s1 = 0;
    s7 = 0xF0;
#endif
    i = 0;
    do {
        fadePaletteToFarColor(b, a, 0x400, farColorAddress, rsin(i << 6));
#ifdef REGION_EUR
        if (!(i & 1)) {
#else
        if (i & 1) {
            rect.x = s1;
            s1 += 0x40;
            rect.y = s7;
            rect.w = 0x10;
            rect.h = 0x10;
            if (s1 >= 0x100) {
                s1 = 0;
                s7 = 0x1F0;
            }
            LoadImage(&rect, (u_long *)b);
            rect.x += 0x10;
            LoadImage(&rect, (u_long *)(b + 0x100));
            rect.x += 0x10;
            LoadImage(&rect, (u_long *)(b + 0x200));
            rect.x += 0x10;
            LoadImage(&rect, (u_long *)(b + 0x300));
        } else {
#endif
            rect.x = s2;
            s2 += 0x10;
#ifdef REGION_EUR
            rect.w = 0x10;
#endif
            rect.h = 0x40;
            rect.y = s6;
#ifndef REGION_EUR
            rect.w = 0x10;
#endif
            if (s2 >= 0x180) {
                s2 = 0x140;
                s6 += 0x40;
            }
            LoadImage(&rect, (u_long *)b);
#ifdef REGION_EUR
            DrawSync(0);
#endif
        }
        i++;
#ifndef REGION_EUR
        DrawSync(0);
#endif
    } while (i < 0x10);
    for (k = 0; k < n; k++) {
        p[3] = a[p[0]];
        p += 6;
    }
}

typedef struct {
    u16 index;
    s16 shift;
    s16 offset;
    s16 rgb555;
    u8 r, g, b;
    u8 padB;
} PaletteAnimationEntry;

/* Interpolate each palette entry, then queue a one-pixel VRAM upload at each of 16 depths. */
u_long *queueAnimatedPaletteUpdates(u_long *ot, u_long *buf, char *rec, int n)
{
    u8 *c;
    int c0;
    int c1;
    int c2;
    int frame;
    int k;
    /* FAKE(var): reuse green and blue for the depth cue and packet index. */
    int i;
    int j;
    u_long *p; /* FAKE(var): copying the packet cursor after k keeps n in s2 and ot in s3. */

    k = 0;
    p = buf;
    c = (u8 *)stageScene->terrain.environment + 8;
    c0 = c[0] << 4;
    c1 = c[1] << 4;
    c2 = c[2] << 4;
    frame = (int)gameDisplayState->frameCounter;
    for (; k < n; k++, rec += sizeof(PaletteAnimationEntry)) {
        PaletteAnimationEntry *entry = (PaletteAnimationEntry *)rec;
        int a;
        int y;
        int v;
        int x;
        s16 *slot;
        int mask;
        int xy;

        a = entry->rgb555;
        gte_mtc2(a, 28);
        a = entry->r << 4;
        i = entry->g << 4;
        j = entry->b << 4;
        gte_ctc2(a, 21);
        gte_ctc2(i, 22);
        gte_ctc2(j, 23);
        i = (u32)frame << entry->shift;
        i += entry->offset;
        i = (angleSinTable[i & 0x3FFF] >> 3) + 0x800;
        gte_mtc2(i, 8);
        gte_intpl();
        slot = stageScene->rangeThresholds;
        i = 0;
        v = entry->index;
        /* Retail tests the shifted red byte here, so the mask bit is always clear. */
        mask = a & 0x8000;
        x = (v & 0xF) + 0x140;
        y = ((s16)v >> 4) + 0x100;
        gte_mfc2(a, 22);
        gte_ldfcdir(c0, c1, c2);
        gte_mtc2(a, 6);
        j = i;
        xy = ((u32)y << 16) | x;
        do {
            u_long *bucket;
            int col;

            gte_mtc2(i, 8);
            gte_dpcs();
            bucket = ot + *slot;
            gte_mfc2_n(col, 29);
            col |= mask;
            p[0] = 0x05000000;
            p[4] = col;
            col = 0x01000000;
            p[1] = 0xA0000000;
            p[2] = xy;
            p[3] = 0x10001;
            p[5] = col;
            addPrim(bucket, p);
            p += 6;
            j++;
            i += 0x100;
            slot++;
        } while (j < 16);
    }
    return p;
}

/* Clear the texture cache, then copy a 16 by 24 strip within VRAM. */
const DR_MOVE stripMovePacket = {
    0x05000000, {0x01000000, 0x80000000, (280 << 16) | 320, (256 << 16) | 320, (24 << 16) | 16}
};

/* Queue the same VRAM copy at each of the 16 strip depths. */
u_long *queueStripMoves(u_long *ot, u_long *cursor)
{
    DR_MOVE packet = stripMovePacket;
    s16 *idx = stageScene->rangeThresholds;
    u_long command, source, destination, size;
    u_long *head = cursor;
    int i;

    for (i = 0; i < 16; i++, head = cursor + 1) {
        u_long *entry = ot + *idx++;

        head[0] = packet.tag;
        head[1] = packet.code[0];

        command = packet.code[1];
        source = packet.code[2];
        destination = packet.code[3];
        size = packet.code[4];
        head[3] = source;
        head[4] = destination;
        head[5] = size;
        head[2] = command;
        addPrim(entry, head);

        /* The next packet starts one word past the copy size. */
        cursor = &head[5];
    }
    return head;
}

void setStripMovesEnabled(int a0) {
    if (a0 != 0) {
        stageScene->flags |= 4;
    } else {
        stageScene->flags &= ~4;
    }
}
