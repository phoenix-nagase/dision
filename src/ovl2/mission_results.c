#include "ovl2/results_menu.h"

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(Ovl2Snd) == 0x101C, "sound capture allocation");
_Static_assert(__builtin_offsetof(Ovl2Snd, capture) == 0x18, "capture offset");
_Static_assert(sizeof(MovieDecoderInit) == 0x48, "movie initializer");
_Static_assert(__builtin_offsetof(MovieDecoderInit, output) == 0x18, "movie outputs");
_Static_assert(__builtin_offsetof(MovieDecoderInit, phase) == 0x40, "movie phase origins");
_Static_assert(sizeof(MenuMovieDecoder) == 0x1106C, "movie decoder allocation");
_Static_assert(__builtin_offsetof(MenuMovieDecoder, decodeStopLatched) == 0x11064, "picture decode stop latch");
_Static_assert(__builtin_offsetof(MenuMovieDecoder, timeout) == 0x11068, "decoder timeout");
#endif

/* Used by this file alone; defined in another. */
extern void setOverlayTextTweenTime(int);
extern void setOverlayTextBlend(short);
extern void configureOverlayTextTween(int, int, int);
extern int syncStreamQueue(int);
extern void requestStreamMode(int);
extern void requestStreamFadeOut(int);
extern void commitStatPanelLoadout(void);
extern void emitScenePaletteFade(int);
extern void updateLoadoutCardSelection(void);
extern int drawPickCards(int, int);
extern int drawStatChart(int);

/* Typed views of the two context globals; stores through members keep later loads of the globals liftable. */
#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(Ovl2Gs, groundBundle) == 0x20, "ground bundle offset");
#endif
#define OVL2_SN menuSoundState

extern void markStageOptions(unsigned int);

void tallyMissionResults(void)
{
    GameDisplayState *state;
    MenuRecordBlock *s;
    ReplayData *r;
    u8 m;
    int diff;
    u8 rank;
    short t;

    s = &((GameDisplayState *)gameDisplayState)->menuRecordBlock;
    r = &((GameDisplayState *)gameDisplayState)->replay;
    m = ((GameDisplayState *)gameDisplayState)->replay.mission;
    diff = ((GameDisplayState *)gameDisplayState)->difficulty;
    rank = ((GameDisplayState *)gameDisplayState)->replay.rank;
    t = ((GameDisplayState *)gameDisplayState)->replay.frames.signedTicks;
    if (t != 0) {
        s->lastFrames[m] = t;
        if (diff == 0 && s->bestFrames[0][m] > t)
            s->bestFrames[0][m] = t;
        if (diff == 1 && s->bestFrames[1][m] > t)
            s->bestFrames[1][m] = t;
        if (diff == 2 && s->bestFrames[2][m] > t)
            s->bestFrames[2][m] = t;
        if (diff == 3 && s->bestFrames[3][m] > t)
            s->bestFrames[3][m] = t;
        s->totalMissionFrames += t;
    }
    markStageEntries(OVL2_CX->missionSlot);
    markStageOptions(OVL2_CX->missionSlot);
    s->lastRank[m] = rank;
    if (diff == 0) {
        if (s->bestRank[0][m] == 0)
            s->bestRank[0][m] = rank;
        else if (s->bestRank[0][m] > rank)
            s->bestRank[0][m] = rank;
    }
    if (diff == 1) {
        if (s->bestRank[1][m] == 0)
            s->bestRank[1][m] = rank;
        else if (s->bestRank[1][m] > rank)
            s->bestRank[1][m] = rank;
    }
    if (diff == 2) {
        if (s->bestRank[2][m] == 0)
            s->bestRank[2][m] = rank;
        else if (s->bestRank[2][m] > rank)
            s->bestRank[2][m] = rank;
    }
    if (diff == 3) {
        if (s->bestRank[3][m] == 0)
            s->bestRank[3][m] = rank;
        else if (s->bestRank[3][m] > rank)
            s->bestRank[3][m] = rank;
    }
    switch (rank) {
    case 0:
        ((MenuGridPrefix *)menuGridState)->selection->f1 = 0;
        break;
    case 1:
        ((MenuGridPrefix *)menuGridState)->selection->f1 = 1;
        break;
    case 2:
        ((MenuGridPrefix *)menuGridState)->selection->f1 = 2;
        break;
    case 3:
        ((MenuGridPrefix *)menuGridState)->selection->f1 = 3;
        break;
    case 4:
        ((MenuGridPrefix *)menuGridState)->selection->f1 = 4;
        break;
    case 5:
        ((MenuGridPrefix *)menuGridState)->selection->f1 = 5;
        break;
    }
    ((MenuGridPrefix *)menuGridState)->selection->f1 = rank;
    state = (GameDisplayState *)gameDisplayState;
    state->menuRecordBlock.lastDebriefEventCount[m] = r->count;
    state->menuRecordBlock.totalDebriefEvents += r->count;
    state->menuRecordBlock.missionCrashes[m] += (s16)state->stageCrashCount;
    state->menuRecordBlock.totalCrashes += (s16)state->stageCrashCount;
}

