#include "common.h"
#include "psyq/string.h"
#include "ovl2/debrief.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "ace3/offset_list.h"
#include "psyq/libgpu.h"
#include "psyq/libpress.h"
#include "psyq/libetc.h"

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
extern long *menuPicker;
extern MenuMovieDecoder *menuMovieDecoder;
extern Ovl2Cam *stageScene;
extern MovieRequest *movieRequest;
extern char drawBundleB[];
extern int (*groundLoadingScreenSteps[])(void);
extern short groundBundleIds[60];
extern int groundCueIds[4];
int expandPictureMovieFrameVlc(MenuMovieDecoder *p);
int syncPictureMovieFrameOutput(MenuMovieDecoder *a0, int a1);
extern void (*menuLoadSteps[14])(int);
typedef struct {
    int w[6];
} Ovl2Blk24;
extern void setOverlayTextTweenTime(int);
extern void setOverlayTextBlend(short);
extern void configureOverlayTextTween(int, int, int);
extern const char linkLostLabel[];
extern char rebootLabel[];
extern int syncStreamQueue(int);
extern void requestStreamMode(int);
extern void requestStreamFadeOut(int);
extern StreamSectorHeader *menuStreamHeader;
extern void commitStatPanelLoadout(void);
extern void emitScenePaletteFade(int);
extern void updateLoadoutCardSelection(void);
extern int drawPickCards(int, int);
extern int drawStatChart(int);
extern void (*statPanelSteps[6])(void);
extern void drawOverlayString(char *);
extern char modelIdLabel[];
extern char *statPanelLines[37][3];
extern int emitMenuDrawScripts(int);

/* Typed views of the two context globals; stores through members keep later loads of the globals liftable. */
#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(Ovl2Gs, groundBundle) == 0x20, "ground bundle offset");
#endif
#define OVL2_MN ((Ovl2Menu *)menuPicker)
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
#define DEBRIEF_ROWS ((UnkBig *)menuLists)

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

