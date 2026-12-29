#include "common.h"
#include "ace3/structs.h"
#include "ace3/chase_view.h"
#include "ace3/hud_tables.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/libgpu.h"

static int *guidancePacketLists;
static int guidancePacketBase;

/* GP-relative declarations for the HUD and targeting state. */
HudCueMessage hudCueMessage;
Reticle reticle;
PanelTransition panelTransition;
int *panelPacketLists;
int panelPacketBase;
int *targetPacketLists;
int targetPacketBase;
int *radarPacketLists;
int radarPacketBase;
u8 panelSelectionTicks;
int targetSelectionTicks;
RadarTransform *radarTransform;
ApproachVoiceState approachWarningVoice;
#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(ApproachVoiceState) == 8, "voice slot extent");
_Static_assert(__builtin_offsetof(ApproachVoiceState, voiceIndex) == 3, "voice index");
#endif
extern ParticlePools *particlePools;

/* Shared with other units, which define them the same way. */
PrimaryObjectBinding *primaryObjectBindings;
SecondaryObjectBinding *secondaryObjectBindings;
int movieTransitionState, movieSkipRequested;
union { int value; u16 low; } movieLastFrame;
unsigned short movieFramesLeft;
int movieFadeLevel, movieLetterboxLevel, movieTransitionFrame;
u_long *drawMovieFade(u_long *ot, u_long *prim, int a2, int a3);
u_long *drawLetterbox(u_long *ot, u_long *prim, int a2);
u_long *drawFrameBlend(u_long *ot, u_long *buf, int a);

void updateMovieTransition(void)
{
    s32 flags = 0;
    s32 val = 0;
    s32 t = movieLastFrame.value - movieFramesLeft + 2;

    if (gameDisplayState->input.pressed & 0x40) {
        movieSkipRequested = 1;
        switch (movieTransitionState) {
        case 1:
            movieTransitionState = 3;
            break;
        case 2:
            movieTransitionState = 4;
            movieFadeLevel = 0x1680;
            movieLetterboxLevel = 0x1800;
            break;
        case 0:
            break;
        }
    }
    if (movieTransitionState >= 1 && movieTransitionState <= 3) {
        if (movieLastFrame.value <= 0) {
            movieFadeLevel = 0;
            movieLetterboxLevel = 0;
        } else {
            movieFadeLevel = (t - 1) << 7;
            movieLetterboxLevel = (t - 1) << 8;
        }
        if (movieFadeLevel < 0)
            movieFadeLevel = 0;
        if (movieLetterboxLevel < 0)
            movieLetterboxLevel = 0;
        if (movieFadeLevel >= 0x1800) {
            if (movieTransitionState == 1) {
                movieTransitionState = 2;
            } else if (movieTransitionState == 3) {
                movieTransitionState = 4;
                movieFadeLevel = 0x1680;
                movieLetterboxLevel = 0x1800;
            }
        }
        if (movieFramesLeft < 0x31) {
            movieTransitionState = 4;
            movieFadeLevel = 0x1680;
            movieLetterboxLevel = 0x1800;
        }
    } else if (movieTransitionState == 4) {
        movieFadeLevel -= 0x80;
        if (movieFadeLevel <= 0) {
            movieFadeLevel = 0;
            movieTransitionState = 5;
            requestSceneChange(0x40, stageScene->sceneArgument);
        }
        if (movieSkipRequested == 0 && movieFramesLeft < 0x19)
            movieLetterboxLevel -= 0x100;
        if (movieLetterboxLevel <= 0)
            movieLetterboxLevel = 0;
    } else if (movieTransitionState == 0 || movieTransitionState == 5) {
        movieFadeLevel = 0;
        movieLetterboxLevel = 0;
        movieTransitionFrame = 0;
    }
#ifdef REGION_INTERNATIONAL
    /* Retail still tests the states, even though both paths now clear flags. */
    if (movieTransitionState >= 4 && movieTransitionState <= 5) {
        flags = 0;
    } else if (movieTransitionState == 1 || movieTransitionState == 3 || movieTransitionState == 0) {
        flags = 0;
    }
#else
    if (movieTransitionState >= 4 && movieTransitionState <= 5) {
        switch (gameDisplayState->stageIndex) {
        case 9:
        case 12:
        case 26:
        case 28:
        case 48:
        case 58:
        case 61:
        case 62:
        case 64:
        case 66:
        case 67:
        case 91:
            flags = 1;
            break;
        default:
            flags = 0;
            break;
        }
    } else if (movieTransitionState == 1 || movieTransitionState == 3 || movieTransitionState == 0) {
        flags = gameDisplayState->stageIndex == 42;
    }
#endif
    stageScene->packetCursor = drawMovieFade(gameDisplayState->frameOrderingTable, stageScene->packetCursor, flags, movieFadeLevel);
    stageScene->packetCursor = drawLetterbox(stageScene->activeOrderingTable, stageScene->packetCursor, movieLetterboxLevel - 0x800);
    flags = 0;
#ifdef REGION_INTERNATIONAL
    if (gameDisplayState->stageIndex == 23 && t >= 301 && t <= movieLastFrame.value) {
        flags |= 2;
        val = (movieTransitionFrame << 11) / (movieLastFrame.value - 300);
    }
    if (gameDisplayState->stageIndex == 24 && t >= 151 && t <= movieLastFrame.value) {
        flags |= 2;
        val = (movieTransitionFrame << 11) / (movieLastFrame.value - 150);
    }
    if (gameDisplayState->stageIndex == 25 && t >= 338 && t <= movieLastFrame.value) {
        flags |= 2;
        val = (movieTransitionFrame << 11) / (movieLastFrame.value - 337);
    }
    if (gameDisplayState->stageIndex == 27 && t >= 170 && t <= 243) {
        flags |= 2;
        val = (movieTransitionFrame << 11) / 74;
    }
#else
    switch (gameDisplayState->stageIndex) {
    case 39:
        if (t >= 0x97 && t <= movieLastFrame.value) {
            flags |= 1;
            val = (movieTransitionFrame << 12) / (movieLastFrame.value - 0x96);
        }
        break;
    case 89:
        if (t >= 0x23B && t <= movieLastFrame.value) {
            flags |= 1;
            val = (movieTransitionFrame << 12) / (movieLastFrame.value - 0x23A);
        }
        break;
    case 52:
        if (t >= 0x97 && t <= movieLastFrame.value) {
            flags |= 1;
            val = (movieTransitionFrame << 12) / (movieLastFrame.value - 0x96);
        }
        break;
    case 40:
    case 90:
        if (t >= 1 && t <= 0x5A) {
            flags |= 1;
            val = 0x1000 - (movieTransitionFrame << 12) / 90;
        }
        break;
    case 53:
        if (t >= 1 && t <= 0x5A) {
            flags = 1;
            val |= 0x1000 - (movieTransitionFrame << 12) / 90;
        }
        break;
    case 58:
        if (t >= 0x1FF && t <= movieLastFrame.value) {
            flags |= 2;
            val = (movieTransitionFrame << 12) / (movieLastFrame.value - 0x1FE);
        }
        break;
    case 91:
        if (t >= 0x14B && t <= movieLastFrame.value) {
            val = (movieTransitionFrame << 11) / (movieLastFrame.value - 0x14A);
            flags |= 2;
        }
        break;
    case 42:
        if (t >= 1 && t <= 0x70) {
            flags |= 2;
            stageEffects->effectFlags |= 1;
            val = 0xA00 - (movieTransitionFrame * 0xA00) / 114;
        }
        if (t >= 0x71 && t <= 0x80) {
            flags |= 1;
            val = 0x400;
            stageEffects->effectFlags |= 1;
        }
        break;
    }
#endif
    if (flags & 1) {
        stageScene->packetCursor = drawScreenNoise(stageScene->activeOrderingTable + 2, stageScene->packetCursor, val);
        movieTransitionFrame++;
        stageEffects->effectFlags |= 1;
    }
    if (flags & 2) {
        stageScene->packetCursor = drawFrameBlend(stageScene->activeOrderingTable, stageScene->packetCursor, val);
        movieTransitionFrame++;
    }
}

#ifdef REGION_INTERNATIONAL
void uppercaseHudName(void);
#endif

void initMissionHud(void)
{
    SharedHudState *p;

    sharedHudState.timerFrames = 0;
    p = &sharedHudState;
    p->targetSlot = 0xFF;
    p->lockedTargetSlot = 0xFF;
    p->cameraTargetSlot = 0xFF;
    p->warningState = 0;
    p->warningTicks = 0;
    objectViewState.closeTargetRange = 0xC80;
    initAvionicsHudPackets();
    allocateFlightHudPackets();
    initRadarPackets();
    initTargetHudPackets();
    initPanelPackets();
    initGuidancePackets();
#ifdef REGION_INTERNATIONAL
    if (activeMissionId == 30)
        uppercaseHudName();
#endif
}

void resetHudWarningColors(void)
{
    SharedHudState *p = &sharedHudState;
    p->brightGreen = 0xFF;
    p->warningState = 0;
    p->warningTicks = 0;
    p->brightRed = 0;
    p->brightBlue = 0;
    p->dimRed = 0;
    p->dimGreen = 0x83;
    p->dimBlue = 0;
    p->digitColor = 0;
}

extern u8 displayNameUpper[16];

#ifdef REGION_INTERNATIONAL
/* Like drawMissionScore in Japan, copy four bytes past the twelve-byte name. */
void uppercaseHudName(void)
{
    int i;
    u8 c;
    for (i = 0; i < 16; i++) {
        c = ((u8 *)gameDisplayState + i)[0x94C];
        if (c >= 'a' && c <= 'z')
            c -= 32;
        displayNameUpper[i] = c;
    }
}
#endif

void drawMissionHud(Unk80063E4C *arg0)
{
    updateHudWarningColors(arg0);
    drawMissionScore(arg0);
    drawHudPanel(arg0);
    drawRadarHud(arg0);
    drawTargetHud(arg0);
    drawAvionicsHud(arg0);
    drawFlightHud(arg0);
    if (stageScene->sceneState & 0x800)
        drawGuidanceHud(arg0);
}

void updateHudWarningColors(Unk80063E4C *arg0)
{
    SharedHudState *p = &sharedHudState;

    if (arg0->damageAndAuthorityFlags & 7)
        p->warningTicks = 0xF;
    if (objectViewState.warningFlags & 2) {
        p->warningState = 1;
    } else if (p->warningTicks > 0) {
        p->warningState = 2;
        p->warningTicks--;
    } else {
        p->warningState = 0;
    }
    if (p->warningState == 1) {
        p->dimRed = 0x83;
        p->dimGreen = 0;
        p->dimBlue = 0;
        p->brightRed = 0xFF;
        p->brightGreen = 0;
        p->brightBlue = 0;
        p->digitColor = 1;
    } else if (p->warningState == 2 && p->timerFrames % 6 < 4) {
        p->dimRed = 0x43;
        p->dimGreen = 0;
        p->dimBlue = 0;
        p->brightRed = 0x83;
        p->brightGreen = 0;
        p->brightBlue = 0;
        p->digitColor = 1;
    } else {
        p->dimGreen = 0x83;
        p->dimRed = 0;
        p->dimBlue = 0;
        p->brightRed = 0;
        p->brightGreen = 0xFF;
        p->brightBlue = 0;
        p->digitColor = 0;
    }
}

void updatePlayerTargeting(Unk8003A23C *arg0)
{
    ObjectViewState *q;

    updatePlayerTargetSelection();
    updateApproachWarning();
    arg0->cameraTargetSlot = updateCameraTargetSlot();
    arg0->lockedTargetSlot = getLockedTargetSlot();
    q = &objectViewState;
    q->targetAngleLimit = arg0->targetHalfAngle;
    if (shouldUseAlternateWeapon() == 0)
        q->targetRangeLimit = arg0->primaryTargetRange;
    else
        q->targetRangeLimit = arg0->alternateTargetRange;
}

s32 projectTargetMarkers(void);
void updateTargetHud(void);
int updatePanelTransition(void);
s32 updatePanelPortrait(void);
void resetPanelTransition(void);
void resetPanelPortrait(void);
void resetPanelSelection(void);
void clearHudCueMessage(void);

void updateFrameBlend(void)
{
    MissionPhaseState *b;
    s32 k;

    projectTargetMarkers();
    updateTargetHud();
    updatePanelTransition();
    updatePanelPortrait();
    if (stageScene->flags & 1)
        resetPanelSelection();
    k = missionPhaseState->blendActive;
    if (k == 1 && getRadioCueState() == 0) {
        b = missionPhaseState;
        if (b->blendMode == k) {
            stageScene->packetCursor = drawFrameBlend(stageScene->activeOrderingTable, stageScene->packetCursor,
                                            (b->blendDuration - b->blendFrame) * 1365 / b->blendDuration);
        } else if (b->blendMode == 2) {
            stageScene->packetCursor = drawFrameBlend(stageScene->activeOrderingTable, stageScene->packetCursor,
                                            (b->blendFrame << 12) / b->blendDuration);
        }
        b = missionPhaseState;
        b->blendFrame++;
        if (b->blendFrame >= b->blendDuration)
            b->blendActive = 0;
    }
}

s32 updateCameraTargetSlot(void)
{
    SharedHudState *p = &sharedHudState;
    s32 v = p->cameraTargetSlot;

    if (v == 0xFF) {
        if (p->targetSlot != 0xFF) {
            v = p->targetSlot;
        } else if (gameDisplayState->input.pressed & 0x2000) {
            v = findNearestCameraTarget();
        }
    }
    if (!(gameDisplayState->input.held & 0x2000))
        v = sharedHudState.targetSlot;
    sharedHudState.cameraTargetSlot = v;
    if (v == 0xFF)
        return -1;
    return v;
}

s32 findNearestCameraTarget(void)
{
    s32 best = 0x1000000;
    s32 ret = 0xFF;
    s32 i;

    for (i = 2; i < 0x20; i++) {
        if (!(~sceneObjectSlots[i]->flags & 0xC000) && (objectSlotFlags[i] & 0x800000) && objectSlotState[i] != 0 && objectSlotState[i]->playerDistance < best) {
            best = objectSlotState[i]->playerDistance;
            ret = i;
        }
    }
    return ret;
}

s32 getLockedTargetSlot(void)
{
    SharedHudState *p = &sharedHudState;
    if (p->lockedTargetSlot == 0xFF)
        return -1;
    return p->lockedTargetSlot;
}

s32 shouldUseAlternateWeapon(void)
{
    s32 i = sharedHudState.targetSlot;

    if (i == 0xFF)
        return 0;
    if (sceneObjectSlots[i]->objectTypeId == HUD_EXCLUDED_TYPE)
        return 0;
    if (objectSlotFlags[i] & 0x400)
        return 0;
    return 1;
}

s32 getPlayerGunOverride(void)
{
    return -1;
}

s32 getPlayerWeaponOverride(void)
{
#if defined(REGION_JPN) || defined(REGION_INTERNATIONAL)
    s32 i = sharedHudState.targetSlot;
#else
    s32 i = sharedHudState.lockedTargetSlot;
#endif
    s32 v;

    if (CURRENT_MISSION == 0x16) {
        if (i != 0xFF) {
            v = objectSlotFlags[i];
            if ((v & 0x100) && (~v & 0x400))
                return 0xB;
        }
    }
    return -1;
}

extern char scoreOpponent[], scorePoint[];

void drawMissionScore(Unk80063E4C *arg0)
{
#ifdef REGION_INTERNATIONAL
    int color, value, x;
#else
    int color, i, value, x;
    u8 c;
#endif
    char digit[2];

#define DRAW_SCORE(x, y, text) \
    stageScene->packetCursor = drawPromptText(stageScene->activeOrderingTable, stageScene->packetCursor, x, y, color, text)
    color = ((sharedHudState.dimBlue >> 1) << 16) | ((sharedHudState.dimGreen >> 1) << 8) | (sharedHudState.dimRed >> 1);
#ifndef REGION_INTERNATIONAL
    /* The original copies four bytes beyond the twelve-byte name. */
    if (gameDisplayState->missionSlot == 30 && !stageScene->sceneArgument && !stageScene->sceneTicks) {
        for (i = 0; i < 16; i++) {
            c = ((u8 *)gameDisplayState + i)[0x948];
            if (c >= 'a' && c <= 'z')
                c -= 32;
            displayNameUpper[i] = c;
        }
    }
    if (gameDisplayState->missionSlot == 30 && (!missionPhaseState->currentPhase || (stageScene->sceneState & 2))) {
        DRAW_SCORE(222, 80, (char *)displayNameUpper);
        digit[0] = '0' + missionPhaseState->playerScore / 10U;
        digit[1] = 0;
        DRAW_SCORE(296, 80, digit);
        digit[0] = '0' + missionPhaseState->playerScore % 10U;
        DRAW_SCORE(304, 80, digit);
        DRAW_SCORE(222, 88, scoreOpponent);
        digit[0] = '0' + missionPhaseState->opponentScore / 10U;
        DRAW_SCORE(296, 88, digit);
        digit[0] = '0' + missionPhaseState->opponentScore % 10U;
        DRAW_SCORE(304, 88, digit);
    }
#endif
    if (CURRENT_MISSION == 3 && (!missionPhaseState->currentPhase || missionPhaseState->currentPhase == 3 || (stageScene->sceneState & 2))) {
        digit[1] = 0;
        DRAW_SCORE(272, 80, scorePoint);
        value = missionPhaseState->points;
        x = 304;
        while (value) {
            digit[0] = '0' + value % 10;
            DRAW_SCORE(x, 88, digit);
            x -= 8;
            value /= 10;
        }
    }
#undef DRAW_SCORE
}

void updatePlayerTargetSelection(void)
{
    s32 v;
    s32 fl;
    s32 k;

    v = sharedHudState.targetSlot;
    if (v != 0xFF) {
        fl = objectSlotFlags[v];
        if ((~fl & 1) || (~objectSlotState[v]->trackingFlags & 1) || (fl & 0x40000))
            sharedHudState.targetSlot = detachObjectLink(0);
    }
    if (stageScene->sceneState & 4) {
        if (CURRENT_MISSION == 3 && stageScene->sceneArgument == 0) {
            k = 2;
            if (sharedHudState.targetSlot != k) {
                sharedHudState.targetSlot = k;
                detachObjectLink(0);
                attachObjectLink(0, k);
            }
        } else {
            cyclePlayerTargetOnInput();
            autoSelectPlayerTarget();
        }
    } else if (stageScene->sceneState & 0x800) {
        k = targetSlotByIndex[missionActorGroupIndex];
        if (k != sharedHudState.targetSlot) {
            sharedHudState.targetSlot = k;
            detachObjectLink(0);
            attachObjectLink(0, k);
        }
    } else {
        sharedHudState.targetSlot = 0xFF;
        detachObjectLink(0);
        attachObjectLink(0, 0xFF);
    }
}

s32 cyclePlayerTargetOnInput(void)
{
    SharedHudState *p;
    s32 r;
    s32 dir;
    s32 flags = gameDisplayState->input.pressed;

    if (flags & 0x200000) {
        dir = 0;
    } else if (flags & 0x400000) {
        dir = 1;
    } else {
        return 0;
    }
    p = &sharedHudState;
    r = cycleTarget(p->targetSlot, dir, 0);
    if (r == 0xFF)
        return 0;
    if (r == p->targetSlot)
        return 0;
    p->targetSlot = r;
    detachObjectLink(0);
    attachObjectLink(0, r);
    return 0;
}

s32 autoSelectPlayerTarget(void)
{
    SharedHudState *p = &sharedHudState;
    SharedHudState *q;
    ObjectSlotState *e;
    s32 v;

    if (p->targetSlot != 0xFF) {
        e = objectSlotState[p->targetSlot];
        if ((e->trackingFlags & 2) || (e->projectionFlags & 0x20000)) {
            targetSelectionTicks = 0;
            return 0;
        }
        targetSelectionTicks++;
    }
    v = cycleTarget(0xFF, 0, 1);
    if (v == 0xFF)
        return 0;
    q = &sharedHudState;
    if (v != q->targetSlot) {
        if (q->targetSlot == 0xFF || (targetSelectionTicks >= 0x1F && objectSlotState[v]->tracking40Ticks >= 0x1F)) {
            q->targetSlot = v;
            detachObjectLink(0);
            attachObjectLink(0, v);
            targetSelectionTicks = 0;
        }
    }
#ifdef REGION_INTERNATIONAL
    return 0;
#endif
}