/* The two eight-row lists start at +0x110 in the debrief allocation. */
#define DEBRIEF_ROWS ((DebriefLists *)menuLists)

void resetDebriefEventLists(void)
{
    int i;

    for (i = 0; i < 8; i++) {
        DEBRIEF_ROWS->a[i].eventCount = 0;
        DEBRIEF_ROWS->a[i].id = 0;
        DEBRIEF_ROWS->a[i].labelFirstByte = 0;
    }
    for (i = 0; i < 8; i++) {
        DEBRIEF_ROWS->b[i].eventCount = 0;
        DEBRIEF_ROWS->b[i].id = 0;
        DEBRIEF_ROWS->b[i].labelFirstByte = 0;
    }
    DEBRIEF_ROWS->countA = 0;
    DEBRIEF_ROWS->countB = 0;
}

void clearDetailAndPictureStatus(void)
{
    u8 *p;
    u8 *q;
    int i;

    p = gameDisplayState;
    i = 0xB3;
    q = p + 0x95C;
    p = p + 0xA0F;
    do {
        p[0x43C] = 0;
        i = i - 1;
        p = p - 1;
    } while (i >= 0);

    i = 0x4F;
    p = q + 0x4F;
    do {
        p[0x3EC] = 0;
        i = i - 1;
        p = p - 1;
    } while (i >= 0);
}

void func_800F60E8(void) {
}

extern void enableGameVoiceReverb(void);
extern void allocateMenuGrid(void);
extern void initOverlayText(void);
extern int checkFiveMissionRanks(int);
extern void initDebriefMarkers(void);
extern void tallyMissionResults(void);
extern void initMenuSoundState(void);
extern char drawBundleA[];
extern u32 menuStreamRequests[36][3];
extern u8 menuStageRemap[60];
#define CXB(off) (*(u8 *)(gameDisplayState + (off)))
/* The head of the block menuLists points to, as this function clears it. */
typedef struct {
    char mode, nextEvent;
    short elapsedSeconds;
    int f4[2];
    char padC[0x3D4 - 0xC];
    short modeTicks;
} Ovl2BigHead;
#define BGH ((Ovl2BigHead *)menuLists)