/* The two releases reserve these buffers at different points in scene setup. */
static inline void allocateMenuPalettes(void)
{
    OVL2_GS->paletteRect.x = 0x3F0;
    OVL2_GS->paletteRect.y = 0xF8;
    OVL2_GS->paletteRect.w = 0x10;
    OVL2_GS->paletteRect.h = 8;
    OVL2_GS->paletteTo = (int)allocResidentBytes(0x100);
    OVL2_GS->paletteFrom = (int)allocResidentBytes(OVL2_GS->paletteRect.h << 5);
}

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
    if (OVL2_CX->f957 == 1) {
        OVL2_CX->missionSlot = menuStageRemap[OVL2_CX->missionSlot];
        OVL2_CX->menuEntryMode = 0;
    }
    OVL2_GS->f80 = selectMenuStageGroup(OVL2_CX->missionSlot);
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
        OVL2_GS->f38[i] = (int)allocResidentBytes(0x129C);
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
        OVL2_GS->fC4 = 0;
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
            OVL2_GS->fE0 = 2;
            if (checkFiveMissionRanks(CXB(0x3BC))) {
                if (OVL2_CX->menuModeFlags & 0x20) {
                    OVL2_CX->menuModeFlags &= ~0x20;
                    OVL2_GS->fE0 = 3;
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
    if (OVL2_CX->f957 == 1)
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
    OVL2_GS->f268 = 0;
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
extern u8 menuStreamChoices[240][2];

/* Step of the debriefing screen: run the current phase, start the result
 * stream at phase 7, draw the panels, and leave on a button. */
extern const char debriefHeading[];
int runDebriefFrame(void)
{
    int r;
    int c;

    OVL2_GS->activeOrderingTable = OVL2_GS->ot[OVL2_CX->displayBufferIndex];
    ClearOTagR(OVL2_GS->activeOrderingTable, 0x10);
    setaddr(OVL2_GS->activeOrderingTable, getaddr(OVL2_CX->f8)), setaddr(OVL2_CX->f8, OVL2_GS->activeOrderingTable + 15);
    OVL2_GS->packetCursor = OVL2_GS->packetBuffers[OVL2_CX->displayBufferIndex];
    if (OVL2_CX->menuModeFlags & 1)
        return 0x4000000;
    if (OVL2_CX->menuModeFlags & 8)
        return 0x4000000;
    if (OVL2_CX->recordConfirmed == 1)
        return 0x4000000;
    if (OVL2_CX->menuEntryMode != 1 && OVL2_CX->menuEntryMode != 3)
        return 0x4000000;
    if (OVL2_CX->f957 == 1)
        return 0x4000000;
    setOverlayTextColor(5, 0x32, 0x35);
    beginOverlayTextFrame(OVL2_GS->activeOrderingTable);
    r = groundLoadSteps[OVL2_GS->loadStep]();
    c = menuStreamChoices[OVL2_CX->missionSlot * 4 + OVL2_CX->debriefMediaVariant][0];
    if (r == 1 || r == 2) {
        OVL2_GS->loadStep++;
        if (OVL2_GS->loadStep == 7 && c != 0) {
            updateMenuStream(1, menuStreamChoices[OVL2_CX->missionSlot * 4 + OVL2_CX->debriefMediaVariant][0]);
            OVL2_GS->f268 = 1;
            if (menuStreamChoices[OVL2_CX->missionSlot * 4 + OVL2_CX->debriefMediaVariant][1] == 0) {
                uploadMenuTimsIndividually((int *)OVL2_GS->groundBundle[4]);
            }
            if (menuStreamChoices[OVL2_CX->missionSlot * 4 + OVL2_CX->debriefMediaVariant][1] == 1) {
                uploadMenuTimsIndividually((int *)OVL2_GS->groundBundle[5]);
            }
        }
    }
    if (OVL2_GS->f268 == 1) {
        if (getCdStreamTicks() != 0) {
            setInputSpriteLayout(3, 0, 0);
            OVL2_GS->f268 = 2;
        }
    } else if (OVL2_GS->f268 == 2) {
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

INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", debriefHeading);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", debriefTextPool);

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

int computeStatPanelUnlockMask(void)
{
    int mask;
    int i;
    int m;
    int v;

    mask = 0xF;
    for (i = 1; i < 0x38; i++) {
        if (i == 0x13 || i == 0x31 || i == 0x36)
            continue;
        v = ((unsigned char *)gameDisplayState)[i + 0xC1C];
        m = 5;
        if (v)
            m = v;
        v = ((unsigned char *)gameDisplayState)[i + 0xC58];
        if (v && v < m)
            m = v;
        v = ((unsigned char *)gameDisplayState)[i + 0xC94];
        if (v && v < m)
            m = v;
        if (m == 5)
            return 0;
        if (m >= 2)
            mask &= ~8;
        if (m >= 3)
            mask &= ~4;
        if (m >= 4)
            mask &= ~2;
    }
    return mask;
}

extern void uploadMenuTimsAndPreparePaletteFade(int, int, int); /* PROTO: this caller supplies a1 and a2, but the callee reads only a0. */

int stepStatPanelPreviewLoad(int a)
{
    int s;
    int *e;

    if (getMenuRampState(2) != 0) {
        if (a == 1)
            return 0;
    }
    if (OVL2_GS->loadStep != 3) {
        if (OVL2_GS->loadStep == 0) {
            *(Ovl2Blk24 *)OVL2_MN->statsCopy = *(Ovl2Blk24 *)OVL2_MN->shownStats;
            OVL2_MN->statsCopyPendingUse = 1;
        }
        OVL2_MN->shownStats = (int)OVL2_MN + 0x124;
        menuLoadSteps[OVL2_GS->loadStep](1);
        return 0;
    }

    s = getStageEntryResourceIndex(OVL2_CX->missionSlot, OVL2_GS->fC0, OVL2_GS->f80);
    e = (int *)relocateOffsetList(((s32 **)OVL2_GS->fF4)[s]);
    uploadMenuTimsAndPreparePaletteFade(e[0], OVL2_GS->paletteTo, OVL2_GS->paletteFrom);
    func_800AFD08(e[1], OVL2_MN->previewBuffer);
    stageScene->nearModels[8] = OVL2_MN->previewBuffer;
    relocateOffsets(stageScene->nearModels[8], (int *)(stageScene->nearModels[8] + 4), 6);
    sceneObjectSlots[0]->flags = 0;
    sceneObjectSlots[2]->flags |= 0x1C000;
    setMenuRamp(2, 1, 0, 0x19);
    setMenuRamp(8, 1, 0, 0x19);
    if (OVL2_MN->statsCopyPendingUse != 0) {
        OVL2_MN->shownStats = OVL2_MN->previousStats = (int)OVL2_MN + 0x124;
        OVL2_MN->statsCopyPendingUse = 0;
    } else
        OVL2_MN->previousStats = OVL2_MN->shownStats;
    OVL2_MN->shownStats = OVL2_GS->fB8 + (s * 3 << 3);
    return 1;
}

int drawStatPanelPreview(void)
{
    if (getMenuRampState(2) == 0)
        return 0;
    setPreviewPoseAndProjectionOffset(2);
    drawPreviewScene(1);
    return 1;
}

/* One 5-bit channel of a 15-bit colour, read as a signed halfword. */
#define CH(c, n) (((short)(c) >> (n)) & 0x1F)

/* Blend the source palette towards the target by t / 25 and queue
 * one 16-colour upload per row. */
void emitScenePaletteFade(int t)
{
    u16 buf[0x100];
    RECT rect;
    int i;
    int j;

    for (j = 0; j < OVL2_GS->paletteRect.h << 4; j++) {
        u16 from = ((u16 *)OVL2_GS->paletteFrom)[j];
        u16 to = ((u16 *)OVL2_GS->paletteTo)[j];
        int r = from & 0x1F;
        int g = CH(from, 5);
        int b = CH(from, 10);

        r += ((to & 0x1F) - r) * t / 25;
        g += (CH(to, 5) - g) * t / 25;
        b += (CH(to, 10) - b) * t / 25;
        buf[j] = r | (g << 5) | (b << 10);
    }
    rect = OVL2_GS->paletteRect;
    rect.h = 1;
    for (i = 0; i < OVL2_GS->paletteRect.h; i++) {
        DR_LOAD *load = (DR_LOAD *)stageScene->packetCursor;

        stageScene->packetCursor = (int)(load + 1);
        rect.y = OVL2_GS->paletteRect.y + i;
        SetDrawLoad(load, &rect);
        for (j = 0; j < 8; j++) {
            load->p[j] = *(u_long *)&buf[i * 16 + j * 2];
        }
        addPrim(stageScene->activeOrderingTable, load);
    }
}

extern void printZeroFilledOverlayQuadText(char *fmt, ...);
extern DVECTOR statChartAxes[6];

/* A status record the menu block points to at 8 (shown) and 0xC (previous). */
typedef struct {
    u8 f0;
    u8 topRating, upperLeftRating, lowerRightRating, upperRightRating, lowerLeftRating;
    s16 secondRowHundredths, firstRowHundredths, thirdRowHundredths;
    int fourthRowValue;
    s16 fifthRowValue;
    u8 selection5Base, selection6Value, f14;
} Ovl2Stat;

#define OT_F7EA4 (OVL2_GS->activeOrderingTable)
#define PT_F7EA4(k, v, n) \
    pts[k].vx = (s16)(v) * statChartAxes[n].vx / 375 + 0xEC; \
    pts[k].vy = (s16)(v) * statChartAxes[n].vy / 375 + 0x134
#define TRI_F7EA4(a, b) \
    g->x0 = pts[0].vx + off; \
    g->y0 = pts[0].vy; \
    g->x1 = pts[a].vx + off; \
    g->y1 = pts[a].vy; \
    g->x2 = pts[b].vx + off; \
    g->y2 = pts[b].vy; \
    p = (int)emitMenuGouraudTriangle(g, (POLY_G3 *)p, OT_F7EA4)

int drawStatChart(int p)
{
    Ovl2Stat cur;
    SVECTOR pts[6];
    Ovl2PrimSrc2 line;
    Ovl2PolySrcG3 tri;
    Ovl2Stat *a;
    Ovl2Stat *b;
    int v1, v2, v3, v4, v5;
    int h6, h8, hA, wC, h10;
    int off;
    int t;
    int i;
    Ovl2PrimSrc2 *l;
    Ovl2PolySrcG3 *g;
    int d;
    int r;

    if (OVL2_MN->chartFlags == 0)
        return p;
    a = (Ovl2Stat *)OVL2_MN->shownStats;
    b = (Ovl2Stat *)OVL2_MN->previousStats;
    off = getMenuRampValue(6);
    if (off > 20)
        off = 20;
    off = (20 - off) * (20 - off) * 325 / 400;
    if (getMenuRampState(2) == 1) {
        cur.f0 = a->f0;
        cur.selection5Base = a->selection5Base;
        cur.selection6Value = a->selection6Value;
        cur.f14 = a->f14;
        t = getMenuRampValue(2);
        v1 = b->topRating * 25 + (a->topRating - b->topRating) * t;
        v2 = b->upperLeftRating * 25 + (a->upperLeftRating - b->upperLeftRating) * t;
        v3 = b->lowerRightRating * 25 + (a->lowerRightRating - b->lowerRightRating) * t;
        v4 = b->upperRightRating * 25 + (a->upperRightRating - b->upperRightRating) * t;
        v5 = b->lowerLeftRating * 25 + (a->lowerLeftRating - b->lowerLeftRating) * t;
        h6 = b->secondRowHundredths + (a->secondRowHundredths - b->secondRowHundredths) * t / 25;
        h8 = b->firstRowHundredths + (a->firstRowHundredths - b->firstRowHundredths) * t / 25;
        hA = b->thirdRowHundredths + (a->thirdRowHundredths - b->thirdRowHundredths) * t / 25;
        wC = b->fourthRowValue + (a->fourthRowValue - b->fourthRowValue) * t / 25;
        h10 = b->fifthRowValue + (a->fifthRowValue - b->fifthRowValue) * t / 25;
    } else {
        h6 = a->secondRowHundredths;
        h8 = a->firstRowHundredths;
        hA = a->thirdRowHundredths;
        wC = a->fourthRowValue;
        h10 = a->fifthRowValue;
        v1 = a->topRating * 25;
        v2 = a->upperLeftRating * 25;
        v3 = a->lowerRightRating * 25;
        v4 = a->upperRightRating * 25;
        v5 = a->lowerLeftRating * 25;
    }
    pts[0].vx = statChartAxes[0].vx + 0xEC;
    pts[0].vy = statChartAxes[0].vy + 0x134;
    PT_F7EA4(1, v1, 1);
    PT_F7EA4(2, v2, 2);
    PT_F7EA4(3, v3, 4);
    PT_F7EA4(4, v4, 5);
    PT_F7EA4(5, v5, 3);
    l = &line;
    for (i = 1; i < 6; i++) {
        l->r = 0x40;
        l->g = 0x40;
        l->b = 0x40;
        l->abe = 0;
        l->x0 = statChartAxes[0].vx + (short)(off + 0xEC);
        l->y0 = statChartAxes[0].vy + 0x134;
        l->x1 = statChartAxes[i].vx + (short)(off + 0xEC);
        l->y1 = statChartAxes[i].vy + 0x134;
        p = (int)emitMenuLinePair(l, (LINE_F2 *)p, OT_F7EA4);
    }
    for (i = 0; i < 5; i++) {
        l->x0 = statChartAxes[i + 1].vx + (short)(off + 0xEC);
        l->y0 = statChartAxes[i + 1].vy + 0x134;
        l->x1 = statChartAxes[(i + 1) % 5 + 1].vx + (short)(off + 0xEC);
        l->y1 = statChartAxes[(i + 1) % 5 + 1].vy + 0x134;
        p = (int)emitMenuLinePair(l, (LINE_F2 *)p, OT_F7EA4);
    }
    if (OVL2_MN->chartFlags & 2) {
        g = &tri;
        g->r0 = 0xCF;
        g->g0 = 0x8B;
        g->b0 = 0x17;
        g->r1 = 0xCF;
        g->g1 = 0x8B;
        g->b1 = 0x17;
        g->r2 = 0xCF;
        g->g2 = 0x8B;
        g->b2 = 0x17;
        g->abe = 0;
        TRI_F7EA4(1, 2);
        TRI_F7EA4(2, 5);
        TRI_F7EA4(5, 3);
        TRI_F7EA4(3, 4);
        TRI_F7EA4(4, 1);
    }
    if (OVL2_MN->chartFlags & 1) {
        d = getMenuRampValue(1);
        off = (25 - d) * (25 - d) * -325 / 625;
        selectOverlayFont(7);
        setOverlayTextBlend(-1);
        configureOverlayTextTween(1, 0, 1);
        setOverlayTextTweenTime(1);
        if (getDrawSelectionByte(1) == 1)
            setOverlayTextColor(0xE1, 0x5F, 0xA);
        else if (getDrawSelectionByte(1) == 0)
            setOverlayTextColor(0xE5, 0xE5, 0xD5);
        setOverlayTextPosition(off + 0x46, 0x102);
        printOverlayQuadText("%2d@", h8 / 100);
        setOverlayTextPosition(off + 0x5B, 0x102);
        printZeroFilledOverlayQuadText("%2d", h8 % 100);
        setOverlayTextPosition(off + 0x46, 0x10D);
        printOverlayQuadText("%2d@", h6 / 100);
        setOverlayTextPosition(off + 0x5B, 0x10D);
        printZeroFilledOverlayQuadText("%2d", h6 % 100);
        setOverlayTextPosition(off + 0x46, 0x118);
        printOverlayQuadText("%2d@", hA / 100);
        setOverlayTextPosition(off + 0x5B, 0x118);
        printZeroFilledOverlayQuadText("%2d", hA % 100);
        setOverlayTextPosition(off + 0x46, 0x123);
        printOverlayQuadText("%5d\n", wC);
        setOverlayTextPosition(off + 0x3C, 0x12E);
        printOverlayQuadText("%5d\n", h10);
    }
    r = getDrawSelectionByte(1);
    setDrawSelectionByte(6, a->selection6Value);
    setDrawSelectionByte(1, 1);
    setDrawSelectionByte(5, a->selection5Base + r * 3);
    return p;
}

/* The two pick lists in the menu record's padding: for each, the shown and
 * the wanted entry, and the entry count. */
typedef struct {
    short panelStep;
    char pad2[0x12];
    u8 shownA, shownB;
    u8 wantA, wantB;
    SPRT spritesA[2][2];
    SPRT spritesB[2][2];
    DR_MODE modes[2];
    char padD0[0x48];
    u8 side;
    u8 selectedOptionId;
    u8 countA, countB;
} Ovl2Pick;
#define PICK ((Ovl2Pick *)menuPicker)

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(Ovl2Pick, spritesA) == 0x18, "first sprite bank");
_Static_assert(__builtin_offsetof(Ovl2Pick, spritesB) == 0x68, "second sprite bank");
_Static_assert(__builtin_offsetof(Ovl2Pick, modes) == 0xB8, "pick draw modes");
_Static_assert(__builtin_offsetof(Ovl2Pick, side) == 0x118, "pick side");
#endif

void initLoadoutCardSprites(void)
{
    int i;
    int j;
    SPRT *p;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            p = &PICK->spritesA[i][j];
            setSprt(p);
            setSemiTrans(p, 1);
            p->r0 = 0x80;
            p->g0 = 0x80;
            p->b0 = 0x80;
            p->w = 0x30;
            p->h = 0x58;
            p->clut = 0xA18;

            p = &PICK->spritesB[i][j];
            setSprt(p);
            setSemiTrans(p, 1);
            p->r0 = 0x80;
            p->g0 = 0x80;
            p->b0 = 0x80;
            p->w = 0x30;
            p->h = 0x58;
            p->clut = 0xA58;

            SetDrawMode(&PICK->modes[i], 0, 0, 0x4C, 0);
        }
    }
}

/* Step of the two pick lists: settle a finished scroll, switch sides, start
 * a scroll up or down, then light the arrows. */
