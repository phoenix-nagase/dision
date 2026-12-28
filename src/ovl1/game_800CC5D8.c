#include "common.h"
#include "psyq/string.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"
#include "ace3/offset_list.h"

extern char titleLogoutLabel[];
extern char titleEasyLabel[];
extern char titleNormalLabel[];
extern char titleHardLabel[];

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(MenuFontState) == 0x24, "small font state");
_Static_assert(__builtin_offsetof(MenuFontState, sprite) == 8, "sprite cursor");
_Static_assert(__builtin_offsetof(MenuFontState, drawMode) == 0x14, "draw mode cursor");
_Static_assert(sizeof(TitleMenuState) == 0xE4, "menu allocation");
_Static_assert(__builtin_offsetof(TitleMenuState, ranks) == 0x94, "mission ranks");
_Static_assert(__builtin_offsetof(GameDisplayState, menuRecordBlock.bestRank) == 0xC1C, "rank table");
#endif
extern DisplayControl *displayControl;
extern DisplayScene *displayScene;
extern char initialMenuScript[];
extern MenuFontState *menuFontState;
extern MenuKey lowerKeys[51];
extern MenuKey upperKeys[51];
extern u32 menuArenaCursor;
extern u32 menuArenaLast;
extern u32 menuArenaBase;
extern u32 menuArenaUsed;
extern char *menuPortStorage;

s32 initMenuSceneState(void)
{
    s16 i;

    gameDisplayState->menuRecordBlock.pictureListIndex = 0;
    gameDisplayState->menuRecordBlock.recordConfirmed = 0;
    gameDisplayState->menuRecordBlock.menuModeFlags &= ~8;
    gameDisplayState->missionSlot = gameDisplayState->savedMissionSlot;
    gameDisplayState->stageEntryId = gameDisplayState->savedStageEntryId;
    titleMenuState = (TitleMenuState *)allocResidentBytes(sizeof(TitleMenuState));
    for (i = 0; i < 2; i++) {
        titleMenuState->packetBuffers[i] = (void *)allocResidentBytes(0x2000);
    }
    initMenuAudio();
    titleMenuState->group = 1;
    titleMenuState->groupStep = 0;
    titleMenuState->menuTicks = 0;
    titleMenuState->f12 = 0;
    titleMenuState->f40 = 0;
    titleMenuState->rankIdleTicks = 0;
    titleMenuState->exitRequest = 0;
    titleMenuState->introChoice = 0;
    titleMenuState->cardPort = 0;
    titleMenuState->accountSlot = 0;
    titleMenuState->fileCursor = 0;
    titleMenuState->pendingFileChoice = 0;
    titleMenuState->introTriangleTick = 0;
    titleMenuState->pages[0] = lowerKeys;
    titleMenuState->pages[1] = upperKeys;
    titleMenuState->keyboardPage = 0;
    titleMenuState->keyIndex = 0;
    titleMenuState->cardNoticeActive = 0;
    titleMenuState->overridePortCondition = 1;
    gameDisplayState->menuRecordBlock.f15 = 0;
    allocateCardBuffers();
    resetCardState();
    titleMenuState->cardEventsActive = 0;
    initMenuText();
    initSmallMenuTextBuffers();
    return 0x04000000;
}

s32 updateMenuScene(void)
{
    u_long *ot = gameDisplayState->f8;

    titleMenuState->menuTicks++;
    titleMenuState->packetCursor = titleMenuState->packetBuffers[gameDisplayState->displayBufferIndex];
    beginMenuOrderingTable(ot + 1);
    beginMenuText(getMenuOrderingTable() + 1);
    setMenuTextOrigin(0x32, 0x12C);
    setMenuTextColor(0x40, 0x40, 0x40);
    if (titleMenuState->cardEventsActive != 0) {
        updateCardPortPolling();
    }
    drawMenuPagesAndStepTransitions();
    if (menuGroups[titleMenuState->group] != 0) {
        menuGroups[titleMenuState->group][titleMenuState->groupStep]();
    }
    if (titleMenuState->rankIdleTicks > 600) {
        if (titleMenuState->cardEventsActive != 0) {
            closeMenuCardEvents();
        }
        gameDisplayState->f3A0 = 4;
        gameDisplayState->menuStreamIndex = 0;
        return 0x60000005;
    }
    if (titleMenuState->exitRequest != 0) {
        requestStreamReset(0, 0);
        if (titleMenuState->cardEventsActive != 0) {
            closeMenuCardEvents();
        }
        if (gameDisplayState->menuRecordBlock.menuModeFlags & 0x10) {
            gameDisplayState->menuEntryMode = 0;
        } else {
            gameDisplayState->menuEntryMode = 2;
        }
        displayControl->requestFlags |= 4;
        return 0x60000003;
    }
    return 0;
}

u8 *sortMissionRanks(u8 *buf)
{
    /* Ranks are 1 through 5. Zero is an empty record. */
    int counts[6];
    int i, out, best, rank;

    for (i = 5; i >= 0; i--)
        counts[i] = 0;
    for (i = 1; i < 0x38; i++) {
        if (i == 0x13 || i == 0x31 || i == 0x36)
            continue;
        rank = gameDisplayState->menuRecordBlock.bestRank[0][i];
        best = 5;
        if (rank)
            best = rank;
        rank = gameDisplayState->menuRecordBlock.bestRank[1][i];
        if (rank && rank < best)
            best = rank;
        rank = gameDisplayState->menuRecordBlock.bestRank[2][i];
        if (rank && rank < best)
            best = rank;
        counts[best]++;
    }

    out = 0;
    for (i = 0; i < counts[1]; ) {
        i++;
        buf[out] = 1;
        out++;
    }
    for (i = 0; i < counts[2]; ) {
        i++;
        buf[out] = 2;
        out++;
    }
    for (i = 0; i < counts[3]; ) {
        i++;
        buf[out] = 3;
        out++;
    }
    for (i = 0; i < counts[4]; ) {
        i++;
        buf[out] = 4;
        out++;
    }
    for (i = 0; i < counts[5]; ) {
        i++;
        buf[out] = 5;
        out++;
    }
    while (out < 0x34) {
        buf[out] = 5;
        out++;
    }
    return buf;
}

TILE *drawRankPulse(u_long *ot, TILE *p)
{
    s32 t;
    s16 r, g, b;

    setTile(p);
    p->x0 = 0x6E;
    p->y0 = 0xE5;
    p->w = 8;
    p->h = 16;
    t = abs(gameDisplayState->vsyncTick % 120 - 60);
    r = t * -29 / 60 + 0xE5;
    g = t * -132 / 60 + 0xE4;
    b = t * -198 / 60 + 0xDE;
    p->r0 = r;
    p->g0 = g;
    p->b0 = b;
    addPrim(ot, p);
    return p + 1;
}

void beginRankDisplay(void)
{
    TitleMenuState *p;
    int i, n;

    p = titleMenuState;
    p->stepTimer = 0;
    p->f10 = 0;
    p->groupStep = 1;
    setMenuPageMask(1);
    displayControl->requestFlags |= 8;
    displayControl->clearR = 0xE5;
    displayControl->clearG = 0xE4;
    displayControl->clearB = 0xDE;
    sortMissionRanks(titleMenuState->ranks);
    i = 0;
    do {
        n = i + 1;
        setMenuScriptCondition(n, titleMenuState->ranks[i]);
        i = n;
    } while (i < 0x34);
}

void updateRankDisplay(void)
{
    int i;

    drawRankPulse(gameDisplayState->f8, titleMenuState->packetCursor);
    if (gameDisplayState->input.pressed & 0x40) {
        titleMenuState->group = 2;
        titleMenuState->groupStep = 0;
        titleMenuState->f10 = 0;
        displayControl->requestFlags |= 8;
        displayControl->clearR = 0;
        displayControl->clearG = 0x70;
        displayControl->clearB = 0x78;
        playGameSample(0x58);
        i = 1;
        do {
            setMenuScriptCondition(i, 0);
            i++;
        } while (i < 0x38);
        titleMenuState->rankIdleTicks = 0;
    } else {
        titleMenuState->rankIdleTicks = titleMenuState->rankIdleTicks + 1;
    }
}

int resolveCardIconFrames(int **pp, int **out) {
    int *a = *pp;
    int n = *a;
    int i;

    for (i = 0; i < *a; i++) {
        out[i] = a + a[i + 1] / 4;
    }
    return n;
}

s32 beginAccountMenuLoad(void)
{
    s32 t;

    displayControl->displayMode = 1;
    displayControl->requestFlags |= 9;
    displayControl->vsyncMode = 0;
    displayControl->clearR = 0;
    displayControl->clearG = 0;
    displayControl->clearB = 0;
    requestStreamReset(0, 0);
    initMenuDrawContext();
    menuDrawContext->pageScripts = relocateOffsetList(initialMenuScript);
    if (gameDisplayState->menuRecordBlock.menuModeFlags & 2) {
        setMenuPageMask(1);
    } else {
        setMenuPageMask(0);
    }
    initMenuText();
    displayScene->streamReadSlot = 0x70;
    t = (s32)allocResidentBytes(streamReadListSize(&displayScene->streamReadSlot, 1));
    gameDisplayState->assetReadPending = 1;
    enqueueStreamReadList(&displayScene->streamReadSlot, 1, t, clearAssetReadPending);
    titleMenuState->stepTimer = 0x78;
    return 0x04000000;
}

int installAccountMenuAssets(void)
{
    s32 **items;

    items = relocateOffsetList((char *)displayScene->streamReadSlot);
    loadSampleBank(items[8]);
    enableGameVoiceReverb();
    menuDrawContext->scriptHeader = *items[0];
    menuDrawContext->pageScripts = relocateOffsetList(items[0]);
    buildCardHeader(&items[1], items[2]);
    uploadTitleMenuTimList(items[4]);
    uploadTitleMenuTim((s32)items[6]);
    setResidentArenaCursor((u32)items[4]);
    initMenuHistory((s32)items[3]);
    gameDisplayState->menuRecordBlock.menuModeFlags &= ~2;
    return 0x04000000;
}

