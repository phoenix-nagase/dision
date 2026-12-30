#include "ace3/hud_render.h"

HudCueMessage hudCueMessage;
PanelTransition panelTransition;
int *panelPacketLists;
int panelPacketBase;
u8 panelSelectionTicks;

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

void drawHudPanel(MissionHudFrame *state)
{
    beginPanelPackets();
    if ((stageScene->sceneState & 4) && (~gameDisplayState->flags & 0x20000000))
        updatePanelSelection(state);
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

void layoutPanelFrame(s32 slideOffset)
{
    PanelFrameSprite *r;
    HudLineOrTile *q;
    s32 a;
    s32 b;
    s32 t;

    r = (PanelFrameSprite *)panelPacketBase;
    r->r0 = sharedHudState.dimRed;
    r->g0 = sharedHudState.dimGreen;
    b = 0x140 - slideOffset;
    r->b0 = sharedHudState.dimBlue;
    r->x0 = 0x10F - slideOffset;
    r->y0 = PANEL_TOP_Y;
    r->u0 = (slideOffset != 0) ? 0x78 : 0xAA;
    r = (PanelFrameSprite *)(panelPacketBase + 0x14);
    r->r0 = sharedHudState.dimRed;
    r->g0 = sharedHudState.dimGreen;
    r->b0 = sharedHudState.dimBlue;
    r->x0 = b;
    r->y0 = PANEL_TOP_Y;
    t = 0;
    if (slideOffset >= 0xF)
        t = slideOffset - 0xE;
    a = 0x14E - slideOffset;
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
    q->x0 = 0x149 - slideOffset;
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

s32 setPanelPortrait(s32 portraitId, s32 baseX, s32 baseY)
{
    PortraitState *p;

    if (portraitId == 0) {
        hidePanelPortrait(1);
    } else {
        p = &panelState;
        portraitId--;
        if (p->portraitIndex != portraitId) {
            p->phase = 1;
            panelState.openingTick = 0;
            p->baseX = baseX;
            p->baseY = baseY;
            p->portraitIndex = portraitId;
        }
    }
}

void hidePanelPortrait(s32 animate)
{
    PortraitState *p = &panelState;
    s32 v = p->phase;

    panelState.openingTick = 0;
    if (v != 0) {
        if (animate == 1)
            p->phase = 3;
        else
            p->phase = 0;
        panelState.portraitIndex = 0xFF;
    }
}

s32 updatePanelPortrait(void)
{
    PortraitState *p;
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
} PortraitPacketBuffer;

s32 drawPanelPortrait(void)
{
    PortraitState *c = &panelState;
    PortraitPacketBuffer *b;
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
    p = &((PortraitPacketBuffer *)panelPacketBase)->windowQuad;
    p->r0 = sharedHudState.dimRed;
    p->g0 = sharedHudState.dimGreen;
    p->b0 = sharedHudState.dimBlue;
    setXYWH(p, x, y, c->windowWidth, c->windowHeight);
    p = &((PortraitPacketBuffer *)panelPacketBase)->portraitQuad;
    p->clut = (c->portraitIndex << 6) + getClut(0x160, 0xC8);
    setXYWH(p, x6, y3, w - 1, h - 1);
    setUVWH(p, (c->portraitIndex & 7) << 5, (c->portraitIndex >> 3) * 36 + 0x80, 0x1F, 0x23);
    w -= 2;
    if (w <= 0)
        w = 1;
    h -= 3;
    if (h <= 0)
        h = 1;
    b = (PortraitPacketBuffer *)panelPacketBase;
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

s32 stepAndDrawHudMessage(PanelIndicator *indicator)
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

    if (indicator->active == 0)
        return 0;
    if (indicator->layoutIndex == 0xFF)
        return 0;
    r = &hudMessageLayouts[indicator->layoutIndex];
    if (~gameDisplayState->flags & 0x20000000) {
        if (indicator->elapsedTicks == r->cueTick) {
            if (getDisplayMessageId() == 0xFF)
                playGameSample(r->cue);
        }
        indicator->elapsedTicks++;
        if (indicator->elapsedTicks >= r->duration)
            indicator->active = 0;
    }
#ifndef REGION_INTERNATIONAL
    kind = r->style & 0xF0;
#endif
    low = r->style & 0xF;
    if (!(low == 1 ? indicator->elapsedTicks & 6 : low == 2 ? indicator->elapsedTicks & 2 : 1))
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
    return indicator->active;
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

void updatePanelSelection(MissionHudFrame *state)
{
    SceneObject *player = sceneObjectSlots[0];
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

void selectPanelMessagePair(s32 choiceIndex)
{
    PanelMessageSelection *p = &panelSelection;
    PanelIndicator *q;
    PanelMessageChoice *t;
    s32 v, v2;

    if (panelSelection.choiceIndex == -1 || choiceIndex < panelSelection.choiceIndex) {
        t = &panelChoices[choiceIndex];
        panelSelection.choiceIndex = choiceIndex;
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

void startHudCueMessage(s32 cueIndex)
{
    PanelIndicator *p;

    hudCueMessage.cue.active = 1;
    p = &hudCueMessage.cue;
    p->layoutIndex = cueIndex + 12;
    p->elapsedTicks = 0;
}