void updateApproachWarning(void)
{
    MissionPhaseState *b = missionPhaseState;
    ObjectViewState *q;
    SharedHudState *c;
    ParticlePools *r;
    void *s2;
    char *e;
    VECTOR v;
    s32 d;
    s32 m;

    sharedHudState.timerFrames = b->timerFrames;
    q = &objectViewState;
    c = &sharedHudState;
    c->timerMode = b->timerMode;
    q->warningFlags &= ~2;
    if (!(~stageScene->sceneState & 4)) {
        if (*(s32 *)&stageScene->sceneTicks == 0)
            initApproachSound((u8 *)&approachWarningVoice, 3, 3, 0x400, 0x10);
        r = particlePools;
        if (r->projectileTargetMaskLo & 1) {
            s2 = (void *)&r->weaponProjectiles[r->slots[0]].positionX;
            e = (char *)sceneObjectSlots[0];
            updateSoundDirection(&objectAudio, (s32 *)stageScene->activeCamera + 1, (VECTOR *)s2);
            updateApproachSound(&objectAudio, &approachWarningVoice);
            if (approachWarningVoice.voiceIndex != 0xFF) {
                restoreGameVoice(approachWarningVoice.voiceIndex);
                panGameVoiceByDirection(approachWarningVoice.voiceIndex, &objectAudio);
            }
            d = worldDistance(s2, e + 8);
            if (d < 0x2000) {
                getLocalPositionDelta(s2, e + 8, &v);
                if (v.vz >= 0) {
                    if (angleFromForward((int *)&v) < 0x600 || d < 0x800) {
                        q->warningFlags |= 2;
                        m = d >> 9;
                        if (m < 2)
                            m = 2;
                        if (sharedHudState.timerFrames % m == 0)
                            restartGameSample(0x2C);
                    }
                }
            }
        }
    }
}

s32 targetCycleScore(s32);

s32 cycleTarget(s32 arg0, s32 dir, s32 filter)
{
    int scores[64];
    int i;
    u8 current = arg0;
    int score;
    u8 priority;
    int lower, higher;
    int high, low;
    u8 prev, next, best, last;

    score = 0;
    lower = high = 0;
    higher = low = 0x800000;
    best = last = 0xFF;
    prev = next = 0xFF;
    priority = 0;
    if (current != 0xFF) {
        score = targetCycleScore(current);
        if (score >= 0x400000)
            priority = 1;
    }
    for (i = 2; i < 64; i++) {
        scores[i] = -1;
        if (i == current)
            continue;
        if (~sceneObjectSlots[i]->flags & 0x4000)
            continue;
        if (~objectSlotFlags[i] & 1)
            continue;
        if (~objectSlotFlags[i] & 0x8000)
            continue;
        if (sceneObjectSlots[i]->flags & 0x40)
            continue;
        if ((objectSlotFlags[i] & 0x40000) && (~objectSlotFlags[i] & 0x100))
            continue;
        if (filter == 1 && (sceneObjectSlots[i]->flags & 0x100))
            continue;
        if (~objectSlotState[i]->trackingFlags & 1)
            continue;
        scores[i] = targetCycleScore(i);
        if (!priority && scores[i] >= 0x400000) {
            current = 0xFF;
            priority = 1;
        }
    }
    for (i = 2; i < 64; i++) {
        if (scores[i] == -1)
            continue;
        if (priority == 1 && scores[i] < 0x400000)
            continue;
        if (high < scores[i]) {
            high = scores[i];
            best = i;
        }
        if (current == 0xFF)
            continue;
        if (scores[i] < low) {
            low = scores[i];
            last = i;
        }
        if (score < scores[i] && scores[i] < higher) {
            higher = scores[i];
            next = i;
        } else if (lower < scores[i] && scores[i] < score) {
            lower = scores[i];
            prev = i;
        }
    }
    if (current == 0xFF)
        prev = best;
    if (prev == 0xFF)
        prev = best;
    if (next == 0xFF)
        next = last;
    if (prev == 0xFF)
        prev = current;
    if (next == 0xFF)
        next = current;
    return dir ? next : prev;
}

s32 targetCycleScore(s32 index)
{
    ObjectSlotState *p = objectSlotState[index];

    if (!p)
        return index;
    if (p->trackingFlags & 1) {
        if (p->trackingFlags & 2)
            index += 0x400000;
        index += (0x8000u - p->playerDistance) << 6;
    } else {
        return index;
    }
    return index;
}

s32 targetMarkerSizeFromDepth(s32 arg0);

s32 projectTargetMarkers(void)
{
    MATRIX m;
    SVECTOR v;
    long p;
    long flag;
    s32 i;
    s32 d;
    s32 lim;
    Unk800BCE4C *e;
    ObjectSlotState *q;
    ObjectSlotState *q2;
    TargetMarkerSlot *w;
    u8 *script;

    SetRotMatrix(&stageScene->viewMatrix);
    m.t[0] = m.t[1] = m.t[2] = 0;
    SetTransMatrix(&m);
    for (i = 2; i < 0x40; i++) {
        e = sceneObjectSlots[i];
        q = objectSlotState[i];
        w = targetMarkerSlots[i];
        if (~e->flags & 0x4000)
            continue;
        if (q == 0)
            continue;
        if (w == 0)
            continue;
        q->projectionFlags = 0;
        d = (e->position.vx - stageScene->activeCamera->positionX) >> 12;
        if (d < -0x8000 || d > 0x7FFF)
            continue;
        v.vx = d;
        d = (e->position.vy - stageScene->activeCamera->positionY) >> 12;
        if (d < -0x8000 || d > 0x7FFF)
            continue;
        v.vy = d;
        d = (e->position.vz - stageScene->activeCamera->positionZ) >> 12;
        if (d < -0x8000 || d > 0x7FFF)
            continue;
        v.vz = d;
        q->projectionFlags |= 0x10000;
        w->markerSize = targetMarkerSizeFromDepth(RotTransPers(&v, (int *)&w->projectedX, &p, &flag));
        if (flag < 0)
            continue;
        q->projectionFlags |= 0x40000;
        if ((u16)w->projectedX > 0x140)
            continue;
        if (w->projectedY > RENDER_HEIGHT)
            continue;
        if (w->projectedY < 0)
            continue;
        q->projectionFlags |= 0x20000;
    }
    for (i = 2; i < 0x40; i++) {
        q2 = objectSlotState[i];
        if (~sceneObjectSlots[i]->flags & 0x4000)
            continue;
        if ((q2->projectionFlags & 0x20000) && (stageScene->sceneState & 4)) {
            if (~gameDisplayState->flags & 0x20000000)
                q2->onScreenTicks++;
            lim = 0x5A;
            if (CURRENT_MISSION == 6)
                lim = 0;
            if ((~objectSlotFlags[i] & 0x1000000) && q2->onScreenTicks >= lim) {
                objectSlotFlags[i] |= 0x1000000;
                if (i < 0x20) {
                    script = (u8 *)primaryObjectBindings[i].onScreenScript;
                } else {
                    s32 k = i - 0x20;

                    script = (u8 *)secondaryObjectBindings[k].onScreenScript;
                }
                if (script != 0)
                    runMissionScript(script);
            }
            if (stageScene->sceneArgument > 0) {
                if ((~objectSlotFlags[i] & 0x2000000) && q2->onScreenTicks >= lim) {
                    objectSlotFlags[i] |= 0x2000000;
                    if (i < 0x20) {
                        script = (u8 *)primaryObjectBindings[i].positiveArgOnScreenScript;
                    } else {
                        s32 k = i - 0x20;

                        script = (u8 *)secondaryObjectBindings[k].positiveArgOnScreenScript;
                    }
                    if (script != 0)
                        runMissionScript(script);
                }
            }
        } else {
            q2->onScreenTicks = 0;
        }
    }
    return 0;
}

s32 targetMarkerSizeFromDepth(s32 arg0)
{
    s32 v;

    if (arg0 > 0x1000)
        return 2;
    arg0 = 0x1000 - arg0;
    arg0 = arg0 * arg0 >> 12;
    v = arg0 * 3 >> 9;
    if (v < 2)
        v = 2;
    if (v >= 0x19)
        v = 0x18;
    return v;
}

void setHudDigitSprite(s32 arg0, s32 arg1, s32 arg2, s32 arg3, SPRT *arg4, s32 arg5)
{
    Unk800B1074 *t;
    s32 ten;

    if (arg3 == 0) {
        t = digitStrip0;
    } else if (arg3 == 1) {
        t = digitStrip1;
    } else {
        t = digitStrip2;
    }
    if (arg5 == 0) {
        arg4->r0 = 0;
        arg4->g0 = 0x83;
        arg4->b0 = 0;
    } else if (arg5 == 1) {
        arg4->r0 = 0x83;
        arg4->g0 = 0;
        arg4->b0 = 0;
    } else if (arg5 == 2) {
        arg4->r0 = 0x83;
        arg4->g0 = 0x83;
        arg4->b0 = 0;
    } else if (arg5 == 3) {
        arg4->r0 = 0x83;
        arg4->g0 = 0x83;
        arg4->b0 = 0x83;
    }
    ten = 10;
    if (arg0 == ten) {
        arg4->y0 = arg2 + 3;
        arg4->w = 4;
        arg4->x0 = arg1;
        arg4->h = 3;
        arg4->u0 = 0;
        arg4->v0 = 0;
    } else if (arg0 == 11) {
        arg4->y0 = arg2 + 2;
        arg4->w = 6;
        arg4->h = 2;
        arg4->x0 = arg1;
        arg4->u0 = 0x2C;
        arg4->v0 = ten;
    } else if (arg0 == -1) {
        arg4->w = 4;
        arg4->x0 = arg1;
        arg4->y0 = arg2;
        arg4->h = 6;
        arg4->u0 = 0x28;
        arg4->v0 = 6;
    } else {
        arg4->x0 = arg1;
        arg4->y0 = arg2;
        arg4->w = t->digitWidth;
        arg4->h = t->digitHeight;
        arg4->u0 = t->baseU + arg0 * t->digitWidth;
        arg4->v0 = t->baseV;
    }
}

u8 radarMapX[8] = { 96, 112, 208, 96, 208, 96, 208, 0 };
#ifdef REGION_EUR
u8 radarMapY[8] = { 80, 64, 80, 64, 64, 176, 176, 0 };
#else
u8 radarMapY[8] = { 72, 56, 72, 56, 56, 168, 168, 0 };
#endif
u8 radarMapW[8] = { 16, 96, 16, 16, 16, 16, 16, 0 };
u8 radarMapH[8] = { 96, 128, 96, 16, 16, 16, 16, 0 };
u8 radarCornerX[4] = { 96, 208, 96, 208 };
#ifdef REGION_EUR
u8 radarCornerY[4] = { 64, 64, 176, 176 };
#else
u8 radarCornerY[4] = { 56, 56, 168, 168 };
#endif
u16 radarLabelX[4] = { 154, 226, 82, 154 };
#ifdef REGION_EUR
u16 radarLabelY[4] = { 55, 124, 124, 194 };
#else
u16 radarLabelY[4] = { 47, 116, 116, 186 };
#endif
u8 radarLabelU[4] = { 124, 136, 148, 160 };
u16 radarWingAngles[2] = { 0xfd00, 0x300 };
u8 radarWingShifts[4] = { 10, 10, 0, 0 };

#define PKT ((RadarDrawPage *)radarPacketBase)

void initSmallRadarPackets(void);

#define setXY2(p, _x0, _y0, _x1, _y1) \
    ((p)->x0 = (_x0), (p)->y0 = (_y0), (p)->x1 = (_x1), (p)->y1 = (_y1))
#define setXY3(p, _x0, _y0, _x1, _y1, _x2, _y2) \
    ((p)->x0 = (_x0), (p)->y0 = (_y0), (p)->x1 = (_x1), (p)->y1 = (_y1), (p)->x2 = (_x2), (p)->y2 = (_y2))
#define setRGB0(p, _r0, _g0, _b0) ((p)->r0 = (_r0), (p)->g0 = (_g0), (p)->b0 = (_b0))

typedef struct { int buf[2]; int blipSpriteCount, mapMarkerTileCount, smallLineCount, smallPolylineCount, specialPointFlags; } Unk800BCFA8_0;
void initRadarPackets(void)
{
    RECT r;
    s32 j;
    s32 i;
    SPRT *s;
    TILE *t;
    LINE_F2 *l2;
    LINE_F3 *l3;
    POLY_FT4 *p;
    POLY_F4 *f4;

    radarPacketLists = allocResidentBytes(0x1C);
    for (j = 0; j < 2; j++) {
        ((Unk800BCFA8_0 *)radarPacketLists)->buf[j] = radarPacketBase = (int)allocResidentBytes(0x1080);
        s = PKT->blipSprites;
        for (i = 0; i < 0x40; i++) {
            setSprt(s);
            s->clut = 0x7F98;
            setSemiTrans(s, 1);
            s++;
        }
        t = PKT->mapMarkerTiles;
        for (i = 0; i < 0x40; i++) {
            setTile(t);
            setSemiTrans(t, 1);
            t++;
        }
        l2 = PKT->smallLines;
        for (i = 0; i < 8; i++) {
            setLineF2(l2);
            setRGB0(l2, 0, 0x80, 0);
            setSemiTrans(l2, 1);
            l2++;
        }
        l3 = PKT->smallPolylines;
        for (i = 0; i < 8; i++) {
            setLineF3(l3);
            setRGB0(l3, 0, 0x80, 0);
            setSemiTrans(l3, 1);
            l3++;
        }
        r.x = 0xC;
        r.y = PANEL_TOP_Y;
        r.w = 0x40;
        r.h = 0x40;
        if (j == 1)
            r.y = 0x100 + PANEL_TOP_Y;
        SetDrawArea(&PKT->smallDrawAreas[0], &r);
        r.x = 0;
        r.y = 0;
        r.w = 0x140;
        r.h = RENDER_HEIGHT;
        if (j == 1)
            r.y += 0x100;
        SetDrawArea(&PKT->smallDrawAreas[1], &r);
        l2 = PKT->specialPointWingLines;
        for (i = 0; i < 2; i++) {
            setLineF2(l2);
            setSemiTrans(l2, 1);
            l2++;
        }
        for (i = 0; i < 3; i++) {
            setPolyF3(&PKT->specialPointTriangles[i]);
            setSemiTrans(&PKT->specialPointTriangles[i], 1);
        }
        p = PKT->mapQuads;
        for (i = 0; i < 7; i++) {
            setPolyFT4(p);
            setSemiTrans(p, 1);
            setRGB0(p, 0x83, 0x83, 0x83);
            p->tpage = 5;
            p->clut = 0x5714;
            setXYWH(p, radarMapX[i], radarMapY[i], radarMapW[i], radarMapH[i]);
            p++;
        }
        p = PKT->mapCornerQuads;
        t = PKT->mapCornerTiles;
        for (i = 0; i < 4; i++) {
            setPolyFT4(p);
            setSemiTrans(p, 1);
            setRGB0(p, 0x83, 0x83, 0x83);
            p->tpage = 0x36;
            p->clut = 0x7F99;
            setXYWH(p, radarCornerX[i], radarCornerY[i], 0x10, 0x10);
            setTile(t);
            setSemiTrans(t, 1);
            setRGB0(t, 0, 0, 0);
            t->x0 = radarCornerX[i];
            t->y0 = radarCornerY[i];
            t->w = 0x10;
            t->h = 0x10;
            p++;
            t++;
        }
        setUV4(&PKT->mapCornerQuads[0], 0x70, 0x37, 0x80, 0x37, 0x70, 0x47, 0x80, 0x47);
        setUV4(&PKT->mapCornerQuads[1], 0x7F, 0x37, 0x6F, 0x37, 0x7F, 0x47, 0x6F, 0x47);
        setUV4(&PKT->mapCornerQuads[2], 0x70, 0x46, 0x80, 0x46, 0x70, 0x36, 0x80, 0x36);
        setUV4(&PKT->mapCornerQuads[3], 0x7F, 0x46, 0x6F, 0x46, 0x7F, 0x36, 0x6F, 0x36);
        l3 = PKT->mapBracketLines;
        for (i = 0; i < 4; i++) {
            setLineF3(l3);
            setSemiTrans(l3, 1);
            setRGB0(l3, 0, 0xFF, 0);
            l3++;
        }
        setXY3(&PKT->mapBracketLines[0], 0x88, RENDER_CENTER_Y - 32, 0x80, RENDER_CENTER_Y - 32, 0x80, RENDER_CENTER_Y - 24);
        setXY3(&PKT->mapBracketLines[1], 0xB8, RENDER_CENTER_Y - 32, 0xC0, RENDER_CENTER_Y - 32, 0xC0, RENDER_CENTER_Y - 24);
        setXY3(&PKT->mapBracketLines[2], 0x88, RENDER_CENTER_Y + 32, 0x80, RENDER_CENTER_Y + 32, 0x80, RENDER_CENTER_Y + 24);
        setXY3(&PKT->mapBracketLines[3], 0xB8, RENDER_CENTER_Y + 32, 0xC0, RENDER_CENTER_Y + 32, 0xC0, RENDER_CENTER_Y + 24);
        l2 = PKT->mapTickLines;
        for (i = 0; i < 10; i++) {
            setLineF2(l2);
            setSemiTrans(l2, 1);
            setRGB0(l2, 0, 0xFF, 0);
            l2++;
        }
        setXY2(&PKT->mapTickLines[0], 0x9C, RENDER_CENTER_Y - 32, 0xA4, RENDER_CENTER_Y - 32);
        setXY2(&PKT->mapTickLines[1], 0x9C, RENDER_CENTER_Y, 0xA4, RENDER_CENTER_Y);
        setXY2(&PKT->mapTickLines[2], 0x9C, RENDER_CENTER_Y + 32, 0xA4, RENDER_CENTER_Y + 32);
        setXY2(&PKT->mapTickLines[3], 0x80, RENDER_CENTER_Y, 0x84, RENDER_CENTER_Y);
        setXY2(&PKT->mapTickLines[4], 0xBC, RENDER_CENTER_Y, 0xC0, RENDER_CENTER_Y);
        setXY2(&PKT->mapTickLines[5], 0x80, RENDER_CENTER_Y - 4, 0x80, RENDER_CENTER_Y + 4);
        setXY2(&PKT->mapTickLines[6], 0xA0, RENDER_CENTER_Y - 4, 0xA0, RENDER_CENTER_Y + 4);
        setXY2(&PKT->mapTickLines[7], 0xC0, RENDER_CENTER_Y - 4, 0xC0, RENDER_CENTER_Y + 4);
        setXY2(&PKT->mapTickLines[8], 0xA0, RENDER_CENTER_Y - 32, 0xA0, RENDER_CENTER_Y - 28);
        setXY2(&PKT->mapTickLines[9], 0xA0, RENDER_CENTER_Y + 32, 0xA0, RENDER_CENTER_Y + 28);
        f4 = PKT->mapHeadingQuads;
        for (i = 0; i < 2; i++) {
            setPolyF4(f4);
            setSemiTrans(f4, 1);
            setRGB0(f4, 0x10, 0x20, 0x10);
            f4++;
        }
        s = &PKT->mapPlayerSprite;
        setSprt(s);
        setSemiTrans(s, 1);
        setRGB0(s, 0x83, 0x83, 0x83);
        s->clut = 0x7F98;
        s->x0 = 0x9C;
        s->y0 = RENDER_CENTER_Y - 4;
        s->w = 8;
        s->h = 9;
        s = PKT->mapLabelSprites;
        for (i = 0; i < 4; i++) {
            setSprt(s);
            setSemiTrans(s, 1);
            setRGB0(s, 0, 0x83, 0);
            s->clut = 0x7F98;
            s->x0 = radarLabelX[i];
            s->y0 = radarLabelY[i];
            s->u0 = radarLabelU[i];
            s->v0 = 0x67;
            s->w = 0xC;
            s->h = 7;
            s++;
        }
        setlen(&PKT->mapTexturePages[0], 1);
        PKT->mapTexturePages[0].code[0] = 0xE1000205;
        setlen(&PKT->mapTexturePages[1], 1);
        PKT->mapTexturePages[1].code[0] = 0xE1000236;
        setlen(&PKT->mapTexturePages[2], 1);
        PKT->mapTexturePages[2].code[0] = 0xE1000236;
        setlen(&PKT->mapTexturePages[3], 1);
        PKT->mapTexturePages[3].code[0] = 0xE1000236;
        PKT->mapMaskModes[0].code[0] = 0xE6000000;
        PKT->mapMaskModes[0].code[1] = 0;
        PKT->mapMaskModes[1].code[0] = 0xE6000002;
        PKT->mapMaskModes[1].code[1] = 0;
        PKT->mapMaskModes[2].code[0] = 0xE6000000;
        PKT->mapMaskModes[2].code[1] = 0;
    }
    initSmallRadarPackets();
}