s32 pollAccountMenuLoad(void)
{
    titleMenuState->stepTimer--;
    if (gameDisplayState->assetReadPending == 0) {
        if (!(gameDisplayState->menuRecordBlock.menuModeFlags & 2) || (gameDisplayState->input.pressed & 0x10) || titleMenuState->stepTimer < 0) {
            return installAccountMenuAssets();
        }
    }
    beginMenuText(gameDisplayState->f8);
    selectMenuFont(7);
    setMenuTextBlendMode(-1);
    setMenuTextReveal(1, 1, 1);
    setMenuTextRevealTick(1);
    setMenuTextColor(0x18, 0xB8, 0xD0);
    if (gameDisplayState->menuRecordBlock.menuModeFlags & 2) {
        setMenuTextOrigin(0xE9, 0x91);
        printMenuText(titleLogoutLabel);
    }
    beginMenuOrderingTable(gameDisplayState->f8);
    drawMenuPagesAndStepTransitions();
    return 0;
}

void initSmallMenuTextBuffers(void)
{
    s16 i;
    s16 j;
    SPRT *p;
    DR_MODE *m;

    menuFontState = (MenuFontState *)allocResidentBytes(sizeof(MenuFontState));
    menuFontState->f18 = 0;
    menuFontState->f1C = 0;
    menuFontState->animationFrame = 0;
    for (i = 0; i < 2; i++) {
        menuFontState->spriteBuffers[i] = (SPRT *)allocResidentBytes(1000 * sizeof(SPRT));
        menuFontState->drawModeBuffers[i] = (DR_MODE *)allocResidentBytes(100 * sizeof(DR_MODE));
        p = menuFontState->spriteBuffers[i];
        for (j = 0; j < 1000; j++) {
            setSprt(p);
            p->w = 8;
            p->h = 14;
            p->clut = getClut(640, 262);
            p++;
        }
        m = menuFontState->drawModeBuffers[i];
        for (j = 0; j < 100; j++) {
            SetDrawMode(m, 0, 0, getTPage(0, 0, 704, 256), 0);
            m++;
        }
    }
}

extern u8 menuGlyphAdvances[92];

typedef struct {
    u8 r, g, b;
} MenuTextColor;

/* Small-font text at (x, y). flags: 1 proportional, 2 pulsing, 4 a bright run sweeping in, 8 one dark letter sweeping. */
void drawSmallMenuText(s32 x, s32 y, u8 *str, u_long *ot, MenuTextColor col, u8 flags)
{
    MenuTextColor c;
    s16 n;
    s16 len;
    u8 px;
    u8 line;
    s32 ch;

    n = 0;
    len = strlen((char *)str);
    px = 0;
    line = 0;

    while ((ch = *str) != 0) {
        if (ch == '\n') {
            px = 0;
            line++;
            str++;
            continue;
        }
        if ((u32)(ch - 0x21) >= 0x5A) {
            *str = ' ';
        }
        if (*str == ' ') {
            if (flags & 1) {
                px += 4;
            } else {
                px += 6;
            }
        } else {
            c.r = col.r;
            c.g = col.g;
            c.b = col.b;
            if (flags & 2) {
                c.r = col.r + abs(menuFontState->animationFrame % 120 - 60) * col.r / 60 - col.r / 2;
                c.g = col.g + abs(menuFontState->animationFrame % 120 - 60) * col.g / 60 - col.g / 2;
                c.b = col.b + abs(menuFontState->animationFrame % 120 - 60) * col.b / 60 - col.b / 2;
            }
            if (flags & 4) {
                if (n < menuFontState->animationFrame / 4 % (len + 4)) {
                    c.r = col.r * 2;
                    c.g = col.g * 2;
                    c.b = col.b * 2;
                } else {
                    c.r = col.r / 4;
                    c.g = col.g / 4;
                    c.b = col.b / 4;
                }
            }
            if (flags & 8) {
                if (n == menuFontState->animationFrame / 5 % (len + 4)) {
                    c.r = col.r / 4;
                    c.g = col.g / 4;
                    c.b = col.b / 4;
                } else {
                    c.r = col.r * 2;
                    c.g = col.g * 2;
                    c.b = col.b * 2;
                }
            }
            menuFontState->sprite->r0 = c.r;
            menuFontState->sprite->g0 = c.g;
            menuFontState->sprite->b0 = c.b;
            menuFontState->sprite->x0 = px + x;
            menuFontState->sprite->y0 = line + y;
            menuFontState->sprite->u0 = (*str - 0x41) % 32 * 8;
            menuFontState->sprite->v0 = (*str - 0x21) / 32 * 14;
            addPrim(ot, menuFontState->sprite);
            menuFontState->sprite++;
            if (flags & 1) {
                px += menuGlyphAdvances[*str - 0x21];
            } else {
                px += 6;
            }
        }
        str++;
        n++;
    }
    addPrim(ot, menuFontState->drawMode);
    menuFontState->drawMode++;
}

void beginSmallMenuTextFrame(void) {
    int *p = (int *)gameDisplayState;
    MenuFontState *q = menuFontState;
    DR_MODE *b;

    q->sprite = q->spriteBuffers[p[1]];
    b = q->drawModeBuffers[p[1]];
    q->animationFrame = q->animationFrame + 1;
    q->drawMode = b;
}

void resetMenuArena(u32 base)
{
    menuArenaCursor = base;
    menuArenaBase = base;
    menuArenaUsed = 0;
}

u32 allocMenuBytes(unsigned int size)
{
    unsigned int words;
    u32 previous;

    previous = menuArenaCursor;
    menuArenaLast = previous;
    words = size + 3;
    words >>= 2;
    menuArenaCursor += words * 4;
    menuArenaUsed += words * 4;
    return menuArenaLast;
}

u32 menuBytesUsed(void)
{
    return menuArenaUsed;
}

void releaseMenuBytes(unsigned size)
{
    unsigned t = (size + 3) >> 2;
    menuArenaUsed = menuArenaUsed - t * 4;
    menuArenaCursor = menuArenaCursor - t * 4;
}

void beginIntroMenu(void)
{
    MenuGradient gradient;
    u_long *ot;
    Unk800DD9D0_7C *p;

    titleMenuState->groupStep = 1;
    titleMenuState->stepTimer = 0;
    titleMenuState->introTriangleTick = 0;
    if (titleMenuState->cardEventsActive == 0) {
        openTitleCardEvents();
        resetCardPorts();
    }
    titleMenuState->cardEventsActive = 1;
    setMenuTransition(1, 1, 0, 0x3C);
    setMenuTransition(3, 1, 0, 0x3C);
    setMenuTransition(0xF, 1, 0, 0x3C);
    ot = getMenuOrderingTable();
    gradient.quad.x0 = 0x10A;
    gradient.quad.y0 = 0x1C;
    gradient.quad.x1 = 0x137;
    gradient.quad.y1 = 0x1C;
    gradient.quad.x2 = 0x10A;
    gradient.quad.y2 = 0x94;
    gradient.quad.x3 = 0x137;
    gradient.quad.y3 = 0x94;
    gradient.quad.semi = 0;
    gradient.quad.r0 = 0;
    gradient.quad.g0 = 0x70;
    gradient.quad.b0 = 0x78;
    gradient.quad.r1 = 0;
    gradient.quad.g1 = 0x70;
    gradient.quad.b1 = 0x78;
    gradient.quad.r2 = 0;
    gradient.quad.g2 = 0x70;
    gradient.quad.b2 = 0x78;
    gradient.quad.r3 = 0;
    gradient.quad.g3 = 0x70;
    gradient.quad.b3 = 0x78;
    titleMenuState->packetCursor = emitTitleMenuGouraudQuad(&gradient.quad, titleMenuState->packetCursor, ot + 14);
    if (gameDisplayState->input.deviceKind & 0x10) {
        setMenuScriptCondition(5, 1);
    } else {
        setMenuScriptCondition(5, 0);
    }
    setMenuPageMask(0xBE);
    setMenuScriptCondition(4, 1);
    titleMenuState->streamTrack.resourceId = 0x83D;
    p = &titleMenuState->streamTrack;
    p->fadeEnabled = 0;
    p->fadeTicks = 0;
    p->sectorSkip = 0;
    p->nextTrack = 0;
    pushMenuHistoryCode(2);
    titleMenuState->overridePortCondition = 1;
    setMenuScriptCondition(0x10, 2);
}