void updateLoadoutCardSelection(void)
{
    int a;
    int b;
    int arrows;

    a = getMenuRampState(9);
    b = getMenuRampState(10);
    if (a == 0 || a == 2) {
        PICK->shownA = PICK->wantA;
    }
    if (b == 0 || b == 2) {
        PICK->shownB = PICK->wantB;
    }
    if (a == 2) {
        setMenuRamp(9, 0, 0, 0);
    }
    if (b == 2) {
        setMenuRamp(10, 0, 0, 0);
    }
    if (a != 0) {
        return;
    }
    if (b != 0) {
        return;
    }
    if (OVL2_CX->pressed & 3) {
        PICK->side = 1 - PICK->side;
    }
    setDrawSelectionByte(9, 0);
    setDrawSelectionByte(8, 0);
    setDrawSelectionByte(0xB, 0);
    setDrawSelectionByte(0xA, 0);
    if (PICK->panelStep != 5) {
        if (OVL2_CX->pressedOrRepeat & 8) {
            if (PICK->side == 0 && PICK->shownA < PICK->countA - 1) {
                PICK->wantA = PICK->shownA + 1;
                setMenuRamp(9, 3, 10, 10);
                setDrawSelectionByte(9, 1);
                playGameSample(0x3D);
            }
            if (PICK->side == 1 && PICK->shownB < PICK->countB - 1) {
                PICK->wantB = PICK->shownB + 1;
                setMenuRamp(10, 3, 10, 10);
                setDrawSelectionByte(0xB, 1);
                playGameSample(0x3D);
            }
        } else if (OVL2_CX->pressedOrRepeat & 4) {
            if (PICK->side == 0 && PICK->shownA != 0) {
                PICK->wantA = PICK->shownA - 1;
                setMenuRamp(9, 1, 0, 10);
                setDrawSelectionByte(8, 1);
                playGameSample(0x3D);
            }
            if (PICK->side == 1 && PICK->shownB != 0) {
                PICK->wantB = PICK->shownB - 1;
                setMenuRamp(10, 1, 0, 10);
                setDrawSelectionByte(0xA, 1);
                playGameSample(0x3D);
            }
        }
    }
    arrows = (PICK->shownA < PICK->countA - 1) << 1;
    if (PICK->shownA != 0) {
        arrows |= 1;
    }
    setDrawSelectionByte(7, arrows);
    arrows = (PICK->shownB < PICK->countB - 1) << 1;
    if (PICK->shownB != 0) {
        arrows |= 1;
    }
    setDrawSelectionByte(0xE, arrows);
    setDrawSelectionByte(0xF, PICK->side);
    if (PICK->side == 0) {
        PICK->selectedOptionId = getStageOptionId(OVL2_CX->missionSlot, OVL2_CX->stageEntryId, 0, PICK->wantA);
    } else if (PICK->side == 1) {
        PICK->selectedOptionId = getStageOptionId(OVL2_CX->missionSlot, OVL2_CX->stageEntryId, 2, PICK->wantB);
    }
}

extern u8 cardPanelStats[16][4];

#define DRAW_PICK_CARD(dst, card, palette, slide, left, top, uOffset) \
    { \
        (dst) = (SPRT *)p; \
        p += sizeof(SPRT); \
        setSprt(dst); \
        setSemiTrans(dst, 1); \
        ((SPRT *)(dst))->r0 = 0x80; \
        ((SPRT *)(dst))->g0 = 0x80; \
        ((SPRT *)(dst))->b0 = 0x80; \
        ((SPRT *)(dst))->w = 0x30; \
        ((SPRT *)(dst))->h = 0x58; \
        ((SPRT *)(dst))->clut = ((((palette) >> 3) + 0x18) << 6) | 0x1B; \
        ((SPRT *)(dst))->x0 = (slide) * 0x30 / 10 + (short)(offset + (left)); \
        ((SPRT *)(dst))->y0 = (top); \
        ((SPRT *)(dst))->u0 = ((card) % 4) * 0x30 + (uOffset); \
        ((SPRT *)(dst))->v0 = ((card) / 4 % 2) * 0x58 + 10; \
        addPrim((u_long *)(ot + 4), dst); \
    }

int drawPickCards(int p, int ot)
{
    int slideA, slideB, stateB;
    u8 shownA, shownB, wantA, wantB;
    int stateA, slide, state;
    int offset, barX;
    void *d;
    DR_MODE *m;
    u8 *stats;
    short x;

    /* Ramp 8 starts at zero. The panel sets 1 or 3 and stepMenuRamps
       changes these to 2 or 0. Only lookups occur between the two reads.
       Other states would leave the offset in s5 unchanged. */
    if (getMenuRampState(8) == 0)
        return p;
    shownA = getStageOptionId(OVL2_CX->missionSlot, OVL2_CX->stageEntryId, 0, PICK->shownA);
    shownB = getStageOptionId(OVL2_CX->missionSlot, OVL2_CX->stageEntryId, 2, PICK->shownB);
    wantA = getStageOptionId(OVL2_CX->missionSlot, OVL2_CX->stageEntryId, 0, PICK->wantA);
    wantB = getStageOptionId(OVL2_CX->missionSlot, OVL2_CX->stageEntryId, 2, PICK->wantB);
    slideA = getMenuRampValue(9);
    slideB = getMenuRampValue(10);
    stateA = getMenuRampState(9);
    stateB = getMenuRampState(10);
    slide = getMenuRampValue(8);
    state = getMenuRampState(8);
    {
        RECT full = { 0, 0, 0x140, 0x1E0 };
        RECT clip;
        Ovl2PrimSrc2 bar;

        d = (DR_AREA *)p;
        p += sizeof(DR_AREA);
        SetDrawArea((DR_AREA *)d, (RECT *)&full);
        addPrim((u_long *)(ot + 4), d);

        if (state == 1)
            offset = (25 - slide) * 325 * (25 - slide) / 625;
        else if (state == 2)
            offset = 0;
        else if (state == 3)
            offset = (25 - slide) * 325 * (25 - slide) / 625;
        if (stateA != 3) {
            DRAW_PICK_CARD(d, shownA, wantA, slideA, 0xEA, 0x44, 0);
            DRAW_PICK_CARD(d, wantA, wantA, slideA, 0xBA, 0x44, 0);
        } else {
            DRAW_PICK_CARD(d, wantA, wantA, slideA, 0xEA, 0x44, 0);
            DRAW_PICK_CARD(d, shownA, wantA, slideA, 0xBA, 0x44, 0);
        }
        d = (DR_AREA *)p;
        p += sizeof(DR_AREA);
        x = offset + 0xEA;
        clip.x = x;
        clip.y = 0x44;
        clip.w = 0x30;
        clip.h = 0x58;
        if (x + clip.w >= 0x140)
            clip.w = 0x140 - x;
        if (x < 0x140) {
            SetDrawArea((DR_AREA *)d, (RECT *)&clip);
            addPrim((u_long *)(ot + 4), d);
        }
        if (stateB != 3) {
            SPRT *t;

            DRAW_PICK_CARD(t, shownB, shownB, slideB, 0xEA, 0xB8, 0);
            DRAW_PICK_CARD(t, wantB, wantB, slideB, 0xBA, 0xB8, 0);
        } else {
            SPRT *t;

            DRAW_PICK_CARD(t, wantB, wantB, slideB, 0xEA, 0xB8, offset);
            DRAW_PICK_CARD(t, shownB, shownB, slideB, 0xBA, 0xB8, offset);
        }
        d = (DR_AREA *)p;
        p += sizeof(DR_AREA);
        clip.x = offset + 0xEA;
        clip.y = 0xB8;
        clip.w = 0x30;
        clip.h = 0x58;
        if (clip.x + clip.w >= 0x140)
            clip.w = 0x140 - clip.x;
        if (clip.x < 0x140) {
            SetDrawArea((DR_AREA *)d, (RECT *)&clip);
            addPrim((u_long *)(ot + 4), d);
        }
        m = (DR_MODE *)p;
        p += sizeof(DR_MODE);
        SetDrawMode(m, 0, 0, 0x4C, 0);
        addPrim((u_long *)(ot + 4), m);
        barX = offset + 0x10A;
        stats = cardPanelStats[PICK->selectedOptionId];
        bar.r = 0xE5;
        bar.g = 0xE5;
        bar.b = 0xD5;
        bar.abe = 0;
        bar.x0 = barX;
        bar.y0 = 0x13A;
        bar.x1 = stats[0] * 0x26 / 0xF;
        bar.y1 = 8;
        stageScene->packetCursor = (int)emitMenuTile(&bar, (TILE *)stageScene->packetCursor, (u_long *)(ot + 4));
        bar.x0 = barX;
        bar.y0 = 0x14D;
        bar.x1 = stats[1] * 0x26 / 0xF;
        bar.y1 = 8;
        stageScene->packetCursor = (int)emitMenuTile(&bar, (TILE *)stageScene->packetCursor, (u_long *)(ot + 4));
        bar.x0 = barX;
        bar.y0 = 0x160;
        bar.x1 = stats[2] * 0x26 / 0xF;
        bar.y1 = 8;
        stageScene->packetCursor = (int)emitMenuTile(&bar, (TILE *)stageScene->packetCursor, (u_long *)(ot + 4));
        ((u8 *)((MenuGridPrefix *)menuGridState)->selection)[0xC] = stats[3];
        ((u8 *)((MenuGridPrefix *)menuGridState)->selection)[0xD] = PICK->selectedOptionId;
    }
    return p;
}

#undef DRAW_PICK_CARD