void initSmallRadarPackets(void)
{
    s32 j;
    s32 i;
    s32 k;
    POLY_FT4 *p;
    RadarDrawPage *b;
    int *r;
    SPRT *s;
    TILE *t;

    for (j = 0; j < 2; j++) {
        r = radarPacketLists + j;
        radarPacketBase = *r;
        p = &PKT->smallMapQuad;
        setPolyFT4(p);
        setSemiTrans(p, 1);
        p->r0 = 0x63;
            p->g0 = 0x63;
            p->b0 = 0x63;
        p->tpage = 5;
        p->clut = 0x5714;
        for (i = 0; i < 8; i++) {
            k = i & 3;
            p = &PKT->smallQuadrants[i];
            setPolyFT4(p);
            setSemiTrans(p, 1);
            p->tpage = 0x36;
            p->r0 = 0x80;
            p->g0 = 0x80;
            p->b0 = 0x80;
            p->clut = 0x7F99;
            p->x0 = hudQuadOrigins[k][0];
            p->y0 = hudQuadOrigins[k][1];
            p->x1 = hudQuadOrigins[k][0] + 0x20;
            p->y1 = hudQuadOrigins[k][1];
            p->x2 = hudQuadOrigins[k][0];
            p->y2 = hudQuadOrigins[k][1] + 0x20;
            p->x3 = hudQuadOrigins[k][0] + 0x20;
            p->y3 = hudQuadOrigins[k][1] + 0x20;
            p->u0 = hudQuadU[k][0];
            p->v0 = hudQuadV[k][0];
            p->u1 = hudQuadU[k][1];
            p->v1 = hudQuadV[k][1];
            p->u2 = hudQuadU[k][2];
            p->v2 = hudQuadV[k][2];
            p->u3 = hudQuadU[k][3];
            p->v3 = hudQuadV[k][3];
        }
        b = PKT;
        for (i = 0; i < 3; i++) {
            setaddr(&b->smallQuadrants[i], &b->smallQuadrants[i + 1]);
            setaddr(&b->smallQuadrants[i + 4], &b->smallQuadrants[i + 5]);
        }
        s = &PKT->smallOverlaySprites[0];
        s->clut = 0x7F18;
        s->v0 = 0x37;
        s->w = 0x50;
        s->h = 0x49;
        setSprt(s);
        s->u0 = 0;
        s->x0 = 6;
        setSemiTrans(s, 1);
        s->y0 = PANEL_TOP_Y - 2;
        s = &PKT->smallOverlaySprites[1];
        s->clut = 0x7F98;
        setSprt(s);
        s->v0 = 0x2D;
        s->u0 = 0;
        s->h = 0xA;
        s->x0 = 0xA;
        setSemiTrans(s, 1);
        s->w = 0xC;
        s->y0 = PANEL_TOP_Y - 2;
        setlen(&PKT->smallTexturePages[0], 1);
        PKT->smallTexturePages[0].code[0] = 0xE1000236;
        setlen(&PKT->smallTexturePages[1], 1);
        PKT->smallTexturePages[1].code[0] = 0xE1000236;
        for (i = 0; i < 2; i++) {
            t = &PKT->smallBlackTiles[i];
            setTile(t);
            setSemiTrans(t, 1);
            t->r0 = 0;
            t->g0 = 0;
            t->b0 = 0;
            t->x0 = hudQuadOrigins[0][0];
            t->y0 = hudQuadOrigins[0][1];
            t->w = 0x40;
            t->h = 0x40;
        }
        PKT->smallMaskModes[0].code[0] = 0xE6000000;
        PKT->smallMaskModes[0].code[1] = 0;
        PKT->smallMaskModes[1].code[0] = 0xE6000002;
        PKT->smallMaskModes[1].code[1] = 0;
        PKT->smallMaskModes[2].code[0] = 0xE6000000;
        PKT->smallMaskModes[2].code[1] = 0;
        PKT->smallMaskModes[3].code[0] = 0xE6000002;
        PKT->smallMaskModes[3].code[1] = 0;
        PKT->smallMaskModes[4].code[0] = 0xE6000000;
        PKT->smallMaskModes[4].code[1] = 0;
    }
}