void updateIntroMenu(void)
{
    MenuGradient gradient;
    s32 card0, card1;
    s32 thirdEnabled;
    u_long *ot;
    s32 i, j;
    s32 t;
    s32 phase;
    s32 inputPhase;
    s32 previous;

    card0 = getCardPortStatus(0);
    card1 = getCardPortStatus(1);
    ot = getMenuOrderingTable();
    thirdEnabled = gameDisplayState->menuRecordBlock.reopenFlags & 1;
    gradient.quad.semi = 0;
    gradient.quad.r0 = 0;
    gradient.quad.g0 = 0x70;
    gradient.quad.b0 = 0x78;
    gradient.quad.r1 = 0;
    gradient.quad.g1 = 0x70;
    gradient.quad.b1 = 0x78;
    gradient.quad.r2 = 0;
    gradient.quad.g2 = 0x70;
    gradient.quad.b2 = 0x78;
    if (titleMenuState->introTriangleTick < 30) {
        for (i = 0; i < 5; i++) {
            for (j = 0; j < 5; j++) {
                t = (j + i) * 2 - (titleMenuState->introTriangleTick - 30);
                if (t >= 0) {
                    gradient.quad.x0 = 0x113 + j * 9 - t;
                    gradient.quad.y0 = 100 - i * 18;
                    gradient.quad.x1 = 0x113 + j * 9;
                    gradient.quad.y1 = 100 - i * 18;
                    gradient.quad.x2 = 0x113 + j * 9;
                    gradient.quad.y2 = 100 - i * 18 + t * 2;
                    titleMenuState->packetCursor = emitTitleMenuGouraudTriangle(&gradient.quad, titleMenuState->packetCursor, ot + 14);
                }
            }
        }
        titleMenuState->introTriangleTick++;
    }
    titleMenuState->packetCursor = queueCounterRotatingTitleMenuQuads(0x46, 0x19A, (gameDisplayState->vsyncTick % 64) << 6, titleMenuState->packetCursor);
    phase = getMenuTransitionPhase(1);
    if ((gameDisplayState->input.pressed & 0x10) || phase == 0) {
        if (phase == 1 || phase == 2) {
            setMenuTransition(1, 3, -1, -1);
            setMenuTransition(3, 3, -1, -1);
            setMenuTransition(8, 3, -1, -1);
            playGameSample(0x59);
        } else {
            setMenuTransition(1, 0, 0, 0);
            setMenuTransition(3, 0, 0, 0);
            setMenuTransition(8, 0, 0, 0);
            if (titleMenuState->introChoice != 2) {
                titleMenuState->group = titleMenuState->introChoice + 3;
                titleMenuState->groupStep = 0;
                titleMenuState->f10 = 0;
            } else {
                titleMenuState->groupStep++;
            }
        }
    } else if (gameDisplayState->input.pressed & 0x20) {
        titleMenuState->group = 1;
        titleMenuState->groupStep = 0;
        titleMenuState->rankIdleTicks = 0;
        playGameSample(0x3B);
        requestStreamReset(0, 0);
        titleMenuState->cardEventsActive = 0;
        closeMenuCardEvents();
        resetCardPorts();
        return;
    }
    previous = titleMenuState->introChoice;
    inputPhase = getMenuTransitionPhase(1);
    if ((gameDisplayState->input.pressed & 2) && inputPhase == 2) {
        if (titleMenuState->introChoice < 2) {
            titleMenuState->introChoice++;
        } else {
            titleMenuState->introChoice = 0;
        }
        if (titleMenuState->introChoice == 1 && card0 != 5 && card1 != 5 && inputPhase == 2) {
            titleMenuState->introChoice = 2;
        }
        if (titleMenuState->introChoice == 2 && thirdEnabled == 0) {
            titleMenuState->introChoice = 0;
        }
    }
    if ((gameDisplayState->input.pressed & 1) && inputPhase == 2) {
        if (titleMenuState->introChoice != 0) {
            titleMenuState->introChoice--;
        } else {
            titleMenuState->introChoice = 2;
        }
        if (titleMenuState->introChoice == 2 && thirdEnabled == 0) {
            titleMenuState->introChoice--;
        }
        if (titleMenuState->introChoice == 1 && card0 != 5 && card1 != 5 && inputPhase == 2) {
            titleMenuState->introChoice = 0;
        }
    }
    if (titleMenuState->introChoice != previous) {
        playGameSample(0x3D);
    }
    if (titleMenuState->introChoice == 1 && card0 != 5 && card1 != 5 && getMenuTransitionPhase(1) == 2) {
        titleMenuState->introChoice = 0;
    }
    if (titleMenuState->introChoice == 0) {
        setMenuScriptCondition(6, 0);
    } else {
        setMenuScriptCondition(6, 1);
    }
    if (card0 != 5 && card1 != 5) {
        setMenuScriptCondition(7, 2);
    } else if (titleMenuState->introChoice == 1) {
        setMenuScriptCondition(7, 0);
    } else {
        setMenuScriptCondition(7, 1);
    }
    if (thirdEnabled == 0) {
        setMenuScriptCondition(8, 2);
    } else if (titleMenuState->introChoice == 2) {
        setMenuScriptCondition(8, 0);
    } else {
        setMenuScriptCondition(8, 1);
    }
    setMenuScriptCondition(1, 1);
    titleMenuState->stepTimer++;
    if (gameDisplayState->input.deviceKind & 0x10) {
        setMenuScriptCondition(5, 1);
    } else {
        setMenuScriptCondition(5, 0);
    }
    if (isDiscResourceAvailable(titleMenuState->streamTrack.resourceId) == 1 && titleMenuState->group == 2 && syncStreamQueue(1) == 0) {
        enqueueStreamTrackList(&titleMenuState->streamTrack, 1, 0);
    }
}

void beginIntroDiscCheck(void)
{
    char *a;
    char *b;

    a = *(char **)&titleMenuState;
    b = *(char * volatile *)&gameDisplayState;
    ((TitleMenuState *)a)->groupStep = *(unsigned short *)(a + 0xE) + 1;
    ((TitleMenuState *)a)->introDiscStep = 0;
    setMenuDiscCheckStage(((GameDisplayState *)b)->missionSlot);
}

void updateIntroDiscCheck(void)
{
    s32 r;
    s32 s;

    r = menuDiscCheckSteps[titleMenuState->introDiscStep]();
    if (r & 1) {
        titleMenuState->introDiscStep++;
    }
    if (r & 2) {
        titleMenuState->exitRequest = 1;
        return;
    }
    if (r & 4) {
        titleMenuState->introDiscStep = 1;
    }
    s = getMenuDiscCheckResult();
    if (titleMenuState->introDiscStep >= 2) {
        setMenuPageMask(0x400036);
        setMenuScriptCondition(4, 4);
    }
    if (s == 1) {
        setMenuScriptCondition(1, 0x49);
    }
    if (s == 2) {
        setMenuScriptCondition(1, 0x46);
    }
    if (s == 3) {
        setMenuScriptCondition(1, 0x47);
    }
    if (s == 4) {
        setMenuScriptCondition(1, 0x65);
    }
    if (s == 5) {
        setMenuScriptCondition(1, 0x66);
    }
    if (s == 6) {
        setMenuScriptCondition(1, 0);
    }
}

void resetNewAccountProgress(void)
{
    s32 i;
    MenuRecordBlock *q = &gameDisplayState->menuRecordBlock;

    q->f0 = 0;
    q->selectedSaveSlot = 6;
    q->pictureListIndex = 0;
    for (i = 0; i < 0x3C; i++) {
        q->bestFrames[0][i] = 0x8CA0;
        q->bestFrames[1][i] = 0x8CA0;
        q->bestFrames[2][i] = 0x8CA0;
        q->bestFrames[3][i] = 0x8CA0;
        q->lastFrames[i] = 0x8CA0;
    }
    for (i = 0; i < 0x3C; i++) {
        q->bestRank[0][i] = 0;
        q->bestRank[1][i] = 0;
        q->bestRank[2][i] = 0;
        q->bestRank[3][i] = 0;
        q->lastRank[i] = 0;
    }
    /* This path clears only 60 of the 80 saved values. */
    for (i = 0; i < 0x3C; i++) {
        q->detailStatus[i] = 0;
    }
    for (i = 0; i < 0xB4; i++) {
        q->pictureStatus[i] = 0;
    }
    for (i = 0; i < 0x3C; i++) {
        q->lastDebriefEventCount[i] = 0;
        q->missionCrashes[i] = 0;
    }
    q->totalMissionFrames = 0;
    q->totalDebriefEvents = 0;
    q->totalCrashes = 0;
    for (i = 0; i < 0x40; i++) {
        q->stageEntryFlags[i] = 0;
    }
    for (i = 0; i < 0x10; i++) {
        q->stageOptionFlags[i] = 0;
    }
    gameDisplayState->menuRecordBlock.menuModeFlags &= ~0x10;
}

void beginAccountNameEntry(void)
{
    TitleMenuState *p = titleMenuState;

    p->pageStep++;
    p->f10 = 0;
    p->stepTimer = 0;
    resetMenuSlot(0xB);
    resetMenuSlot(6);
    setMenuPageMask(0x85E);
    setMenuTransition(0xF, 1, 0, 0x3C);
    setMenuScriptCondition(1, 0xF);
    setMenuScriptCondition(4, 0x16);
    setAccountNameDisplay(0x6F, 0x96, 1, 1);
    pushMenuHistoryCode(0xE);
}