void commitStatPanelLoadout(void)
{
    int r;

    r = getStageOptionId(OVL2_CX->missionSlot, OVL2_CX->stageEntryId, 0, ((u8 *)menuPicker)[0x14]);
    switch (r) {
    case 0:
        gameDisplayState[0x3A9] = 1;
        break;
    case 1:
        gameDisplayState[0x3A9] = 2;
        break;
    case 2:
        gameDisplayState[0x3A9] = 3;
        break;
    case 3:
        gameDisplayState[0x3A9] = 4;
        break;
    case 4:
        gameDisplayState[0x3A9] = 5;
        break;
    case 5:
        gameDisplayState[0x3A9] = 6;
        break;
    }
    r = getStageOptionId(OVL2_CX->missionSlot, OVL2_CX->stageEntryId, 1, ((u8 *)menuPicker)[0x15]);
    switch (r) {
    case 0:
        gameDisplayState[0x3AA] = 0;
        gameDisplayState[0x3AB] = 0;
        break;
    case 1:
        gameDisplayState[0x3AA] = 1;
        gameDisplayState[0x3AB] = 1;
        break;
    case 2:
        gameDisplayState[0x3AA] = 2;
        gameDisplayState[0x3AB] = 2;
        break;
    case 3:
        gameDisplayState[0x3AA] = 1;
        gameDisplayState[0x3AB] = 3;
        break;
    case 4:
        gameDisplayState[0x3AA] = 4;
        gameDisplayState[0x3AB] = 4;
        break;
    case 5:
        gameDisplayState[0x3AA] = 10;
        gameDisplayState[0x3AB] = 10;
        break;
    case 6:
        gameDisplayState[0x3AA] = 7;
        gameDisplayState[0x3AB] = 7;
        break;
    case 7:
        gameDisplayState[0x3AA] = 1;
        gameDisplayState[0x3AB] = 5;
        break;
    case 8:
        gameDisplayState[0x3AA] = 6;
        gameDisplayState[0x3AB] = 6;
        break;
    }
}

INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText00);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText01);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText02);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText03);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText04);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText05);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText06);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText07);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText08);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText09);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText10);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText11);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText12);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText13);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText14);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText15);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText16);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText17);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText18);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText19);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText20);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText21);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText22);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText23);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText24);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText25);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText26);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText27);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText28);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText29);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText30);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText31);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText32);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText33);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText34);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText35);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText36);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText37);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText38);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText39);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText40);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText41);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText42);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText43);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText44);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText45);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText46);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText47);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText48);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText49);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText50);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText51);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText52);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText53);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText54);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText55);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText56);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText57);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText58);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText59);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText60);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText61);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", statPanelText62);

INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", modelIdLabel);

void drawStatPanelLines(void)
{
    TILE *p;
    int i;

    p = (TILE *)OVL2_GS->packetCursor;
    p->x0 = 0;
    p->w = 0x84;
    p->h = 0x13E;
    p->y0 = 0x1D;
    setlen(p, 3);
    p->r0 = 0;
    p->g0 = 0;
    p->b0 = 0;
    p->code = 0x60;
    setaddr(p, getaddr(OVL2_GS->activeOrderingTable));
    setaddr(OVL2_GS->activeOrderingTable, p);
    OVL2_GS->packetCursor = (int)(p + 1);
    i = OVL2_GS->pageIds[OVL2_GS->fC0];
    if (i <= 0) i = 1;
    if (i >= 0x25) i = 0x24;
    selectOverlayFont(7);
    setOverlayTextColor(0, 0x80, 0);
    setOverlayTextPosition(0xC, 0x40);
    drawOverlayString(modelIdLabel);
    setOverlayTextPosition(0xC, 0x60);
    drawOverlayString(statPanelLines[i][0]);
    setOverlayTextPosition(0xC, 0x70);
    drawOverlayString(statPanelLines[i][1]);
    setOverlayTextPosition(0xC, 0x90);
    drawOverlayString(statPanelLines[i][2]);
}

void beginStatPanelBrowsing(void)
{
    long *p = (long *)menuPicker;
    ((Ovl2Menu *)p)->transitionChoice = 0;
    ((Ovl2Menu *)p)->panelStep = 1;
    setDrawSelectionByte(4, 0);
    if (OVL2_CX->menuModeFlags & 0x10)
        drawStatPanelLines();
}

#define GSW(off) (menuGraphics[(off) / 4])
#define SND_F9EC8() (playGameSample(0x3D), setMenuRamp(2, 3, -1, -1), setMenuRamp(8, 3, -1, -1))

void handleStatPanelBrowseInput(void)
{
    int ok;
    int r;

    if ((OVL2_CX->menuModeFlags & 0x10) && OVL2_GS->loadStep != 3) {
        OVL2_CX->pressedOrRepeat &= ~0x3C;
        OVL2_CX->pressed &= ~0x3C;
    }
    setDrawSelectionByte(1, 0);
    if (OVL2_CX->menuModeFlags & 0x10) {
        if (OVL2_CX->missionSlot == 0x2A) {
            setDrawSelectionByte(3, 2);
            setDrawSelectionByte(2, 2);
        } else {
            if (OVL2_CX->held & 4)
                setDrawSelectionByte(2, 1);
            else
                setDrawSelectionByte(2, 0);
            if (OVL2_CX->held & 8)
                setDrawSelectionByte(3, 1);
            else
                setDrawSelectionByte(3, 0);
        }
    } else {
        if (OVL2_GS->fC0 == 0)
            setDrawSelectionByte(2, 2);
        else if (OVL2_CX->held & 4)
            setDrawSelectionByte(2, 1);
        else
            setDrawSelectionByte(2, 0);
        if (OVL2_GS->fC0 == GSW(0xE4) - 1)
            setDrawSelectionByte(3, 2);
        else if (OVL2_CX->held & 8)
            setDrawSelectionByte(3, 1);
        else
            setDrawSelectionByte(3, 0);
    }
    if (OVL2_GS->records[0][8].phase == 2)
        setDrawSelectionByte(4, 1);
    else
        setDrawSelectionByte(4, 0);
    if (OVL2_CX->missionSlot != 0x2A) {
        if (OVL2_CX->pressedOrRepeat & 8) {
            if (OVL2_CX->menuModeFlags & 0x10) {
                getStageEntryGroup(0, OVL2_GS->pageIds[OVL2_GS->fC0]);
                if (OVL2_GS->fC0 < OVL2_GS->pageCount - 1)
                    OVL2_GS->fC0++;
                else
                    OVL2_GS->fC0 = 0;
                GSW(0xC4) = 0;
                SND_F9EC8();
            } else if (OVL2_GS->fC0 < GSW(0xE4) - 1) {
                OVL2_GS->fC0++;
                SND_F9EC8();
            }
        } else if (OVL2_CX->pressedOrRepeat & 4) {
            if (OVL2_CX->menuModeFlags & 0x10) {
                getStageEntryGroup(0, OVL2_GS->pageIds[OVL2_GS->fC0]);
                if (OVL2_GS->fC0 > 0)
                    OVL2_GS->fC0--;
                else
                    OVL2_GS->fC0 = OVL2_GS->pageCount - 1;
                GSW(0xC4) = 0;
                SND_F9EC8();
            } else if (OVL2_GS->fC0 > 0) {
                OVL2_GS->fC0--;
                SND_F9EC8();
            }
        }
    }
    if (OVL2_CX->menuModeFlags & 0x10)
        drawStatPanelLines();
    else
        stepStatPanelPreviewLoad(1);
    ok = 1;
    if (OVL2_CX->menuModeFlags & 0x10) {
        if ((OVL2_CX->pressed & 0x10) && !(OVL2_CX->held & 0x2F)) {
            playGameSample(0x5B);
            playGameSample(0x3C);
            ((short *)menuPicker)[1] = 1;
            ((short *)menuPicker)[0] = 2;
        }
    } else {
        if (OVL2_GS->loadStep != 3)
            ok = 0;
        if ((OVL2_CX->pressed & 0x10) && !(OVL2_CX->held & 0x2F)) {
            r = getMenuRampState(2);
            if (r == 2 && ok) {
                setMenuRamp(5, 3, -1, -1);
                setMenuRamp(6, 3, -1, -1);
                setMenuRamp(3, 3, -1, -1);
                setMenuRamp(8, 3, -1, -1);
                playGameSample(0x5B);
                playGameSample(0x3C);
                ((short *)menuPicker)[1] = 1;
                ((short *)menuPicker)[0] = 2;
            }
        }
    }
    if ((OVL2_CX->pressed & 0x20) && !(OVL2_CX->held & 0x5F)) {
        setMenuRamp(2, 3, -1, -1);
        setMenuRamp(1, 3, -1, -1);
        setMenuRamp(3, 3, -1, -1);
        setMenuRamp(0xB, 3, -1, -1);
        setMenuRamp(5, 3, -1, -1);
        setMenuRamp(6, 3, -1, -1);
        setMenuRamp(7, 3, -1, -1);
        setMenuRamp(8, 3, -1, -1);
        playGameSample(0x5B);
        playGameSample(0x3B);
        retractMenuPathSprites();
        ((short *)menuPicker)[1] = 2;
        ((short *)menuPicker)[0] = 2;
    }
}

extern int getStageEntryId(int, unsigned int);
extern int defaultStageOption(int, unsigned, int);
extern int countStageOptions(int, unsigned int, int);

/* State step: when slot 6 is idle, f2 == 1 fills in the two pick lists and
 * f2 == 2 tears the screen down; otherwise fade the palette. */