void drawRadarHud(Unk80063E4C *arg0)
{
    beginRadarPackets();
    prepareRadarView(arg0);
    updateRadarDistances();
    updateRadarRange();
    prepareSmallRadarOverlay();
#ifdef REGION_INTERNATIONAL
    mapRadarQuad();
#else
    mapRadarQuad(arg0);
#endif
    projectRadarBlips();
    drawSmallRadarBlips();
    linkRadarPackets();
#ifdef REGION_INTERNATIONAL
    if (gameDisplayState->radarMapDisabled == 0 && (gameDisplayState->input.held & 0x8000)) {
#else
    if (gameDisplayState->f95A == 0 && (gameDisplayState->input.held & 0x8000)) {
#endif
        drawRadarMap();
        linkRadarMapPackets();
    }
}

void beginRadarPackets(void)
{
    int *p = radarPacketLists;
    GameDisplayState *q = gameDisplayState;
    int *r;
    int t;

    p[5] = 0;
    p[4] = 0;
    p[3] = 0;
    p[2] = 0;
    p[6] = 0;
    t = q->displayBufferIndex;
    r = p + t;
    radarPacketBase = *r;
}

#define HUD ((Unk800BCFA8_0 *)radarPacketLists)

/* Links a draw-mode packet (two words long) in front of an ordering-table entry. */
#define ADD_MODE(ot, p) (*(u_long *)(p) = *(ot) | 0x02000000, *(ot) = (u_long)(p) << 8 >> 8)

void linkRadarPackets(void)
{
    u_long *ot = (u_long *)stageScene->activeOrderingTable;
    LINE_F3 *l;
    s32 i;

    if (HUD->specialPointFlags & 2) {
        for (i = 0; i < 3; i++) {
            addPrim(ot, &PKT->specialPointTriangles[i]);
        }
    }
    for (i = 0; i < HUD->smallLineCount; i++) {
        addPrim(ot, &PKT->smallLines[i]);
    }
    addPrim(ot, &PKT->smallOverlaySprites[0]);
    addPrim(ot, &PKT->smallOverlaySprites[1]);
    addPrim(ot, &PKT->smallDrawAreas[1]);
    ADD_MODE(ot, &PKT->smallMaskModes[4]);
    if (HUD->specialPointFlags & 1) {
        for (i = 0; i < 2; i++) {
            addPrim(ot, &PKT->specialPointWingLines[i]);
        }
    }
    for (i = 0, l = PKT->smallPolylines; i < HUD->smallPolylineCount; i++, l++) {
        addPrim(ot, l);
    }
    for (i = 0; i < HUD->blipSpriteCount; i++) {
        addPrim(ot, &PKT->blipSprites[i]);
    }
    ADD_MODE(ot, &PKT->smallMaskModes[3]);
    addPrims(ot, &PKT->smallQuadrants[4], &PKT->smallQuadrants[7]);
    addPrim(ot, &PKT->smallBlackTiles[1]);
    ADD_MODE(ot, &PKT->smallMaskModes[2]);
    addPrim(ot, &PKT->smallTexturePages[0]);
    addPrim(ot, &PKT->smallMapQuad);
    ADD_MODE(ot, &PKT->smallMaskModes[1]);
    addPrims(ot, &PKT->smallQuadrants[0], &PKT->smallQuadrants[3]);
    addPrim(ot, &PKT->smallBlackTiles[0]);
    ADD_MODE(ot, &PKT->smallMaskModes[0]);
    addPrim(ot, &PKT->smallDrawAreas[0]);
    addPrim(ot, &PKT->smallTexturePages[1]);
}

void linkRadarMapPackets(void)
{
    u_long *ot = (u_long *)stageScene->activeOrderingTable;
    s32 i;

    if (stageScene->sceneTicks & 8) {
        addPrim(ot, &PKT->mapPlayerSprite);
    }
    addPrim(ot, &PKT->mapTexturePages[3]);
    for (i = 0; i < HUD->mapMarkerTileCount; i++) {
        addPrim(ot, &PKT->mapMarkerTiles[i]);
    }
    addPrim(ot, &PKT->mapTexturePages[2]);
    for (i = 0; i < 2; i++) {
        addPrim(ot, &PKT->mapHeadingQuads[i]);
    }
    for (i = 0; i < 4; i++) {
        addPrim(ot, &PKT->mapLabelSprites[i]);
    }
    addPrim(ot, &PKT->mapTexturePages[1]);
    for (i = 0; i < 10; i++) {
        addPrim(ot, &PKT->mapTickLines[i]);
    }
    for (i = 0; i < 4; i++) {
        addPrim(ot, &PKT->mapBracketLines[i]);
    }
    for (i = 0; i < 3; i++) {
        addPrim(ot, &PKT->mapQuads[i]);
    }
    ADD_MODE(ot, &PKT->mapMaskModes[2]);
    for (i = 3; i < 7; i++) {
        addPrim(ot, &PKT->mapQuads[i]);
    }
    ADD_MODE(ot, &PKT->mapMaskModes[1]);
    for (i = 0; i < 4; i++) {
        addPrim(ot, &PKT->mapCornerQuads[i]);
    }
    for (i = 0; i < 4; i++) {
        addPrim(ot, &PKT->mapCornerTiles[i]);
    }
    ADD_MODE(ot, &PKT->mapMaskModes[0]);
}

void prepareRadarView(Unk80063E4C *arg0)
{
    RadarTransform *out;
    s32 *p;
    u16 *q;

    p = (s32 *)arg0->position;
    out = (RadarTransform *)0x1F800100;
    out->worldX = p[0] >> 12;

    p = (s32 *)arg0->position;
    out->worldZ = p[2] >> 12;

    q = (u16 *)arg0->angles;
    out->sinHeading = ((s16)angleSinTable[q[1] & 0x3FFF]) >> 2;

    q = (u16 *)arg0->angles;
    out->cosHeading = ((s16)angleSinTable[(q[1] & 0x3FFF) + 0x1000]) >> 2;

    q = (u16 *)arg0->angles;
    out->heading = *(s16 *)(q + 1);
    radarTransform = out;
}

void updateRadarDistances(void)
{
    s32 i = 2;
    s32 dx;
    s32 dz;
    s32 m = -1; /* FAKE(var): -1 held in a saved register for the whole loop; the store is written twice to the same end */
    Unk800BCE4C *e;
    RadarBlip *p;

    for (; i < 0x40; i++) {
        p = &radarBlips[i];
        e = sceneObjectSlots[i];
        if (!(objectSlotFlags[i] & 0x2000)) {
            p->dist = m;
        } else if (e->flags & 0x40) {
            p->dist = m;
        } else {
            dx = (e->position.vx >> 12) - radarTransform->worldX;
            dz = radarTransform->worldZ - (e->position.vz >> 12);
            if (((dx < 0) ? -dx : dx) < 0x4000 && ((dz < 0) ? -dz : dz) < 0x4000) {
                p->dist = SquareRoot0(dx * dx + dz * dz);
            } else {
                dx >>= 4;
                dz >>= 4;
                p->dist = SquareRoot0(dx * dx + dz * dz) << 4;
            }
        }
    }
}

void updateRadarRange(void)
{
    s32 id = sharedHudState.targetSlot;
    s32 dist = 0x40000;
    s32 i;
    s32 d;

    if (gameDisplayState->input.held & 0x8000) {
        if (id != 0xFF && (objectSlotFlags[id] & 0x100) && radarBlips[id].dist != -1) {
            dist = radarBlips[id].dist;
        } else {
            for (i = 2; i < 0x40; i++) {
                if (!(~objectSlotFlags[i] & 0x100) && radarBlips[i].dist != -1 && radarBlips[i].dist < dist)
                    dist = radarBlips[i].dist;
            }
        }
        dist += dist >> 2;
    } else {
        if (id != 0xFF) {
            if (radarBlips[id].dist != -1)
                dist = radarBlips[id].dist;
        } else {
            for (i = 2; i < 0x20; i++) {
                if (radarBlips[i].dist != -1 && radarBlips[i].dist < dist)
                    dist = radarBlips[i].dist;
            }
        }
        if (dist < 0x3000)
            dist = 0x4000;
        else if (dist < 0x6000)
            dist = 0x8000;
        else
            dist = 0x10000;
    }
    d = sharedHudState.radarRange;
    dist = (d + dist) >> 1;
    if (dist & 1) {
        if (d < dist)
            dist++;
        else
            dist--;
    }
    if (dist < 0x2000)
        dist = 0x2000;
    if (dist > 0x40000)
        dist = 0x40000;
    sharedHudState.radarRange = dist;
}

void prepareSmallRadarOverlay(void)
{
    RadarDrawPage *base = PKT;
    LINE_F2 *q = &base->smallLines[radarPacketLists[4]];
    SharedHudState *p = &sharedHudState;
    SPRT *r;
    s32 v;

    q->r0 = p->brightRed >> 1;
    q->g0 = p->brightGreen >> 1;
    q->b0 = p->brightBlue >> 1;
    q->x0 = 0;
    q->y0 = RADAR_CENTER_Y - 1;
    q->x1 = 5;
    q->y1 = RADAR_CENTER_Y - 1;
    radarPacketLists[4]++;
    q++;
    q->r0 = p->brightRed >> 1;
    q->g0 = p->brightGreen >> 1;
    q->b0 = p->brightBlue >> 1;
    q->x0 = 0x56;
    q->y0 = PANEL_TOP_Y;
    q->x1 = 0x140;
    q->y1 = PANEL_TOP_Y;
    radarPacketLists[4]++;
    r = &PKT->smallOverlaySprites[0];
    r->r0 = p->dimRed;
    r->g0 = p->dimGreen;
    r->b0 = p->dimBlue;
    r = &PKT->smallOverlaySprites[1];
    r->r0 = p->dimRed >> 1;
    r->g0 = p->dimGreen >> 1;
    r->b0 = p->dimBlue >> 1;
    v = p->radarRange;
    if (v < 0x4001) {
        r->u0 = 0x18;
    } else if (v <= 0x8000) {
        /* FAKE(asm): keep the 0xC load out of the branch delay slot on PSX. */
        __asm__ volatile("" : : : "memory");
        r->u0 = 0xC;
    } else {
        r->u0 = 0;
    }
}

void mapRadarQuad(
#ifdef REGION_INTERNATIONAL
    void
#else
    Unk80063E4C *arg0
#endif
)
{
    s32 range = sharedHudState.radarRange;
    s32 left, right, top, bottom;
    s32 x0, y0, x1, y1, x2, y2, x3, y3;
    POLY_FT4 *p;

    left = ((radarTransform->worldX - range) >> 12) << 12;
    right = (((radarTransform->worldX + range) >> 12) << 12) + 0x1000;
    top = (((radarTransform->worldZ + range) >> 12) << 12) + 0x1000;
    bottom = ((radarTransform->worldZ - range) >> 12) << 12;
    if (left > 0x3FFFF) left = 0x3FFFF;
    if (left < -0x40000) left = -0x40000;
    if (right > 0x3FFFF) right = 0x3FFFF;
    if (right < -0x40000) right = -0x40000;
    if (top > 0x40000) top = 0x40000;
    if (top <= -0x40000) top = -0x3FFFF;
    if (bottom > 0x40000) bottom = 0x40000;
    if (bottom <= -0x40000) bottom = -0x3FFFF;

    left -= radarTransform->worldX;
    right -= radarTransform->worldX;
    top = radarTransform->worldZ - top;
    bottom = radarTransform->worldZ - bottom;
    x0 = (((left * radarTransform->cosHeading + top * radarTransform->sinHeading) >> 12) << 5) / range;
    y0 = (((-left * radarTransform->sinHeading + top * radarTransform->cosHeading) >> 12) << 5) / range;
    x1 = (((right * radarTransform->cosHeading + top * radarTransform->sinHeading) >> 12) << 5) / range;
    y1 = (((-right * radarTransform->sinHeading + top * radarTransform->cosHeading) >> 12) << 5) / range;
    x2 = (((left * radarTransform->cosHeading + bottom * radarTransform->sinHeading) >> 12) << 5) / range;
    y2 = (((-left * radarTransform->sinHeading + bottom * radarTransform->cosHeading) >> 12) << 5) / range;
    x3 = (((right * radarTransform->cosHeading + bottom * radarTransform->sinHeading) >> 12) << 5) / range;
    y3 = (((-right * radarTransform->sinHeading + bottom * radarTransform->cosHeading) >> 12) << 5) / range;

    p = &PKT->smallMapQuad;
    p->x0 = x0 + 44;
    p->y0 = y0 + RADAR_CENTER_Y;
    p->x1 = x1 + 44;
    p->y1 = y1 + RADAR_CENTER_Y;
    p->x2 = x2 + 44;
    p->y2 = y2 + RADAR_CENTER_Y;
    p->x3 = x3 + 44;
    p->y3 = y3 + RADAR_CENTER_Y;
    p->u0 = p->u2 = ((left + radarTransform->worldX) >> 12) + 64;
    p->u1 = p->u3 = ((right + radarTransform->worldX) >> 12) + 64;
    p->v0 = p->v1 = ((top - radarTransform->worldZ) >> 12) + 64;
    p->v2 = p->v3 = ((bottom - radarTransform->worldZ) >> 12) + 64;
}

void projectRadarBlips(void)
{
    projectObjectRadarBlips();
    if (sharedHudState.radarRange <= 0x8000)
        projectWeaponRadarBlips();
}

void projectObjectRadarBlips(void)
{
    s32 i;
    s32 range = sharedHudState.radarRange;
    Unk800BCE4C *self = sceneObjectSlots[0];
    s32 wide = range > 0x7FFF;

    for (i = 2; i < 0x40; i++) {
        RadarBlip *p = &radarBlips[i];
        Unk800BCE4C *e = sceneObjectSlots[i];
        s32 dx, dz;
        s32 x, y;
        s32 d;

        p->flags &= 0xF0;
        if (~e->flags & 0x4000) {
            continue;
        }
        if (~objectSlotFlags[i] & 1) {
            continue;
        }
        if (!(objectSlotFlags[i] & 0x2000)) {
            continue;
        }
        if (range < p->dist) {
            continue;
        }
        dx = (e->position.vx >> 12) - radarTransform->worldX;
        dz = radarTransform->worldZ - (e->position.vz >> 12);
        x = (((dx * radarTransform->cosHeading + dz * radarTransform->sinHeading) >> 12) << 5) / range;
        y = (((-dx * radarTransform->sinHeading + dz * radarTransform->cosHeading) >> 12) << 5) / range;
        if ((u32)(x + 0x1F) < 0x3F) {
            if ((u32)(y + 0x1F) < 0x3F) {
                u8 f;

                /* FAKE(var): dx and dz are reused for the screen position */
                dx = x + 0x2C;
                dz = y + RADAR_CENTER_Y;
                p->x = dx;
                p->y = dz;
                f = p->flags;
                p->flags = f | 1;
                if (wide) {
                    p->flags = f | 9;
                }
                if (sharedHudState.targetSlot == i) {
                    p->flags |= 4;
                }
                d = (-e->position.vy + self->position.vy) >> 12; /* FAKE(expr): the other height is read first */
                if (d > 0x1000) {
                    p->level = 2;
                } else if (d < -0x1000) {
                    p->level = 0;
                } else {
                    p->level = 1;
                }
                p->heading = ((e->rotation.vy - self->rotation.vy + 0x200) & 0x3FFF) >> 10;
                if (p->flags & 0x10) {
                    ObjectSlotState *o = objectSlotState[i];

                    if (o != 0) {
                        s32 v;

                        if (!(o->trackingFlags & 2) && !(o->projectionFlags & 0x20000)) {
                            v = 0x83 - ((o->playerDistance - 0x8000) >> 6);
                            if (v > 0x83) {
                                v = 0x83;
                            }
                            if (v < 0x13) {
                                v = 0x13;
                            }
                        } else {
                            v = 0x83;
                        }
                        p->lock = v;
                    }
                }
            }
        }
    }
}

void projectWeaponRadarBlips(void)
{
    s32 range = sharedHudState.radarRange;
    s32 i = 0;
    u32 dx;
    ParticlePools *objects;
    u32 flags;
    u32 bit;
    u32 dz;
    s32 x;
    s32 y;
    Unk800BD080_C8 *e;
    RadarBlip *q;

    for (; i < 0x20; i++) {
        q = &particleRadarBlips[i];
        q->flags = 0;
        objects = particlePools;
        flags = ~objects->weaponProjectileMask;
        bit = 1u << i;
        if ((flags & bit) == 0) {
            u32 rotatedX, rotatedZ;

            /* FAKE(asm): keep the inactive path's branch delay slot empty. */
            __asm__ volatile("" : : : "memory");
            e = &objects->weaponProjectiles[i];
            dx = (u32)(e->positionX >> 12) - radarTransform->worldX;
            dz = (u32)radarTransform->worldZ - (e->positionZ >> 12);
            /* Keep the low word of each dot product before the signed shift. */
            rotatedX = dx * radarTransform->cosHeading + dz * radarTransform->sinHeading;
            x = (s32)((u32)((s32)rotatedX >> 12) << 5) / range;
            rotatedZ = -dx * radarTransform->sinHeading + dz * radarTransform->cosHeading;
            y = (s32)((u32)((s32)rotatedZ >> 12) << 5) / range;
            if ((u32)(x + 0x1F) < 0x3F && (u32)(y + 0x1F) < 0x3F) {
                dx = x + 0x2C;
                dz = y + RADAR_CENTER_Y;
                q->x = dx;
                q->y = dz;
                q->style = 2;
                q->color = 0;
                q->flags = q->flags | 1;
            }
        }
    }
}

/* Mission slots 0x12 and 0x25 copy this position when sceneArgument is 1. */
const RadarPoint specialRadarPoint = { -0x4C00000, -0x600000, -0x5B00000, {0} };

s32 emitRadarBlip(RadarBlip *blip);
s32 drawSpecialRadarPoint(RadarPoint *pose);

void drawSmallRadarBlips(void)
{
    s32 i;
    RadarPoint tbl;

    for (i = 2; i < 0x40; i++) {
        if (!(~objectSlotFlags[i] & 0x2000) && radarBlips[i].color == 0)
            emitRadarBlip(&radarBlips[i]);
    }
    for (i = 2; i < 0x40; i++) {
        if (!(~objectSlotFlags[i] & 0x2000) && radarBlips[i].color != 0)
            emitRadarBlip(&radarBlips[i]);
    }
    if (sharedHudState.radarRange <= 0x8000) {
        for (i = 0; i < 0x20; i++)
            emitRadarBlip(&particleRadarBlips[i]);
    }
    if ((CURRENT_MISSION == 0x12 || CURRENT_MISSION == 0x25) && stageScene->sceneArgument == 1) {
        /* FAKE(asm): keep address setup for the copy after the scene check. */
        __asm__ volatile("" : : : "memory");
        tbl = specialRadarPoint;
        drawSpecialRadarPoint(&tbl);
    }
}

s32 emitRadarBlip(RadarBlip *blip)
{
    SPRT *o;
    u32 brightness;
    s16 size;

    if (~blip->flags & 1)
        return 0;
    o = &PKT->blipSprites[radarPacketLists[2]];
    o->clut = 0x7F98;
    if (blip->flags & 8) {
        o->u0 = 0x62;
        o->v0 = 6;
        if (blip->color == 1) {
            o->w = 3;
            o->h = 3;
        } else {
            o->w = 2;
            o->h = 2;
        }
    } else if (blip->style == 0) {
        if (blip->level == 0) {
            o->u0 = blip->heading * 4 + 0x3E;
            o->v0 = 0x33;
            o->w = 4;
            o->h = 4;
        } else if (blip->level == 1) {
            o->u0 = blip->heading * 6;
            o->v0 = 0xB;
            o->w = 6;
            o->h = 6;
        } else if (blip->level == 2) {
            o->u0 = blip->heading << 3;
            o->v0 = 0x11;
            o->w = 8;
            o->h = 8;
        }
    } else if (blip->style == 1) {
        size = blip->level + 2;
        o->u0 = 0x62;
        o->v0 = 6;
        o->w = size;
        o->h = size;
    } else if (blip->style == 2) {
        o->u0 = 0x62;
        o->v0 = 6;
        o->w = 1;
        o->h = 1;
    }
    brightness = 0x83;
    if (blip->flags & 0x10)
        brightness = blip->lock;
    if (blip->flags & 4) {
        if (stageScene->sceneTicks & 2)
            brightness >>= 3;
    }
    switch (blip->color) {
    case 0:
        o->r0 = brightness >> 1;
        o->g0 = brightness >> 1;
        o->b0 = brightness >> 1;
        break;
    case 1:
        o->r0 = brightness;
        o->g0 = 0;
        o->b0 = 0;
        break;
    case 2:
        o->r0 = 0;
        o->g0 = 0;
        o->b0 = brightness;
        break;
    case 3:
        o->r0 = brightness;
        o->g0 = brightness;
        o->b0 = 0;
        break;
    }
    o->x0 = blip->x - (o->w >> 1);
    o->y0 = blip->y - (o->h >> 1);
    radarPacketLists[2]++;
    return 0;
}

s32 drawSpecialRadarPoint(RadarPoint *pose)
{
    MATRIX m;
    SVECTOR v;
    DVECTOR xy;
    long p, flag;
    s32 dx, dz, x, y, distance, i, range;
    s32 a, b;
    s32 j;
    u16 angle;
    s32 size, cameraDistance;
    LINE_F2 *line;
    POLY_F3 *tri;

    dx = (pose->x >> 12) - radarTransform->worldX;
    dz = radarTransform->worldZ - (pose->z >> 12);
    if (abs(dx) < 0x4000 && abs(dz) < 0x4000) {
        a = dx * dx + dz * dz;
        distance = SquareRoot0(a);
    } else {
        a = dx >> 4;
        b = dz >> 4;
        a = a * a + b * b;
        distance = SquareRoot0(a) << 4;
    }
    range = sharedHudState.radarRange;
    if (range < distance)
        return 0;
    x = (dx * radarTransform->cosHeading + dz * radarTransform->sinHeading) >> 12;
    y = (-dx * radarTransform->sinHeading + dz * radarTransform->cosHeading) >> 12;
    dx = (x * 32) / range;
    dz = (y * 32) / range;
    if ((u32)(dx + 31) >= 63 || (u32)(dz + 31) >= 63)
        return 0;

    dx += 44;
    dz += RADAR_CENTER_Y;
    for (i = 0; i < 2; i++) {
        s32 sine, cosine;

        angle = (radarWingAngles[i] + ((u16)radarTransform->heading - pose->tail[3])) & 0x3FFF;
        sine = angleSinTable[angle] >> radarWingShifts[i];
        cosine = angleSinTable[angle + 0x1000] >> radarWingShifts[i];
        line = &PKT->specialPointWingLines[i];
        a = dx + sine;
        b = dz + cosine;
        setRGB0(line, 255, 0, 0);
        setXY2(line, dx, dz, a, b);
    }
    HUD->specialPointFlags = 1;

    cameraDistance = worldDistance(pose, &stageScene->activeCamera->positionX);
    if (cameraDistance > 0x7FFF)
        return 0;
    v.vx = (pose->x - stageScene->activeCamera->positionX) >> 12;
    v.vy = (pose->y - stageScene->activeCamera->positionY) >> 12;
    v.vz = (pose->z - stageScene->activeCamera->positionZ) >> 12;
    m.t[0] = m.t[1] = m.t[2] = 0;
    SetRotMatrix(&stageScene->viewMatrix);
    SetTransMatrix(&m);
    RotTransPers(&v, (int *)&xy, &p, &flag);
    if (flag < 0)
        return 0;

    size = (0x8000 - cameraDistance) >> 10;
    if (size > 8)
        size = 8;
    if (size < 2)
        size = 2;
    for (tri = PKT->specialPointTriangles, j = 0; j < 3; j++, tri++) {
        tri->r0 = (j + ((stageScene->sceneTicks >> 2) & 3)) << 6;
        tri->g0 = tri->r0 >> 1;
        tri->b0 = 0;
        tri->x0 = xy.vx;
        tri->y0 = xy.vy - (j * 2 + 1) * size;
        tri->x1 = xy.vx + size;
        tri->x2 = xy.vx - size;
        tri->y1 = tri->y2 = xy.vy - (j * 2 + 2) * size;
    }
    HUD->specialPointFlags |= 2;
    return 0;
}

int projectRadarPoint(void *st, short *out, unsigned short *in);

u8 radarMapU[8] = { 0, 8, 56, 0, 56, 0, 56, 0 };
u8 radarMapV[8] = { 8, 0, 8, 0, 0, 56, 56, 0 };
u8 radarMapWidth[8] = { 8, 48, 8, 8, 8, 8, 8, 0 };
u8 radarMapHeight[8] = { 48, 64, 48, 8, 8, 8, 8, 0 };

#define RADAR_SIN(a) ((s16)angleSinTable[(a) & 0x3FFF] >> 10)
#define RADAR_COS(a) ((s16)angleSinTable[((a) & 0x3FFF) + 0x1000] >> 10)

void drawRadarMap(void)
{
    s16 out[2];
    s16 in[2];
    Unk800BCE4C *o;
    TILE *t;
    s32 i;
    s32 x, z;
    s16 cx, cy;
    POLY_FT4 *q;
    POLY_F4 *f;
    s32 ang;
    s16 ox, oy;

    o = sceneObjectSlots[0];
    x = (o->position.vx >> 23) + 0x80;
    z = (-o->position.vz >> 23) + 0x80;
    if (x >= 0x100) {
        x = 0xFF;
    }
    if (x < 0) {
        x = 0;
    }
    if (z >= 0x100) {
        z = 0xFF;
    }
    if (z < 0) {
        z = 0;
    }
    if (x < 0x40) {
        in[0] = 0;
    } else if (x > 0xC0) {
        in[0] = 0x80;
    } else {
        in[0] = x - 0x40;
    }
    if (z < 0x40) {
        in[1] = 0;
    } else if (z > 0xC0) {
        in[1] = 0x80;
    } else {
        in[1] = z - 0x40;
    }
    ox = in[0] / 2;
    oy = in[1] / 2;
    for (i = 0, q = PKT->mapQuads; i < 7; i++, q++) {
        q->u0 = radarMapU[i] + ox;
        q->v0 = radarMapV[i] + oy;
        q->u1 = radarMapU[i] + ox + radarMapWidth[i];
        q->v1 = radarMapV[i] + oy;
        q->u2 = radarMapU[i] + ox;
        q->v2 = radarMapV[i] + oy + radarMapHeight[i];
        q->u3 = radarMapU[i] + ox + radarMapWidth[i];
        q->v3 = radarMapV[i] + oy + radarMapHeight[i];
    }
    {
        SPRT *s = &PKT->mapPlayerSprite;
        s32 frame;

        projectRadarPoint(&o->position, out, (u16 *)in);
        cx = out[0] + 0x60;
        cy = out[1] + RENDER_CENTER_Y - 64;
        s->x0 = cx - 4;
        s->y0 = cy - 4;
        frame = (((u32)(0x4200 - (o->rotation.vy & 0x3FFF)) >> 7) & 0x78) - 0x80;
        s->u0 = frame;
        s->v0 = 0x3B;
        ang = (0x1AAC - o->rotation.vy) & 0x3FFF;
    }
    for (i = 0, f = PKT->mapHeadingQuads; i < 2; i++, f++) {
        s32 s0, c0, s1, c1, s2, c2;

        s0 = RADAR_SIN(ang);
        c0 = RADAR_COS(ang);
        ang = (ang + 0x2AA) & 0x3FFF;
        s1 = RADAR_SIN(ang);
        c1 = RADAR_COS(ang);
        ang = (ang + 0x2AA) & 0x3FFF;
        f->x0 = cx + s0;
        f->y0 = cy + c0;
        f->x1 = cx;
        f->y1 = cy;
        f->x2 = cx + s1;
        f->y2 = cy + c1;
        s2 = RADAR_SIN(ang);
        c2 = RADAR_COS(ang);
        f->x3 = cx + s2;
        f->y3 = cy + c2;
    }
    /* Emit flagged targets before the translucent side markers. */
    t = &PKT->mapMarkerTiles[HUD->mapMarkerTileCount];
    for (i = 2; i < 0x40; i++) {
        o = sceneObjectSlots[i];
        if (~objectSlotFlags[i] & 0x100) {
            continue;
        }
        if (~o->flags & 0x4000) {
            continue;
        }
        if (~objectSlotFlags[i] & 1) {
            continue;
        }
        if (~objectSlotFlags[i] & 0x2000) {
            continue;
        }
        if (projectRadarPoint(&o->position, out, (u16 *)in) < 0) {
            continue;
        }
        t->x0 = out[0] + 0x60;
        t->y0 = out[1] + RENDER_CENTER_Y - 64;
        t->r0 = 0xFF;
        t->g0 = 0x40;
        t->b0 = 0x40;
        t->w = 2;
        t->h = 2;
        t->code &= ~2;
        t->x0--;
        t->y0--;
        HUD->mapMarkerTileCount++;
        t++;
    }
    for (i = 2; i < 0x40; i++) {
        o = sceneObjectSlots[i];
        if (objectSlotFlags[i] & 0x100) {
            continue;
        }
        if (~o->flags & 0x4000) {
            continue;
        }
        if (~objectSlotFlags[i] & 1) {
            continue;
        }
        if (~objectSlotFlags[i] & 0x2000) {
            continue;
        }
        if (projectRadarPoint(&o->position, out, (u16 *)in) < 0) {
            continue;
        }
        t->x0 = out[0] + 0x60;
        t->y0 = out[1] + RENDER_CENTER_Y - 64;
        if (o->flags & 0x40) {
            t->r0 = 0;
            t->g0 = 0;
            t->b0 = 0xFF;
            t->w = 2;
            t->h = 2;
        } else if (o->flags & 0x100) {
            t->r0 = 0xFF;
            t->g0 = 0xFF;
            t->b0 = 0;
            t->w = 2;
            t->h = 2;
        } else {
            t->r0 = 0x40;
            t->g0 = 0x40;
            t->b0 = 0x40;
            t->w = 2;
            t->h = 2;
        }
        t->code |= 2;
        HUD->mapMarkerTileCount++;
        t++;
    }
}

#undef RADAR_SIN
#undef RADAR_COS

int projectRadarPoint(void *st, short *out, unsigned short *in)
{
    int r1, r2, s, d;

    r1 = (*(int *)st >> 23) + 0x80;
    r2 = (-((int *)st)[2] >> 23) + 0x80;
    if (r1 >= 0x100) r1 = 0xFF;
    if (r1 < 0) r1 = 0;
    if (r2 >= 0x100) r2 = 0xFF;
    if (r2 < 0) r2 = 0;
    out[0] = r1 - in[0];
    out[1] = r2 - in[1];
    s = out[0];
    if (s < 0) return -1;
    d = out[1];
    if (d < 0) return -1;
    if (s >= 0x80) return -1;
    if (d >= 0x80) return -1;
    return 0;
}

/* Allocates the two marker packet buffers and presets every packet: 0x40 green
 * lines, 0x80 green three-point lines, 0x40 and 4 sprites, all semi-transparent. */
void initTargetHudPackets(void)
{
    /* The packet buffer behind targetPacketBase, by its primitive types. */
    typedef struct {
        u_long tag;
        u_long tpage;
        LINE_F2 linesF2[0x40];
        Unk800BCFBC_408 linesF3[0x80];
        SPRT labelAndIconSprites[0x40];
        SPRT distanceDigits[4];
    } Queue;
    /* What targetPacketLists points to: the two buffers, then a count per packet run. */
    typedef struct { int buf[2]; int n[4]; } Lists;
#define QUEUE ((Queue *)targetPacketBase)
    void resetTargetMarkers(void);
    void resetLockReticle(void);
    s32 i;
    s32 j;

    targetPacketLists = allocResidentBytes(0x18);
    for (i = 0; i < 2; i++) {
        targetPacketBase = (int)allocResidentBytes(0x1558);
        ((Lists *)targetPacketLists)->buf[i] = targetPacketBase;
        for (j = 0; j < 0x40; j++) {
            setLineF2(&QUEUE->linesF2[j]);
            (QUEUE->linesF2 + j)->r0 = 0;
            (QUEUE->linesF2 + j)->g0 = 0xFF;
            (QUEUE->linesF2 + j)->b0 = 0;
            setSemiTrans(&QUEUE->linesF2[j], 1);
        }
        for (j = 0; j < 0x80; j++) {
            setLineF3((LINE_F3 *)&QUEUE->linesF3[j]);
            ((LINE_F3 *)&QUEUE->linesF3[j])->r0 = 0;
            ((LINE_F3 *)&QUEUE->linesF3[j])->g0 = 0xFF;
            ((LINE_F3 *)&QUEUE->linesF3[j])->b0 = 0;
            setSemiTrans(&QUEUE->linesF3[j], 1);
        }
        for (j = 0; j < 0x40; j++) {
            setSprt(&QUEUE->labelAndIconSprites[j]);
            QUEUE->labelAndIconSprites[j].clut = 0x7F9B;
            setSemiTrans(&QUEUE->labelAndIconSprites[j], 1);
        }
        for (j = 0; j < 4; j++) {
            setSprt(&QUEUE->distanceDigits[j]);
            QUEUE->distanceDigits[j].clut = 0x7F98;
            setSemiTrans(&QUEUE->distanceDigits[j], 1);
        }
        setlen(QUEUE, 1);
        QUEUE->tpage = 0xE1000636;
    }
    resetTargetMarkers();
    resetLockReticle();
#undef QUEUE
}

void updateTargetHud(void)
{
#if defined(REGION_JPN) || defined(REGION_INTERNATIONAL)
    s32 override = getPlayerWeaponOverride();
    s32 alternate = shouldUseAlternateWeapon();
    s32 weapon;

    if (override != -1)
        weapon = override;
    else if (!alternate)
        weapon = gameDisplayState->primaryWeaponId;
    else
        weapon = gameDisplayState->alternateWeaponId;
    if (weapon == 5 || weapon == 6 || weapon == 9) {
#else
    if (gameDisplayState->primaryWeaponId == 5 || gameDisplayState->primaryWeaponId == 6 || gameDisplayState->primaryWeaponId == 9
        || (shouldUseAlternateWeapon() == 1 && (gameDisplayState->alternateWeaponId == 5 || gameDisplayState->alternateWeaponId == 6 || gameDisplayState->alternateWeaponId == 9))) {
#endif
        sharedHudState.showBallisticImpact = 1;
    } else {
        sharedHudState.showBallisticImpact = 0;
    }
    updateTargetMarkerStates();
    updateLockReticle();
}

void drawTargetHud(Unk80063E4C *arg0)
{
    beginTargetHudPackets();
    drawTargetMarkers();
    drawLockReticle();
    linkTargetHudPackets();
}

void beginTargetHudPackets(void)
{
    int *p = targetPacketLists;
    GameDisplayState *q = gameDisplayState;
    int *r;
    int t;

    p[5] = 0;
    p[4] = 0;
    p[3] = 0;
    p[2] = 0;
    t = q->displayBufferIndex;
    r = p + t;
    targetPacketBase = *r;
}

void linkTargetHudPackets(void)
{
    u_long *ot = stageScene->activeOrderingTable;
    s32 i;

    for (i = 0; i < targetPacketLists[2]; i++)
        addPrim(ot, &((Unk800BCFBC *)targetPacketBase)->linesF2[i]);
    for (i = 0; i < targetPacketLists[3]; i++)
        addPrim(ot, &((Unk800BCFBC *)targetPacketBase)->linesF3[i]);
    for (i = 0; i < targetPacketLists[4]; i++)
        addPrim(ot, &((Unk800BCFBC *)targetPacketBase)->labelAndIconSprites[i]);
    for (i = 0; i < targetPacketLists[5]; i++)
        addPrim(ot, &((Unk800BCFBC *)targetPacketBase)->distanceDigits[i]);
    addPrim(ot, targetPacketBase);
}

void resetTargetMarkers(void)
{
    s32 i;

    for (i = 0; i < 0x40; i++) {
        TargetMarkerSlot *p = targetMarkerSlots[i];
        if (p != 0) {
            p->markerState = 0;
            p->reticleRequestStatus = 0;
            p->markerSize = 0;
            p->projectedX = 0;
            p->projectedY = 0;
        }
    }
}

void updateTargetMarkerStates(void)
{
    SharedHudState *c;
    SharedHudState *d;
    u8 *u;
    TargetMarkerSlot *o;
    ObjectSlotState *e;
    s32 i;

    c = &sharedHudState;
    c->lockedTargetSlot = 0xFF;
    i = 2;
    d = c;
    u = &reticle.slot;
    for (; i < 0x40; i++) {
        o = targetMarkerSlots[i];
        e = objectSlotState[i];
        if (o == 0)
            continue;
        o->markerState = 0;
        if (e == 0)
            continue;
        if (~*(s32 *)sceneObjectSlots[i] & 0x4000)
            continue;
        if (!(objectSlotFlags[i] & 0x1000))
            continue;
        if (o->markerStyleFlags == 0)
            continue;
        if (~e->projectionFlags & 0x20000)
            continue;
        if (~*(s32 *)e & 1)
            continue;
        o->markerState = 1;
        if (c->targetSlot == i) {
            o->markerState = 2;
            if (!(~*(s32 *)sceneObjectSlots[i] & 0x40))
                continue;
            if (!(*(s32 *)e & 8))
                continue;
            if (!(objectSlotFlags[i] & 0x4000))
                continue;
            if (!(~*(s32 *)missionPhaseState & 4))
                continue;
            if (d->showBallisticImpact != 0)
                continue;
            if (o->reticleRequestStatus == 0 || reticle.slot != i) {
                o->reticleRequestStatus = tryStartLockReticle(i);
            } else if (u[-1] == 2) {
                o->markerState = 3;
                d->lockedTargetSlot = i;
            } else if (u[-1] == 0) {
                o->reticleRequestStatus = 0;
            }
        } else {
            if (o->reticleRequestStatus != 0 && reticle.slot == i)
#ifdef REGION_INTERNATIONAL
                o->reticleRequestStatus = cancelLockReticle();
#else
                o->reticleRequestStatus = cancelLockReticle(o->reticleRequestStatus);
#endif
        }
    }
}

s32 drawHeadingArrow(s32 slot);
void drawTargetIcon(s32 kind, s32 x, s32 y);
HudMarkerResult drawBoxMarker(s32 slot, u32 colour);
HudMarkerResult drawHexMarker(s32 slot, u32 colour);
HudMarkerResult drawDiagonalMarker(s32 slot, u32 colour);

void drawTargetLabel(s32, s32, s32);
void drawSmallTargetLabel(s32, s32, s32);

void drawTargetMarkers(void)
{
    s32 i;
    TargetMarkerSlot *m;
    ObjectSlotState *d;
#ifdef REGION_INTERNATIONAL
    s32 colour = 0xFF00;
#else
    s32 colour;
#endif
    s16 x0, x1, y0, y1;
    s32 dist;
    s32 tens, hundreds;
    SPRT *spr;

    for (i = 0; i < 0x40; i++) {
        if (!(objectSlotFlags[i] & 0x1000)) {
            continue;
        }
        m = targetMarkerSlots[i];
        if (m == 0) {
            continue;
        }
        if (m->markerState == 0) {
            continue;
        }
        if (m->markerState == 1) {
            colour = 0xFF00;
        } else if (m->markerState == 2) {
            colour = 0;
            if (sharedHudState.timerFrames & 2) {
                colour = 0x40FF40;
            }
        } else if (m->markerState == 3) {
            colour = 0xFF;
        }
        if ((objectSlotFlags[i] & 0x40000) && m->iconKind != 1) {
            x0 = m->projectedX - m->markerSize;
            x1 = m->projectedX + m->markerSize;
            y0 = m->projectedY - 4;
            y1 = m->projectedY - 4;
        } else {
            x0 = m->projectedX - m->markerSize;
            x1 = m->projectedX + m->markerSize;
            y0 = m->projectedY - m->markerSize - 4;
            y1 = m->projectedY + m->markerSize;
        }
        if (m->markerState != 1) {
            d = objectSlotState[i];
            if (d == 0) {
                continue;
            }
            if (objectSlotFlags[i] & 0x400) {
                drawHeadingArrow(i);
            }
            dist = d->playerDistance >> 2;
            spr = &((Unk800BCFBC *)targetPacketBase)->distanceDigits[targetPacketLists[5]];
            setHudDigitSprite(dist / 1000, x1 + 2, y1, 2, spr, 0);
            targetPacketLists[5]++;
            spr++;
            hundreds = dist / 100;
            setHudDigitSprite(hundreds % 10, x1 + 7, y1, 2, spr, 0);
            targetPacketLists[5]++;
            spr++;
            tens = dist / 10;
            setHudDigitSprite(tens % 10, x1 + 0xC, y1, 2, spr, 0);
            targetPacketLists[5]++;
            spr++;
            setHudDigitSprite(dist % 10, x1 + 0x11, y1, 2, spr, 0);
            targetPacketLists[5]++;
            drawTargetLabel(m->labelIndex, x0, y0);
        }
#ifndef REGION_INTERNATIONAL
        if (m->smallLabelIndex != 0xFF) {
            drawSmallTargetLabel(m->smallLabelIndex, x1, y0);
        }
#endif
        if (m->iconKind == 1) {
            drawTargetIcon(m->iconKind, x0, y1);
        } else if (m->iconKind == 2) {
            drawTargetIcon(m->iconKind, x0, y1);
        } else if (m->iconKind == 3) {
            colour = 0xFF4000;
            drawTargetLabel(m->labelIndex, x0, y0);
            drawTargetIcon(m->iconKind, x0, y1);
        }
        if ((objectSlotFlags[i] & 0x40000) && m->markerState == 1) {
            drawTargetLabel(m->labelIndex, x0, y0);
            continue;
        }
        if (missionPhaseState->eventFlags & 4) {
            drawDiagonalMarker(i, colour);
        } else {
            switch (m->markerStyleFlags & 0xF) {
            case 1:
                drawBoxMarker(i, colour);
                break;
            case 2:
                drawHexMarker(i, colour);
                break;
            case 3:
                drawDiagonalMarker(i, colour);
                break;
            }
        }
    }
}

/* Queues the target marker for entity idx: two L shapes, or four corner
 * brackets, as three-point lines. Japan returns 1 when there is nothing to draw;
 * retail sets no return value on the drawing paths. */
HudMarkerResult drawBoxMarker(s32 idx, u32 colour)
{
    s32 v[4];
    TargetMarkerSlot *box;
    ObjectSlotState *o;
    LINE_F3 *p;
    s32 d;

    colour |= 0x4A000000;
    box = targetMarkerSlots[idx];
    if (box == 0 || (o = objectSlotState[idx]) == 0) {
        return HUD_MARKER_STATUS(1);
    }
    d = box->markerSize >> 2;
    v[0] = box->projectedX - box->markerSize;
    v[1] = box->projectedX + box->markerSize;
    v[2] = box->projectedY - box->markerSize;
    v[3] = box->projectedY + box->markerSize;
    if (o->trackingFlags & 0x100) {
        int *counts = targetPacketLists;

        p = (LINE_F3 *)&((Unk800BCFBC *)targetPacketBase)->linesF3[counts[3]];
        *(u_long *)&p->r0 = colour;
        p->x0 = p->x1 = v[0];
        p->x2 = v[1];
        p->y0 = v[3];
        p->y1 = p->y2 = v[2];
        counts[3]++;
        p++;
        *(u_long *)&p->r0 = colour;
        p->x0 = p->x1 = v[1];
        p->x2 = v[0];
        p->y0 = v[2];
        p->y1 = p->y2 = v[3];
        counts[3]++;
    } else {
        int *counts = targetPacketLists;

        p = (LINE_F3 *)&((Unk800BCFBC *)targetPacketBase)->linesF3[counts[3]];
        *(u_long *)&p->r0 = colour;
        p->x0 = (p->x1 = p->x2 = v[0]) + d;
        p->y0 = p->y1 = p->y2 = v[2];
        p->y2 += d;
        counts[3]++;
        p++;
        *(u_long *)&p->r0 = colour;
        p->x0 = (p->x1 = p->x2 = v[1]) - d;
        p->y0 = p->y1 = p->y2 = v[2];
        p->y2 += d;
        counts[3]++;
        p++;
        *(u_long *)&p->r0 = colour;
        p->x0 = (p->x1 = p->x2 = v[0]) + d;
        p->y0 = p->y1 = p->y2 = v[3];
        p->y2 -= d;
        counts[3]++;
        p++;
        *(u_long *)&p->r0 = colour;
        p->x0 = (p->x1 = p->x2 = v[1]) - d;
        p->y0 = p->y1 = p->y2 = v[3];
        p->y2 -= d;
        counts[3]++;
    }
}

/* PROTO: Japan returns 1 for a missing target. The drawing paths leave no result and the caller ignores it. */
HudMarkerResult drawHexMarker(s32 idx, u32 colour)
{
    s32 v[8];
    TargetMarkerSlot *box;
    ObjectSlotState *o;
    LINE_F3 *p;
    s32 d;
    int e, f;

    colour |= 0x4A000000;
    box = targetMarkerSlots[idx];
    if (box == 0 || (o = objectSlotState[idx]) == 0) {
        return HUD_MARKER_STATUS(1);
    }
    d = box->markerSize >> 2;
    e = box->markerSize >> 3;
    f = (e * 9) >> 2;
    v[0] = box->projectedX - box->markerSize;
    v[1] = box->projectedX;
    v[2] = box->projectedX + box->markerSize;
    v[4] = box->projectedY - box->markerSize;
    v[5] = box->projectedY - (box->markerSize >> 1);
    v[6] = box->projectedY + (box->markerSize >> 1);
    v[7] = box->projectedY + box->markerSize;
    if (o->trackingFlags & 0x100) {
        int *counts = targetPacketLists;

        p = (LINE_F3 *)&((Unk800BCFBC *)targetPacketBase)->linesF3[counts[3]];
        *(u_long *)&p->r0 = colour;
        p->x0 = v[0];
        p->x1 = v[1];
        p->x2 = v[2];
        p->y0 = v[5];
        p->y1 = v[4];
        p->y2 = v[5];
        counts[3]++;
        p++;
        *(u_long *)&p->r0 = colour;
        p->x0 = p->x1 = v[0];
        p->x2 = v[1];
        p->y0 = v[5];
        p->y1 = v[6];
        p->y2 = v[7];
        counts[3]++;
        p++;
        *(u_long *)&p->r0 = colour;
        p->x0 = p->x1 = v[2];
        p->x2 = v[1];
        p->y0 = v[5];
        p->y1 = v[6];
        p->y2 = v[7];
        counts[3]++;
    } else {
        int *counts = targetPacketLists;

        p = (LINE_F3 *)&((Unk800BCFBC *)targetPacketBase)->linesF3[counts[3]];
        *(u_long *)&p->r0 = colour;
        p->x0 = (p->x1 = p->x2 = v[1]) - d;
        p->x2 += d;
        p->y1 = v[4];
        p->y0 = p->y2 = v[4] + e;
        counts[3]++;
        p++;
        *(u_long *)&p->r0 = colour;
        p->x0 = p->x1 = p->x2 = v[0];
        p->x2 += d;
        p->y0 = (p->y1 = p->y2 = v[5]) + f;
        p->y2 -= e;
        counts[3]++;
        p++;
        *(u_long *)&p->r0 = colour;
        p->x0 = p->x1 = p->x2 = v[0];
        p->x2 += d;
        p->y0 = (p->y1 = p->y2 = v[6]) - f;
        p->y2 += e;
        counts[3]++;
        p = (LINE_F3 *)&((Unk800BCFBC *)targetPacketBase)->linesF3[counts[3]];
        *(u_long *)&p->r0 = colour;
        p->x0 = (p->x1 = p->x2 = v[1]) - d;
        p->x2 += d;
        p->y1 = v[7];
        p->y0 = p->y2 = v[7] - e;
        counts[3]++;
        p++;
        *(u_long *)&p->r0 = colour;
        p->x0 = p->x1 = p->x2 = v[2];
        p->x2 -= d;
        p->y0 = (p->y1 = p->y2 = v[5]) + f;
        p->y2 -= e;
        counts[3]++;
        p++;
        *(u_long *)&p->r0 = colour;
        p->x0 = p->x1 = p->x2 = v[2];
        p->x2 -= d;
        p->y0 = (p->y1 = p->y2 = v[6]) - f;
        p->y2 += e;
        counts[3]++;
    }
}

/* PROTO: Japan returns 1 for a missing target. The drawing paths leave no result and the caller ignores it. */
HudMarkerResult drawDiagonalMarker(s32 idx, u32 colour)
{
    s32 v[4];
    TargetMarkerSlot *box;
    ObjectSlotState *o;
    LINE_F2 *p;
    s32 d;
    int *counts;

    colour |= 0x42000000;
    box = targetMarkerSlots[idx];
    if (box == 0 || (o = objectSlotState[idx]) == 0) {
        return HUD_MARKER_STATUS(1);
    }
    d = box->markerSize >> 2;
    v[0] = box->projectedX - box->markerSize;
    v[1] = box->projectedX + box->markerSize;
    v[2] = box->projectedY - box->markerSize;
    v[3] = box->projectedY + box->markerSize;
    counts = targetPacketLists;
    p = &((Unk800BCFBC *)targetPacketBase)->linesF2[counts[2]];
    *(u_long *)&p->r0 = colour;
    p->x0 = v[0];
    p->x1 = v[0] + d;
    p->y0 = v[2];
    p->y1 = v[2] + d;
    counts[2]++;
    p++;
    *(u_long *)&p->r0 = colour;
    p->x0 = v[1];
    p->x1 = v[1] - d;
    p->y0 = v[2];
    p->y1 = v[2] + d;
    counts[2]++;
    p++;
    *(u_long *)&p->r0 = colour;
    p->x0 = v[0];
    p->x1 = v[0] + d;
    p->y0 = v[3];
    p->y1 = v[3] - d;
    counts[2]++;
    p++;
    *(u_long *)&p->r0 = colour;
    p->x0 = v[1];
    p->x1 = v[1] - d;
    p->y0 = v[3];
    p->y1 = v[3] - d;
    counts[2]++;
    p++;
    if (o->trackingFlags & 0x20) {
        int crossSize = box->markerSize >> 3;

        *(u_long *)&p->r0 = colour;
        p->x0 = v[0] - crossSize;
        p->x1 = v[0] + crossSize;
        p->y0 = v[2] + crossSize;
        p->y1 = v[2] - crossSize;
        counts[2]++;
        p++;
        *(u_long *)&p->r0 = colour;
        p->x0 = v[1] - crossSize;
        p->x1 = v[1] + crossSize;
        p->y0 = v[2] - crossSize;
        p->y1 = v[2] + crossSize;
        counts[2]++;
        p++;
        *(u_long *)&p->r0 = colour;
        p->x0 = v[0] - crossSize;
        p->x1 = v[0] + crossSize;
        p->y0 = v[3] - crossSize;
        p->y1 = v[3] + crossSize;
        counts[2]++;
        p++;
        *(u_long *)&p->r0 = colour;
        p->x0 = v[1] - crossSize;
        p->x1 = v[1] + crossSize;
        p->y0 = v[3] + crossSize;
        p->y1 = v[3] - crossSize;
        counts[2]++;
        p++;
        *(u_long *)&p->r0 = colour;
        *(u_long *)&p->x0 = *(u_long *)&box->projectedX;
        *(u_long *)&p->x1 = *(u_long *)&box->projectedX;
        counts[2]++;
    }
}

s32 drawHeadingArrow(s32 slot)
{
    TargetMarkerSlot *o = targetMarkerSlots[slot];
    s16 pt[6];
    s32 ang;
    s32 s;
    s32 c;
    s32 h;
    s32 i;
    s32 dx;
    s32 dy;
    s16 *q;
    s32 x;
    s32 y;
    LINE_F2 *p;

    if (o == 0)
        return 1;
    ang = (u16)sceneObjectSlots[slot]->rotation.vy - (u16)stageScene->activeCamera->angleY;
    s = angleSinTable[ang & 0x3FFF];
    c = angleSinTable[(ang & 0x3FFF) + 0x1000];
    h = (s16)o->markerSize >> 1;
    dx = ((c - s) * h) >> 14;
    dy = ((s + c) * h) >> 14;
    q = pt;
    pt[0] = 0;
    pt[1] = o->markerSize - 4;
    pt[2] = 4;
    pt[3] = o->markerSize + 4;
    pt[4] = -4;
    pt[5] = o->markerSize + 4;
    for (i = 0; i < 3; i++) {
        x = q[i * 2];
        y = q[i * 2 + 1];
        q[i * 2] = o->projectedX + ((c * x - s * y) >> 14) + dx;
        q[i * 2 + 1] = o->projectedY + ((s * x + c * y) >> 14) + dy;
    }
    p = &((Unk800BCFBC *)targetPacketBase)->linesF2[targetPacketLists[2]];
    p->r0 = 0;
    p->g0 = 0xFF;
    p->b0 = 0;
    p->x0 = pt[0];
    p->y0 = pt[1];
    p->x1 = pt[2];
    p->y1 = pt[3];
    targetPacketLists[2]++;
    p++;
    p->r0 = 0;
    p->g0 = 0xFF;
    p->b0 = 0;
    p->x0 = pt[0];
    p->y0 = pt[1];
    p->x1 = pt[4];
    p->y1 = pt[5];
    targetPacketLists[2]++;
    return 0;
}

void drawTargetIcon(s32 kind, s32 x, s32 y)
{
    Unk800B10CC *t;
    Unk800BCFBC_1008 *p;
    Unk800BCFBC *b;
    int *counts;
    u8 icon = kind;

    if (icon != 0) {
        t = &hudIconRects[icon];
        counts = targetPacketLists;
        b = (Unk800BCFBC *)targetPacketBase;
        p = &b->labelAndIconSprites[counts[4]];
        p->x0 = x - t->width - 2;
        p->y0 = y;
        p->u0 = t->u;
        p->v0 = t->v;
        p->w = t->width;
        p->h = t->height;
        switch (icon) {
        case 1:
            p->r0 = 0x83;
            p->g0 = 0;
            p->b0 = 0;
            break;
        case 2:
            p->r0 = 0x83;
            p->g0 = 0x83;
            p->b0 = 0;
            break;
        case 3:
            p->r0 = 0;
            p->g0 = 0x23;
            p->b0 = 0x83;
            break;
        }
        targetPacketLists[4]++;
    }
}

void drawTargetLabel(s32 arg0, s32 arg1, s32 arg2)
{
    Unk800B10CC *t = &hudLabelRects[arg0];
    Unk800BCFBC_1008 *p;

    if (t->width != 0) {
        p = &((Unk800BCFBC *)targetPacketBase)->labelAndIconSprites[targetPacketLists[4]];
        p->r0 = 0;
        p->g0 = 0x83;
        p->b0 = 0;
        p->x0 = arg1 - t->width - 2;
        p->y0 = arg2;
        p->u0 = t->u;
        p->v0 = t->v;
        p->w = t->width;
        p->h = t->height;
        targetPacketLists[4]++;
    }
}

#ifndef REGION_INTERNATIONAL
void drawSmallTargetLabel(s32 arg0, s32 arg1, s32 arg2)
{
    Unk800B10CC *t = &hudSmallLabelRects[arg0];
    Unk800BCFBC_1008 *p;

    if (t->width != 0) {
        p = &((Unk800BCFBC *)targetPacketBase)->labelAndIconSprites[targetPacketLists[4]];
        p->r0 = 0;
        p->g0 = 0x83;
        p->b0 = 0;
        p->x0 = arg1 + 2;
        p->y0 = arg2;
        p->u0 = t->u;
        p->v0 = t->v;
        p->w = t->width;
        p->h = t->height;
        targetPacketLists[4]++;
    }
}
#endif

void resetLockReticle(void)
{
    reticle.x = 0xA0;
    reticle.y = RENDER_CENTER_Y;
    reticle.state = 0;
    reticle.slot = 0;
    reticle.size = 0x40;
}

s32 tryStartLockReticle(s32 arg0)
{
    if (reticle.state == 0) {
        reticle.state = 1;
        reticle.x = 0xA0;
        reticle.y = RENDER_CENTER_Y;
        reticle.slot = arg0;
        reticle.size = 2;
        return 1;
    } else {
        return 0;
    }
}

s32 cancelLockReticle(
#ifdef REGION_INTERNATIONAL
    void
#else
    s32 arg0
#endif
)
{
    reticle.state = 0;
    return 0xFF;
}

/* PROTO: Japan returns zero on early exits and on lock. The caller ignores the result during pursuit. */
HudMarkerResult updateLockReticle(void)
{
    Reticle *r = &reticle;
    TargetMarkerSlot *target = targetMarkerSlots[r->slot];
    int dx, dy, ds;

    if (!target)
        return HUD_MARKER_STATUS(0);
    if (!reticle.state)
        return HUD_MARKER_STATUS(0);
    if (!target->markerState) {
#ifdef REGION_INTERNATIONAL
        cancelLockReticle();
#else
        cancelLockReticle(0);
#endif
        return HUD_MARKER_STATUS(0);
    }
    if (objectSlotFlags[r->slot] & 1) {
        if (!objectSlotState[r->slot])
            return HUD_MARKER_STATUS(0);
        if (!(objectSlotState[r->slot]->trackingFlags & 8)) {
            reticle.state = 0;
            return HUD_MARKER_STATUS(0);
        }
    } else {
        reticle.state = 0;
        return HUD_MARKER_STATUS(0);
    }
    if (reticle.state == 1 && !(stageScene->sceneTicks & 7))
        restartGameSample(0x2D);
    if (r->state == 2 && !(stageScene->sceneTicks & 7))
        restartGameSample(0x32);
    if (r->state == 2) {
        r->x = target->projectedX;
        r->y = target->projectedY;
        r->size = target->markerSize;
        return HUD_MARKER_STATUS(0);
    }
    dx = target->projectedX - r->x;
    dy = target->projectedY - r->y;
    ds = target->markerSize - r->size;
    if (dx == 0 && dy == 0 && ds == 0) {
        if (r->state != 2 && (CURRENT_MISSION == 4 || CURRENT_MISSION == 8 ||
                              CURRENT_MISSION == 15 || CURRENT_MISSION == 30) &&
            (sceneObjectSlots[r->slot]->flags & 0x100))
            selectDisplayMessage(14);
#ifndef REGION_INTERNATIONAL
        if (objectSlotFlags[r->slot] & 0x800000)
            requestPanelCue(8, 0, primaryObjectBindings[r->slot].kindParams->panelCueSelector);
#endif
        r->state = 2;
        return HUD_MARKER_STATUS(0);
    }
    if (dx > r->size)
        r->x += r->size;
    else if (dx < -r->size)
        r->x -= r->size;
    else
        r->x += dx;
    if (dy > r->size)
        r->y += r->size;
    else if (dy < -r->size)
        r->y -= r->size;
    else
        r->y += dy;
    if (ds > 4)
        r->size += 4;
    else if (ds < -4)
        r->size -= 4;
    else
        r->size += ds;
    dx = target->projectedX - r->x;
    dy = target->projectedY - r->y;
    ds = target->markerSize - r->size;
    if (dx == 0 && dy == 0 && ds == 0) {
        if (r->state != 2 && (CURRENT_MISSION == 4 || CURRENT_MISSION == 8 ||
                              CURRENT_MISSION == 15 || CURRENT_MISSION == 30) &&
            (sceneObjectSlots[r->slot]->flags & 0x100))
            selectDisplayMessage(14);
#ifndef REGION_INTERNATIONAL
        if (objectSlotFlags[r->slot] & 0x800000)
            requestPanelCue(8, 0, primaryObjectBindings[r->slot].kindParams->panelCueSelector);
#endif
        r->state = 2;
        return HUD_MARKER_STATUS(0);
    }
}

/* Queues the lock-on reticle around (reticle.x, reticle.y): a diamond of two
 * three-point lines while the kind is under 0x20, otherwise eight line
 * segments. Japan returns 0 when the reticle is off; retail sets no return value on
 * the drawing paths. */
HudMarkerResult drawLockReticle(void)
{
    s16 w;
    s32 x;
    s32 y;
    s32 s;
    s32 kind;

    if (reticle.state == 0) {
        return HUD_MARKER_STATUS(0);
    }
    w = reticle.size;
    x = reticle.x;
    y = reticle.y;
    kind = reticle.slot;
    s = w;
    if (kind < 0x20) {
        LINE_F3 *t;

        s += w >> 3;
        t = (LINE_F3 *)&((Unk800BCFBC *)targetPacketBase)->linesF3[targetPacketLists[3]];
        t->r0 = 0xFF;
        t->g0 = 0;
        t->b0 = 0;
        t->x0 = x;
        t->y0 = y - s;
        t->x1 = x + s;
        t->y1 = y;
        t->x2 = x;
        t->y2 = y + s;
        targetPacketLists[3]++;
        t++;
        t->r0 = 0xFF;
        t->g0 = 0;
        t->b0 = 0;
        t->x0 = x;
        t->y0 = y - s;
        t->x1 = x - s;
        t->y1 = y;
        t->x2 = x;
        t->y2 = y + s;
        targetPacketLists[3]++;
    } else {
        LINE_F2 *p;
        s32 q = w >> 2;

        p = &((Unk800BCFBC *)targetPacketBase)->linesF2[targetPacketLists[2]];
        p->r0 = 0xFF;
        p->g0 = 0;
        p->b0 = 0;
        p->x0 = p->x1 = x;
        p->y0 = y - s;
        p->y1 = y - q;
        targetPacketLists[2]++;
        p++;
        p->r0 = 0xFF;
        p->g0 = 0;
        p->b0 = 0;
        p->x0 = p->x1 = x;
        p->y0 = y + s;
        p->y1 = y + q;
        targetPacketLists[2]++;
        p++;
        p->r0 = 0xFF;
        p->g0 = 0;
        p->b0 = 0;
        p->x0 = x - s;
        p->x1 = x - q;
        p->y0 = p->y1 = y;
        targetPacketLists[2]++;
        p++;
        p->r0 = 0xFF;
        p->g0 = 0;
        p->b0 = 0;
        p->x0 = x + s;
        p->x1 = x + q;
        p->y0 = p->y1 = y;
        targetPacketLists[2]++;
        p++;
        p->r0 = 0xFF;
        p->g0 = 0;
        p->b0 = 0;
        p->x0 = x - q;
        p->x1 = x + q;
        p->y0 = p->y1 = y - s;
        targetPacketLists[2]++;
        p++;
        p->r0 = 0xFF;
        p->g0 = 0;
        p->b0 = 0;
        p->x0 = x - q;
        p->x1 = x + q;
        p->y0 = p->y1 = y + s;
        targetPacketLists[2]++;
        p++;
        p->r0 = 0xFF;
        p->g0 = 0;
        p->b0 = 0;
        p->x0 = p->x1 = x - s;
        p->y0 = y - q;
        p->y1 = y + q;
        targetPacketLists[2]++;
        p++;
        p->r0 = 0xFF;
        p->g0 = 0;
        p->b0 = 0;
        p->x0 = p->x1 = x + s;
        p->y0 = y - q;
        p->y1 = y + q;
        targetPacketLists[2]++;
    }
}

void initPanelPackets(void)
{
    /* panelPacketLists holds both buffer addresses followed by two counters. */
    typedef struct {
        SPRT transitionSprites[2];
        TILE transitionTiles[3];
        DR_TPAGE transitionDrawPages[2];
        SPRT messageSprites[16];
        DR_TPAGE f1A8[8];
        POLY_FT4 portraitQuads[2];
        TILE f238[3];
        DR_TPAGE portraitDrawPages[2];
    } Buf;
#if defined(__clang__) && defined(__mips__)
    _Static_assert(sizeof(Buf) == 0x278, "panel packet buffer");
    _Static_assert(__builtin_offsetof(Buf, portraitQuads[0].code) == 0x1EF, "quad code");
    _Static_assert(__builtin_offsetof(Buf, f238[0].code) == 0x23F, "tile code");
#endif
    typedef struct { int buffers[2]; int counts[2]; } HudLists;
    SPRT *s;
    u8 *pft;
    u8 *ptl;
    s32 i;
    s32 j;

    panelPacketLists = (int *)allocResidentBytes(0x10);
    for (i = 0; i < 2; i++) {
        panelPacketBase = (int)allocResidentBytes(sizeof(Buf));
        ((HudLists *)panelPacketLists)->buffers[i] = panelPacketBase;
        for (j = 0; j < 16; j++) {
            setSprt(&((Buf *)panelPacketBase)->messageSprites[j]);
            setSemiTrans(&((Buf *)panelPacketBase)->messageSprites[j], 1);
        }
        /* The third sprite starts at +0x28, where the first tile is
         * initialized below. Address all three from the allocation. */
        for (j = 0; j < 3; j++) {
            s = (SPRT *)((u8 *)panelPacketBase + j * sizeof(SPRT));

            setSprt(s);
            setRGB0(s, 0, 0x83, 0);
            s->clut = 0x7F98;
            setSemiTrans(s, 1);
        }

        s = &((Buf *)panelPacketBase)->transitionSprites[0];
        s->u0 = 0xAA;
        s->v0 = 0;
        s->w = 0x31;
        s->h = 0xF;
        s = &((Buf *)panelPacketBase)->transitionSprites[1];
        s->u0 = 0xCC;
        s->v0 = 0x10;
        s->w = 0xE;
        s->h = 0x28;

        for (j = 0; j < 3; j++) {
            TILE *p = &((Buf *)panelPacketBase)->transitionTiles[j];

            setTile(p);
            setSemiTrans(p, 1);
        }
        setlen(&((Buf *)panelPacketBase)->transitionDrawPages[0], 1);
        ((Buf *)panelPacketBase)->transitionDrawPages[0].code[0] = 0xE1000636;
        setlen(&((Buf *)panelPacketBase)->transitionDrawPages[1], 1);
        ((Buf *)panelPacketBase)->transitionDrawPages[1].code[0] = 0xE1000616;
        /* Walk the FT4 and final tile arrays from their command bytes.
         * Length is four bytes earlier and RGB immediately precedes code. */
        pft = (u8 *)panelPacketBase + 0x1EF;
        for (j = 0; j < 2; j++) {
            u8 *code = pft + j * sizeof(POLY_FT4);
            code[-4] = 9;
            code[0] = 0x2C;
            code[-3] = 0x83;
            code[-2] = 0x83;
            code[-1] = 0x83;
            code[0] |= 2;
        }
        {
            POLY_FT4 *p = &((Buf *)panelPacketBase)->portraitQuads[0];

            p->tpage = 0x25;
            p++;

            p->tpage = 0x36;
            p->u0 = 0x50;
            p->v0 = 0x57;
            p->u1 = 0x7B;
            p->v1 = 0x57;
            p->u2 = 0x50;
            p->v2 = 0x80;
            p->u3 = 0x7B;
            p->v3 = 0x80;
            p->clut = 0x7F98;
        }
        ptl = (u8 *)panelPacketBase + 0x23F;
        for (j = 0; j < 3; j++) {
            u8 *code = ptl + j * sizeof(TILE);
            code[-4] = 3;
            code[0] = 0x60;
            code[-3] = 0;
            code[-2] = 0;
            code[-1] = 0;
            code[0] |= 2;
        }
        setlen(&((Buf *)panelPacketBase)->portraitDrawPages[0], 1);
        ((Buf *)panelPacketBase)->portraitDrawPages[0].code[0] = 0xE1000616;
        setlen(&((Buf *)panelPacketBase)->portraitDrawPages[1], 1);
        ((Buf *)panelPacketBase)->portraitDrawPages[1].code[0] = 0xE1000616;
    }
    resetPanelTransition();
    resetPanelPortrait();
    resetPanelSelection();
    clearHudCueMessage();
}

void drawHudPanel(Unk80063E4C *arg0)
{
    beginPanelPackets();
    if ((stageScene->sceneState & 4) && (~gameDisplayState->flags & 0x20000000))
        updatePanelSelection(arg0);
    if (stageScene->sceneState & 0x2C00)
        drawHudCueMessage();
    layoutPanelFrame(panelTransition.timer);
    drawPanelPortrait();
    linkPanelFrame();
}

void beginPanelPackets(void)
{
    int *p = panelPacketLists;
    GameDisplayState *q = gameDisplayState;
    int *r;
    int t;

    p[3] = 0;
    p[2] = 0;
    t = q->displayBufferIndex;
    r = p + t;
    panelPacketBase = *r;
}

void linkPanelFrame(void)
{
    u_long *ot = stageScene->activeOrderingTable;
    char *p;

#ifdef REGION_INTERNATIONAL
    stageScene->packetCursor = drawRadioCaption(ot, stageScene->packetCursor);
#endif
    p = (char *)panelPacketBase;
    addPrim(ot, p);
    if (panelTransition.state) {
        addPrim(ot, p + 0x14);
        addPrim(ot, p + 0x28);
        addPrim(ot, p + 0x48);
        addPrim(ot, p + 0x58);
        addPrim(ot, p + 0x38);
        addPrim(ot, p + 0x60);
    }
}

void resetPanelTransition(void)
{
    panelTransition.state = 0;
    panelTransition.word = 0;
    panelTransition.timer = 0;
}

void requestPanelOpen(void)
{
    if (panelTransition.state != 2)
        panelTransition.state = 1;
}

s32 getPanelTransitionState(void)
{
    return panelTransition.state;
}

void requestPanelClose(void)
{
    if (panelTransition.state == 2)
        panelTransition.state = 3;
}

int updatePanelTransition(void)
{
    if (gameDisplayState->flags & 0x20000000)
        return 0;
    switch (panelTransition.state) {
    case 0:
        break;
    case 1:
        if (panelTransition.timer == 0)
            playGameSample(0x3E);
        panelTransition.timer += 16;
        if (panelTransition.timer >= 200) {
            panelTransition.state = 2;
            panelTransition.timer = 200;
            panelTransition.word = 0;
        }
        break;
    case 2:
        break;
    case 3:
        if (panelTransition.timer == 200)
            playGameSample(0x36);
        panelTransition.timer -= 32;
        if (panelTransition.timer <= 0) {
            panelTransition.timer = 0;
            panelTransition.state = 0;
        }
        break;
    }
    return 0;
}

void layoutPanelFrame(s32 arg0)
{
    Unk800BCFAC_C0C *r;
    HudLineOrTile *q;
    s32 a;
    s32 b;
    s32 t;

    r = (Unk800BCFAC_C0C *)panelPacketBase;
    r->r0 = sharedHudState.dimRed;
    r->g0 = sharedHudState.dimGreen;
    b = 0x140 - arg0;
    r->b0 = sharedHudState.dimBlue;
    r->x0 = 0x10F - arg0;
    r->y0 = PANEL_TOP_Y;
    r->u0 = (arg0 != 0) ? 0x78 : 0xAA;
    r = (Unk800BCFAC_C0C *)(panelPacketBase + 0x14);
    r->r0 = sharedHudState.dimRed;
    r->g0 = sharedHudState.dimGreen;
    r->b0 = sharedHudState.dimBlue;
    r->x0 = b;
    r->y0 = PANEL_TOP_Y;
    t = 0;
    if (arg0 >= 0xF)
        t = arg0 - 0xE;
    a = 0x14E - arg0;
    q = (HudLineOrTile *)(panelPacketBase + 0x28);
    q->x0 = a;
    q->y0 = PANEL_TOP_Y;
    q->x1OrWidth = t;
    q->y1OrHeight = 3;
    q->r0 = sharedHudState.brightRed;
    q->g0 = sharedHudState.brightGreen;
    q->b0 = sharedHudState.brightBlue;
    q = (HudLineOrTile *)(panelPacketBase + 0x38);
    q->r0 = 0;
    q->g0 = 0;
    q->b0 = 0;
    q->x0 = 0x149 - arg0;
    q->y0 = PANEL_TOP_Y + 3;
    q->x1OrWidth = t + 5;
    q->y1OrHeight = 0x22;
    q = (HudLineOrTile *)(panelPacketBase + 0x48);
    q->x0 = a;
    q->y0 = PANEL_TOP_Y + 37;
    q->x1OrWidth = t;
    q->y1OrHeight = 3;
    q->r0 = sharedHudState.brightRed;
    q->g0 = sharedHudState.brightGreen;
    q->b0 = sharedHudState.brightBlue;
}

void resetPanelPortrait(void)
{
    panelState.portraitIndex = 0xFF;
    panelState.f4 = 0xFF;
    panelState.phase = 0;
    panelState.openingTick = 0;
}

s32 setPanelPortrait(s32 arg0, s32 arg1, s32 arg2)
{
    Unk800C7170 *p;

    if (arg0 == 0) {
        hidePanelPortrait(1);
    } else {
        p = &panelState;
        arg0--;
        if (p->portraitIndex != arg0) {
            p->phase = 1;
            panelState.openingTick = 0;
            p->baseX = arg1;
            p->baseY = arg2;
            p->portraitIndex = arg0;
        }
    }
}

void hidePanelPortrait(s32 arg0)
{
    Unk800C7170 *p = &panelState;
    s32 v = p->phase;

    panelState.openingTick = 0;
    if (v != 0) {
        if (arg0 == 1)
            p->phase = 3;
        else
            p->phase = 0;
        panelState.portraitIndex = 0xFF;
    }
}

s32 updatePanelPortrait(void)
{
    Unk800C7170 *p;
    s32 v;

    if (gameDisplayState->flags & 0x20000000)
        return 0;
    p = &panelState;
    switch (p->phase) {
    case 0:
        return 0;
    case 1:
        v = p->openingTick;
        if (v == 0) {
            p->windowWidth = 0x2B;
            p->windowHeight = 6;
        } else if (v == 1) {
            p->windowWidth = 0xC;
            p->windowHeight = 0x29;
        } else if (v == 2) {
            p->windowWidth = 0x15;
            p->windowHeight = 0x14;
        } else if (v == 3) {
            p->windowWidth = 0x2B;
            p->windowHeight = 0x29;
            p->phase = 2;
        }
        panelState.openingTick++;
        break;
    case 2:
        break;
    case 3:
        p->windowWidth = 0x2B;
        p->windowHeight >>= 2;
        if (p->windowHeight == 0)
            p->phase = 0;
        break;
    }
    return 0;
}

/* The portrait window's packets, from +0x1E8 of what panelPacketBase points to. */
typedef struct {
    char pad0[0x1E8];
    POLY_FT4 portraitQuad;
    POLY_FT4 windowQuad;
    TILE insetTile;
    TILE scanline4x;
    TILE scanline5x;
    DR_TPAGE scanlineDrawPage;
    DR_TPAGE insetDrawPage;
} Unk800BCFC8_1E8;

s32 drawPanelPortrait(void)
{
    Unk800C7170 *c = &panelState;
    Unk800BCFC8_1E8 *b;
    POLY_FT4 *p;
    TILE *t;
    s16 w;
    s16 h;
    s16 x;
    s16 y;
    s16 x6;
    s16 y3;

    if (c->phase == 0)
        return 0;
    w = c->windowWidth - 0xB;
    h = c->windowHeight - 5;
    x = c->baseX + (0x2B - c->windowWidth) / 2;
    y = c->baseY + (0x29 - c->windowHeight) / 2;
    x6 = x + 6;
    y3 = y + 3;
    if (w <= 0)
        w = 1;
    if (h <= 0)
        h = 1;
    p = &((Unk800BCFC8_1E8 *)panelPacketBase)->windowQuad;
    p->r0 = sharedHudState.dimRed;
    p->g0 = sharedHudState.dimGreen;
    p->b0 = sharedHudState.dimBlue;
    setXYWH(p, x, y, c->windowWidth, c->windowHeight);
    p = &((Unk800BCFC8_1E8 *)panelPacketBase)->portraitQuad;
    p->clut = (c->portraitIndex << 6) + getClut(0x160, 0xC8);
    setXYWH(p, x6, y3, w - 1, h - 1);
    setUVWH(p, (c->portraitIndex & 7) << 5, (c->portraitIndex >> 3) * 36 + 0x80, 0x1F, 0x23);
    w -= 2;
    if (w <= 0)
        w = 1;
    h -= 3;
    if (h <= 0)
        h = 1;
    b = (Unk800BCFC8_1E8 *)panelPacketBase;
    t = &b->insetTile;
    t->x0 = x + 7;
    t->y0 = y + 4;
    t->w = w;
    t->h = h;
    t = &b->scanline4x;
    t->x0 = x + 7;
    t->y0 = y3 + stageScene->sceneTicks * 4 % h;
    t->w = w;
    t->h = 1;
    t = &b->scanline5x;
    t->x0 = x + 7;
    t->y0 = y3 + stageScene->sceneTicks * 5 % h;
    t->w = w;
    t->h = 1;
    addPrim(stageScene->activeOrderingTable, &b->windowQuad);
    addPrim(stageScene->activeOrderingTable, &b->portraitQuad);
    addPrim(stageScene->activeOrderingTable, &b->scanline4x);
    addPrim(stageScene->activeOrderingTable, t);
    addPrim(stageScene->activeOrderingTable, &b->scanlineDrawPage);
    addPrim(stageScene->activeOrderingTable, &b->insetTile);
    addPrim(stageScene->activeOrderingTable, &b->insetDrawPage);
    return 0;
}

s32 getDisplayMessageId(void);

s32 stepAndDrawHudMessage(PanelIndicator *arg0)
{
    u_long *ot = stageScene->activeOrderingTable;
    HudMessageLayout *r;
    SPRT *p;
    DR_TPAGE *dm;
#ifndef REGION_INTERNATIONAL
    s32 kind;
#endif
    s32 low;
    u8 *t;

    if (arg0->active == 0)
        return 0;
    if (arg0->layoutIndex == 0xFF)
        return 0;
    r = &hudMessageLayouts[arg0->layoutIndex];
    if (~gameDisplayState->flags & 0x20000000) {
        if (arg0->elapsedTicks == r->cueTick) {
            if (getDisplayMessageId() == 0xFF)
                playGameSample(r->cue);
        }
        arg0->elapsedTicks++;
        if (arg0->elapsedTicks >= r->duration)
            arg0->active = 0;
    }
#ifndef REGION_INTERNATIONAL
    kind = r->style & 0xF0;
#endif
    low = r->style & 0xF;
    if (!(low == 1 ? arg0->elapsedTicks & 6 : low == 2 ? arg0->elapsedTicks & 2 : 1))
        goto end; /* FAKE(goto): the blink phase skips the drawing but still returns the live flag; an early return duplicates the load */
    p = (SPRT *)(panelPacketBase + 0x68 + panelPacketLists[2] * 20);
    t = hudMessageRects[r->first];
    setRGB0(p, 0x50, 0x50, 0x50);
    p->clut = 0x7F9B;
    p->x0 = r->x + r->firstX;
    p->y0 = r->y + 2;
    p->u0 = t[0];
    p->v0 = t[1];
    p->w = t[2];
    p->h = t[3];
    addPrim(ot, p);
    panelPacketLists[2]++;
    if (r->second != 0xFF) {
        p++;
        t = hudMessageRects[r->second];
        setRGB0(p, 0x50, 0x50, 0x50);
        p->clut = 0x7F9B;
        p->x0 = r->x + r->secondX;
        p->y0 = r->y + 2;
        p->u0 = t[0];
        p->v0 = t[1];
        p->w = t[2];
        p->h = t[3];
        addPrim(ot, p);
        panelPacketLists[2]++;
    }
#ifndef REGION_INTERNATIONAL
    if (kind != 0) {
        p++;
        if (r->palette == 0) {
            setRGB0(p, 0x80, 0, 0);
        } else if (r->palette == 1) {
            setRGB0(p, 0x80, 0x40, 0);
        } else if (r->palette == 2) {
            setRGB0(p, 0, 0, 0x80);
        } else {
            setRGB0(p, 0xFF, 0xFF, 0xFF);
        }
        p->clut = 0x7F9B;
        p->x0 = r->x + 0x1C;
        if (kind == 0x10)
            p->y0 = r->y - 0xA;
        else
            p->y0 = r->y + 0xA;
        p->u0 = 0x1C;
        p->v0 = 0;
        p->w = 0x4A;
        p->h = 9;
        addPrim(ot, p);
        panelPacketLists[2]++;
    }
#endif
    dm = (DR_TPAGE *)(panelPacketBase + 0x1A8 + panelPacketLists[3] * 8);
    setlen(dm, 1);
    dm->code[0] = 0xE1000636;
    addPrim(ot, dm);
    panelPacketLists[3]++;
    p++;
    if (r->palette == 0) {
        setRGB0(p, 0x80, 0, 0);
    } else if (r->palette == 1) {
        setRGB0(p, 0x80, 0x40, 0);
    } else if (r->palette == 2) {
        setRGB0(p, 0, 0, 0x80);
    } else {
        setRGB0(p, 0xFF, 0xFF, 0xFF);
    }
    p->clut = 0x7F9B;
    p->x0 = r->x;
    p->y0 = r->y;
    p->u0 = 0;
    p->v0 = 0xA;
    p->w = 0x84;
    p->h = 9;
    addPrim(ot, p);
    panelPacketLists[2]++;
    dm++;
    setlen(dm, 1);
    dm->code[0] = 0xE1000616;
    addPrim(ot, dm);
    panelPacketLists[3]++;
end:
    return arg0->active;
}

void resetPanelSelection(void)
{
    panelSelection.choiceIndex = -1;
    panelSelection.ticksRemaining = 0;
    panelSelection.firstMessage.active = 0;
    panelSelection.secondMessage.active = 0;
}

void selectPanelMessagePair(s32);
s32 checkMissionBoundary(s32);

void updatePanelSelection(Unk80063E4C *state)
{
    Unk800BCE4C *player = sceneObjectSlots[0];
    u8 active = 0;
    int a, b;

    if (objectViewState.warningFlags & 2)
        selectPanelMessagePair(1);
    else if (objectViewState.warningFlags & 1)
        selectPanelMessagePair(2);
    else if (state->damageAndAuthorityFlags & 7) {
        selectPanelMessagePair(0);
#ifndef REGION_INTERNATIONAL
        if (state->damageAndAuthorityFlags & 2)
            requestPanelCue(1, 60, 0);
        if (state->damageAndAuthorityFlags & 4)
            requestPanelCue(2, 60, 0);
#endif
    } else if (checkMissionBoundary(0) == 1 && CURRENT_MISSION != 32 &&
               CURRENT_MISSION != 47 && CURRENT_MISSION != 53) {
        selectPanelMessagePair(3);
    } else if (player->position.vy < missionParameters->panel4YThreshold) {
        selectPanelMessagePair(4);
    } else if (state->damageAndAuthorityFlags & 0x18) {
        selectPanelMessagePair(5);
    } else if (state->groundClearance < -missionParameters->panel6YThreshold ||
               ((CURRENT_MISSION == 42 || CURRENT_MISSION == 58) &&
                player->position.vy > missionParameters->panel6YThreshold)) {
        active = 1;
        if (++panelSelectionTicks >= 30)
            selectPanelMessagePair(6);
    } else if (!state->count && (gameDisplayState->input.pressed & 0x1000)) {
        selectPanelMessagePair(7);
    } else if (missionPhaseState->eventFlags & 8) {
        selectPanelMessagePair(8);
    } else if (gameDisplayState->input.held & 0x80000000) {
        if (gameDisplayState->input.pressed & 0x80000000)
            playGameSample(0x37);
        selectPanelMessagePair(9);
    } else if ((missionPhaseState->eventFlags & 0x10) && CURRENT_MISSION == 3 && !stageScene->sceneArgument) {
        selectPanelMessagePair(10);
    }
    if (!active)
        panelSelectionTicks = 0;
    if (!state->count)
        missionPhaseState->eventFlags |= 0x20;
    else
        missionPhaseState->eventFlags &= ~0x20;
    if (panelSelection.choiceIndex != -1) {
        a = stepAndDrawHudMessage(&panelSelection.firstMessage);
        b = stepAndDrawHudMessage(&panelSelection.secondMessage);
        if (~gameDisplayState->flags & 0x20000000)
            panelSelection.ticksRemaining--;
        if (!a && !b && !panelSelection.ticksRemaining)
            panelSelection.choiceIndex = -1;
    }
}

void selectPanelMessagePair(s32 arg0)
{
    Unk800C7180 *p = &panelSelection;
    PanelIndicator *q;
    Unk800B149C *t;
    s32 v, v2;

    if (panelSelection.choiceIndex == -1 || arg0 < panelSelection.choiceIndex) {
        t = &panelChoices[arg0];
        panelSelection.choiceIndex = arg0;
        p->ticksRemaining = t->durationTicks;
        p->firstMessage.active = 1;
        v = t->firstLayoutIndex;
        q = &p->firstMessage;
        q->elapsedTicks = 0;
        q->layoutIndex = v;
        p->secondMessage.active = 1;
        v2 = t->secondLayoutIndex;
        q = &p->secondMessage;
        q->elapsedTicks = 0;
        q->layoutIndex = v2;
    }
}

void clearHudCueMessage(void)
{
    hudCueMessage.cue.active = 0;
}

void drawHudCueMessage(void)
{
    stepAndDrawHudMessage(&hudCueMessage.cue);
}

void startHudCueMessage(s32 arg0)
{
    PanelIndicator *p;

    hudCueMessage.cue.active = 1;
    p = &hudCueMessage.cue;
    p->layoutIndex = arg0 + 12;
    p->elapsedTicks = 0;
}

typedef struct {
    LINE_F3 path[128];
    LINE_F2 line[128];
    POLY_F3 triangle[4];
} HudPrimitives;

typedef struct { int buffers[2]; int count[3]; } HudLists;
#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(HudPrimitives) == 0x1450, "HUD packet allocation");
_Static_assert(__builtin_offsetof(HudPrimitives, line) == 0xC00, "HUD lines");
_Static_assert(__builtin_offsetof(HudPrimitives, triangle) == 0x1400, "HUD triangles");
_Static_assert(sizeof(HudLists) == 0x14, "HUD buffer selection and counts");
#endif

#define HUD_PRIMS ((HudPrimitives *)guidancePacketBase)

void initGuidancePackets(void)
{
    s32 i, k;

    guidancePacketLists = allocResidentBytes(sizeof(HudLists));
    for (k = 0; k < 2; k++) {
        guidancePacketBase = (int)allocResidentBytes(sizeof(HudPrimitives));
        ((HudLists *)guidancePacketLists)->buffers[k] = guidancePacketBase;
        for (i = 0; i < 128; i++) {
            setLineF3(&HUD_PRIMS->path[i]);
            (HUD_PRIMS->path + i)->r0 = 0;
            (HUD_PRIMS->path + i)->g0 = 255;
            (HUD_PRIMS->path + i)->b0 = 0;
            setSemiTrans(&HUD_PRIMS->path[i], 1);
        }
        for (i = 0; i < 128; i++) {
            setLineF2(&HUD_PRIMS->line[i]);
            setSemiTrans(&HUD_PRIMS->line[i], 1);
        }
        for (i = 0; i < 4; i++) {
            setPolyF3(&HUD_PRIMS->triangle[i]);
            (HUD_PRIMS->triangle + i)->r0 = 0;
            (HUD_PRIMS->triangle + i)->g0 = 255;
            (HUD_PRIMS->triangle + i)->b0 = 0;
            setSemiTrans(&HUD_PRIMS->triangle[i], 1);
        }
    }
}
#undef HUD_PRIMS

void drawGuidanceHud(Unk80063E4C *arg0)
{
    MissionActorGroup *r = &missionActorGroups[missionActorGroupIndex];
    u8 m;

    beginGuidancePackets();
    if (!(getPlayerControlFlags() & 0x240)) {
        m = r->mode;
        if (m == 0 || m == 1) {
            drawChasePathAndOffsets(arg0);
        } else if (m == 2 || m == 3) {
            drawChaseBarsAndDiamonds(arg0);
        } else if (m == 5 || m == 6) {
#ifndef REGION_INTERNATIONAL
            guidanceHudNoOp(arg0);
#endif
        } else if (m == 4) {
            drawRollAndPitchGuidance(arg0);
        }
    }
    linkGuidancePackets();
}

void beginGuidancePackets(void)
{
    int *p = guidancePacketLists;
    GameDisplayState *q = gameDisplayState;
    int *r;
    int t;

    p[4] = 0;
    p[3] = 0;
    p[2] = 0;
    t = q->displayBufferIndex;
    r = p + t;
    guidancePacketBase = *r;
}

void linkGuidancePackets(void)
{
    u_long *ot = stageScene->activeOrderingTable;
    s32 i;

    for (i = 0; i < guidancePacketLists[2]; i++)
        addPrim(ot, &((Unk800BCFE4 *)guidancePacketBase)[i]);
    for (i = 0; i < guidancePacketLists[3]; i++)
        addPrim(ot, &((Unk800BCFE4_0C00 *)guidancePacketBase)->guidanceLines[i]);
    for (i = 0; i < guidancePacketLists[4]; i++)
        addPrim(ot, &((Unk800BCFE4_1400s *)guidancePacketBase)->arrowTriangles[i]);
}

void appendChasePathCorner(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void appendChasePathCenter(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void appendGuidanceArrow(s32 arg0, s16 arg1, s16 arg2);

void drawChasePathAndOffsets(Unk80063E4C *arg0)
{
    MATRIX m;
    SVECTOR sv;
    int sxy[4];
    VECTOR v;
    VECTOR out;
    SVECTOR ang;
    long p;
    long flag;
    Unk800BCE4C *e;
    ChaseView *view;
    HudLineOrTile *l;
    s32 i;
    s32 j;
    s32 t;
    s16 d;
    s32 x;
    s32 y;
    s16 *py;

    view = arg0->chaseView;
    e = sceneObjectSlots[0];
    v.vx = (view->pose.position.vx - stageScene->activeCamera->positionX) >> 12;
    v.vy = (view->pose.position.vy - stageScene->activeCamera->positionY) >> 12;
    v.vz = (view->pose.position.vz - stageScene->activeCamera->positionZ) >> 12;
    if (CURRENT_MISSION == 0x19) {
        v.vx += rsin(view->pose.rotation.vy) >> 3;
        v.vz += rcos(view->pose.rotation.vy) >> 3;
    } else {
        v.vx += rsin(view->pose.rotation.vy) >> 8;
        v.vz += rcos(view->pose.rotation.vy) >> 8;
    }
    ApplyMatrixLV(&stageScene->viewMatrix, &v, &out);
    m.t[0] = out.vx;
    m.t[1] = out.vy;
    m.t[2] = out.vz;
    buildYxzRotationQ12(&view->pose.rotation, &m);
    SetMulMatrix(&stageScene->viewMatrix, &m);
    SetTransMatrix(&m);
    for (i = 0; i < 0x10; i++) {
        for (j = 0; j < 3; j++) {
            sv.vx = hudLeftX[j];
            sv.vy = hudCornerY[j] - i * i * 8;
            sv.vz = -i * 0x400 + hudCornerZ[j];
            RotTransPers(&sv, &sxy[j], &p, &flag);
            if (flag < 0)
                goto next0; /* FAKE(goto): a failed projection skips the call after the inner loop; a flag would be tested again */
        }
        appendChasePathCorner(sxy[0], sxy[1], sxy[2], i);
    next0:;
    }
    for (i = 0; i < 0x10; i++) {
        for (j = 0; j < 3; j++) {
            sv.vx = hudRightX[j];
            sv.vy = hudCornerY[j] - i * i * 8;
            sv.vz = -i * 0x400 + hudCornerZ[j];
            RotTransPers(&sv, &sxy[j], &p, &flag);
            if (flag < 0)
                goto next1;
        }
        appendChasePathCorner(sxy[0], sxy[1], sxy[2], i);
    next1:;
    }
    for (i = 0; i < 0x10; i++) {
        for (j = 0, py = hudEndY; j < 4; py++, j++) {
            sv.vx = hudEndX[j];
            sv.vy = *py - i * i * 8;
            sv.vz = -i * 0x400;
            RotTransPers(&sv, &sxy[j], &p, &flag);
            if (flag < 0)
                goto next2;
        }
        appendChasePathCenter(sxy[0], sxy[1], sxy[2], sxy[3]);
    next2:;
    }
    /* The moving cross uses the player offset transformed here. The
     * direction cues below use the stored relative pose. */
    ang = view->pose.rotation;
    ang.vy = 0x4000 - ang.vy;
    v.vx = (sceneObjectSlots[0]->position.vx - view->pose.position.vx) >> 12;
    v.vy = (sceneObjectSlots[0]->position.vy - view->pose.position.vy) >> 12;
    v.vz = (sceneObjectSlots[0]->position.vz - view->pose.position.vz) >> 12;
    buildYxzRotationQ12(&ang, &m);
    ApplyMatrixLV(&m, &v, &out);
    t = (angleAtan2(view->delta.pos.vx >> 12, -view->delta.pos.vz >> 12) * 2 +
         (u16)view->delta.rot.vy) & 0x3FFF;
    if (t > 0x200 && t < 0x2000) {
        if (t > 0x800) {
            if (!(stageScene->sceneTicks & 0x7F))
                startHudCueMessage(0xD);
        }
        appendGuidanceArrow(0, 0x50, 0x78);
    } else if (t >= 0x2000 && t < 0x3E00) {
        if (t < 0x3800) {
            if (!(stageScene->sceneTicks & 0x7F))
                startHudCueMessage(0xC);
        }
        appendGuidanceArrow(1, 0xF0, 0x78);
    }
    if (view->result == 1) {
        if (!(stageScene->sceneTicks & 0x7F))
            startHudCueMessage(3);
    } else {
        d = (u16)e->rotation.vx - angleAtan2(view->delta.pos.vy >> 12, -view->delta.pos.vz >> 12);
        if (d > 0x200 && view->distance > 0x800 && view->distance < 0x4000) {
            if (view->delta.pos.vz < 0 && d > 0x800) {
                if ((stageScene->sceneTicks & 0x7F) == 0x40)
                    startHudCueMessage(0xB);
            }
            appendGuidanceArrow(3, 0xA0, 0xB4);
        } else if (arg0->groundClearance <= 0xFFFFF || d < -0x200) {
            if ((stageScene->sceneTicks & 0x7F) == 0x40)
                startHudCueMessage(0xA);
            appendGuidanceArrow(2, 0xA0, 0x3C);
        }
    }
    x = -out.vx / 100;
    if (x > 0x40)
        x = 0x40;
    if (x < -0x40)
        x = -0x40;
    y = (-out.vy - 0x46) / 100;
    if (y > 0x40)
        y = 0x40;
    if (y < -0x40)
        y = -0x40;
    l = (HudLineOrTile *)(guidancePacketBase + 0xC00 + guidancePacketLists[3] * 16);
    l->r0 = 0;
    l->g0 = 0xFF;
    l->b0 = 0;
    l->x0 = l->x1OrWidth = x + 0xA0;
    l->y0 = 100;
    l->y1OrHeight = 0x8C;
    guidancePacketLists[3]++;
    l++;
    l->r0 = 0;
    l->g0 = 0xFF;
    l->b0 = 0;
    l->x0 = 0x8C;
    l->x1OrWidth = 0xB4;
    l->y0 = l->y1OrHeight = y + 0x78;
    guidancePacketLists[3]++;
    l++;
    l->r0 = 0;
    l->g0 = 0x40;
    l->b0 = 0;
    l->x0 = l->x1OrWidth = 0xA0;
    l->y0 = 100;
    l->y1OrHeight = 0x8C;
    guidancePacketLists[3]++;
    l++;
    l->r0 = 0;
    l->g0 = 0x40;
    l->b0 = 0;
    l->x0 = 0x8C;
    l->x1OrWidth = 0xB4;
    l->y0 = l->y1OrHeight = 0x78;
    guidancePacketLists[3]++;
}

/* Distance gates the cues. The two bars and diamond still track the
 * relative X, Y and Z offsets at close range. */
s32 drawChaseBarsAndDiamonds(Unk80063E4C *arg0)
{
    ChaseView *view = arg0->chaseView;
    Unk800BCE4C *e = sceneObjectSlots[0];
    HudLineOrTile *l;
    s32 t;
    s16 d;
    s32 v;

    if (getPlayerControlFlags() & 0x80)
        return 0;
    if (view->distance > 0x2000) {
        t = ((u16)e->rotation.vy +
             angleAtan2(view->delta.pos.vx >> 12, -view->delta.pos.vz >> 12)) & 0x3FFF;
        d = t;
        if (t >= 0x2000)
            d = t | 0xC000;
        if (d > 0x100) {
            if (d > 0x400) {
                if (!(stageScene->sceneTicks & 0x7F))
                    startHudCueMessage(0xD);
            }
            appendGuidanceArrow(0, 0x50, 0x78);
        } else if (d < -0x100) {
            if (d < -0x400) {
                if (!(stageScene->sceneTicks & 0x7F))
                    startHudCueMessage(0xC);
            }
            appendGuidanceArrow(1, 0xF0, 0x78);
        }
        if (view->delta.pos.vy > 0 && e->rotation.vx < 0) {
            if (e->rotation.vx < -0x800) {
                if ((stageScene->sceneTicks & 0x7F) == 0x40)
                    startHudCueMessage(0xA);
            }
            appendGuidanceArrow(2, 0xA0, 0x3C);
        }
        if (view->delta.pos.vy < -1 && e->rotation.vx > 0) {
            if (e->rotation.vx > 0x800) {
                if ((stageScene->sceneTicks & 0x7F) == 0x40)
                    startHudCueMessage(0xB);
            }
            appendGuidanceArrow(3, 0xA0, 0xB4);
        }
    }
    v = view->delta.pos.vx >> 12;
    v = v / 50;
    v = -v;
    if (v > 0x40)
        v = 0x40;
    if (v < -0x40)
        v = -0x40;
    l = (HudLineOrTile *)(guidancePacketBase + 0xC00 + guidancePacketLists[3] * 16);
    if (v == 0) {
        l->r0 = 0;
        l->g0 = 0;
        l->b0 = 0xFF;
    } else {
        l->r0 = 0;
        l->g0 = 0xFF;
        l->b0 = 0;
    }
    l->x0 = v + 0xA0;
    l->y0 = 0x9C;
    l->x1OrWidth = v + 0xA0;
    l->y1OrHeight = 0xCC;
    guidancePacketLists[3]++;
    v = view->delta.pos.vy >> 12;
    v = v / 80;
    v = -v;
    if (v > 0x40)
        v = 0x40;
    if (v < -0x40)
        v = -0x40;
    l++;
    if (v == 0) {
        l->r0 = 0;
        l->g0 = 0;
        l->b0 = 0xFF;
    } else {
        l->r0 = 0;
        l->g0 = 0xFF;
        l->b0 = 0;
    }
    l->x0 = 0x88;
    l->y0 = v + 0xB4;
    l->x1OrWidth = 0xB8;
    l->y1OrHeight = v + 0xB4;
    guidancePacketLists[3]++;
    v = view->delta.pos.vz >> 12;
    v = v / 150;
    v = -v;
    if (v > 0x18)
        v = 0x18;
    if (v < -0x18)
        v = -0x18;
    l++;
    if (v == 0) {
        l->r0 = 0;
        l->g0 = 0;
        l->b0 = 0xFF;
    } else {
        l->r0 = 0;
        l->g0 = 0xFF;
        l->b0 = 0;
    }
    l->x0 = 0xA0;
    l->y0 = 0x9C - v;
    l->x1OrWidth = v + 0xB8;
    l->y1OrHeight = 0xB4;
    guidancePacketLists[3]++;
    l++;
    if (v == 0) {
        l->r0 = 0;
        l->g0 = 0;
        l->b0 = 0xFF;
    } else {
        l->r0 = 0;
        l->g0 = 0xFF;
        l->b0 = 0;
    }
    l->x0 = v + 0xB8;
    l->y0 = 0xB4;
    l->x1OrWidth = 0xA0;
    l->y1OrHeight = v + 0xCC;
    guidancePacketLists[3]++;
    l++;
    if (v == 0) {
        l->r0 = 0;
        l->g0 = 0;
        l->b0 = 0xFF;
    } else {
        l->r0 = 0;
        l->g0 = 0xFF;
        l->b0 = 0;
    }
    l->x0 = 0xA0;
    l->y0 = v + 0xCC;
    l->x1OrWidth = 0x88 - v;
    l->y1OrHeight = 0xB4;
    guidancePacketLists[3]++;
    l++;
    if (v == 0) {
        l->r0 = 0;
        l->g0 = 0;
        l->b0 = 0xFF;
    } else {
        l->r0 = 0;
        l->g0 = 0xFF;
        l->b0 = 0;
    }
    l->x0 = 0x88 - v;
    l->y0 = 0xB4;
    l->x1OrWidth = 0xA0;
    l->y1OrHeight = 0x9C - v;
    guidancePacketLists[3]++;
    l++;
    if (v == 0) {
        l->r0 = 0;
        l->g0 = 0;
        l->b0 = 0xFF;
    } else {
        l->r0 = 0;
        l->g0 = 0xFF;
        l->b0 = 0;
    }
    l->x0 = 0xA0;
    l->y0 = 0x9C;
    l->x1OrWidth = 0xB8;
    l->y1OrHeight = 0xB4;
    guidancePacketLists[3]++;
    l++;
    if (v == 0) {
        l->r0 = 0;
        l->g0 = 0;
        l->b0 = 0xFF;
    } else {
        l->r0 = 0;
        l->g0 = 0xFF;
        l->b0 = 0;
    }
    l->x0 = 0xB8;
    l->y0 = 0xB4;
    l->x1OrWidth = 0xA0;
    l->y1OrHeight = 0xCC;
    guidancePacketLists[3]++;
    l++;
    if (v == 0) {
        l->r0 = 0;
        l->g0 = 0;
        l->b0 = 0xFF;
    } else {
        l->r0 = 0;
        l->g0 = 0xFF;
        l->b0 = 0;
    }
    l->x0 = 0xA0;
    l->y0 = 0xCC;
    l->x1OrWidth = 0x88;
    l->y1OrHeight = 0xB4;
    guidancePacketLists[3]++;
    l++;
    if (v == 0) {
        l->r0 = 0;
        l->g0 = 0;
        l->b0 = 0xFF;
    } else {
        l->r0 = 0;
        l->g0 = 0xFF;
        l->b0 = 0;
    }
    l->x0 = 0x88;
    l->y0 = 0xB4;
    l->x1OrWidth = 0xA0;
    l->y1OrHeight = 0x9C;
    guidancePacketLists[3]++;
    return 0;
}

#ifndef REGION_INTERNATIONAL
void guidanceHudNoOp(Unk80063E4C *arg0)
{
}
#endif

/* Mode 4 compares roll and pitch against separate limits. */
void drawRollAndPitchGuidance(Unk80063E4C *arg0)
{
    Unk800BCE4C *plane = *sceneObjectSlots;
    int angle = plane->rotation.vz;
    int pitchError;
    short offset;
    HudLineOrTile *line;

    if (angle >= 0x1C8) {
        appendGuidanceArrow(2, 0x50, 0x78);
        appendGuidanceArrow(3, 0xF0, 0x78);
    }
    if (angle < -0x1C7) {
        appendGuidanceArrow(3, 0x50, 0x78);
        appendGuidanceArrow(2, 0xF0, 0x78);
    }
    pitchError = 0x71C - (unsigned short)plane->rotation.vx;
    angle = (short)pitchError;
    if (angle >= 0xE4) {
        appendGuidanceArrow(2, 0xA0, 0x3C);
    }
    if (angle < -0xE3) {
        appendGuidanceArrow(3, 0xA0, 0xB4);
    }
    offset = (short)angleSinTable[(-angle) & 0x3FFF] >> 8;
    line = &((Unk800BCFE4_0C00 *)guidancePacketBase)->guidanceLines[guidancePacketLists[3]];
    if ((unsigned short)(pitchError + 0xE3) >= 0x1C7) {
        line->r0 = 0x80;
        line->g0 = 0;
        line->b0 = 0;
    } else {
        line->r0 = 0;
        line->g0 = 0x80;
        line->b0 = 0;
    }
    line->x0 = 0x8C;
    line->y0 = offset + 0x78;
    line->x1OrWidth = 0xB4;
    line->y1OrHeight = offset + 0x78;
    line++;
    guidancePacketLists[3]++;
    line->r0 = 0;
    line->g0 = 0x40;
    line->b0 = 0;
    line->x0 = 0x8C;
    line->y0 = 0x78;
    line->x1OrWidth = 0xB4;
    line->y1OrHeight = 0x78;
    guidancePacketLists[3]++;
    line++;
    line->r0 = 0;
    line->g0 = 0x20;
    line->b0 = 0;
    line->x0 = 0x8C;
    line->y0 = 0x73;
    line->x1OrWidth = 0xB4;
    line->y1OrHeight = 0x73;
    guidancePacketLists[3]++;
    line++;
    line->r0 = 0;
    line->g0 = 0x20;
    line->b0 = 0;
    line->x0 = 0x8C;
    line->y0 = 0x7D;
    line->x1OrWidth = 0xB4;
    line->y1OrHeight = 0x7D;
    guidancePacketLists[3]++;
}

void appendChasePathCorner(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    Unk800BCFE4 *p = &((Unk800BCFE4 *)guidancePacketBase)[guidancePacketLists[2]];
    s32 t = *(s32 *)&stageScene->sceneTicks; /* FAKE(var): read as a word before the stores; in place it is read as a byte after them */
    /* FAKE(var): the three words go through a walking pointer; as members
       their stores sink below the reload of the count. */
    s32 *q;

    p->r0 = 0;
    p->b0 = 0;
    p->g0 = ((t + arg3) & 0xF) << 4;
    q = p->packedScreenPoints;
    *q++ = arg0;
    *q++ = arg1;
    *q = arg2;
    guidancePacketLists[2]++;
}

void appendChasePathCenter(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    Unk800BCFE4 *p = &((Unk800BCFE4 *)guidancePacketBase)[guidancePacketLists[2]];
    s32 *q;

    p->r0 = 0;
    p->g0 = 0xFF;
    p->b0 = 0;
    q = p->packedScreenPoints;
    *q++ = arg0;
    *q++ = arg1;
    *q = arg3;
    guidancePacketLists[2]++;
    p++;
    p->r0 = 0;
    p->g0 = 0xFF;
    p->b0 = 0;
    q = p->packedScreenPoints;
    *q++ = arg0;
    *q++ = arg2;
    *q = arg3;
    guidancePacketLists[2]++;
}

void appendGuidanceArrow(s32 arg0, s16 arg1, s16 arg2)
{
    s8 *t = hudMarkerOffsets[arg0];
    Unk800BCFE4_1400 *p = (Unk800BCFE4_1400 *)(guidancePacketBase + 0x1400 + guidancePacketLists[4] * 20);
    HudLineOrTile *q;

    p->x0 = arg1;
    p->y0 = arg2;
    p->x1 = arg1 + t[0];
    p->y1 = arg2 + t[1];
    p->x2 = arg1 + t[2];
    p->y2 = arg2 + t[3];
    guidancePacketLists[4]++;
    q = (HudLineOrTile *)(guidancePacketBase + 0xC00 + guidancePacketLists[3] * 16);
    q->r0 = 0;
    q->g0 = 0xFF;
    q->b0 = 0;
    q->x0 = arg1 + t[4];
    q->y0 = arg2 + t[5];
    q->x1OrWidth = arg1 + t[6];
    q->y1OrHeight = arg2 + t[7];
    guidancePacketLists[3]++;
}

s32 requestObjectLeveling(s32 arg0)
{
    Unk800BCE4C *e = sceneObjectSlots[arg0];
    ObjectController *p = &objectControllers[arg0];

    p->pendingTurn.vz = -e->rotation.vz;
    if (p->pendingTurn.vz != 0)
        return 1;
    p->pendingTurn.vx = -e->rotation.vx;
    return p->pendingTurn.vx != 0;
}

s32 stepDirectLeveling(s32 idx)
{
    Unk800BCE4C *p;
    PrimaryFlightProfile *params;
    ObjectController *q;
    s32 step, angle;
    s32 high, low;
    s32 bits;

    p = sceneObjectSlots[idx];
    q = objectControllers + idx;
    params = primaryObjectBindings[idx].flightParams;
    q->pendingTurn.vz = 0;
    q->pendingTurn.vy = 0;
    q->pendingTurn.vx = 0;

    angle = p->rotation.vz;
    bits = (u16)p->rotation.vz;
    if (angle != 0) {
        step = -angle;
        high = (s16)params->baseRollRate;
        if (high < step)
            step = high;
        low = -high;
        if (step < low)
            step = low;
        p->rotation.vz = bits + step;
        return 1;
    }

    angle = p->rotation.vx;
    bits = (u16)p->rotation.vx;
    if (angle != 0) {
        step = -angle;
        high = (s16)params->maxPitchRate;
        if (high < step)
            step = high;
        low = (s16)params->minPitchRate;
        if (step < low)
            step = low;
        p->rotation.vx = bits + step;
        return 1;
    }
    return 0;
}

s32 requestLocalGoalTurn(s32 arg0, VECTOR *arg1, s16 arg2, SVECTOR *arg3)
{
    Unk800BCE4C *e = sceneObjectSlots[arg0];
    ObjectController *p = &objectControllers[arg0];

    if (arg2 < 0x80)
        return 0;
    arg3->vx = angleAtan2(-arg1->vy, arg1->vz);
    arg3->vy = angleAtan2(arg1->vx, arg1->vz);
    if (arg2 < 0x300) {
        arg3->vz = -e->rotation.vz;
    } else if (arg2 >= 0x1FFF) {
        arg3->vz = 0;
    } else {
        arg3->vz = angleAtan2(arg1->vx, -arg1->vy);
        if (arg3->vx < 0) {
            if (arg3->vx >= -0x3FF) {
                if (arg3->vy < 0x200) {
                    if (arg3->vy >= -0x1FF)
                        arg3->vz += 0x2000;
                }
            }
        }
        arg3->vz &= 0x3FFF;
        arg3->vx &= 0x3FFF;
        if (arg3->vz >= 0x2000)
            arg3->vz -= 0x4000;
        if (arg3->vx >= 0x2000)
            arg3->vx -= 0x4000;
    }
    p->pendingTurn.vz = arg3->vz;
    if ((u16)(arg3->vz + 0x7F) < 0xFF) {
        p->pendingTurn.vx = arg3->vx;
        if ((u16)(arg3->vx + 0x7F) < 0xFF)
            p->pendingTurn.vy = arg3->vy;
    }
    return 1;
}

s32 requestPitchForHeight(s32 arg0, VECTOR *arg1)
{
    Unk800BCE4C *e = sceneObjectSlots[arg0];
    ObjectController *p = &objectControllers[arg0];
    s32 ang;
    s32 lim;

    p->pendingTurn.vz = -e->rotation.vz;
    if (p->pendingTurn.vz != 0)
        return 1;
    ang = angleAtan2(-((arg1->vy - e->position.vy) >> 12), 0x800);
    lim = primaryObjectBindings[arg0].flightParams->heightPitchLimit;
    if (lim == 0)
        lim = 0xE38;
    if (ang > lim)
        ang = lim;
    lim = -lim;
    if (ang < lim)
        ang = lim;
    if (ang > 0 && ang < 8)
        ang = 8;
    if (ang < 0 && ang > -8)
        ang = -8;
    p->pendingTurn.vx = ang - e->rotation.vx;
    return 1;
}

s32 stepBankedHeading(s32 index, VECTOR *target)
{
    PrimaryFlightProfile *params = primaryObjectBindings[index].flightParams;
    Unk800BCE4C *entity = sceneObjectSlots[index];
    ObjectController *state = &objectControllers[index];
    s16 limit = params->bankAngleLimit;
    s16 delta;
    s16 turn;
    s16 step;
    s32 signedStep;

    if ((s16)params->bankAngleLimit > 0x1000)
        limit = 0x1000;
    if (limit == 0)
        limit = 0x1000;
    turn = (angleAtan2((target->vx - entity->position.vx) >> 12,
                       (target->vz - entity->position.vz) >> 12) - (u16)entity->rotation.vy) & 0x3FFF;
    delta = turn;
    if (delta == 0)
        return 0;
    /* Sign-extend the wrapped 14-bit turn before clamping. */
    if (turn >= 0x2000)
        delta |= 0xC000;
    if (delta < -limit)
        delta = -limit;
    else if (limit < delta)
        delta = limit;
    state->pendingTurn.vz = delta - entity->rotation.vz;
    step = ((s16)params->maxPitchRate * entity->rotation.vz) >> 12;
    signedStep = step;
    if ((signedStep < 0 ? -signedStep : signedStep) < params->yawStep) {
        if (signedStep < 0)
            step = -params->yawStep;
        else
            step = params->yawStep;
    }
    if (__builtin_abs(delta) < __builtin_abs(step))
        step = delta;
    entity->rotation.vy += step;
    return 1;
}

void foldObjectAngles(unsigned short *a0)
{
    if ((short)a0[0] >= 0x1001) {
        a0[0] = 0x2000 - (short)a0[0];
        a0[1] = a0[1] + 0x2000;
        a0[2] = a0[2] + 0x2000;
    }
    if ((short)a0[0] < -0x1000) {
        a0[0] = -0x2000 - (short)a0[0];
        a0[1] = a0[1] + 0x2000;
        a0[2] = a0[2] + 0x2000;
    }
    if ((short)a0[1] >= 0x2000) {
        a0[1] = a0[1] - 0x4000;
    }
    if ((short)a0[1] < -0x2000) {
        a0[1] = a0[1] + 0x4000;
    }
    if ((short)a0[2] >= 0x2000) {
        a0[2] = a0[2] - 0x4000;
    }
    if ((short)a0[2] < -0x2000) {
        a0[2] = a0[2] + 0x4000;
    }
}

s32 updateObjectRollRate(s32 index, s32 distance)
{
    PrimaryObjectBinding *h = primaryObjectBindings;
    ObjectController *p = &objectControllers[index];
    PrimaryFlightProfile *q = h[index].flightParams;
    s32 scale = h[index].behaviorParams->responseScale + 1;
    s32 speed = (s16)q->baseRollRate;
    s16 limit = (speed * 3 + ((speed * scale) >> 3)) >> 2;

    int negativeStep;
    int positiveStep;

    if (distance >= 0) {
        u16 v = p->rollRate;
        if ((s16)v < -1) {
            p->rollRate = (s16)v >> 1;
        } else if ((s16)v * 2 >= distance) {
            p->rollRate = distance >> 1;
        } else {
            positiveStep = distance;
            if (distance >= limit)
                positiveStep = limit;
            p->rollRate = v + 1 + ((positiveStep * scale) >> 8);
        }
        if (limit < p->rollRate)
            p->rollRate = limit;
    } else {
        u16 v = p->rollRate;
        if ((s16)v > 0) {
            p->rollRate = (s16)v >> 1;
        } else if (distance >= (s16)v * 2) {
            p->rollRate = distance >> 1;
        } else {
            negativeStep = -limit < distance ? distance : -limit;
            p->rollRate = v + ((negativeStep * scale) >> 8);
        }
        if (-limit > p->rollRate)
            p->rollRate = -limit;
    }
    return p->rollRate;
}

s32 updateObjectPitchRate(s32 index, s32 distance)
{
    ObjectController *p = &objectControllers[index];
    PrimaryFlightProfile *q = primaryObjectBindings[index].flightParams;

    if (distance >= 0) {
        u16 s = p->pitchRate;
        if ((s16)s < -1) {
            p->pitchRate = (s16)s >> 1;
        } else if ((s16)s * 2 >= distance) {
            p->pitchRate = distance >> 1;
        } else {
            s32 step = distance;
            if (distance >= (s16)q->maxPitchRate)
                step = (s16)q->maxPitchRate;
            if (primaryObjectBindings[index].behaviorParams->responseScale >= (stageScene->sceneTicks & 3))
                p->pitchRate = s + 1 + (step >> 4);
        }
        if (p->pitchRate > (s16)q->maxPitchRate)
            p->pitchRate = q->maxPitchRate;
    } else {
        u16 s = p->pitchRate;
        if ((s16)s > 0) {
            p->pitchRate = (s16)s >> 1;
        } else if (distance >= (s16)s * 2) {
            p->pitchRate = distance >> 1;
        } else {
            if (distance <= (s16)q->minPitchRate)
                distance = (s16)q->minPitchRate;
            if (primaryObjectBindings[index].behaviorParams->responseScale >= (stageScene->sceneTicks & 3))
                p->pitchRate = s + (distance >> 4);
        }
        if (p->pitchRate < (s16)q->minPitchRate)
            p->pitchRate = q->minPitchRate;
    }
    return p->pitchRate;
}

s32 updateObjectYawRate(s32 arg0, s32 arg1)
{
    ObjectController *p = &objectControllers[arg0];
    PrimaryFlightProfile *e = primaryObjectBindings[arg0].flightParams;

    if (arg1 == 0) {
        p->yawRate = 0;
    } else if (arg1 > 0) {
        if (arg1 < e->yawStep)
            p->yawRate = arg1;
        else
            p->yawRate = e->yawStep;
    } else {
        if (-e->yawStep >= arg1)
            p->yawRate = -e->yawStep;
        else
            p->yawRate = arg1;
    }
    return p->yawRate;
}

void applyPendingObjectTurn(s32 arg0)
{
    Unk800BCE4C *e = sceneObjectSlots[arg0];
    ObjectController *p = &objectControllers[arg0];
    ObjectSlotState *q = objectSlotState[arg0];
    s32 v;

    if (q != 0 && q->playerDistance < 0x4000) {
        if (p->pendingTurn.vx >= 0x800)
            e->modelFlags |= 8;
        {
            s32 w = p->pendingTurn.vz;
            if (w < 0)
                w = -w;
            if (w >= 0x1000)
                e->modelFlags |= 8;
        }
        if (p->pendingTurn.vx == 0 && p->pendingTurn.vz == 0)
            e->modelFlags &= ~8;
    } else {
        e->modelFlags &= ~8;
    }
    v = updateObjectPitchRate(arg0, p->pendingTurn.vx);
    if (v != 0) {
        e->orientationDelta.vx = v;
        e->motionAndHitFlags |= 0x800000;
        p->pendingTurn.vx -= v;
    }
    v = updateObjectRollRate(arg0, p->pendingTurn.vz);
    if (v != 0) {
        e->rotation.vz += v;
        p->pendingTurn.vz -= v;
    }
    v = updateObjectYawRate(arg0, p->pendingTurn.vy);
    if (v != 0) {
        e->orientationDelta.vy = v;
        e->motionAndHitFlags |= 0x800000;
        p->pendingTurn.vy -= v;
    }
    foldObjectAngles((unsigned short *)&e->rotation);
}