/* Name entry: the cursor f5B runs over rows 0-13, 14-26, 27-38, 39-49 and the two keys 50, 51. */
void updateAccountNameEntry(void)
{
    char *name;
    s32 len;

    setMenuScriptCondition(2, titleMenuState->keyIndex);
    name = getAccountDisplayName(0);
    len = strlen(name);
    if (gameDisplayState->input.pressedOrRepeat & 8) {
        if (titleMenuState->keyIndex < 14) {
            if (titleMenuState->keyIndex == 13) {
                titleMenuState->keyIndex = 0;
            } else {
                titleMenuState->keyIndex++;
            }
        } else if (titleMenuState->keyIndex < 27) {
            if (titleMenuState->keyIndex == 26) {
                titleMenuState->keyIndex = 14;
            } else {
                titleMenuState->keyIndex++;
            }
        } else if (titleMenuState->keyIndex < 39) {
            if (titleMenuState->keyIndex == 38) {
                titleMenuState->keyIndex = 26;
            } else {
                titleMenuState->keyIndex++;
            }
        } else if (titleMenuState->keyIndex < 50) {
            if (titleMenuState->keyIndex == 49) {
                titleMenuState->keyIndex = 39;
            } else {
                titleMenuState->keyIndex++;
            }
        } else if (titleMenuState->keyIndex < 52) {
            if (titleMenuState->keyIndex == 51) {
                titleMenuState->keyIndex = 50;
            } else {
                titleMenuState->keyIndex++;
            }
        }
        playGameSample(0x3D);
    } else if (gameDisplayState->input.pressedOrRepeat & 4) {
        if (titleMenuState->keyIndex < 14) {
            if (titleMenuState->keyIndex == 0) {
                titleMenuState->keyIndex = 13;
            } else {
                titleMenuState->keyIndex--;
            }
        } else if (titleMenuState->keyIndex < 27) {
            if (titleMenuState->keyIndex == 14) {
                titleMenuState->keyIndex = 26;
            } else {
                titleMenuState->keyIndex--;
            }
        } else if (titleMenuState->keyIndex < 39) {
            if (titleMenuState->keyIndex == 27) {
                titleMenuState->keyIndex = 26;
            } else {
                titleMenuState->keyIndex--;
            }
        } else if (titleMenuState->keyIndex < 50) {
            if (titleMenuState->keyIndex == 39) {
                titleMenuState->keyIndex = 49;
            } else {
                titleMenuState->keyIndex--;
            }
        } else if (titleMenuState->keyIndex < 52) {
            if (titleMenuState->keyIndex == 50) {
                titleMenuState->keyIndex = 51;
            } else {
                titleMenuState->keyIndex--;
            }
        }
        playGameSample(0x3D);
    } else if (gameDisplayState->input.pressedOrRepeat & 2) {
        if (titleMenuState->keyIndex < 14) {
            if (titleMenuState->keyIndex == 13) {
                titleMenuState->keyIndex += 13;
            } else {
                titleMenuState->keyIndex += 14;
            }
        } else if (titleMenuState->keyIndex < 27) {
            if (titleMenuState->keyIndex == 26) {
                titleMenuState->keyIndex += 23;
            } else {
                titleMenuState->keyIndex += 13;
            }
        } else if (titleMenuState->keyIndex < 39) {
            if (titleMenuState->keyIndex == 38) {
                titleMenuState->keyIndex += 11;
            } else {
                titleMenuState->keyIndex += 12;
            }
        } else if (titleMenuState->keyIndex < 48) {
            titleMenuState->keyIndex = 50;
        } else if (titleMenuState->keyIndex < 50) {
            titleMenuState->keyIndex = 51;
        } else if (titleMenuState->keyIndex < 51) {
            titleMenuState->keyIndex = 2;
        } else if (titleMenuState->keyIndex < 52) {
            titleMenuState->keyIndex = 9;
        }
        playGameSample(0x3D);
    } else if (gameDisplayState->input.pressedOrRepeat & 1) {
        if (titleMenuState->keyIndex < 9) {
            titleMenuState->keyIndex = 50;
        } else if (titleMenuState->keyIndex < 14) {
            titleMenuState->keyIndex = 51;
        } else if (titleMenuState->keyIndex < 27) {
            titleMenuState->keyIndex -= 14;
        } else if (titleMenuState->keyIndex < 39) {
            titleMenuState->keyIndex -= 13;
        } else if (titleMenuState->keyIndex < 50) {
            titleMenuState->keyIndex -= 12;
        } else if (titleMenuState->keyIndex < 51) {
            titleMenuState->keyIndex = 41;
        } else if (titleMenuState->keyIndex < 52) {
            titleMenuState->keyIndex = 48;
        }
        playGameSample(0x3D);
    } else if (gameDisplayState->input.pressed & 0x40) {
        if (len > 0) {
            titleMenuState->page = 1;
            titleMenuState->pageStep = 0;
            playGameSample(0x59);
        } else {
            playGameSample(0x30);
        }
    } else if (gameDisplayState->input.pressed & 0x300) {
        titleMenuState->keyboardPage ^= 1;
        playGameSample(0x2F);
    } else if (gameDisplayState->input.pressed & 0x10) {
        switch (titleMenuState->keyIndex) {
        case 13:
            if (len > 0) {
                len--;
                playGameSample(0x2E);
            }
            name[len] = 0;
            break;
        case 26:
            if (len > 0) {
                titleMenuState->page = 1;
                titleMenuState->pageStep = 0;
                playGameSample(0x59);
            } else {
                playGameSample(0x30);
            }
            break;
        case 49:
            titleMenuState->keyboardPage ^= 1;
            playGameSample(0x2F);
            break;
        case 51:
            titleMenuState->keyIndex = 0;
            titleMenuState->group = 2;
            titleMenuState->groupStep = 0;
            titleMenuState->f10 = 0;
            resetMenuSlot(7);
            resetMenuSlot(9);
            setMenuPageMask(0xBE);
            playGameSample(0x3B);
            setResidentArenaCursor((s32)menuPortStorage);
            break;
        default:
            if (len < 8) {
                if (titleMenuState->pages[titleMenuState->keyboardPage][titleMenuState->keyIndex].label[0] == ' ' && len == 0) {
                    playGameSample(0x30);
                } else {
                    name[len++] = titleMenuState->pages[titleMenuState->keyboardPage][titleMenuState->keyIndex].label[0];
                    name[len] = 0;
                    playGameSample(0x2F);
                }
            }
            break;
        }
    } else if (gameDisplayState->input.pressed & 0x20) {
        if (len > 0) {
            len--;
            playGameSample(0x2E);
            name[len] = 0;
        } else if (titleMenuState->keyIndex != 51) {
            titleMenuState->keyIndex = 51;
            playGameSample(0x3D);
        }
    }
    titleMenuState->stepTimer++;
}

void beginAccountNameConfirmation(void)
{
    unsigned short *p = (unsigned short *)titleMenuState;

    p[0x27] = p[0x27] + 1;
    resetMenuSlot(0xC);
    setMenuPageMask(0x105E);
    setMenuScriptCondition(1, 0x10);
    setMenuScriptCondition(4, 0x16);
    setAccountNameDisplay(0x6F, 0x96, 1, 0);
    pushMenuHistoryCode(0xE);
}

void updateAccountNameConfirmation(void)
{
    if (gameDisplayState->input.held & 0x10) {
        if (gameDisplayState->input.pressed & 0x10) {
            char *s;
            titleMenuState->page = 2;
            titleMenuState->pageStep = 0;
            s = getAccountDisplayName(0);
            strcpy(gameDisplayState->playerName, s);
            resetNewAccountProgress();
#ifdef REGION_JPN
            resetPadProfiles(gameDisplayState->profiles);
            {
                GameDisplayState *state = gameDisplayState;
                state->f39C = 1;
                state->input.flags |= 1;
                state->input.flags &= ~4;
            }
            gameDisplayState->f95A = 0;
#endif
            gameDisplayState->menuRecordBlock.reopenFlags &= ~1;
            playGameSample(0x59);
        }
    }
    if (gameDisplayState->input.held & 0x20) {
        if (gameDisplayState->input.pressed & 0x20) {
            titleMenuState->page = 0;
            titleMenuState->pageStep = 0;
            playGameSample(0x3B);
        }
    }
}

void beginDifficultyMenu(void)
{
    TitleMenuState *p;
    int h;

    p = titleMenuState;
    h = *(u16 *)((char *)p + 0x4E);
    p->stepTimer = 0;
    *(u16 *)((char *)p + 0x4E) = h + 1;
    resetMenuSlot(10);
    setMenuPageMask(0x43E);
    setMenuTransition(0xF, 1, 0, 0x3C);
    setMenuScriptCondition(1, 0xB);
    setMenuScriptCondition(4, 6);
    setAccountNameDisplay(0x40, 0x32, 1, 0);
    pushMenuHistoryCode(0x10);
}

void updateDifficultyMenu(void)
{
    int difficulty, direction, pressed, line, i;

    difficulty = gameDisplayState->difficulty;
    direction = gameDisplayState->input.pressedOrRepeat;
    pressed = gameDisplayState->input.pressed;
    if (difficulty < 0) {
        difficulty = 0;
    } else if (difficulty >= 3) {
        difficulty = 2;
    }
    selectMenuFont(4);
    setMenuTextColor(0x80, 0x80, 0x80);
    setMenuTextBlendMode(2);
    setMenuTextOrigin(0x6A, 0xA6);
    printMenuText(titleEasyLabel);
    setMenuTextOrigin(0x6A, 0xDA);
    printMenuText(titleNormalLabel);
    setMenuTextOrigin(0x6A, 0x10E);
    printMenuText(titleHardLabel);
    if (pressed & 0x20) {
        titleMenuState->page = 0;
        titleMenuState->pageStep = 0;
        playGameSample(0x3B);
    } else if (pressed & 0x10) {
        titleMenuState->page = 3;
        titleMenuState->pageStep = 0;
        playGameSample(0x59);
    } else if (direction & 3) {
        if (direction & 2) {
            difficulty = (difficulty + 1) % 3;
        }
        if (direction & 1) {
            difficulty = (difficulty + 2) % 3;
        }
        gameDisplayState->difficulty = difficulty;
        playGameSample(0x3D);
    }
    i = 0;
    line = 6;
    do {
        if (i == difficulty)
            setMenuScriptCondition(line, 0);
        else
            setMenuScriptCondition(line, 1);
        line++;
        i++;
    } while (i < 3);
    titleMenuState->stepTimer = titleMenuState->stepTimer + 1;
}

void beginSoundOptionsPrompt(void)
{
    s16 v;

    v = titleMenuState->pageStep;
    *(s32 *)((char *)titleMenuState + 0x50) = 0;
    titleMenuState->stepTimer = 0;
    titleMenuState->pageStep = v + 1;
    resetMenuSlot(0xD);
    setMenuPageMask(0x2056);
    setMenuScriptCondition(1, 0x11);
    setMenuScriptCondition(4, 0x17);
    setAccountNameDisplay(0x40, 0x32, 1, 0);
    pushMenuHistoryCode(0x11);
}

void updateSoundOptionsPrompt(void)
{
    if ((gameDisplayState->input.held & 0x10) && (gameDisplayState->input.pressed & 0x10))
    {
        titleMenuState->page = 4;
        titleMenuState->pageStep = 0;
        playGameSample(0x59);
    }
    else if ((gameDisplayState->input.held & 0x20) && (gameDisplayState->input.pressed & 0x20))
    {
        titleMenuState->page = 7;
        titleMenuState->pageStep = 0;
        playGameSample(0x3B);
    }
    titleMenuState->stepTimer++;
}

void beginSoundOptions(void)
{
    void *v = titleMenuState;

    *(unsigned short *)((char *)v + 0x4E) = *(unsigned short *)((char *)v + 0x4E) + 1;
    ((TitleMenuState *)v)->stepTimer = 0;
    resetMenuSlot(0xE);
    setMenuPageMask(0x4016);
    setMenuScriptCondition(1, 0x12);
    setAccountNameDisplay(0x40, 0x32, 1, 0);
    pushMenuHistoryCode(0x12);
}

extern void setStreamMono(s32);
extern void applyStreamMix(void);
extern s32 measureTitleMenuCdLevel(void);
extern s32 soundOptionLine; /* the selected line of the sound options: 0 output mode, 1 and 2 the two volumes */

/* On page 4, the rotating quads leave zero at both MenuBox.semi
 * addresses before every update. The handler leaves both flags untouched. */
