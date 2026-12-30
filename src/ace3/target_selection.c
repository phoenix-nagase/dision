#include "ace3/hud_render.h"

PrimaryObjectBinding *primaryObjectBindings;

/* GP-relative declarations for the HUD and targeting state. */
int targetSelectionTicks;
ApproachVoiceState approachWarningVoice;
#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(ApproachVoiceState) == 8, "voice slot extent");
_Static_assert(__builtin_offsetof(ApproachVoiceState, voiceIndex) == 3, "voice index");
#endif

/* Shared with other units, which define them the same way. */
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

void drawMissionHud(MissionHudFrame *hudFrame)
{
    updateHudWarningColors(hudFrame);
    drawMissionScore(hudFrame);
    drawHudPanel(hudFrame);
    drawRadarHud(hudFrame);
    drawTargetHud(hudFrame);
    drawAvionicsHud(hudFrame);
    drawFlightHud(hudFrame);
    if (stageScene->sceneState & 0x800)
        drawGuidanceHud(hudFrame);
}

void updateHudWarningColors(MissionHudFrame *hudFrame)
{
    SharedHudState *p = &sharedHudState;

    if (hudFrame->damageAndAuthorityFlags & 7)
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

void updatePlayerTargeting(TargetingFrame *frame)
{
    ObjectViewState *view;

    updatePlayerTargetSelection();
    updateApproachWarning();
    frame->cameraTargetSlot = updateCameraTargetSlot();
    frame->lockedTargetSlot = getLockedTargetSlot();
    view = &objectViewState;
    view->targetAngleLimit = frame->targetHalfAngle;
    if (shouldUseAlternateWeapon() == 0)
        view->targetRangeLimit = frame->primaryTargetRange;
    else
        view->targetRangeLimit = frame->alternateTargetRange;
}

s32 projectTargetMarkers(void);
void updateTargetHud(void);
int updatePanelTransition(void);
s32 updatePanelPortrait(void);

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

void drawMissionScore(MissionHudFrame *hudFrame)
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

s32 cycleTarget(s32 currentTarget, s32 dir, s32 filter)
{
    int scores[64];
    int i;
    u8 current = currentTarget;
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

s32 targetMarkerSizeFromDepth(s32 depth);

s32 projectTargetMarkers(void)
{
    MATRIX m;
    SVECTOR v;
    long p;
    long flag;
    s32 i;
    s32 d;
    s32 lim;
    SceneObject *e;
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

s32 targetMarkerSizeFromDepth(s32 depth)
{
    s32 v;

    if (depth > 0x1000)
        return 2;
    depth = 0x1000 - depth;
    depth = depth * depth >> 12;
    v = depth * 3 >> 9;
    if (v < 2)
        v = 2;
    if (v >= 0x19)
        v = 0x18;
    return v;
}

void setHudDigitSprite(s32 digit, s32 x, s32 y, s32 stripIndex, SPRT *sprite, s32 colorIndex)
{
    HudDigitStrip *t;
    s32 ten;

    if (stripIndex == 0) {
        t = digitStrip0;
    } else if (stripIndex == 1) {
        t = digitStrip1;
    } else {
        t = digitStrip2;
    }
    if (colorIndex == 0) {
        sprite->r0 = 0;
        sprite->g0 = 0x83;
        sprite->b0 = 0;
    } else if (colorIndex == 1) {
        sprite->r0 = 0x83;
        sprite->g0 = 0;
        sprite->b0 = 0;
    } else if (colorIndex == 2) {
        sprite->r0 = 0x83;
        sprite->g0 = 0x83;
        sprite->b0 = 0;
    } else if (colorIndex == 3) {
        sprite->r0 = 0x83;
        sprite->g0 = 0x83;
        sprite->b0 = 0x83;
    }
    ten = 10;
    if (digit == ten) {
        sprite->y0 = y + 3;
        sprite->w = 4;
        sprite->x0 = x;
        sprite->h = 3;
        sprite->u0 = 0;
        sprite->v0 = 0;
    } else if (digit == 11) {
        sprite->y0 = y + 2;
        sprite->w = 6;
        sprite->h = 2;
        sprite->x0 = x;
        sprite->u0 = 0x2C;
        sprite->v0 = ten;
    } else if (digit == -1) {
        sprite->w = 4;
        sprite->x0 = x;
        sprite->y0 = y;
        sprite->h = 6;
        sprite->u0 = 0x28;
        sprite->v0 = 6;
    } else {
        sprite->x0 = x;
        sprite->y0 = y;
        sprite->w = t->digitWidth;
        sprite->h = t->digitHeight;
        sprite->u0 = t->baseU + digit * t->digitWidth;
        sprite->v0 = t->baseV;
    }
}