void finishStatPanelBrowseTransition(void)
{
    setDrawSelectionByte(1, 0);
    if (OVL2_MN->transitionChoice == 1) {
        setDrawSelectionByte(4, 1);
    } else {
        setDrawSelectionByte(4, 0);
    }
    if (getMenuRampState(6) == 0) {
        if (OVL2_MN->transitionChoice == 1) {
            setMenuRamp(8, 1, 0, 0x19);
            resetDrawSlotOffset(0, 0xB);
            setActiveDrawSlotMask(0, 0x7A01);
            playGameSample(0x5A);
            OVL2_MN->panelStep = 3;
            OVL2_MN->chartFlags &= ~2;
            OVL2_CX->stageEntryId = getStageEntryId(OVL2_CX->missionSlot, OVL2_GS->fC0);
            PICK->shownA = PICK->wantA = defaultStageOption(OVL2_CX->missionSlot, OVL2_CX->stageEntryId, 0);
            PICK->shownB = PICK->wantB = defaultStageOption(OVL2_CX->missionSlot, OVL2_CX->stageEntryId, 1);
            PICK->countA = countStageOptions(OVL2_CX->missionSlot, OVL2_CX->stageEntryId, 0);
            PICK->countB = countStageOptions(OVL2_CX->missionSlot, OVL2_CX->stageEntryId, 1);
        }
        if (OVL2_MN->transitionChoice == 2) {
            requestStreamReset(0, 0);
            if (mapTracks[OVL2_CX->missionSlot].id != -1 && !(OVL2_CX->menuModeFlags & 0x10)) {
                initDrawSlotMotion(0, 5);
                initDrawSlotMotion(0, 6);
                setDrawSlotMotion(0, 7, 0, 0, 0x1F0, 0);
                setActiveDrawSlotMask(0, 0xE1);
                playGameSample(0x5A);
                OVL2_GS->viewerBank = 1;
            } else {
                OVL2_GS->menuBank = 0;
                OVL2_GS->menuPhase = 0;
                OVL2_GS->menuChoice = 0;
                initDrawSlotMotion(0, 1);
                if (OVL2_CX->menuModeFlags & 0x10) {
                    OVL2_CX->missionSlot = 0x3B;
                }
            }
            OVL2_GS->menuVoiceIndices[0] = playGameSample(0x5D);
            OVL2_GS->menuVoiceIndices[1] = playGameSample(0x5E);
            OVL2_GS->menuVoiceIndices[2] = playGameSample(0x5F);
            OVL2_GS->menuVoiceIndices[3] = playGameSample(0x60);
            OVL2_GS->menuVoiceIndices[4] = playGameSample(0x61);
            OVL2_GS->menuStep = 0;
            setMenuRamp(1, 1, 0, 0x28);
            OVL2_MN->chartFlags = 0;
            setResidentArenaCursor((int)menuPicker);
            stageScene->packetBuffers[1] = 0;
            stageScene->packetBuffers[0] = 0;
        }
    } else {
        emitScenePaletteFade(0x19 - getMenuRampValue(6));
    }
    if (OVL2_CX->menuModeFlags & 0x10) {
        drawStatPanelLines();
    }
}

void waitForLoadoutCards(void)
{
    setDrawSelectionByte(1, 1);
    setDrawSelectionByte(4, 0);
    if (getMenuRampState(8) == 2) {
        OVL2_MN->panelStep = 4;
        OVL2_MN->transitionChoice = 0;
    }
    if (OVL2_CX->menuModeFlags & 0x10)
        drawStatPanelLines();
}

void handleLoadoutConfirmation(void)
{
    short *p;

    if (OVL2_CX->menuModeFlags & 0x10)
        drawStatPanelLines();
    if (OVL2_CX->pressed & 0x10) {
        if ((OVL2_CX->held & 0x2F) == 0) {
            setMenuRamp(8, 3, -1, -1);
            setMenuRamp(2, 3, -1, -1);
            setMenuRamp(8, 3, -1, -1);
            setMenuRamp(1, 3, -1, -1);
            setMenuRamp(7, 3, -1, -1);
            playGameSample(0x5B);
            playGameSample(0x3C);
            p = (short *)menuPicker;
            p[0] = 5;
            p[1] = 1;
        }
    }
    if (OVL2_CX->pressed & 0x20) {
        if ((OVL2_CX->held & 0x5F) == 0) {
            setMenuRamp(8, 3, -1, -1);
            playGameSample(0x5B);
            playGameSample(0x3B);
            p = (short *)menuPicker;
            p[0] = 5;
            p[1] = 2;
        }
    }
}

void finishLoadoutTransition(void)
{
    int n;

    if (OVL2_MN->transitionChoice == 2)
        setDrawSelectionByte(4, 0);
    else
        setDrawSelectionByte(4, 1);
    if (getMenuRampState(8) == 0) {
        if (OVL2_MN->transitionChoice == 1) {
            OVL2_MN->chartFlags = 0;
            OVL2_GS->viewerBank = 3;
            OVL2_GS->menuStep = 0;
            commitStatPanelLoadout();
            setResidentArenaCursor((int)menuPicker);
            updateMenuStream(3, 0);
            playGameSample(0x5A);
        }
        if (OVL2_MN->transitionChoice == 2) {
            if (!(OVL2_CX->menuModeFlags & 0x10)) {
                setMenuRamp(3, 1, 0, 0x19);
                setMenuRamp(5, 1, 0, 0x19);
                setMenuRamp(6, 1, 0, 0x19);
                n = 8;
            } else
                n = 3;
            setMenuRamp(n, 1, 0, 0x19);
            setActiveDrawSlotMask(0, 0x7701);
            playGameSample(0x5A);
            OVL2_MN->panelStep = 0;
            OVL2_MN->chartFlags |= 2;
        }
    } else
        emitScenePaletteFade(getMenuRampValue(8));
    if (OVL2_CX->menuModeFlags & 0x10)
        drawStatPanelLines();
}

extern int computeStatPanelUnlockMask(void);
/* Three bar values scaled by 38/15 and a byte copied to the selection. */
u8 cardPanelStats[16][4] = {
    {5, 13, 6, 0}, {8, 12, 4, 0},
    {14, 9, 6, 0}, {6, 13, 8, 1},
    {15, 0, 15, 1}, {10, 12, 10, 1},
    {0, 0, 0, 2}, {8, 8, 13, 0},
    {8, 13, 4, 0}, {12, 8, 2, 0},
    {2, 6, 6, 0}, {8, 8, 13, 1},
    {15, 6, 15, 1}, {15, 6, 0, 0},
    {15, 6, 0, 1}, {7, 8, 13, 0},
};

u32 statPanelRequest[3] = {0x83E, 0, 0};
Ovl2Stat initialPanelStats = {0};

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(Ovl2Stat) == 0x18, "stat panel record");
#endif
void initStatPanel(void)
{
    int mask;
    int i;
    int n;

    mask = computeStatPanelUnlockMask();
    OVL2_GS->unlockMask = mask;
    requestStreamReset(0, 0);
    menuPicker = (long *)allocResidentBytes(0x13C);
    OVL2_MN->previewBuffer = (int)allocResidentBytes(0x4000);
    OVL2_MN->panelStep = 0;
    OVL2_MN->transitionChoice = 0;
    OVL2_MN->statsCopyPendingUse = 0;
    OVL2_GS->fC0 = 0;
    if (OVL2_CX->menuModeFlags & 0x10) {
        if (mask & 4)
            OVL2_CX->pageOpen[25] = 1;
        if (mask & 2)
            OVL2_CX->pageOpen[27] = 1;
        if (mask & 1) {
            OVL2_CX->pageOpen[31] = 1;
            OVL2_CX->pageOpen[32] = 1;
            OVL2_CX->pageOpen[33] = 1;
            OVL2_CX->pageOpen[34] = 1;
            OVL2_CX->pageOpen[35] = 1;
            OVL2_CX->pageOpen[36] = 1;
            OVL2_CX->pageOpen[1] = 1;
            OVL2_CX->pageOpen[2] = 1;
            OVL2_CX->pageOpen[18] = 1;
            OVL2_CX->pageOpen[19] = 1;
        }
        OVL2_GS->pageCount = 0;
        OVL2_GS->initialPage = 0;
        if (OVL2_CX->missionSlot == 0x2A) {
            OVL2_GS->pageIds[0] = 0x18;
            OVL2_GS->pageCount = 1;
        } else {
            for (i = 0; i < 0x40; i++) {
                if (OVL2_CX->pageOpen[i] == 1 && i != 0x18) {
                    OVL2_GS->pageIds[OVL2_GS->pageCount] = i;
                    if (OVL2_CX->stageEntryId == i)
                        OVL2_GS->initialPage = OVL2_GS->pageCount;
                    OVL2_GS->pageCount++;
                }
            }
        }
        OVL2_GS->fC0 = OVL2_GS->initialPage;
        if (OVL2_GS->pageIds[OVL2_GS->fC0] != OVL2_CX->stageEntryId) {
            OVL2_GS->fC0 = 0;
            OVL2_GS->initialPage = 0;
        }
        OVL2_GS->fC4 = 0;
    }
    allocateOverlaySceneBuffers();
    initOverlaySceneCamera();
    OVL2_MN->previousStats = (int)&initialPanelStats;
    OVL2_MN->shownStats = OVL2_GS->fB8 + OVL2_GS->fC0 * 0x18;
    *((u8 *)menuPicker + 0x118) = 0;
    if (~OVL2_CX->menuModeFlags & 0x10)
        setMenuStreamRequestTable(statPanelRequest);
    requestGameVoiceKeyOff(OVL2_GS->menuVoiceIndices[0]);
    requestGameVoiceKeyOff(OVL2_GS->menuVoiceIndices[1]);
    requestGameVoiceKeyOff(OVL2_GS->menuVoiceIndices[2]);
    requestGameVoiceKeyOff(OVL2_GS->menuVoiceIndices[3]);
    requestGameVoiceKeyOff(OVL2_GS->menuVoiceIndices[4]);
    if (~OVL2_CX->menuModeFlags & 0x10)
        updateMenuStream(1, 0);
    playGameSample(0x5A);
    if (OVL2_CX->menuModeFlags & 0x10) {
        setMenuRamp(3, 1, 0, 0x19);
        n = 0xB;
    } else {
        setMenuRamp(2, 1, 0, 0x19);
        setMenuRamp(8, 1, 0, 0x19);
        setMenuRamp(1, 1, 0, 0x19);
        setMenuRamp(3, 1, 0, 0x19);
        setMenuRamp(0xB, 1, 0, 0x19);
        setMenuRamp(5, 1, 0, 0x19);
        n = 6;
    }
    setMenuRamp(n, 1, 0, 0x19);
    setMenuRamp(7, 1, 0, 0x19);
    setActiveDrawSlotMask(0, 0x7701);
    sceneObjectSlots[2]->flags |= 0x1C000;
    sceneObjectSlots[2]->modelIndex = 2;
    sceneObjectSlots[2]->position.vx = 0;
    sceneObjectSlots[2]->position.vy = 0;
    sceneObjectSlots[2]->position.vz = 0;
    sceneObjectSlots[2]->rotation.vx = 0;
    sceneObjectSlots[2]->rotation.vy = 0x1000;
    sceneObjectSlots[2]->rotation.vz = 0x1000;
    LoadImage(&OVL2_GS->paletteRect, (u_long *)OVL2_GS->paletteFrom);
    DrawSync(0);
    OVL2_MN->chartFlags = 3;
    initLoadoutCardSprites();
    stepStatPanelPreviewLoad(0);
    if (OVL2_CX->menuModeFlags & 0x10) {
        setMenuRamp(2, 3, -1, -1);
        setMenuRamp(8, 3, -1, -1);
    }
    OVL2_GS->menuStep += 1;
}