void updateSoundOptions(void)
{
    MenuBox bar;
    s32 pad1[2]; /* FAKE(pad): frame size */
    MenuBox gauge;
    s32 pad2[2]; /* FAKE(pad): frame size */
    u_long *ot;
    s32 v;
    s32 keys;
    s32 level;

    ot = getMenuOrderingTable();
    level = measureTitleMenuCdLevel();
    gauge.x = 0x44;
    gauge.y = 0xE0;
    level = level * 15 / 0x7FFF;
    gauge.w = level * 7;
    gauge.h = 12;
    gauge.r = 0xC8;
    gauge.g = 0xC8;
    gauge.b = 0xC8;
    titleMenuState->packetCursor = drawMenuBox(&gauge, titleMenuState->packetCursor, getMenuOrderingTable());
    if (!(gameDisplayState->audioFlags & 1)) {
        if (soundOptionLine == 0) {
            setMenuScriptCondition(6, 0);
        } else {
            setMenuScriptCondition(6, 1);
        }
    } else {
        setMenuScriptCondition(6, 2);
    }
    if (gameDisplayState->audioFlags & 1) {
        if (soundOptionLine == 0) {
            setMenuScriptCondition(7, 0);
        } else {
            setMenuScriptCondition(7, 1);
        }
    } else {
        setMenuScriptCondition(7, 2);
    }
    if (gameDisplayState->audioFlags & 1) {
        setStreamMono(1);
    } else {
        setStreamMono(0);
    }
    applyStreamMix();

    bar.x = gameDisplayState->voiceVolume * 221 / 255 + 0x45;
    bar.y = 0xE5;
    bar.r = bar.g = bar.b = 0;
    bar.w = 4;
    bar.h = 0x40;
    titleMenuState->packetCursor = drawMenuBox(&bar, titleMenuState->packetCursor, ot + 1);
    bar.x = 0x46;
    bar.y = 0xE5;
    if (soundOptionLine == 1) {
        bar.r = 0xC8;
        bar.g = 0xC8;
        bar.b = 0xC8;
    } else {
        bar.r = 8;
        bar.g = 0xC8;
        bar.b = 0xC0;
    }
    bar.w = gameDisplayState->voiceVolume * 221 / 255;
    bar.h = 0x40;
    titleMenuState->packetCursor = drawMenuBox(&bar, titleMenuState->packetCursor, ot + 1);

    bar.x = gameDisplayState->cdVolume * 221 / 255 + 0x45;
    bar.y = 0x133;
    bar.r = bar.g = bar.b = 0;
    bar.w = 4;
    bar.h = 0x40;
    titleMenuState->packetCursor = drawMenuBox(&bar, titleMenuState->packetCursor, ot + 1);
    bar.x = 0x46;
    bar.y = 0x133;
    if (soundOptionLine == 2) {
        bar.r = 0xC8;
        bar.g = 0xC8;
        bar.b = 0xC8;
    } else {
        bar.r = 8;
        bar.g = 0xC8;
        bar.b = 0xC0;
    }
    bar.w = gameDisplayState->cdVolume * 221 / 255;
    bar.h = 0x40;
    titleMenuState->packetCursor = drawMenuBox(&bar, titleMenuState->packetCursor, ot + 1);

    if (gameDisplayState->input.pressedOrRepeat & 2) {
        if (soundOptionLine < 2) {
            soundOptionLine++;
        } else {
            soundOptionLine = 0;
        }
        playGameSample(0x3D);
    }
    if (gameDisplayState->input.pressedOrRepeat & 1) {
        if (soundOptionLine > 0) {
            soundOptionLine--;
        } else {
            soundOptionLine = 2;
        }
        playGameSample(0x3D);
    }
    keys = gameDisplayState->input.pressedOrRepeat;
    if (keys & 0xC) {
        switch (soundOptionLine) {
        case 0:
            if (keys & 8) {
                if (gameDisplayState->audioFlags & 1) {
                    gameDisplayState->audioFlags &= ~1;
                } else {
                    gameDisplayState->audioFlags |= 1;
                }
            }
            if (keys & 4) {
                if (gameDisplayState->audioFlags & 1) {
                    gameDisplayState->audioFlags &= ~1;
                } else {
                    gameDisplayState->audioFlags |= 1;
                }
            }
            playGameSample(0x3D);
            break;
        case 1:
            v = gameDisplayState->voiceVolume;
            if (keys & 8) {
                v += 0x10;
            }
            if (keys & 4) {
                v -= 0x10;
            }
            if (v >= 0x100) {
                v = 0xFF;
            } else if (v < 0) {
                v = 0;
            }
            if (gameDisplayState->voiceVolume != v) {
                playGameSample(0x2E);
                gameDisplayState->voiceVolume = v;
            }
            break;
        case 2:
            v = gameDisplayState->cdVolume;
            if (keys & 8) {
                v += 0x10;
            }
            if (keys & 4) {
                v -= 0x10;
            }
            if (v >= 0x100) {
                v = 0xFF;
            } else if (v < 0) {
                v = 0;
            }
            if (gameDisplayState->cdVolume != v) {
                playGameSample(0x2E);
                gameDisplayState->cdVolume = v;
            }
            break;
        }
    }
    if (gameDisplayState->input.pressed & 0x10) {
        titleMenuState->page = 6;
        titleMenuState->pageStep = 0;
        playGameSample(0x59);
    } else if (gameDisplayState->input.pressed & 0x20) {
        titleMenuState->page = 3;
        titleMenuState->pageStep = 0;
        playGameSample(0x3B);
    }
    setMenuScriptCondition(8, 0);
    setMenuScriptCondition(9, 0);
    setMenuScriptCondition(10, 0);
    setMenuScriptCondition(soundOptionLine + 8, 1);
    titleMenuState->stepTimer++;
}

void beginScreenPositionAdjustment(void)
{
    TitleMenuState *v = titleMenuState;

    v->pageStep = v->pageStep + 1;
    resetMenuSlot(0xF);
    setMenuPageMask(0x8010);
    setMenuScriptCondition(1, 0x14);
    setAccountNameDisplay(0x40, 0x32, 0, 0);
    pushMenuHistoryCode(0x13);
}

/* Menu step: the pad moves the offset pair at 8 and 0xC of displayControl
 * within limits, a button resets it, then confirm or cancel. */
void updateScreenPositionAdjustment(void)
{
    s32 dy = 0;
    s32 dx;
    s32 x;
    s32 y;
    s32 pad;

    pad = gameDisplayState->input.pressedOrRepeat;
    x = displayControl->screenX;
    y = displayControl->screenY;
    dx = dy;
    if (pad & 0xF) {
        if (pad & 8) {
            dx = x < 12;
        }
        if (pad & 4) {
            if (x >= -11) {
                dx = -1;
            }
        }
        if (pad & 2) {
            if (y < 8) {
                dy = 1;
            }
        }
        if (pad & 1) {
            if (y > 0) {
                dy = -1;
            }
        }
        if (dx != 0 || dy != 0) {
            playGameSample(0x2E);
            displayControl->screenX = x + dx;
            displayControl->screenY = y + dy;
        }
    }
    if (dy == -1) {
        setMenuScriptCondition(6, 1);
    } else {
        setMenuScriptCondition(6, 0);
    }
    if (dx == 1) {
        setMenuScriptCondition(7, 1);
    } else {
        setMenuScriptCondition(7, 0);
    }
    if (dy == 1) {
        setMenuScriptCondition(8, 1);
    } else {
        setMenuScriptCondition(8, 0);
    }
    if (dx == -1) {
        setMenuScriptCondition(9, 1);
    } else {
        setMenuScriptCondition(9, 0);
    }
    if (gameDisplayState->input.deviceKind & 0x10) {
        if (gameDisplayState->padInput[0].axes[3] > 0x80) {
            displayControl->screenX = -2;
            displayControl->screenY = 0;
        }
    } else if (gameDisplayState->padInput[0].pressed & 0x1000) {
        displayControl->screenX = -2;
        displayControl->screenY = 0;
        playGameSample(0x30);
    }
    if (GetODE() == 1) {
        displayControl->requestFlags |= 2;
    }
    pad = gameDisplayState->input.pressed;
    if (pad & 0x30) {
        displayControl->requestFlags |= 2;
        if (pad & 0x10) {
            titleMenuState->page = 7;
            titleMenuState->pageStep = 0;
            playGameSample(0x59);
        } else if (pad & 0x20) {
            titleMenuState->page = 6;
            titleMenuState->pageStep = 0;
            playGameSample(0x3B);
        }
    }
}

void beginScreenPositionPrompt(void)
{
    titleMenuState->pageStep = titleMenuState->pageStep + 1;
    setMenuPageMask(0x10016);
    setMenuScriptCondition(1, 0x13);
    setAccountNameDisplay(0x40, 0x32, 1, 0);
    pushMenuHistoryCode(0x14);
}

void updateScreenPositionPrompt(void)
{
    int fl;

    fl = gameDisplayState->input.pressed;
    if (fl & 0x10) {
        TitleMenuState *p = titleMenuState;
        char *a = (char *)displayControl;
        p->page = 5;
        p->pageStep = 0;
        *(u16 *)((char *)p + 0xDC) = *(u16 *)(a + 8);
        *(u16 *)((char *)p + 0xDE) = *(u16 *)(a + 0xC);
        playGameSample(0x59);
    } else if (fl & 0x20) {
        TitleMenuState *p = titleMenuState;
        p->page = 4;
        p->pageStep = 0;
        playGameSample(0x3B);
    }
    drawScreenPositionGradients();
}

void beginAccountSavePrompt(void)
{
    UnkLocal *v1;

    v1 = (UnkLocal *)titleMenuState;
    v1->pageStep = v1->pageStep + 1;
    resetMenuSlot(0x11);
    setMenuPageMask(0x20056);
    setMenuTransition(2, 3, -1, -1);
    setMenuScriptCondition(2, 1);
    setMenuScriptCondition(1, 0x16);
    setMenuScriptCondition(4, 0x16);
    setAccountNameDisplay(0x40, 0x32, 1, 0);
    pushMenuHistoryCode(0x15);
    titleMenuState->overridePortCondition = 1;
}

