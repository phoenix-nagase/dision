#include "ovl1/account_setup.h"

extern char titleLogoutLabel[];

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(MenuFontState) == 0x24, "small font state");
_Static_assert(__builtin_offsetof(MenuFontState, sprite) == 8, "sprite cursor");
_Static_assert(__builtin_offsetof(MenuFontState, drawMode) == 0x14, "draw mode cursor");
_Static_assert(sizeof(TitleMenuState) == 0xE4, "menu allocation");
_Static_assert(__builtin_offsetof(TitleMenuState, ranks) == 0x94, "mission ranks");
_Static_assert(__builtin_offsetof(GameDisplayState, menuRecordBlock.bestRank) == 0xC1C, "rank table");
#endif
extern DisplayScene *displayScene;
extern char initialMenuScript[];
extern MenuFontState *menuFontState;
extern MenuKey lowerKeys[51];
extern MenuKey upperKeys[51];
extern u32 menuArenaCursor;
extern u32 menuArenaLast;
extern u32 menuArenaBase;
extern u32 menuArenaUsed;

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
    u_long *ot = gameDisplayState->sceneOrderingTableSlot;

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
        gameDisplayState->returnSceneIndex = 4;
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

    drawRankPulse(gameDisplayState->sceneOrderingTableSlot, titleMenuState->packetCursor);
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
    beginMenuText(gameDisplayState->sceneOrderingTableSlot);
    selectMenuFont(7);
    setMenuTextBlendMode(-1);
    setMenuTextReveal(1, 1, 1);
    setMenuTextRevealTick(1);
    setMenuTextColor(0x18, 0xB8, 0xD0);
    if (gameDisplayState->menuRecordBlock.menuModeFlags & 2) {
        setMenuTextOrigin(0xE9, 0x91);
        printMenuText(titleLogoutLabel);
    }
    beginMenuOrderingTable(gameDisplayState->sceneOrderingTableSlot);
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
    TitleStreamTrack *p;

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