void runStatPanel(void)
{
    if (~OVL2_CX->menuModeFlags & 0x10) {
        if (*(short *)menuPicker != 5)
            updateMenuStream(1, 0);
    }
    if (*menuPicker != 0x20002) {
        ClearOTagR((unsigned long *)stageScene->activeOrderingTable, 0x40);
        setaddr(stageScene->activeOrderingTable, getaddr(OVL2_GS->activeOrderingTable + 3)), setaddr(OVL2_GS->activeOrderingTable + 3, stageScene->activeOrderingTable + 0xFC);
        drawStatPanelPreview();
    }
    if ((unsigned)(*(unsigned short *)menuPicker - 3) < 3) {
        updateLoadoutCardSelection();
        OVL2_GS->packetCursor = drawPickCards(OVL2_GS->packetCursor, (int)OVL2_GS->activeOrderingTable);
    }
    OVL2_GS->packetCursor = drawStatChart(OVL2_GS->packetCursor);
    statPanelSteps[*(short *)menuPicker]();
    updateMenuStream(0, 0);
}

/* Only stage zero also writes the selected group. */
int selectMenuStageGroup(int stage)
{
    int result;

    if (stage == 0) {
        OVL2_GS->f80 = 1;
        goto returnOne; /* FAKE(goto): share the return with stages 20 to 34 and 54 so the store uses the result register */
    }
    if (stage < 0x14)
        return 0;
    if (stage < 0x23)
        goto returnOne;
    if (stage < 0x28)
        return 3;
    if (stage < 0x2D)
        return 2;
    if (stage < 0x31)
        return 3;
    if (stage < 0x36)
        return 2;
    if (stage == 0x36) {
returnOne:
        return 1;
    }
    if (stage < 0x39)
        return 2;
    result = stage < 0x3B;
    if (result)
        result = 3;
    return result;
}

int drawGroundLoadProgress(int arg)
{
    Ovl2PolySrcG4 s;
    Ovl2PolySrcG4 *p;
    s32 w;
    int i;

    p = &s;
    p->r0 = 0xE5;
    p->g0 = 0xE5;
    p->abe = 0;
    p->b0 = 0xD5;
    p->r1 = 0xE5;
    p->g1 = 0xE5;
    p->b1 = 0xD5;
    p->r2 = 0xE5;
    p->g2 = 0xE5;
    p->b2 = 0xD5;
    p->r3 = 0xE5;
    p->g3 = 0xE5;
    p->b3 = 0xD5;

    w = OVL2_GS->f1CC * 115 / OVL2_GS->f1C8;
#ifdef REGION_JPN
    if (w >= 0x74)
        w = 0x73;
#else
    if (w >= 0x73)
        w = 0x72;
#endif
    else if (w < 0)
        w = 0;

    p->x0 = 0xC0;
    p->y0 = 0x1A4;
    p->x1 = w + 0xC0;
    p->y1 = 0x1A4;
    p->x2 = 0xC0;
    p->y2 = 0x1AA;
    p->x3 = w + 0xC0;
    p->y3 = 0x1AA;
    arg = (int)emitMenuGouraudQuad(p, (POLY_G4 *)arg, OVL2_GS->activeOrderingTable);

    for (i = 0; i < 6; i++) {
        if (i < OVL2_GS->f1CC * 7 / OVL2_GS->f1C8)
            setDrawSelectionByte(i + 1, 1);
        else
            setDrawSelectionByte(i + 1, 0);
    }
    return arg;
}

int queueGroundLoadingScreenRead(void)
{
    int r;
    int one; /* FAKE(var): the constant 1 is a variable kept in a saved register across the call */

    displayScene->streamReadSlot = 0x71;
    r = streamReadListSize(&displayScene->streamReadSlot, 1);
    r = (int)allocResidentBytes(r);
    one = 1;
    OVL2_CX->assetReadPending = one;
    enqueueStreamReadList(&displayScene->streamReadSlot, 1, r, clearAssetReadPending);
    OVL2_GS->f1C8 = one;
    OVL2_GS->f1CC = 0;
    return 1;
}

int waitForGroundLoadingScreenRead(void) {
    return OVL2_CX->assetReadPending == 0;
}

int initGroundLoadingScreen(void)
{
    int *p;

    p = (int *)relocateOffsetList((void *)displayScene->streamReadSlot);
    uploadMenuTimBundle(p[0]);
    if (OVL2_GS->f80 == 0)
        uploadMenuTimBundle(p[2]);
    if (OVL2_GS->f80 == 1)
        uploadMenuTimBundle(p[3]);
    if (OVL2_GS->f80 == 2)
        uploadMenuTimBundle(p[4]);
    if (OVL2_GS->f80 == 3)
        uploadMenuTimBundle(p[5]);
    loadSampleBank((void *)p[1]);
    setResidentArenaCursor(p[1]);
    if (OVL2_GS->loadStep == 0)
        setActiveDrawSlotMask(2, (1 << (OVL2_GS->f80 + 2)) | 2);
    OVL2_GS->menuVoiceIndices[0] = playGameSample(groundCueIds[OVL2_GS->f80]);
    return 1;
}

int queueGroundBundleRead(void)
{
    int r, size;

    displayScene->streamReadSlot = groundBundleIds[OVL2_CX->missionSlot];
    size = streamReadListSize(&displayScene->streamReadSlot, 1);
    OVL2_GS->f1C8 += size;
    r = (int)allocResidentBytes(size);
    OVL2_GS->f1D0 = r;
    OVL2_GS->f1CC = 0;
    OVL2_CX->assetReadPending = 1;
    enqueueStreamReadList(&displayScene->streamReadSlot, 1, r, clearAssetReadPending);
    return 1;
}

int pollGroundBundleRead(void) {
    u32 local;
    Ovl2Gs *gs;
    int cur;
    int old;

    getStreamReadProgress(&local);
    gs = OVL2_GS;
    cur = local;
    old = gs->f1D0;
    gs->f1D0 = cur;
    cur = cur - old;
    gs->f1CC = gs->f1CC + cur;
    return OVL2_CX->assetReadPending == 0;
}

extern u8 *groundShadeMap;

int installGroundBundle(void)
{
    int *v;
    int t;
    int *q;

    v = (int *)relocateOffsetList((void *)displayScene->streamReadSlot);
    OVL2_GS->groundBundle = v;
    OVL2_GS->viewCommands = (GroundCommand *)v[2];
    q = OVL2_GS->groundBundle;
    groundShadeMap = (u8 *)q[0];
    uploadMenuTimBundle(OVL2_GS->groundBundle[7]);
    uploadMenuTimBundle(OVL2_GS->groundBundle[8]);
    t = menuStreamChoices[OVL2_CX->missionSlot * 4 + OVL2_CX->debriefMediaVariant][1];
    if (t == 0) {
        uploadMenuTim(*(int *)relocateOffsetList((void *)OVL2_GS->groundBundle[4]));
    } else if (t == 1) {
        uploadMenuTim(*(int *)relocateOffsetList((void *)OVL2_GS->groundBundle[5]));
    }
    setResidentArenaCursor(OVL2_GS->groundBundle[7]);
    OVL2_GS->f120 = (int *)relocateOffsetList((void *)OVL2_GS->groundBundle[1]);
    return 1;
}

int queueSharedMenuBundleRead(void)
{
    int r;

    displayScene->streamReadSlot = 0x72;
    r = streamReadListSize(&displayScene->streamReadSlot, 1);
    r = (int)allocResidentBytes(r);
    OVL2_GS->f1D0 = r;
    OVL2_CX->assetReadPending = 1;
    enqueueStreamReadList(&displayScene->streamReadSlot, 1, r, clearAssetReadPending);
    return 1;
}

int pollSharedMenuBundleRead(void)
{
    u32 t;
    int old;
    Ovl2Gs *p;

    getStreamReadProgress(&t);
    p = OVL2_GS;
    old = p->f1D0;
    p->f1D0 = t;
    p->f1CC += (int)t - old;
    if (OVL2_CX->assetReadPending == 0)
    {
        requestGameVoiceKeyOff(p->menuVoiceIndices[0]);
        return 1;
    }
    return 0;
}

int installSharedMenuBundle(void)
{
    s32 **v;
    int a;
    s32 **scripts;

    v = relocateOffsetList((void *)displayScene->streamReadSlot);
    menuGraphics[6] = (int)v;
    loadSampleBank(v[8]);
    uploadMenuTimBundle(*(int *)(menuGraphics[6] + 0x1C));
    setResidentArenaCursor(*(int *)(menuGraphics[6] + 0x1C));
    menuGraphics[0x2B] = *(int *)(menuGraphics[6] + 0x14);
    menuGraphics[0x55] = (int)allocResidentBytes(0x80);
    a = (int)allocResidentBytes(0x10);
    menuGraphics[0x6F] = a;
    copyOffsetListPointers((int **)(menuGraphics[6] + 0x10), (int **)a);
    menuGraphics[0x56] = (int)relocateOffsetList(((s32 **)menuGraphics[6])[3]);
    scripts = relocateOffsetList(((s32 **)menuGraphics[6])[2]);
    menuGraphics[0x57] = (int)scripts;
    setDrawScriptBank(scripts, 0x1B, 0);
    buildCardHeader((s32 **)menuGraphics[6], *(s32 **)(menuGraphics[6] + 4));
    initMenuEffects();
    return 1;
}

int dismissGroundLoadingScreen(void)
{
    if (getMenuRampState(1) != 2)
    {
        char *p = gameDisplayState;
        if (!(((Ovl2Ctx *)p)->pressed & 0x10))
            return 0;
        if (((Ovl2Ctx *)p)->held & 0x2F)
            return 0;
    }
    setActiveDrawSlotMask(2, 0);
    return 2;
}

int startGroundLoadRamp(void)
{
    setMenuRamp(1, 1, 0, 10);
    return 2;
}

int waitForGroundLoadRamp(void)
{
    if (getMenuRampState(1) == 2)
        return 3;
    return 0;
}

int func_800FBC40(void) { return 0; }