void updateAccountSavePrompt(void)
{
    int v1;
    int v0;
    int a0;

    v1 = gameDisplayState->input.pressed;
    if (v1 & 0x10)
    {
        a0 = 0x59;
        v1 = (int)titleMenuState;
        v0 = 9;
    }
    else if (v1 & 0x20)
    {
        a0 = 0x3B;
        v1 = (int)titleMenuState;
        v0 = 8;
    }
    else
    {
        return;
    }
    ((TitleMenuState *)v1)->page = v0;
    ((TitleMenuState *)v1)->pageStep = 0;
    playGameSample(a0);
}

void beginSkipSavePrompt(void)
{
    setMenuScriptCondition(2, 2);
    setMenuScriptCondition(1, 0x17);
    titleMenuState->pageStep = titleMenuState->pageStep + 1;
    pushMenuHistoryCode(0x16);
    setMenuScriptCondition(4, 0x16);
}

void updateSkipSavePrompt(void) {
    s32 flags = gameDisplayState->input.pressed;

    if (flags & 0x10) {
        titleMenuState->page = 0x13;
        titleMenuState->pageStep = 0;
        resetMenuRecords();
        gameDisplayState->menuEntryMode = 2;
        gameDisplayState->menuRecordBlock.saveId = getSaveIdFromVSync();
        copyWorkingAccountNameToPlayer();
        playGameSample(0x59);
    } else if (flags & 0x20) {
        titleMenuState->page = 0;
        titleMenuState->pageStep = 0;
        playGameSample(0x3B);
    }
}

void beginAccountCardScanWait(void)
{
    titleMenuState->pageStep++;
    setMenuScriptCondition(1, 0x1A);
}

void waitForAccountCardStatuses(void)
{
    s32 a;
    s32 b;

    a = getCardPortStatus(0);
    b = getCardPortStatus(1);
    if (a != 0 && a != 6 && b != 0 && b != 6) {
        titleMenuState->page = 10;
        titleMenuState->pageStep = 0;
        setMenuScriptCondition(4, 0x15);
    }
}

void checkForAccountCards(void)
{
    int a;
    int b;
    TitleMenuState *p;
    unsigned short v;

    a = getCardPortStatus(0);
    b = getCardPortStatus(1);
    if ((a == 2 || a == 6) && (b == 2 || b == 6)) {
        setMenuTransition(1, 3, -1, -1);
        setMenuTransition(2, 1, 0, 0x14);
        p = titleMenuState;
        v = *(unsigned short *)((char *)p + 0x4E);
        *(unsigned short *)((char *)p + 0x4E) = v + 1;
        setMenuScriptCondition(1, 0x18);
        pushMenuHistoryCode(0x17);
        p = titleMenuState;
        p->overridePortCondition = 1;
        setMenuPageMask(0x20056);
    } else {
        p = titleMenuState;
        p->page = 0xB;
        p->pageStep = 0;
    }
}

void updateNoCardPrompt(void)
{
    int r1;
    int r2;
    int t;

    r1 = getCardPortStatus(0);
    r2 = getCardPortStatus(1);

    if ((r1 != 2 && r1 != 6) || (r2 != 2 && r2 != 6)) {
        titleMenuState->page = 9;
        titleMenuState->pageStep = 0;
    } else {
        t = gameDisplayState->input.pressed;
        if (t & 0x10) {
            titleMenuState->page = 0x13;
            titleMenuState->pageStep = 0;
            resetMenuRecords();
            gameDisplayState->menuEntryMode = 2;
            gameDisplayState->menuRecordBlock.saveId = getSaveIdFromVSync();
            copyWorkingAccountNameToPlayer();
            playGameSample(0x59);
        } else if (t & 0x20) {
            titleMenuState->page = 7;
            titleMenuState->pageStep = 0;
            playGameSample(0x3B);
        }
    }
}

void beginAccountPortSelection(void)
{
    s32 a;
    s32 b;

    a = getCardPortStatus(0);
    b = getCardPortStatus(1);
    *(unsigned short *)&titleMenuState->pageStep = *(unsigned short *)&titleMenuState->pageStep + 1;
    resetMenuSlot(0x12);
    setMenuPageMask(0x40036);
    setMenuTransition(4, 1, 0, 0x3C);
    setMenuScriptCondition(1, 0x19);
    setMenuScriptCondition(4, 2);
    setAccountNameDisplay(0x40, 0x32, 1, 0);
    pushMenuHistoryCode(0x18);
    if (a != 5) {
        if (b == 5) {
            titleMenuState->cardPort = 1;
        }
    }
    titleMenuState->overridePortCondition = 0;
}

void selectAccountCardPort(void)
{
    int old;
    s32 a, b;

    old = titleMenuState->cardPort;
    if (gameDisplayState->input.pressedOrRepeat & 3) {
        titleMenuState->cardPort = old ^ 1;
    }
    a = getCardPortStatus(0);
    b = getCardPortStatus(1);
    if ((a == 2 || a == 6) && (b == 2 || b == 6)) {
        titleMenuState->overridePortCondition = 1;
        titleMenuState->page = 10;
        titleMenuState->pageStep = 0;
        resetMenuSlot(0x11);
        setMenuPageMask(0x20056);
        setMenuTransition(2, 1, 0, 0x14);
        setMenuTransition(1, 3, -1, -1);
        return;
    }
    if (a == 0 || a == 2 || a == 6) {
        titleMenuState->cardPort = 1;
    }
    if (b == 0 || b == 2 || b == 6) {
        titleMenuState->cardPort = 0;
    }
    if (titleMenuState->cardPort != old) {
        playGameSample(0x3D);
    }
    if (titleMenuState->cardPort == 0) {
        setMenuScriptCondition(6, 0);
        setMenuScriptCondition(7, 1);
    }
    if (titleMenuState->cardPort == 1) {
        setMenuScriptCondition(6, 1);
        setMenuScriptCondition(7, 0);
    }
    if (a == 0 || a == 2) {
        setMenuScriptCondition(6, 2);
    }
    if (b == 0 || b == 2) {
        setMenuScriptCondition(7, 2);
    }
    if (gameDisplayState->input.pressed & 0x10) {
        titleMenuState->page = 12;
        titleMenuState->pageStep = 0;
        playGameSample(0x59);
        pushMenuHistoryCode(0x19);
    } else if (gameDisplayState->input.pressed & 0x20) {
        titleMenuState->page = 7;
        titleMenuState->pageStep = 0;
        playGameSample(0x3B);
    }
}

void checkAccountCardError(void)
{
    TitleMenuState **pp = &titleMenuState;
    u16 t;

    setMenuScriptCondition(1, 0x1A);
    if (getCardPortStatus((*pp)->cardPort) == 1)
    {
        t = *(u16 *)((char *)*pp + 0x4E);
        *(u16 *)((char *)*pp + 0x4E) = t + 1;
        resetMenuSlot(0x11);
        setMenuPageMask(0x20056);
        setMenuScriptCondition(1, 0x1C);
        setMenuScriptCondition(4, 0x15);
        pushMenuHistoryCode(0x1A);
    }
    else
    {
        (*pp)->page = 13;
    }
}

void updateAccountCardErrorPrompt(void)
{
    int r;
    int flags;

    r = getCardPortStatus(titleMenuState->cardPort);
    if (r == 2 || r == 6) {
        titleMenuState->page = 9;
        titleMenuState->pageStep = 0;
    } else {
        flags = gameDisplayState->input.pressed;
        if (flags & 0x10) {
            titleMenuState->page = 0x13;
            titleMenuState->pageStep = 0;
            resetMenuRecords();
            gameDisplayState->menuEntryMode = 2;
            r = getSaveIdFromVSync();
            gameDisplayState->menuRecordBlock.saveId = r;
            copyWorkingAccountNameToPlayer();
            playGameSample(0x59);
        } else if (flags & 0x20) {
            titleMenuState->page = 7;
            titleMenuState->pageStep = 0;
            playGameSample(0x3B);
        }
    }
}

void checkAccountCardFormat(void)
{
    if (getCardPortStatus(titleMenuState->cardPort) == 3) {
        *(u16 *)((char *)titleMenuState + 0x4E) = *(u16 *)((char *)titleMenuState + 0x4E) + 1;
        resetMenuSlot(0x13);
        setMenuPageMask(0x80056);
        setMenuTransition(1, 3, -1, -1);
        setMenuTransition(2, 3, -1, -1);
        setMenuTransition(3, 3, -1, -1);
        setMenuTransition(4, 1, 0, 0x14);
        setMenuScriptCondition(1, 0x1E);
        setMenuScriptCondition(4, 0x15);
        pushMenuHistoryCode(0x1B);
    } else {
        titleMenuState->page = 0xE;
    }
}

void updateAccountCardFormatPrompt(void)
{
    int r;
    int w;

    r = getCardPortStatus(((UnkLocalDD9D0 *)titleMenuState)->cardPort);
    if (r == 2 || r == 6) {
        ((UnkLocalDD9D0 *)titleMenuState)->page = 9;
        ((UnkLocalDD9D0 *)titleMenuState)->pageStep = 0;
    } else if (r != 0) {
        w = ((UnkLocalBCE60 *)gameDisplayState)->pressed;
        if (w & 0x40) {
            setMenuScriptCondition(1, 0x20);
            ((UnkLocalDD9D0 *)titleMenuState)->pageStep = ((UnkLocalDD9D0 *)titleMenuState)->pageStep + 1;
            playGameSample(0x59);
            pushMenuHistoryCode(0x1C);
        } else if (w & 0x20) {
            ((UnkLocalDD9D0 *)titleMenuState)->page = 7;
            ((UnkLocalDD9D0 *)titleMenuState)->pageStep = 0;
            playGameSample(0x3B);
        }
    }
}

void stepAccountCardFormat(void)
{
    if (stepTitleCardFormat(titleMenuState->cardPort)) {
        titleMenuState->page = 14;
        titleMenuState->pageStep = 3;
    }
}

void checkAccountFileCreationNeeded(void) {
    if (getCardPortStatus(titleMenuState->cardPort) == 4) {
        titleMenuState->pageStep = titleMenuState->pageStep + 1;
    } else {
        titleMenuState->page = 0xF;
        setMenuScriptCondition(1, 0x1A);
    }
}