int initOverlay2Scene(void)
{
    int i, k;

    displayControl->movieDraw.isbg = 1;
    displayControl->displayMode = 1;
    displayControl->vsyncMode = 0;
    displayControl->requestFlags |= 9;
    requestStreamReset(0, 0);
    displayControl->clearR = 0;
    displayControl->clearG = 0;
    displayControl->clearB = 0;
    initInputSprites();
    menuGraphics = (int *)allocResidentBytes(sizeof(Ovl2Gs));
#ifdef REGION_JPN
    allocateMenuPalettes();
#endif
    for (i = 0; i < 2; i++)
        OVL2_GS->packetBuffers[i] = (int)allocResidentBytes(0x8000);
    if (CXB(0x3BC) == 0x36)
        CXB(0x3BC) = 0x22;
    if (CXB(0x3BC) == 0x3A)
        CXB(0x3BC) = 0x27;
    if (CXB(0x3BD) == 0x38)
        CXB(0x3BD) = 0x2A;
    if (CXB(0x3BD) == 0x39)
        CXB(0x3BD) = 0x25;
    if (OVL2_CX->transitionFlag == 1) {
        OVL2_CX->missionSlot = menuStageRemap[OVL2_CX->missionSlot];
        OVL2_CX->menuEntryMode = 0;
    }
    OVL2_GS->stageGroup = selectMenuStageGroup(OVL2_CX->missionSlot);
    for (k = 0; k < 3; k++) {
        OVL2_GS->records[k] = (MenuDrawMotion *)allocResidentBytes(0x180);
        for (i = 0; i < 0x20; i++) {
            OVL2_GS->records[k][i].f0 = 0;
            OVL2_GS->records[k][i].f2 = 0;
            resetDrawSlotOffset(k, i);
        }
    }
    OVL2_GS->f1AC = (short *)allocResidentBytes(0x10);
    OVL2_GS->f1AC[5] = -1;
    for (i = 0; i < 2; i++) {
        OVL2_GS->ot[i] = (u_long *)allocResidentBytes(0x40);
        OVL2_GS->sub[i] = (int)allocResidentBytes(0x400);
    }
    for (i = 0; i < 2; i++)
        OVL2_GS->graphicsBuffers[i] = (int)allocResidentBytes(0x129C);
    allocateMenuGrid();
    setDrawScriptBank(relocateOffsetList(drawBundleA), 1, 2);
    setActiveDrawSlotMask(0, 0);
    setActiveDrawSlotMask(1, 0);
    setActiveDrawSlotMask(2, 1);
    initOverlayText();
    stageScene = (Ovl2Cam *)allocResidentBytes(0x2BC);
    allocateMenuCardBuffers();
    initMenuSoundState();
    setMenuStreamRequestTable(menuStreamRequests);
    OVL2_GS->loadStep = 0;
    enableGameVoiceReverb();
    if (OVL2_CX->menuModeFlags & 0x10) {
        OVL2_GS->stageEntryGroup = 0;
        if (OVL2_CX->menuEntryMode == 1)
            OVL2_CX->menuEntryMode = 3;
        if (OVL2_CX->menuModeFlags & 0x10)
            OVL2_CX->missionSlot = 0x3B;
    }
    if (OVL2_CX->menuEntryMode == 1) {
        switch (CXB(0x3BC)) {
        case 0x12:
        case 0x22:
        case 0x27:
        case 0x30:
        case 0x35:
            OVL2_CX->menuModeFlags |= 8;
            OVL2_GS->saveMenuReturnMode = 2;
            if (checkFiveMissionRanks(CXB(0x3BC))) {
                if (OVL2_CX->menuModeFlags & 0x20) {
                    OVL2_CX->menuModeFlags &= ~0x20;
                    OVL2_GS->saveMenuReturnMode = 3;
                } else {
                    OVL2_CX->menuModeFlags |= 0x20;
                }
            }
            break;
        default:
            OVL2_CX->menuModeFlags &= ~8;
            break;
        }
        if (OVL2_CX->menuModeFlags & 8) {
            tallyMissionResults();
            return 0x4000000;
        }
    }
    if (OVL2_CX->recordConfirmed == 1)
        return 0x4000000;
    if (OVL2_CX->menuModeFlags & 1)
        return 0x4000000;
    if (OVL2_CX->transitionFlag == 1)
        return 0x4000000;
    switch (OVL2_CX->menuEntryMode) {
    case 0:
    case 2:
        if (OVL2_CX->menuModeFlags & 0x10)
            OVL2_CX->missionSlot = 0x3B;
        return 0x4000000;
    case 1:
        OVL2_CX->missionSlot = CXB(0x3BD);
        if (OVL2_CX->menuModeFlags & 0x10)
            OVL2_CX->missionSlot = 0x3B;
        break;
    case 3:
        OVL2_CX->missionSlot = 0x3B;
        break;
    }
    tallyMissionResults();
    menuLists = (u8 *)allocResidentBytes(0x3D8);
    BGH->mode = 0;
    BGH->elapsedSeconds = 0;
    BGH->nextEvent = 0;
    BGH->mode = 0;
    BGH->modeTicks = 0;
    OVL2_GS->debriefStreamPhase = 0;
    for (i = 0; i < 2; i++)
        BGH->f4[i] = (int)allocResidentBytes(0x1000);
    initDebriefMarkers();
    resetDebriefEventLists();
    selectOverlayFont(7);
    setOverlayTextBlend(1);
    configureOverlayTextTween(1, 1, 1);
    setOverlayTextTweenTime(1);
    {
        RECT r1 = { 0x140, 0, 0x20, 0x80 };
        RECT r2 = { 0x140, 0x15C, 0x10, 1 };

        MoveImage(&r1, 0x3C0, 0x100);
        DrawSync(0);
        MoveImage(&r2, 0x3C0, 0x180);
        DrawSync(0);
    }
    return 0x4000000;
}