int initGroundLoadNotices(void)
{
    GameDisplayState *p;

    ((char *)menuGraphics)[0x7C] = 0;
    ((char *)menuGraphics)[0x7D] = 0;
    OVL2_GS->packetCursor = OVL2_GS->packetBuffers[OVL2_CX->displayBufferIndex];
    setDrawScriptBank(relocateOffsetList(drawBundleB), 8, 2);
    setActiveDrawSlotMask(2, 0);
    setMenuRamp(1, 1, 0, 0x78);
    if (OVL2_CX->f957 == 1) {
        setActiveDrawSlotMask(2, 0x40);
        menuGraphics[0x14] = 0x78;
        p = (GameDisplayState *)gameDisplayState;
        p->menuRecordBlock.missionCrashes[p->missionSlot] += (s16)p->stageCrashCount;
        p->menuRecordBlock.totalCrashes += (s16)p->stageCrashCount;
    }
    if (OVL2_CX->menuModeFlags & 1) {
        setActiveDrawSlotMask(2, 0x80);
        menuGraphics[0x14] = 0x78;
    }
    return 0x4000000;
}

int showGroundLoadNotices(void)
{
    if (OVL2_CX->menuModeFlags & 8)
        return 0x4000000;
    if (OVL2_CX->f957 == 0 && !(OVL2_CX->menuModeFlags & 1))
        return 0x4000000;
    OVL2_GS->activeOrderingTable = OVL2_GS->ot[OVL2_CX->displayBufferIndex];
    ClearOTagR(OVL2_GS->activeOrderingTable, 0x10);
    setaddr(OVL2_GS->activeOrderingTable, getaddr(OVL2_CX->f8)), setaddr(OVL2_CX->f8, OVL2_GS->activeOrderingTable + 15);
    OVL2_GS->packetCursor = OVL2_GS->packetBuffers[OVL2_CX->displayBufferIndex];
    beginOverlayTextFrame(OVL2_GS->activeOrderingTable);
    selectOverlayFont(7);
    setOverlayTextBlend(-1);
    configureOverlayTextTween(1, 1, 1);
    setOverlayTextTweenTime(1);
    setOverlayTextColor(0x18, 0xB8, 0xD0);
    if (OVL2_CX->f957 == 1) {
        setOverlayTextPosition(0xCA, 0x9B);
        printOverlayQuadText(linkLostLabel);
    }
    if (OVL2_CX->menuModeFlags & 1) {
        setOverlayTextPosition(0xE9, 0x91);
        printOverlayQuadText(rebootLabel);
    }
    if (OVL2_CX->pressed & 0x10) {
        if ((OVL2_CX->held & 0x2F) == 0)
            return 0x4000000;
    }
    if (OVL2_GS->f50 > 0) {
        OVL2_GS->f50--;
        OVL2_GS->packetCursor = emitMenuDrawScripts(OVL2_GS->packetCursor);
        return 0;
    }
    return 0x4000000;
}

INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", linkLostLabel);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", rebootLabel);

int stepGroundLoadingScreen(void)
{
    int r;
    int f;

    OVL2_GS->packetCursor = OVL2_GS->packetBuffers[OVL2_CX->displayBufferIndex];
    OVL2_CX->f957 = 0;
    f = OVL2_CX->menuModeFlags;
    OVL2_CX->menuModeFlags = f & ~1;
    if (OVL2_GS->loadStep != 0) {
        OVL2_GS->f88 = 0;
        OVL2_GS->sceneEntryStep = 0;
        return 0x4000000;
    }
    if (f & 8) return 0x4000000;
    if (OVL2_CX->recordConfirmed == 1) return 0x4000000;
    if (OVL2_CX->pictureListIndex != 0) return 0x4000000;
    if (OVL2_CX->missionSlot == 0x3B) return 0x4000000;
    r = groundLoadingScreenSteps[OVL2_GS->menuPhase]();
    OVL2_GS->activeOrderingTable = OVL2_GS->ot[OVL2_CX->displayBufferIndex];
    ClearOTagR(OVL2_GS->activeOrderingTable, 0x10);
    setaddr(OVL2_GS->activeOrderingTable, getaddr(OVL2_CX->f8)), setaddr(OVL2_CX->f8, OVL2_GS->activeOrderingTable + 15);
    OVL2_GS->packetCursor = drawGroundLoadProgress(OVL2_GS->packetCursor);
    OVL2_GS->packetCursor = emitMenuDrawScripts(OVL2_GS->packetCursor);
    if (r == 0) return 0;
    if (r == 1) {
        OVL2_GS->menuPhase++;
        return 0;
    }
    if (r == 2) {
        OVL2_GS->f88 = 0;
        OVL2_GS->sceneEntryStep = 0;
        OVL2_GS->loadStep = 1;
        return 0x4000000;
    }
    return 0;
}

void allocateOverlaySceneBuffers(void)
{
    int i;

#ifndef REGION_JPN
    allocateMenuPalettes();
#endif
    for (i = 0; i < 2; i++) {
        stageScene->orderingTables[i] = (int)allocResidentBytes(0x100);
        stageScene->packetBuffers[i] = (int)allocResidentBytes(0x4800);
    }
    stageScene->activeOrderingTable = stageScene->orderingTables[OVL2_CX->displayBufferIndex];
    stageScene->packetCursor = stageScene->packetBuffers[OVL2_CX->displayBufferIndex];
    sceneObjectSlots = (Ovl2Obj **)allocResidentBytes(0x100);
    extendedSceneObjects = sceneObjectSlots + 32;
    for (i = 0; i < 2; i++) {
        (sceneObjectSlots[i] = (Ovl2Obj *)allocResidentBytes(0x58))->flags = 0;
    }
    for (i = 2; i < 0x20; i++) {
        (sceneObjectSlots[i] = (Ovl2Obj *)allocResidentBytes(0x5C))->flags = 0;
    }
    for (i = 0; i < 0x20; i++) {
        sceneObjectSlots[i]->modelFlags = 0;
        sceneObjectSlots[i]->modelFrameQ12 = 0;
    }
    for (i = 0; i < 0x20; i++) {
        (extendedSceneObjects[i] = (Ovl2Obj *)allocResidentBytes(0x94))->flags = 0;
    }
    /* Retail requests one word. The other 63 entries overlap the next nine allocations. */
    stageScene->nearModels = (int *)allocResidentBytes(4);
    for (i = 0; i < 0x40; i++)
        stageScene->nearModels[i] = (int)allocResidentBytes(0x1C);
}

void initOverlaySceneLighting(void)
{
    SVECTOR v;
    SVECTOR r;
    MATRIX m;
    short *a;
    short *b;
    int *c;
    char *p;

    v.vz = 0x1000;
    p = (char *)stageScene;
    v.vx = 0;
    v.vy = 0;
    a = (short *)(p + 0x8C);
    b = (short *)(p + 0x6C);
    a[0] = 0x800;
    a[3] = 0x800;
    a[6] = 0x800;
    a[1] = 0;
    a[4] = 0;
    a[7] = 0;
    a[2] = 0;
    a[5] = 0;
    a[8] = 0;
    c = (int *)(p + 0xAC);
    b[0] = 0;
    b[1] = 0;
    b[2] = 0;
    b[3] = 0;
    b[4] = 0;
    b[5] = 0;
    b[6] = 0;
    b[7] = 0;
    b[8] = 0;
    c[0] = 0x54;
    c[1] = 0x54;
    c[2] = 0x54;
    r.vx = 0;
    r.vy = 0;
    r.vz = 0;
    RotMatrixYXZ(&r, &m);
    ApplyMatrixSV(&m, &v, (SVECTOR *)b);
    r.vx = 0;
    r.vy = 0;
    r.vz = 0;
    RotMatrixYXZ(&r, &m);
    ApplyMatrixSV(&m, &v, (SVECTOR *)(p + 0x72));
}

void initOverlaySceneCamera(void)
{
    SVECTOR buf;
    Ovl2Cam *p;

    memset(&buf, 0, sizeof(buf));
    stageScene->activeCamera = &stageScene->camera;
    initCamera(stageScene->activeCamera, 200, 8000, 0x6D60, &buf);
    initOverlaySceneLighting();
    p = stageScene;
    p->activeCamera->positionX = 0;
    p->activeCamera->positionY = 0xFFE00000;
    p->activeCamera->positionZ = 0;
    p->activeCamera->angleX = -0x1000;
    p->activeCamera->angleY = 0;
    p->activeCamera->angleZ = 0;
    p->cameraMatrix.t[2] = 0;
    p->cameraMatrix.t[1] = 0;
    p->cameraMatrix.t[0] = 0;
    p->viewMatrix.t[2] = 0;
    p->viewMatrix.t[1] = 0;
    p->viewMatrix.t[0] = 0;
    buildYxzRotationQ12((SVECTOR *)&p->activeCamera->angleX, &p->cameraMatrix);
    TransposeMatrix(&stageScene->cameraMatrix, &stageScene->viewMatrix);
    halveGroundMatrixRowsXZ(&stageScene->viewMatrix);
    SetGeomOffset(0, 0);
    func_800A7138(stageScene->activeCamera->projectionScale);
}

void resetPictureMovieDecoder(void) {
    DecDCTReset(0);
    DecDCToutCallback(uploadPictureMovieSlice);
    DecDCTvlcBuild(menuMovieDecoder->vlcTable);
    menuMovieDecoder->stopRequested = 0;
    menuMovieDecoder->outputDone = 1;
}