void checkAccountFileSpace(void)
{
    s32 r;
    char *p;
    u16 v;

    r = scanCardDirectory(titleMenuState->cardPort);
    if (r == -1) {
        return;
    }
    if (r < 2) {
        p = (char *)titleMenuState;
        v = *(u16 *)(p + 0x4E) + 1;
        *(u16 *)(p + 0x4E) = v;
        setMenuScriptCondition(1, 0x22);
        pushMenuHistoryCode(0x1E);
        setMenuPageMask(0x20016);
    } else {
        p = (char *)titleMenuState;
        *(u16 *)(p + 0x4E) = *(u16 *)(p + 0x4E) + 2;
    }
}

void updateInsufficientCardSpacePrompt(void) {
    int r;

    r = getCardPortStatus(titleMenuState->cardPort);
    if (r == 2 || r == 6) {
        titleMenuState->page = 9;
        titleMenuState->pageStep = 0;
        return;
    }
    if (gameDisplayState->input.pressed & 0x10) {
        titleMenuState->page = 0x13;
        titleMenuState->pageStep = 0;
        resetMenuRecords();
        gameDisplayState->menuEntryMode = 2;
        gameDisplayState->menuRecordBlock.saveId = getSaveIdFromVSync();
        copyWorkingAccountNameToPlayer();
        playGameSample(0x59);
    } else if (gameDisplayState->input.pressed & 0x20) {
        titleMenuState->page = 7;
        titleMenuState->pageStep = 0;
        playGameSample(0x3B);
    }
}

void stepAccountFileCreation(void)
{
    s32 r;

    r = stepTitleSaveFileCreation(titleMenuState->cardPort);
    if (r == 1) {
        titleMenuState->pageStep = titleMenuState->pageStep + 1;
    } else if (r == -1) {
        titleMenuState->pageStep = titleMenuState->pageStep + 3;
        setMenuScriptCondition(1, 0x23);
        pushMenuHistoryCode(0x20);
        setMenuPageMask(0x20016);
    }
}

void stepAccountFileHeaderWrite(void) {
    s32 r;

    r = stepCardHeaderWrite(titleMenuState->cardPort, 1);
    if (r == -1) {
        titleMenuState->pageStep += 2;
        setMenuScriptCondition(1, 0x23);
        pushMenuHistoryCode(0x20);
        setMenuPageMask(0x20016);
    }
    if (r == 1) {
        titleMenuState->pageStep += 1;
    }
}

void stepEmptyAccountIndexWrite(void)
{
    s32 ret;

    ret = stepCardIndexWrite(titleMenuState->cardPort, -1, 1);
    if (ret == -1) {
        titleMenuState->pageStep = (u16)titleMenuState->pageStep + 1;
        setMenuScriptCondition(1, 0x23);
        pushMenuHistoryCode(0x20);
        setMenuPageMask(0x20016);
    }
    if (ret == 1) {
        titleMenuState->page = 0x10;
        titleMenuState->pageStep = 0;
    }
}

void updateAccountFileSetupErrorPrompt(void)
{
    int two;
    int r;

    two = 2;
    r = getCardPortStatus(titleMenuState->cardPort);
    if (r == two || r == 6) {
        titleMenuState->page = 9;
        titleMenuState->pageStep = 0;
    } else {
        if (((UnkBCE60F *)gameDisplayState)->pressed & 0x10) {
            titleMenuState->page = 0x13;
            titleMenuState->pageStep = 0;
            resetMenuRecords();
            ((UnkBCE60F *)gameDisplayState)->menuEntryMode = two;
            ((UnkBCE60F *)gameDisplayState)->saveId = getSaveIdFromVSync();
            copyWorkingAccountNameToPlayer();
            playGameSample(0x59);
        } else if (((UnkBCE60F *)gameDisplayState)->pressed & 0x20) {
            titleMenuState->page = 7;
            titleMenuState->pageStep = 0;
            playGameSample(0x3B);
        }
    }
}

void beginAccountReadForSlotSelection(void)
{
    titleMenuState->pageStep++;
}

void readAccountIndexForSlotSelection(void)
{
    s32 r;

    r = stepCardIndexRead(titleMenuState->cardPort, 1);
    if (r == -1) {
        *(u16 *)&titleMenuState->pageStep += 2;
        setMenuScriptCondition(1, 0x23);
        setMenuPageMask(0x20056);
        pushMenuHistoryCode(0x20);
        setMenuScriptCondition(4, 0x15);
    }
    if (r == 2) {
        *(u16 *)&titleMenuState->pageStep += 2;
        setMenuScriptCondition(1, 0x25);
        setMenuPageMask(0x20056);
        pushMenuHistoryCode(0x20);
        setMenuScriptCondition(4, 0x15);
    }
    if (r == 1) {
        *(u16 *)&titleMenuState->pageStep += 1;
    }
}

void readOccupiedAccountsForSlotSelection(void)
{
    s32 r;

    r = stepCardAccountReads(titleMenuState->cardPort, 1);
    if (r == -1) {
        titleMenuState->pageStep = titleMenuState->pageStep + 1;
        setMenuScriptCondition(1, 0x23);
        setMenuPageMask(0x20056);
        pushMenuHistoryCode(0x20);
        setMenuScriptCondition(4, 0x15);
    }
    if (r == 2) {
        titleMenuState->pageStep = titleMenuState->pageStep + 1;
        setMenuScriptCondition(1, 0x25);
        resetMenuSlot(6);
        setMenuPageMask(0x20056);
        pushMenuHistoryCode(0x20);
        setMenuScriptCondition(4, 0x15);
    }
    if (r == 1) {
        titleMenuState->page = 0x10;
        titleMenuState->pageStep = 0;
    }
}

void updateSlotSelectionReadErrorPrompt(void) {
    int r;
    int flags;

    r = getCardPortStatus(titleMenuState->cardPort);
    if (r == 2 || r == 6) {
        titleMenuState->page = 9;
        titleMenuState->pageStep = 0;
    } else {
        flags = gameDisplayState->input.pressed;
        if (flags & 0x10) {
            titleMenuState->page = 0x13;
            titleMenuState->pageStep = 0;
            resetMenuRecords();
            gameDisplayState->menuEntryMode = 2;
            gameDisplayState->menuRecordBlock.saveId = getSaveIdFromVSync();
            copyWorkingAccountNameToPlayer();
            playGameSample(0x59);
        } else if (flags & 0x20) {
            titleMenuState->page = 7;
            titleMenuState->pageStep = 0;
            playGameSample(0x3B);
        }
    }
}

void beginAccountSlotSelection(void)
{
    (*titleMenuState).stepTimer = 0;
    (titleMenuState->pageStep)++;
    resetMenuSlot(0x14);
    setMenuPageMask(0x100056);
    setMenuScriptCondition(1, 0x24);
    setMenuScriptCondition(4, 0x16);
    setAccountListMode(1);
    titleMenuState->maskSelectedAccount[0] = 0;
    setAccountNameDisplay(0x40, 0x32, 1, 0);
    pushMenuHistoryCode(0x1F);
}

extern s32 getAccountSlotBit(s32);

/* Occupied accounts require confirmation on page 0x11 before the write. */
void selectAccountWriteSlot(void)
{
    s32 r;
    s32 pad;
    r = getCardPortStatus(titleMenuState->cardPort);
    if (r == 2 || r == 6) {
        titleMenuState->page = 9;
        titleMenuState->pageStep = 0;
        setAccountListMode(0);
        return;
    }
    if (gameDisplayState->input.pressedOrRepeat & 2) {
        if (titleMenuState->accountSlot < 2) {
            titleMenuState->accountSlot++;
        } else {
            titleMenuState->accountSlot = 0;
        }
        playGameSample(0x3D);
    }
    if (gameDisplayState->input.pressedOrRepeat & 1) {
        if (titleMenuState->accountSlot == 0) {
            titleMenuState->accountSlot = 2;
        } else {
            titleMenuState->accountSlot--;
        }
        playGameSample(0x3D);
    }
    if (titleMenuState->accountSlot == 0) {
        setMenuScriptCondition(6, 0);
    } else {
        setMenuScriptCondition(6, 1);
    }
    if (titleMenuState->accountSlot == 1) {
        setMenuScriptCondition(7, 0);
    } else {
        setMenuScriptCondition(7, 1);
    }
    if (titleMenuState->accountSlot == 2) {
        setMenuScriptCondition(8, 0);
    } else {
        setMenuScriptCondition(8, 1);
    }
    pad = gameDisplayState->input.pressed;
    if (pad & 0x40) {
        if (getAccountSlotBit(titleMenuState->accountSlot)) {
            titleMenuState->page = 0x11;
        } else {
            titleMenuState->page = 0x12;
            titleMenuState->maskSelectedAccount[0] = 1;
        }
        titleMenuState->pageStep = 0;
        playGameSample(0x59);
    } else if (pad & 0x20) {
        titleMenuState->page = 0xB;
        titleMenuState->pageStep = 0;
        setAccountListMode(0);
        playGameSample(0x3B);
    }
}

void beginAccountOverwritePrompt(void) {
    titleMenuState->pageStep = titleMenuState->pageStep + 1;
    resetMenuSlot(0x15);
    setMenuPageMask(0x200056);
    setMenuScriptCondition(1, 0x26);
    setMenuScriptCondition(4, 0x18);
    setMenuTransition(titleMenuState->accountSlot + 6, 1, 0, 0xA);
    setAccountListMode(2);
    pushMenuHistoryCode(0x21);
}

void updateAccountOverwritePrompt(void)
{
    s32 r = getCardPortStatus(titleMenuState->cardPort);

    if (r == 2 || r == 6) {
        titleMenuState->page = 9;
        titleMenuState->pageStep = 0;
        setAccountListMode(0);
        return;
    }
    if (titleMenuState->accountSlot == 0) {
        setMenuScriptCondition(6, 0);
    } else {
        setMenuScriptCondition(6, 1);
    }
    if (titleMenuState->accountSlot == 1) {
        setMenuScriptCondition(7, 0);
    } else {
        setMenuScriptCondition(7, 1);
    }
    if (titleMenuState->accountSlot == 2) {
        setMenuScriptCondition(8, 0);
    } else {
        setMenuScriptCondition(8, 1);
    }
    if (gameDisplayState->input.pressed & 0x40) {
        titleMenuState->page = 0x12;
        titleMenuState->pageStep = 0;
        setMenuTransition(titleMenuState->accountSlot + 6, 0, 0, 0);
        playGameSample(0x59);
    } else if (gameDisplayState->input.pressed & 0x20) {
        titleMenuState->page = 0x10;
        titleMenuState->pageStep = 0;
        setMenuTransition(titleMenuState->accountSlot + 6, 0, 0, 0);
        playGameSample(0x3B);
    }
    titleMenuState->stepTimer++;
}