int *emitDebriefDrawArea(int *p, int mode) {
    short arr[4];
    int *q = p;
    int *base = q;
    Ovl2Gs *g;

    q = q + 3;

    if (mode == 0) {
        arr[0] = 0;
        arr[1] = 0;
        arr[2] = 0x140;
        arr[3] = 0x1E0;
    } else if (mode == 1) {
        arr[0] = 0x14;
        arr[1] = 0x46;
        arr[2] = 0x80;
        arr[3] = 0xF0;
    }

    SetDrawArea((DR_AREA *)base, (RECT *)arr);

    g = OVL2_GS;
    *(unsigned *)base = (*(unsigned *)base & 0xFF000000) | (*g->activeOrderingTable & 0xFFFFFF);
    *g->activeOrderingTable = (*g->activeOrderingTable & 0xFF000000) | ((unsigned)base & 0xFFFFFF);

    return q;
}

extern int stepDebriefEvents(void);
extern void drawDebriefEventCounts(void);
extern void stepDebriefMode(void);
extern int advanceDebriefTime(void);
extern int drawDebriefTrail(int);

/* Step of the debriefing screen: run the current phase, start the result
 * stream at phase 7, draw the panels, and leave on a button. */
extern const char debriefHeading[];
int runDebriefFrame(void)
{
    int r;
    int c;

    OVL2_GS->activeOrderingTable = OVL2_GS->ot[OVL2_CX->displayBufferIndex];
    ClearOTagR(OVL2_GS->activeOrderingTable, 0x10);
    setaddr(OVL2_GS->activeOrderingTable, getaddr(OVL2_CX->sceneOrderingTableSlot)),
    setaddr(OVL2_CX->sceneOrderingTableSlot, OVL2_GS->activeOrderingTable + 15);
    OVL2_GS->packetCursor = OVL2_GS->packetBuffers[OVL2_CX->displayBufferIndex];
    if (OVL2_CX->menuModeFlags & 1)
        return 0x4000000;
    if (OVL2_CX->menuModeFlags & 8)
        return 0x4000000;
    if (OVL2_CX->recordConfirmed == 1)
        return 0x4000000;
    if (OVL2_CX->menuEntryMode != 1 && OVL2_CX->menuEntryMode != 3)
        return 0x4000000;
    if (OVL2_CX->transitionFlag == 1)
        return 0x4000000;
    setOverlayTextColor(5, 0x32, 0x35);
    beginOverlayTextFrame(OVL2_GS->activeOrderingTable);
    r = groundLoadSteps[OVL2_GS->loadStep]();
    c = menuStreamChoices[OVL2_CX->missionSlot * 4 + OVL2_CX->debriefMediaVariant][0];
    if (r == 1 || r == 2) {
        OVL2_GS->loadStep++;
        if (OVL2_GS->loadStep == 7 && c != 0) {
            updateMenuStream(1, menuStreamChoices[OVL2_CX->missionSlot * 4 + OVL2_CX->debriefMediaVariant][0]);
            OVL2_GS->debriefStreamPhase = 1;
            if (menuStreamChoices[OVL2_CX->missionSlot * 4 + OVL2_CX->debriefMediaVariant][1] == 0) {
                uploadMenuTimsIndividually((int *)OVL2_GS->groundBundle[4]);
            }
            if (menuStreamChoices[OVL2_CX->missionSlot * 4 + OVL2_CX->debriefMediaVariant][1] == 1) {
                uploadMenuTimsIndividually((int *)OVL2_GS->groundBundle[5]);
            }
        }
    }
    if (OVL2_GS->debriefStreamPhase == 1) {
        if (getCdStreamTicks() != 0) {
            setInputSpriteLayout(3, 0, 0);
            OVL2_GS->debriefStreamPhase = 2;
        }
    } else if (OVL2_GS->debriefStreamPhase == 2) {
        OVL2_GS->packetCursor = (int)updateAndDrawInputSprites(OVL2_GS->activeOrderingTable, (u_long *)OVL2_GS->packetCursor);
    }
    OVL2_GS->packetCursor = emitMenuDrawScripts(OVL2_GS->packetCursor);
    stepDebriefEvents();
    drawDebriefEventCounts();
    drawMenuTimer();
    OVL2_GS->packetCursor = (int)emitDebriefDrawArea((int *)OVL2_GS->packetCursor, 0);
    OVL2_GS->packetCursor = (int)drawDebriefMarkers((void *)OVL2_GS->packetCursor);
    OVL2_GS->packetCursor = drawDebriefTrail(OVL2_GS->packetCursor);
    OVL2_GS->packetCursor = (int)drawDebriefMap((POLY_FT4 *)OVL2_GS->packetCursor);
    OVL2_GS->packetCursor = (int)emitDebriefDrawArea((int *)OVL2_GS->packetCursor, 1);
    setOverlayTextPosition(0x14, 0x29);
    printOverlayQuadText(debriefHeading);
    setOverlayTextPosition(0x8B, 0x157);
    printOverlayQuadText(debriefTextPool.rating);
    stepDebriefMode();
    if (OVL2_CX->pressed != 0 && (OVL2_CX->held & 0xF) == 0 && OVL2_GS->loadStep == 7) {
        setActiveDrawSlotMask(2, 0);
        setMenuRamp(1, 0, 0, 0);
        requestStreamReset(0, 0);
        return 0x4000000;
    }
    advanceDebriefTime();
    return 0;
}

INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/mission_results", debriefHeading);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/mission_results", debriefTextPool);

void menuMode4NoOp(void) {
}

DR_MODE *emitMenuDrawMode(DrawModeSrc *src, DR_MODE *p, u_long *ot)
{
    DR_MODE *q;
    int dfe, dtd, depth, blend;
    int y;
    unsigned int x;
    int flags;

    q = p;
    dfe = src->dfe;
    dtd = src->dtd;
    depth = src->tp;
    blend = src->abr;
    y = src->y;
    x = src->x;
    p++;
    flags = ((depth & 3) << 7) | ((blend & 3) << 5);
    flags |= (short)(((y & 0x100) << 16) >> 20);
    flags |= (x & 0x3FF) >> 6;
    flags |= (short)(y & 0x200) << 2;
    SetDrawMode(q, dfe, dtd, flags, 0);
    addPrim(ot, q);
    return p;
}

LINE_F2 *emitMenuLinePacket(Ovl2PrimSrc2 *s, LINE_F2 *p, u_long *ot)
{
    LINE_F2 *q = p;
    p++;
    setlen(q, 3);
    setcode(q, 0x40);
    setSemiTrans(q, s->abe);
    q->r0 = s->r;
    q->g0 = s->g;
    q->b0 = s->b;
    q->x0 = s->x0;
    q->y0 = s->y0;
    q->x1 = s->x1;
    q->y1 = s->y1;
    addPrim(ot, q);
    return p;
}