void configurePictureMovieBuffers(MovieDecoderInit *a)
{
    MenuMovieDecoder *p, *q;
    int i;
    char *dst;
    u16 t;

    p = menuMovieDecoder;
    p->streamId = a->stream;
    p->streamRingBytes = a->size;
    p->streamRingAddress = (int)a->buffer;
    p->input[0] = (u_int *)a->input[0];
    p->input[1] = (u_int *)a->input[1];
    /* FAKE(expr): advance the decoder base and keep output at offset 0x10. */
    dst = (char *)p;
    for (i = 0; i < 10; i++) {
        *(u_int **)(dst + 0x10) = (u_int *)a->output[i];
        dst += sizeof(p->output[0]);
    }
    menuMovieDecoder->rgb24 = a->mode;
    menuMovieDecoder->pageRects[0].a = a->phase[0].x;
    menuMovieDecoder->pageRects[0].b = a->phase[0].y;
    menuMovieDecoder->pageRects[1].a = a->phase[1].x;
    t = a->phase[1].y;
    menuMovieDecoder->pageRects[0].c = 0;
    menuMovieDecoder->pageRects[0].d = 0;
    menuMovieDecoder->pageRects[1].c = 0;
    menuMovieDecoder->pageRects[1].d = 0;
    menuMovieDecoder->pageRects[1].b = t;
    menuMovieDecoder->sliceX = a->phase[0].x;
    menuMovieDecoder->sliceY = a->phase[0].y;
    if (a->mode == 0)
        menuMovieDecoder->sliceWidth = 0x10;
    else
        menuMovieDecoder->sliceWidth = 0x18;
    q = menuMovieDecoder; /* FAKE(var): separate reset pointer keeps the reload before the f4E store. */
    q->outputIndex = 0;
    q->inputIndex = 0;
    q->sliceHeight = 0;
    menuMovieDecoder->frameHeight = 0;
    menuMovieDecoder->frameWidth = 0;
    menuMovieDecoder->sliceWords = 0;
    menuMovieDecoder->writePage = 0;
    menuMovieDecoder->outputDone = 0;
    menuMovieDecoder->stopRequested = 0;
    menuMovieDecoder->decodeStopLatched = 0;
    menuMovieDecoder->timeout = 0x12C;
}

void markPictureMovieStreamEnded(s32 result)
{
    menuMovieDecoder->stopRequested = 1;
}

char *initPictureMovieDecoderArena(int a0, int a1, char *buf, unsigned a3, unsigned arg4,
                    unsigned arg5, int arg6, int arg7, int arg8, int arg9)
{
    MovieDecoderInit s;
    int i;

    menuMovieDecoder = (MenuMovieDecoder *)buf;
    buf += sizeof(*menuMovieDecoder);
    a3 = ((a3 + 3) >> 2) << 2;
    s.buffer = buf;
    buf = buf + a3;
    s.stream = a0;
    s.size = a3;
    s.input[0] = buf;
    arg4 = (arg4 + 3) >> 2;
    arg5 = (arg5 + 3) >> 2;
    buf = buf + arg4 * 4;
    s.input[1] = buf;
    buf = buf + arg4 * 4;
    for (i = 0; i < 10; i++) {
        s.output[i] = buf;
        buf = buf + arg5 * 4;
    }
    s.phase[0].x = arg6;
    s.phase[0].y = arg7;
    s.phase[1].x = arg8;
    s.phase[1].y = arg9;
    s.mode = a1;
    configurePictureMovieBuffers(&s);
    resetPictureMovieDecoder();
    requestStreamReset(0, 0);
    return buf;
}

void queuePictureMoviePlayback(void)
{
    enqueueStreamPlayback(menuMovieDecoder->streamId, menuMovieDecoder->streamRingAddress,
                  menuMovieDecoder->streamRingBytes, 0x1000, markPictureMovieStreamEnded);
}

int primePictureMovieFrame(int nonblocking)
{
    volatile int cnt;

    if (nonblocking != 0) {
        if (expandPictureMovieFrameVlc(menuMovieDecoder))
            return 1;
        if (--menuMovieDecoder->timeout < 0)
            menuMovieDecoder->stopRequested = 1;
        return 0;
    }
    cnt = 120;
    while (!expandPictureMovieFrameVlc(menuMovieDecoder)) {
        pumpStreamQueue();
        VSync(0);
        if (--cnt < 0) {
            menuMovieDecoder->stopRequested = 1;
            break;
        }
    }
    return 1;
}

int decodeAvailablePictureMovieFrame(int arg)
{
    if (menuMovieDecoder->stopRequested)
        return 1;
    if (expandPictureMovieFrameVlc(menuMovieDecoder)) {
        menuMovieDecoder->outputDone = 0;
        DecDCTin(menuMovieDecoder->input[menuMovieDecoder->inputIndex], menuMovieDecoder->rgb24 | 2);
        DecDCTout(menuMovieDecoder->output[menuMovieDecoder->outputIndex], menuMovieDecoder->sliceWords);
        syncPictureMovieFrameOutput(menuMovieDecoder, arg);
        menuMovieDecoder->timeout = 300;
    } else if (menuMovieDecoder->timeout > 0) {
        menuMovieDecoder->timeout--;
    } else {
        menuMovieDecoder->stopRequested = 1;
    }
    return 0;
}

int syncPictureMovieFrameOutput(MenuMovieDecoder *a0, int a1)
{
    volatile int cnt;
    volatile int t;
    int r;

    cnt = 0x40000;
    if (a1 != 0) {
        r = a0->outputDone;
    } else {
        while ((r = a0->outputDone) == 0) {
            t = menuMovieDecoder->stopRequested;
            cnt = cnt - 1;
            if (cnt <= 0 || t != 0) {
                a0->outputDone = 1;
                a0->writePage = (a0->writePage == 0);
                a0->sliceX = a0->pageRects[a0->writePage].a;
                a0->sliceY = a0->pageRects[a0->writePage].b;
            }
        }
    }
    return r;
}

void uploadPictureMovieSlice(void)
{
    LoadImage((RECT *)&menuMovieDecoder->sliceX, (u_long *)menuMovieDecoder->output[menuMovieDecoder->outputIndex]);
    if (menuMovieDecoder->outputIndex < 9)
        menuMovieDecoder->outputIndex = menuMovieDecoder->outputIndex + 1;
    else
        menuMovieDecoder->outputIndex = 0;
    menuMovieDecoder->sliceX = menuMovieDecoder->sliceX + menuMovieDecoder->sliceWidth;
    if ((short)menuMovieDecoder->sliceX <
        menuMovieDecoder->pageRects[menuMovieDecoder->writePage].a + menuMovieDecoder->pageRects[menuMovieDecoder->writePage].c) {
        DecDCTout(menuMovieDecoder->output[menuMovieDecoder->outputIndex], menuMovieDecoder->sliceWords);
    } else {
        menuMovieDecoder->outputDone = 1;
        menuMovieDecoder->writePage = menuMovieDecoder->writePage ^ 1;
        menuMovieDecoder->sliceX = menuMovieDecoder->pageRects[menuMovieDecoder->writePage].a;
        menuMovieDecoder->sliceY = menuMovieDecoder->pageRects[menuMovieDecoder->writePage].b;
    }
}

int expandPictureMovieFrameVlc(MenuMovieDecoder *p)
{
    u_int *t;
    int v;
    int a;

    if (OVL2_GS->f118 == 1) {
        if (acquireStreamChunk(&t, &menuStreamHeader) != 0)
            return 0;
        OVL2_GS->f118 = 0;
        if (menuStreamHeader->chunkKey == 0)
            p->stopRequested = 1;
        p->f11054 = menuStreamHeader->chunkKey;
        a = menuStreamHeader->frameHeight;
        if (p->frameHeight != a) {
            p->frameHeight = a;
            p->sliceWords = (a * p->sliceWidth) >> 1;
            p->sliceHeight = a;
            p->pageRects[1].d = a;
            p->pageRects[0].d = a;
        }
        if (p->frameWidth != menuStreamHeader->widthOrFrameCount) {
            v = menuStreamHeader->widthOrFrameCount;
            p->frameWidth = v;
            if (p->rgb24)
                v = v * 3 >> 1;
            p->pageRects[1].c = v;
            p->pageRects[0].c = v;
        }
        p->inputIndex ^= 1;
        DecDCTvlcSize2(DecDCTBufSize(t) / 4 + 1);
        if (DecDCTvlc2(t, p->input[p->inputIndex], p->vlcTable) == 1)
            return 0;
        OVL2_GS->f118 = 1;
        releaseStreamChunk(menuStreamHeader);
        return 1;
    }
    if (OVL2_GS->f118 != 0)
        return 1;
    if (DecDCTvlc2(0, 0, p->vlcTable) != 1) {
        OVL2_GS->f118 = 1;
        releaseStreamChunk(menuStreamHeader);
        return 1;
    }
    return 0;
}

void beginPictureMovie(void)
{
    RECT s;
    int a, b, c, d;
    int v;
    int *f = (int *)gameDisplayState;
    int m = 0x10000000;
    DisplayControl *p = displayControl;
    *f |= m;
    p->vsyncMode = 0;

    movieRequest = (MovieRequest *)allocResidentBytes(sizeof(MovieRequest));
    movieRequest->packets[0] = (u_long *)allocResidentBytes(0x400);
    movieRequest->packets[1] = (u_long *)allocResidentBytes(0x400);
    a = 0x340;
    b = 0x100;
    c = 0x180;
    d = 0xC0;
    movieRequest->state = 0;
    movieRequest->pos[0].x = a;
    movieRequest->pos[0].y = b;
    movieRequest->pos[1].x = a;
    movieRequest->pos[1].y = c;
    movieRequest->width = d;
    movieRequest->height = 0x80;
    movieRequest->offsetX = 0;
    movieRequest->offsetY = 0;
    v = OVL2_GS->pictureStreamId;
    if (v)
        movieRequest->streamId = v;
    movieRequest->rgb24 = 0;
    movieRequest->vramBackup = 0;
    movieRequest->timeout = 0x78;
    s.x = a;
    s.y = b;
    s.w = d;
    s.h = 0x80;
    ClearImage(&s, 0, 0, 0);
    s.x = a;
    s.y = c;
    ClearImage(&s, 0, 0, 0);
    OVL2_GS->pictureMovieState = 0x8000;
    menuGraphics[0x46] = 1;
}

void finishPictureMovie(void) {
    RECT s;
    int mask;

    mask = 0xEFFFFFFF;
    *(int *)gameDisplayState = *(int *)gameDisplayState & mask;
    s.x = 0x340;
    s.y = 0x100;
    s.w = 0xC0;
    s.h = 0x80;
    ClearImage(&s, 0, 0, 0);
    s.x = 0x340;
    s.y = 0x180;
    ClearImage(&s, 0, 0, 0);
    OVL2_GS->pictureComplete = 1;
    setResidentArenaCursor((int)menuMovieDecoder);
}