void beginAccountWrite(void)
{
    titleMenuState->pageStep = titleMenuState->pageStep + 1;
    setMenuScriptCondition(1, 0x27);
    setMenuScriptCondition(4, 0x18);
    gameDisplayState->menuRecordBlock.saveId = getSaveIdFromVSync();
    copyWorkingAccountNameToPlayer();
}

void updateAccountIndexWrite(void)
{
    s32 r;
    char *p;

    /* Read cardPort and accountSlot before advancing pageStep at +0x4E. */
    r = stepCardIndexWrite(titleMenuState->cardPort,
                      titleMenuState->accountSlot, 1);
    if (r == -1) {
        p = (char *)titleMenuState;
        *(u16 *)(p + 0x4E) = *(u16 *)(p + 0x4E) + 2;
        setMenuScriptCondition(1, 0x28);
        setMenuPageMask(0x20016);
        pushMenuHistoryCode(0x23);
        setAccountListMode(0);
    }
    if (r == 1) {
        copyWorkingAccountNameToPlayer();
        packWorkingAccount();
        p = (char *)titleMenuState;
        *(u16 *)(p + 0x4E) = *(u16 *)(p + 0x4E) + 1;
    }
}

void updateCardWrite(void)
{
    int r;

    r = stepCardAccountWrite(titleMenuState->cardPort, titleMenuState->accountSlot, 6, 1);
    if (r == -1) {
        titleMenuState->pageStep = titleMenuState->pageStep + 1;
        setMenuScriptCondition(1, 0x28);
        setMenuPageMask(0x20056);
        pushMenuHistoryCode(0x23);
        setAccountListMode(0);
    }
    if (r == 1) {
        titleMenuState->accountWriteDelay = 0x78;
        titleMenuState->pageStep = titleMenuState->pageStep + 2;
        resetMenuRecords();
        gameDisplayState->menuEntryMode = 2;
        titleMenuState->f10 = 0;
        pushMenuHistoryCode(0x24);
    }
}

void updateAccountWriteError(void) {
    s32 x = 2;
    s32 r;
    s32 f;

    r = getCardPortStatus(titleMenuState->cardPort);
    if (r == x || r == 6) {
        titleMenuState->page = 9;
        titleMenuState->pageStep = 0;
    } else {
        setMenuScriptCondition(1, 0x28);
        f = gameDisplayState->input.pressed;
        if (f & 0x10) {
            GameDisplayState *b;
            TitleMenuState *d;
            titleMenuState->page = 0x13;
            titleMenuState->pageStep = 0;
            resetMenuRecords();
            b = gameDisplayState;
            d = titleMenuState;
            b->menuEntryMode = x;
            d->f10 = 0;
        } else if (f & 0x20) {
            titleMenuState->page = 0xB;
            titleMenuState->pageStep = 0;
        }
    }
}

void updateAccountWriteDelay(void)
{
    TitleMenuState *v;
    int t;

    setMenuScriptCondition(1, 0x2A);
    v = titleMenuState;
    t = v->accountWriteDelay;
    if (t < 0) {
        v->page = 0x13;
        v->pageStep = 0;
    } else if ((gameDisplayState->input.pressed & 0x30) != 0) {
        v->page = 0x13;
        v->pageStep = 0;
    } else {
        v->accountWriteDelay = t - 1;
    }
}

void beginMenuDiscCheck(void)
{
    TitleMenuState *p;
    unsigned short n;

    p = titleMenuState;
    n = *(unsigned short *)((char *)p + 0x4E);
    p->discPromptOffset = 0;
    *(unsigned short *)((char *)p + 0x4E) = n + 1;
    gameDisplayState->missionSlot = 1;
    setAccountNameDisplay(0x6F, 0x96, 0, 1);
}

void checkMenuDiscStatus(void)
{
    int s;

    s = getDiscStatus();
    if (s == 0) {
        setMenuScriptCondition(1, 0x49);
    }
    if (s == 3 || s == 1) {
        ((UnkLocal800DD9D0 *)titleMenuState)->group = 6;
        ((UnkLocal800DD9D0 *)titleMenuState)->groupStep = 0;
    } else if (s == 4 || s == -1 || s == 2) {
        setMenuScriptCondition(1, ((UnkLocal800DD9D0 *)titleMenuState)->discPromptOffset + 0x46);
        beginCdStop();
        ((UnkLocal800DD9D0 *)titleMenuState)->pageStep = ((UnkLocal800DD9D0 *)titleMenuState)->pageStep + 1;
        pushMenuHistoryCode(0x25);
    }
}

void showMenuDiscPrompt(void)
{
    setMenuPageMask(0x400036);
    setMenuScriptCondition(4, 4);
    setAccountListMode(0);
    if (getCdRecoveryPhase() == 3)
    {
        titleMenuState->pageStep = titleMenuState->pageStep + 1;
    }
}

void waitForMenuDiscRetry(void) {
    TitleMenuState *p;
    u16 v;

    if (getCdRecoveryPhase() == 1) {
        setMenuScriptCondition(1, 0x49);
        p = titleMenuState;
        v = p->pageStep;
        p->pageStep = v - 2;
        pushMenuHistoryCode(0x26);
        p = titleMenuState;
        p->discPromptOffset = 0x1F;
    }
}

void initMenuPages(void)
{
    char *ports;

    (*titleMenuState).stepTimer = 0;
    titleMenuState->f10 = 0;
    (*titleMenuState).groupStep = 1;
    ports = allocResidentBytes(4);
    menuPortStorage = ports;
    menuPortStorage[0] = 0;
    menuPortStorage[1] = 0;
    (*titleMenuState).maskSelectedAccount[0] = 0;
    (*titleMenuState).page = 0;
    (*titleMenuState).pageStep = 0;
    initializeCardIndex();
    initializeCardSlots();
    cardResetNoOp();
}

/* Group 3 dispatches menuPages[page][pageStep] once per update. */

Ovl1Handler menuIntroSteps[] = {beginIntroMenu, updateIntroMenu, beginIntroDiscCheck, updateIntroDiscCheck};
s32 soundOptionLine = 0;
Ovl1Handler accountNameEntrySteps[] = {beginAccountNameEntry, updateAccountNameEntry};
Ovl1Handler accountNameConfirmationSteps[] = {beginAccountNameConfirmation, updateAccountNameConfirmation};
Ovl1Handler difficultySteps[] = {beginDifficultyMenu, updateDifficultyMenu};
Ovl1Handler soundOptionsPromptSteps[] = {beginSoundOptionsPrompt, updateSoundOptionsPrompt};
Ovl1Handler soundOptionsSteps[] = {beginSoundOptions, updateSoundOptions};
Ovl1Handler screenPositionAdjustmentSteps[] = {beginScreenPositionAdjustment, updateScreenPositionAdjustment};
Ovl1Handler screenPositionPromptSteps[] = {beginScreenPositionPrompt, updateScreenPositionPrompt};
Ovl1Handler accountSavePromptSteps[] = {beginAccountSavePrompt, updateAccountSavePrompt};
Ovl1Handler skipSavePromptSteps[] = {beginSkipSavePrompt, updateSkipSavePrompt};
Ovl1Handler accountCardScanSteps[] = {beginAccountCardScanWait, waitForAccountCardStatuses};
Ovl1Handler accountCardPresenceSteps[] = {checkForAccountCards, updateNoCardPrompt};
Ovl1Handler accountPortSelectionSteps[] = {beginAccountPortSelection, selectAccountCardPort};
Ovl1Handler accountCardErrorSteps[] = {checkAccountCardError, updateAccountCardErrorPrompt};
Ovl1Handler accountCardFormatSteps[] = {checkAccountCardFormat, updateAccountCardFormatPrompt, stepAccountCardFormat};
Ovl1Handler accountFileSetupSteps[] = {checkAccountFileCreationNeeded, checkAccountFileSpace, updateInsufficientCardSpacePrompt, stepAccountFileCreation, stepAccountFileHeaderWrite, stepEmptyAccountIndexWrite, updateAccountFileSetupErrorPrompt};
Ovl1Handler accountSlotReadSteps[] = {beginAccountReadForSlotSelection, readAccountIndexForSlotSelection, readOccupiedAccountsForSlotSelection, updateSlotSelectionReadErrorPrompt};
Ovl1Handler accountSlotSelectionSteps[] = {beginAccountSlotSelection, selectAccountWriteSlot};
Ovl1Handler accountOverwritePromptSteps[] = {beginAccountOverwritePrompt, updateAccountOverwritePrompt};
Ovl1Handler cardWriteSteps[] = {beginAccountWrite, updateAccountIndexWrite, updateCardWrite, updateAccountWriteError, updateAccountWriteDelay};
Ovl1Handler accountDiscCheckSteps[] = {beginMenuDiscCheck, checkMenuDiscStatus, showMenuDiscPrompt, waitForMenuDiscRetry};
Ovl1Handler *menuPages[20] = {
    accountNameEntrySteps, accountNameConfirmationSteps, difficultySteps, soundOptionsPromptSteps,
    soundOptionsSteps, screenPositionAdjustmentSteps, screenPositionPromptSteps, accountSavePromptSteps,
    skipSavePromptSteps, accountCardScanSteps, accountCardPresenceSteps, accountPortSelectionSteps,
    accountCardErrorSteps, accountCardFormatSteps, accountFileSetupSteps, accountSlotReadSteps,
    accountSlotSelectionSteps, accountOverwritePromptSteps, cardWriteSteps, accountDiscCheckSteps,
};
Ovl1Handler menuPageSteps[] = {initMenuPages, dispatchMenuPage};