LINE_F2 *emitMenuLinePair(Ovl2PrimSrc2 *s, LINE_F2 *p, u_long *ot)
{
    p = emitMenuLinePacket(s, p, ot);
    s->y0++;
    s->y1++;
    return emitMenuLinePacket(s, p, ot);
}

LINE_F3 *emitMenuThreePointLine(Ovl2LineSrc3 *s, LINE_F3 *p, u_long *ot)
{
    LINE_F3 *q = p;
    p++;
    setlen(q, 5);
    setcode(q, 0x48);
    q->pad = 0x55555555;
    setSemiTrans(q, s->abe);
    q->r0 = s->r;
    q->g0 = s->g;
    q->b0 = s->b;
    q->x0 = s->x0;
    q->y0 = s->y0;
    q->x1 = s->x1;
    q->y1 = s->y1;
    q->x2 = s->x2;
    q->y2 = s->y2;
    addPrim(ot, q);
    return p;
}

LINE_F3 *emitMenuThreePointLinePair(Ovl2LineSrc3 *s, LINE_F3 *p, u_long *ot)
{
    p = emitMenuThreePointLine(s, p, ot);
    s->y0++;
    s->y1++;
    s->y2++;
    return emitMenuThreePointLine(s, p, ot);
}

LINE_F4 *emitMenuFourPointLine(Ovl2LineSrc4 *s, LINE_F4 *p, u_long *ot)
{
    LINE_F4 *q = p;
    p++;
    setlen(q, 6);
    setcode(q, 0x4C);
    q->pad = 0x55555555;
    setSemiTrans(q, s->abe);
    q->r0 = s->r;
    q->g0 = s->g;
    q->b0 = s->b;
    q->x0 = s->x0;
    q->y0 = s->y0;
    q->x1 = s->x1;
    q->y1 = s->y1;
    q->x2 = s->x2;
    q->y2 = s->y2;
    q->x3 = s->x3;
    q->y3 = s->y3;
    addPrim(ot, q);
    return p;
}

LINE_F4 *emitMenuFourPointLinePair(Ovl2LineSrc4 *s, LINE_F4 *p, u_long *ot)
{
    p = emitMenuFourPointLine(s, p, ot);
    s->y0++;
    s->y1++;
    s->y2++;
    return emitMenuFourPointLine(s, p, ot);
}

TILE *emitMenuTile(Ovl2PrimSrc2 *s, TILE *p, u_long *ot)
{
    TILE *q = p;
    p++;
    setlen(q, 3);
    setcode(q, 0x60);
    setSemiTrans(q, s->abe);
    q->r0 = s->r;
    q->g0 = s->g;
    q->b0 = s->b;
    q->x0 = s->x0;
    q->y0 = s->y0;
    q->w = s->x1;
    q->h = s->y1;
    addPrim(ot, q);
    return p;
}

POLY_G4 *emitMenuGouraudQuad(Ovl2PolySrcG4 *s, POLY_G4 *p, u_long *ot)
{
    POLY_G4 *q = p;
    p++;
    setlen(q, 8);
    setcode(q, 0x38);
    setSemiTrans(q, s->abe);
    q->r0 = s->r0;
    q->g0 = s->g0;
    q->b0 = s->b0;
    q->r1 = s->r1;
    q->g1 = s->g1;
    q->b1 = s->b1;
    q->r2 = s->r2;
    q->g2 = s->g2;
    q->b2 = s->b2;
    q->r3 = s->r3;
    q->g3 = s->g3;
    q->b3 = s->b3;
    q->x0 = s->x0;
    q->y0 = s->y0;
    q->x1 = s->x1;
    q->y1 = s->y1;
    q->x2 = s->x2;
    q->y2 = s->y2;
    q->x3 = s->x3;
    q->y3 = s->y3;
    addPrim(ot, q);
    return p;
}

POLY_G3 *emitMenuGouraudTriangle(Ovl2PolySrcG3 *s, POLY_G3 *p, u_long *ot)
{
    POLY_G3 *q = p;
    p++;
    setlen(q, 6);
    setcode(q, 0x30);
    setSemiTrans(q, s->abe);
    q->r0 = s->r0;
    q->g0 = s->g0;
    q->b0 = s->b0;
    q->r1 = s->r1;
    q->g1 = s->g1;
    q->b1 = s->b1;
    q->r2 = s->r2;
    q->g2 = s->g2;
    q->b2 = s->b2;
    q->x0 = s->x0;
    q->y0 = s->y0;
    q->x1 = s->x1;
    q->y1 = s->y1;
    q->x2 = s->x2;
    q->y2 = s->y2;
    addPrim(ot, q);
    return p;
}

void initMenuSoundState(void)
{
    Ovl2Snd *p;

    menuSoundState = p = (Ovl2Snd *)allocResidentBytes(0x101C); /* FAKE(expr): the global is stored first, then the fields through p */
    p->fC = 0x3FFF;
    p->queuedStreamIndex = 0;
    p->requestedStreamIndex = 0;
    p->streamFlags = 0;
    p->f10 = 0xFF;
    p->f14 = 0;
}

void setMenuStreamRequestTable(void *a0)
{
    OVL2_SN->streamRequestTable = (int)a0;
}

void updateMenuStream(int a, int b)
{
    int r;

    r = syncStreamQueue(1);
    OVL2_SN->requestedStreamIndex = b;
    switch (a) {
    case 1:
        if (r == 0) {
            enqueueStreamTrackList((u8 *)OVL2_SN->streamRequestTable + (b * 3 << 2), 1, 0);
            OVL2_SN->queuedStreamIndex = OVL2_SN->requestedStreamIndex;
            OVL2_SN->streamFlags |= 1;
        }
        break;
    case 2:
        if (OVL2_SN->streamFlags & 2)
            requestStreamMode(0);
        else
            requestStreamMode(1);
        break;
    case 3:
        requestStreamFadeOut(0);
        OVL2_SN->streamFlags &= ~1;
        OVL2_SN->streamFlags &= ~2;
        break;
    }
    if (OVL2_SN->queuedStreamIndex != OVL2_SN->requestedStreamIndex || (r == 0 && (OVL2_SN->streamFlags & 1))) {
        if (r < 2 && !(OVL2_CX->held & 0xC) && a == 0) {
            requestStreamFadeOut(0);
            enqueueStreamTrackList((u8 *)OVL2_SN->streamRequestTable + (OVL2_SN->requestedStreamIndex * 3 << 2), 1, 0);
            OVL2_SN->queuedStreamIndex = OVL2_SN->requestedStreamIndex;
            OVL2_SN->streamFlags |= 1;
            OVL2_SN->streamFlags &= ~2;
        }
    }
}

short *readMenuCdChannelWindow(int channel)
{
    int r;
    short *right;
    short *result;

    r = SpuReadDecodedData(&OVL2_SN->capture, 5);
    SpuIsTransferCompleted(1);
    if (r == 0) {
        result = OVL2_SN->capture.cd_left + 100;
        right = OVL2_SN->capture.cd_right + 100;
    } else {
        result = OVL2_SN->capture.cd_left;
        right = OVL2_SN->capture.cd_right;
    }

    if (channel == 0)
        return result;
    else if (channel == 1)
        result = right;
    else
        return (short *)1;
    return result;
}

int measureMenuCdLevel(void)
{
    int sum0;
    int sum1;
    int i;
    short *p0;
    short *p1;

    sum0 = 0;
    sum1 = 0;
    p0 = readMenuCdChannelWindow(0);
    p1 = readMenuCdChannelWindow(1);

    for (i = 0; i < 100; i++) {
        sum0 += abs(*p0++);
        sum1 += abs(*p1++);
    }
    sum0 /= 100;
    sum1 /= 100;
    return (short)((sum0 + sum1) / 2);
}

int getQueuedMenuTrackId(void) {
    int *p = (int *)menuSoundState;
    short *tbl = *(short **)((char *)p + 0x1018);
    return tbl[p[1] * 6];
}
