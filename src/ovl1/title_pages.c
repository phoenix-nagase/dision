#include "ovl1/title_load.h"

/* Used by this file alone; defined in another (a common in commons.c). */
extern const char *saveDifficultyNames[];
extern const char *saveMissionNames[];
extern const char *saveControlNames[];

void dispatchMenuPage(void)
{
    int v;
    int k;

    if (getDiscStatus() == 0) {
        gameDisplayState->input.pressed = 0;
        gameDisplayState->input.held = 0;
    }
    k = (s16)(titleMenuState->page - 1);
    switch (k) {
    case 0:
    case 2:
    case 6:
    case 7:
    case 8:
    case 9:
        v = gameDisplayState->vsyncTick;
        titleMenuState->packetCursor = queueCounterRotatingTitleMenuQuads(0xF9, 0x169, (v - ((v / 64) * 64)) << 6, titleMenuState->packetCursor);
        break;
    case 1:
    case 10:
        v = gameDisplayState->vsyncTick;
        titleMenuState->packetCursor = queueCounterRotatingTitleMenuQuads(0x46, 0x19A, (v - ((v / 64) * 64)) << 6, titleMenuState->packetCursor);
        break;
    case 3:
        v = gameDisplayState->vsyncTick;
        titleMenuState->packetCursor = queueCounterRotatingTitleMenuQuads(0x3A, 0x172, (v - ((v / 64) * 64)) << 6, titleMenuState->packetCursor);
        break;
    default:
        break;
    }
    menuPages[titleMenuState->page][titleMenuState->pageStep]();
    drawWorkingAccountNameIfVisible();
    drawAccountList(1, *((u8 *)titleMenuState + 0xD2));
    setMenuScriptCondition(0x11, titleMenuState->cardNoticeActive);
    if (titleMenuState->overridePortCondition == 1) {
        setMenuScriptCondition(0x10, 2);
    } else {
        setMenuScriptCondition(0x10, titleMenuState->cardPort);
    }
    setMenuScriptCondition(3, gameDisplayState->difficulty);
    if (gameDisplayState->input.deviceKind & 0x10) {
        setMenuScriptCondition(5, 1);
    } else {
        setMenuScriptCondition(5, 0);
    }
    if (syncStreamQueue(1) == 0) {
        enqueueStreamTrackList(&titleMenuState->streamTrack, 1, 0);
    }
}

void beginLoadCardScanWait(void)
{
    unsigned short *p;

    setMenuTransition(2, 1, 0, 0x3C);
    setMenuTransition(4, 1, 0, 0x3C);
    setMenuTransition(9, 1, 0, 0x3C);
    p = (unsigned short *)&titleMenuState->pageStep;
    *p = *p + 1;
    setMenuScriptCondition(1, 7);
    setMenuScriptCondition(4, 5);
}

void waitForLoadCardStatuses(void)
{
    int a;
    int b;
    short *p;

    a = getCardPortStatus(0);
    b = getCardPortStatus(1);
    if (a != 0 && b != 0)
    {
        p = (short *)titleMenuState;
        ((TitleMenuState *)p)->page = 1;
        ((TitleMenuState *)p)->pageStep = 0;
    }
}

void checkForLoadCards(void)
{
    s32 a;
    s32 b;

    a = getCardPortStatus(0);
    b = getCardPortStatus(1);
    if ((a == 2 || a == 6) && (b == 2 || b == 6)) {
        resetMenuSlot(8);
        setMenuPageMask(0x13E);
        setMenuTransition(4, 1, 0, 0x3C);
        *(u16 *)&titleMenuState->pageStep += 1;
        setMenuScriptCondition(1, 2);
        setMenuScriptCondition(6, 2);
        setMenuScriptCondition(7, 2);
        pushMenuHistoryCode(3);
        titleMenuState->cardNoticeActive = 1;
        setMenuScriptCondition(4, 5);
    } else {
        titleMenuState->page = 2;
        titleMenuState->pageStep = 0;
    }
}

void updateNoLoadCardPrompt(void)
{
    s32 a;
    s32 b;

    a = getCardPortStatus(0);
    b = getCardPortStatus(1);
    if (!((a == 2 || a == 6) && (b == 2 || b == 6))) {
        titleMenuState->page = 0;
        titleMenuState->pageStep = 0;
        titleMenuState->cardNoticeActive = 0;
        setMenuScriptCondition(1, 7);
        setMenuScriptCondition(4, 5);
    } else {
        if (gameDisplayState->input.pressed & 0x20) {
            titleMenuState->group = 2;
            titleMenuState->groupStep = 0;
            setMenuPageMask(0x9E);
            playGameSample(0x59);
            titleMenuState->cardNoticeActive = 0;
        }
    }
}

void beginLoadPortSelection(void)
{
    s32 a;
    s32 b;

    a = getCardPortStatus(0);
    b = getCardPortStatus(1);
    *(u16 *)&titleMenuState->pageStep += 1;
    resetMenuSlot(8);
    setMenuPageMask(0x13E);
    setMenuTransition(4, 1, 0, 0x3C);
    setMenuScriptCondition(1, 3);
    setMenuScriptCondition(4, 2);
    pushMenuHistoryCode(4);
    titleMenuState->overridePortCondition = 0;
    if (a == 5) {
        if (b != 5) {
            titleMenuState->cardPort = 0;
        }
    } else if (b == 5) {
        titleMenuState->cardPort = 1;
    }
}

void selectLoadCardPort(void) {
    s32 a;
    s32 b;
    s32 old;
    s32 fl;

    a = getCardPortStatus(0);
    b = getCardPortStatus(1);
    if ((a == 2 || a == 6) && (b == 2 || b == 6)) {
        s32 one = 1;
        titleMenuState->page = one;
        titleMenuState->pageStep = 0;
        setMenuTransition(2, 1, 0, 0x14);
        setMenuTransition(1, 3, -1, -1);
        titleMenuState->overridePortCondition = 1;
        return;
    }
    old = titleMenuState->cardPort;
    if (gameDisplayState->input.pressedOrRepeat & 3) {
        titleMenuState->cardPort = old ^ 1;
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
    if (a == 0 || a == 2 || a == 6) {
        setMenuScriptCondition(6, 2);
    }
    if (b == 0 || b == 2 || b == 6) {
        setMenuScriptCondition(7, 2);
    }
    fl = gameDisplayState->input.pressed;
    if (fl & 0x10) {
        titleMenuState->page = 3;
        titleMenuState->pageStep = 0;
        playGameSample(0x59);
        setMenuScriptCondition(4, 5);
    } else if (fl & 0x20) {
        titleMenuState->group = 2;
        titleMenuState->groupStep = 0;
        setMenuPageMask(0xBE);
        playGameSample(0x3B);
    }
}

void checkLoadCardError(void)
{
    s32 r;
    TitleMenuState *p;

    r = getCardPortStatus(titleMenuState->cardPort);
    setMenuScriptCondition(1, 7);
    if (r == 1) {
        p = titleMenuState;
        p->pageStep = p->pageStep + 1;
        setMenuScriptCondition(1, 4);
        pushMenuHistoryCode(6);
        titleMenuState->cardNoticeActive = r;
    } else {
        titleMenuState->page = 4;
    }
}

void updateLoadCardErrorPrompt(void)
{
    int r;

    r = getCardPortStatus(titleMenuState->cardPort);
    if (r == 2 || r == 6) {
        titleMenuState->page = 0;
        titleMenuState->pageStep = 0;
        titleMenuState->cardNoticeActive = 0;
    } else if (gameDisplayState->input.pressed & 0x20) {
        titleMenuState->page = 0;
        titleMenuState->pageStep = 0;
        playGameSample(0x59);
        titleMenuState->cardNoticeActive = 0;
    }
}

void checkLoadCardFormat(void)
{
    if (getCardPortStatus(titleMenuState->cardPort) == 3)
    {
        titleMenuState->pageStep = titleMenuState->pageStep + 1;
        setMenuScriptCondition(1, 5);
        pushMenuHistoryCode(7);
        titleMenuState->cardNoticeActive = 1;
    }
    else
    {
        titleMenuState->page = 5;
    }
}

void updateUnformattedCardPrompt(void)
{
    s32 r;

    r = getCardPortStatus(titleMenuState->cardPort);
    if (r == 2 || r == 6) {
        titleMenuState->page = 0;
        titleMenuState->pageStep = 0;
        titleMenuState->cardNoticeActive = 0;
    } else if (gameDisplayState->input.pressed & 0x20) {
        titleMenuState->page = 0;
        titleMenuState->pageStep = 0;
        playGameSample(0x59);
        titleMenuState->cardNoticeActive = 0;
    }
}

void checkForMissingSaveFile(void)
{
    if (getCardPortStatus(titleMenuState->cardPort) == 4) {
        titleMenuState->pageStep = titleMenuState->pageStep + 1;
        setMenuScriptCondition(1, 6);
        pushMenuHistoryCode(8);
        titleMenuState->cardNoticeActive = 1;
    } else {
        titleMenuState->page = 6;
    }
}

void updateMissingSaveFilePrompt(void)
{
    s32 r;

    r = getCardPortStatus(titleMenuState->cardPort);
    if (r == 2 || r == 6) {
        titleMenuState->page = 0;
        titleMenuState->pageStep = 0;
        titleMenuState->cardNoticeActive = 0;
    } else if (gameDisplayState->input.pressed & 0x20) {
        titleMenuState->page = 2;
        titleMenuState->pageStep = 0;
        playGameSample(0x59);
        titleMenuState->cardNoticeActive = 0;
    }
}

void beginAccountListRead(void)
{
    titleMenuState->pageStep = titleMenuState->pageStep + 1;
    setMenuScriptCondition(1, 7);
    initializeCardIndex();
    initializeCardSlots();
    cardResetNoOp();
}

void updateAccountListIndexRead(void)
{
    s32 r;

    r = stepCardIndexRead(titleMenuState->cardPort, 1);
    if (r == -1) {
        *(u16 *)&titleMenuState->pageStep += 2;
        setMenuScriptCondition(1, 14);
        pushMenuHistoryCode(6);
    }
    if (r == 2) {
        *(u16 *)&titleMenuState->pageStep += 2;
        setMenuScriptCondition(1, 8);
        pushMenuHistoryCode(6);
    }
    if (r == 1) {
        *(u16 *)&titleMenuState->pageStep += 1;
    }
}

void updateAccountListRead(void)
{
    s32 r;

    r = stepCardAccountReads(titleMenuState->cardPort, 1);
    if (r == -1) {
        *(u16 *)&titleMenuState->pageStep += 1;
        setMenuScriptCondition(1, 14);
        pushMenuHistoryCode(6);
        titleMenuState->cardNoticeActive = 1;
    }
    if (r == 2) {
        *(u16 *)&titleMenuState->pageStep += 1;
        setMenuScriptCondition(1, 8);
        pushMenuHistoryCode(6);
        titleMenuState->cardNoticeActive = 1;
    }
    if (r == 1) {
        titleMenuState->page = 7;
        titleMenuState->pageStep = 0;
    }
}

void updateAccountListReadError(void) {
    int ret;

    ret = getCardPortStatus(titleMenuState->cardPort);
    titleMenuState->cardNoticeActive = 1;
    if (ret == 2 || ret == 6) {
        titleMenuState->page = 0;
        titleMenuState->pageStep = 0;
        titleMenuState->cardNoticeActive = 0;
    } else {
        if (gameDisplayState->input.pressed & 0x20) {
            titleMenuState->page = 2;
            titleMenuState->pageStep = 0;
            playGameSample(0x59);
            titleMenuState->cardNoticeActive = 0;
        }
    }
}

void beginAccountSelection(void)
{
    TitleMenuState *p = titleMenuState;

    p->stepTimer = 0;
    p->useFileQuadPosition = 0;
    p->pageStep = p->pageStep + 1;
    setMenuPageMask(0xBE);
    setMenuTransition(1, 1, 0, 0x14);
    setMenuTransition(2, 3, -1, -1);
    setMenuTransition(4, 3, -1, -1);
    setMenuTransition(9, 3, -1, -1);
    setMenuTransition(1, 1, 0, 0x3C);
    setMenuTransition(5, 1, 0, 0x3C);
    setMenuTransition(0xA, 1, 0, 0x3C);
    setAccountListMode(1);
    setMenuScriptCondition(1, 9);
    setMenuScriptCondition(4, 3);
    pushMenuHistoryCode(9);
}

void updateAccountSelection(void)
{
    s32 r;
    s32 m;
    s32 f;

    r = getCardPortStatus(titleMenuState->cardPort);
    m = occupiedAccountMask();
    if (r == 2 || r == 6) {
        titleMenuState->page = 0;
        titleMenuState->pageStep = 0;
        setAccountListMode(0);
        return;
    }
    if (gameDisplayState->input.pressedOrRepeat & 2) {
        if (titleMenuState->accountSlot < 2) {
            titleMenuState->accountSlot = titleMenuState->accountSlot + 1;
        } else {
            titleMenuState->accountSlot = 0;
        }
        playGameSample(0x3D);
    }
    if (gameDisplayState->input.pressedOrRepeat & 1) {
        if (titleMenuState->accountSlot == 0) {
            titleMenuState->accountSlot = 2;
        } else {
            titleMenuState->accountSlot = titleMenuState->accountSlot - 1;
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
    f = gameDisplayState->input.pressed;
    if (f & 0x10) {
        if ((m >> titleMenuState->accountSlot) & 1) {
            titleMenuState->page = 8;
            titleMenuState->pageStep = 0;
            playGameSample(0x59);
            setMenuScriptCondition(4, 5);
        } else {
            playGameSample(0x30);
        }
    } else if (f & 0x20) {
        titleMenuState->page = 2;
        titleMenuState->pageStep = 0;
        setMenuTransition(2, 1, 0, 0x14);
        setMenuTransition(1, 3, -1, -1);
        setAccountListMode(0);
        playGameSample(0x3B);
    }
}

void beginSelectedAccountLoad(void)
{
    u16 *p = (u16 *)&titleMenuState->pageStep;

    *p = *p + 1;
    setMenuScriptCondition(1, 12);
    pushMenuHistoryCode(12);
}

void applySelectedAccount(void)
{
    copyTitleAccountToWorkingAccount(titleMenuState->accountSlot);
    unpackWorkingAccount(&titleMenuState->fileCursor);
    gameDisplayState->menuRecordBlock.reopenFlags &= ~1;
    *(u16 *)&titleMenuState->pageStep += 1;
}

void updateSelectedAccountSaveReads(void)
{
    s32 r;

    r = stepCardSaveReads(titleMenuState->cardPort, titleMenuState->accountSlot, 1);
    if (r == -1) {
        *(u16 *)&titleMenuState->pageStep += 1;
        setMenuScriptCondition(1, 14);
        pushMenuHistoryCode(13);
        titleMenuState->cardNoticeActive = 1;
        setAccountListMode(0);
    }
    if (r == 2) {
        *(u16 *)&titleMenuState->pageStep += 1;
        setMenuScriptCondition(1, 8);
        pushMenuHistoryCode(6);
        titleMenuState->cardNoticeActive = 1;
    }
    if (r == 1) {
        titleMenuState->page = 9;
        titleMenuState->pageStep = 0;
        pushMenuHistoryCode(10);
        setAccountListMode(0);
    }
}

void waitForSaveReadErrorExit(void) {
    int r;

    r = getCardPortStatus(titleMenuState->cardPort);
    titleMenuState->cardNoticeActive = 1;
    if (gameDisplayState->input.pressed & 0x20) {
        titleMenuState->page = 2;
        titleMenuState->pageStep = 0;
        playGameSample(0x59);
        titleMenuState->cardNoticeActive = 0;
        setAccountListMode(0);
    }
    if (r == 2 || r == 6) {
        titleMenuState->group = 2;
        titleMenuState->groupStep = 0;
        titleMenuState->cardNoticeActive = 0;
        setAccountListMode(0);
    }
}

int hasSimulationRanks(void) {
    unsigned char *p = (unsigned char *)gameDisplayState + 0x95C;

    if (!(p[0x2E2] | p[0x31E] | p[0x35A] | p[0x396])) return 0;
    if (!(p[0x2E7] | p[0x323] | p[0x35F] | p[0x39B])) return 0;
    if (!(p[0x2D2] | p[0x30E] | p[0x34A] | p[0x386])) return 0;
    if (!(p[0x2F5] | p[0x331] | p[0x36D] | p[0x3A9])) return 0;
    return (p[0x2F0] | p[0x32C] | p[0x368] | p[0x3A4]) != 0;
}

extern char fileNewLabel[];
extern char fileSimulationLabel[];
extern char fileLevelLabel[];
extern char fileTimeLabel[];
extern char fileUnitLabel[];
extern char fileControlLabel[];
extern char fileNoDataLabel[];
extern char fileEasyLabel[];
extern char fileNormalLabel[];

INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", fileNewLabel);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", fileSimulationLabel);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", fileLevelLabel);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", fileTimeLabel);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", fileUnitLabel);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", fileControlLabel);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", fileNoDataLabel);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", fileEasyLabel);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", fileNormalLabel);

void drawFileSelectionDetails(u8 a0, u8 a1)
{
    selectMenuFont(4);
    setMenuTextBlendMode(2);
    setMenuTextReveal(1, 10, 20);
    setMenuTextRevealTick(getMenuTransitionTick(15));
    setMenuTextColor(0x80, 0x80, 0x80);
    setMenuTextOrigin(0x40, 0x32);
    printMenuText(getAccountDisplayName(0));
    selectMenuFont(3);
    if (a1 == 6) {
        setMenuTextOrigin(0x8C, 0x147);
        printMenuText(fileNewLabel);
    } else if (a1 == 7) {
        setMenuTextOrigin(0x8C, 0x147);
        printMenuText(fileSimulationLabel);
    } else if (isTitleAccountSaveSlotOccupied(a0, a1)) {
        setMenuTextOrigin(0x6A, 0x118);
        printMenuText(saveMissionName(a1));
        setMenuTextOrigin(0x6A, 0x140);
        printMenuText(fileLevelLabel);
        setMenuTextOrigin(0x96, 0x140);
        printMenuText(saveDifficultyName(a1));
        setMenuTextOrigin(0x6A, 0x154);
        printMenuText(fileTimeLabel);
        setMenuTextOrigin(0x96, 0x154);
        printMenuText(formatSaveTime(a1));
        setMenuTextOrigin(0x6A, 0x168);
        printMenuText(fileUnitLabel);
        setMenuTextOrigin(0x96, 0x168);
        printMenuText(saveUnitName(a1));
        setMenuTextOrigin(0x6A, 0x17C);
        printMenuText(fileControlLabel);
        setMenuTextOrigin(0x96, 0x17C);
        printMenuText(saveControlName(a0));
    } else {
        setMenuTextOrigin(0x8C, 0x147);
        printMenuText(fileNoDataLabel);
    }
}

void initFileSelection(void)
{
    s32 i;

    setMenuPageMask(0x21E);
    resetMenuSlot(9);
    setMenuTransition(1, 1, 0, 0x14);
    setMenuTransition(0xF, 1, 0, 0x14);
    setMenuScriptCondition(1, 0xA);
    titleMenuState->pageStep++;
    titleMenuState->useFileQuadPosition = 1;
    for (i = 0; i < 8; i++) {
        if (titleMenuState->fileCursor == i) {
            setMenuScriptCondition(i + 6, 1);
        } else {
            setMenuScriptCondition(i + 6, 0);
        }
    }
    /* FAKE(var): the loop counter takes the call's result; with a variable of
       its own the counter and the stepped i + 6 swap registers. */
    i = hasSimulationRanks();
    if (i) {
        gameDisplayState->menuRecordBlock.menuModeFlags |= 0x10;
        if (titleMenuState->fileCursor != 6) {
            setMenuScriptCondition(0xC, 2);
        } else {
            setMenuScriptCondition(0xD, 2);
        }
    } else {
        gameDisplayState->menuRecordBlock.menuModeFlags &= ~0x10;
        setMenuScriptCondition(0xD, 2);
    }
}

extern int workingTitleAccountSaveMask(void);
extern void unpackTitleSaveRecord(u8);

/* Step of the file-select menu: move the cursor over six slots, "new file"
 * and "simulation", then confirm or cancel. */
void updateFileSelection(void)
{
    s32 state;
    s32 mask;
    s32 r;
    s32 i;

    state = getMenuTransitionPhase(1);
    mask = workingTitleAccountSaveMask();
    r = getCardPortStatus(titleMenuState->cardPort);
    if (r == 2 || r == 6) {
        titleMenuState->page = 0;
        titleMenuState->pageStep = 0;
        titleMenuState->useFileQuadPosition = 0;
        setMenuPageMask(0x13E);
        return;
    }
    if ((gameDisplayState->input.pressedOrRepeat & 8) && state == 2) {
        if (gameDisplayState->menuRecordBlock.menuModeFlags & 0x10) {
            i = titleMenuState->fileCursor;
            if ((u32)i >= 8) {
                titleMenuState->fileCursor = 0;
            } else {
                switch (i) {
                case 6:
                    titleMenuState->fileCursor = 0;
                    break;
                case 5:
                    titleMenuState->fileCursor = 7;
                    break;
                case 7:
                    titleMenuState->fileCursor = 6;
                    break;
                default:
                    titleMenuState->fileCursor = i + 1;
                    break;
                }
            }
        } else if (titleMenuState->fileCursor < 6) {
            titleMenuState->fileCursor++;
        } else {
            titleMenuState->fileCursor = 0;
        }
        playGameSample(0x3D);
    }
    if ((gameDisplayState->input.pressedOrRepeat & 4) && state == 2) {
        if (gameDisplayState->menuRecordBlock.menuModeFlags & 0x10) {
            i = titleMenuState->fileCursor;
            if ((u32)i >= 8) {
                titleMenuState->fileCursor = 0;
            } else {
                switch (i) {
                case 0:
                    titleMenuState->fileCursor = 7;
                    break;
                case 6:
                    titleMenuState->fileCursor = 7;
                    break;
                case 7:
                    titleMenuState->fileCursor = 5;
                    break;
                default:
                    titleMenuState->fileCursor = i - 1;
                    break;
                }
            }
        } else if (titleMenuState->fileCursor == 0) {
            titleMenuState->fileCursor = 6;
        } else {
            titleMenuState->fileCursor--;
        }
        playGameSample(0x3D);
    }
    for (i = 0; i < 8; i++) {
        if (titleMenuState->fileCursor == i) {
            setMenuScriptCondition(i + 6, 1);
        } else {
            setMenuScriptCondition(i + 6, 0);
        }
    }
    if (gameDisplayState->menuRecordBlock.menuModeFlags & 0x10) {
        if (titleMenuState->fileCursor != 6) {
            setMenuScriptCondition(0xC, 2);
        } else {
            setMenuScriptCondition(0xD, 2);
        }
    } else {
        setMenuScriptCondition(0xD, 2);
    }
    drawFileSelectionDetails(titleMenuState->accountSlot, titleMenuState->fileCursor);
    if ((gameDisplayState->input.pressed & 0x30) == 0x10 || state == 0) {
        if ((titleMenuState->fileCursor >= 6 && titleMenuState->fileCursor < 8) || ((mask >> titleMenuState->fileCursor) & 1)) {
            if (state != 0 && state != 3) {
                setMenuTransition(1, 3, -1, -1);
                titleMenuState->pendingFileChoice = 1;
                playGameSample(0x59);
            } else if (titleMenuState->pendingFileChoice == 1) {
                if (titleMenuState->fileCursor < 6) {
                    setMenuTransition(1, 0, 0, 0);
                    unpackTitleSaveRecord(titleMenuState->fileCursor);
                    titleMenuState->page = 0xB;
                    titleMenuState->pageStep = 0;
                    gameDisplayState->menuEntryMode = 2;
                    gameDisplayState->menuRecordBlock.menuModeFlags &= ~0x10;
                }
                if (titleMenuState->fileCursor == 6) {
                    titleMenuState->page = 0xA;
                    titleMenuState->pageStep = 0;
                    gameDisplayState->menuRecordBlock.menuModeFlags &= ~0x10;
                }
                if (titleMenuState->fileCursor == 7) {
                    titleMenuState->group = 6;
                    titleMenuState->groupStep = 0;
                }
                gameDisplayState->menuRecordBlock.selectedSaveSlot = titleMenuState->fileCursor;
            }
        } else if (gameDisplayState->input.pressed & 0x10) {
            playGameSample(0x30);
        }
    }
    if ((gameDisplayState->input.pressed & 0x20) || state == 0) {
        if (state != 0 && state != 3) {
            setMenuTransition(1, 3, -1, -1);
            titleMenuState->pendingFileChoice = 2;
            playGameSample(0x3B);
        } else if (titleMenuState->pendingFileChoice == 2) {
            setMenuTransition(1, 0, 0, 0);
            titleMenuState->page = 7;
            titleMenuState->pageStep = 0;
            setAccountNameDisplay(0x40, 0x1E, 0, 0);
        }
    }
}

void initNewFileDifficulty(void)
{
    unsigned short v;

    v = *(unsigned short *)&titleMenuState->pageStep;
    v = v + 1;
    *(unsigned short *)&titleMenuState->pageStep = v;

    setMenuPageMask(0x43E);
    setMenuTransition(0xF, 1, 0, 0x3C);
    setMenuScriptCondition(1, 0xB);
    setMenuScriptCondition(4, 6);
    setAccountNameDisplay(0x40, 0x32, 1, 0);
    pushMenuHistoryCode(0xB);
    setMenuScriptCondition(4, 6);
}

extern short newFileDifficulty;
/* "hard", followed by three bytes that are not zero: it stays in the asm
 * rodata included after the function. */
extern char hardDifficultyLabel[];

/* Step of the difficulty menu: easy, normal or hard for a new file. */
void updateNewFileDifficulty(void)
{
    s32 r;
    s32 i;
    s32 j;

    r = getCardPortStatus(titleMenuState->cardPort);
    selectMenuFont(4);
    setMenuTextColor(0x80, 0x80, 0x80);
    setMenuTextBlendMode(2);
    setMenuTextOrigin(0x6A, 0xA6);
    printMenuText(fileEasyLabel);
    setMenuTextOrigin(0x6A, 0xDA);
    printMenuText(fileNormalLabel);
    setMenuTextOrigin(0x6A, 0x10E);
    printMenuText(hardDifficultyLabel);
    if (gameDisplayState->input.pressedOrRepeat & 2) {
        if (newFileDifficulty < 2)
            newFileDifficulty++;
        else
            newFileDifficulty = 0;
        playGameSample(0x3D);
    }
    if (gameDisplayState->input.pressedOrRepeat & 1) {
        if (newFileDifficulty > 0)
            newFileDifficulty--;
        else
            newFileDifficulty = 2;
        playGameSample(0x3D);
    }
    if (gameDisplayState->input.pressed & 0x10) {
#ifdef REGION_JPN
        gameDisplayState->menuRecordBlock.totalMissionFrames = 0;
#endif
        gameDisplayState->difficulty = newFileDifficulty;
        for (j = 0; j < 0x3C; j++) {
            gameDisplayState->menuRecordBlock.lastRank[j] = 0;
            gameDisplayState->menuRecordBlock.lastFrames[j] = 0xD2F0;
            gameDisplayState->menuRecordBlock.lastDebriefEventCount[j] = 0;
            gameDisplayState->menuRecordBlock.missionCrashes[j] = 0;
        }
        titleMenuState->page = 0xB;
        titleMenuState->pageStep = 0;
        playGameSample(0x59);
        gameDisplayState->menuEntryMode = 2;
        gameDisplayState->missionSlot = 1;
    } else if (gameDisplayState->input.pressed & 0x20) {
        titleMenuState->page = 9;
        titleMenuState->pageStep = 0;
        playGameSample(0x3B);
    }
    for (i = 0; i < 3; i++) {
        if (i == newFileDifficulty) {
            setMenuScriptCondition(i + 6, 0);
        } else {
            setMenuScriptCondition(i + 6, 1);
        }
    }
    if (r == 2 || r == 6) {
        titleMenuState->page = 2;
        titleMenuState->pageStep = 0;
        setAccountNameDisplay(0x6F, 0x94, 0, 0);
    }
}

INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", hardDifficultyLabel);

/* Save-screen labels in disc order. Some missions share a label. */

INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel59);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel58);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel57);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel56);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel55);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel54);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel53);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel52);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel51);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel50);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel48);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel47);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel46);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel45);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel44);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel43);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel42);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel41);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel40);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel39);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel38);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel37);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel36);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel35);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel34);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel33);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel32);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel31);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel30);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel29);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel28);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel27);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel26);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel25);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel24);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel23);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel22);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel21);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel20);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel19);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel18);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel17);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel16);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel15);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel14);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel13);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel12);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel11);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel10);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel9);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel8);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel7);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel6);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel5);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel4);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel3);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel2);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel1);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", missionLabel0);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", unitLabel5);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", unitLabel4);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", unitLabel3);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", unitLabel2);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", unitLabel1);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_pages", unitLabel0);

void initFileDiscCheck(void)
{
    s16 t;

    t = titleMenuState->pageStep;
    titleMenuState->discPromptOffset = 0;
    titleMenuState->pageStep = t + 1;
    setAccountNameDisplay(0x6F, 0x96, 0, 0);
}

void checkFileStageDisc(void)
{
    s32 r = getDiscStatus();
    s32 c;

    if (r == 0) {
        setMenuScriptCondition(1, 0x49);
        return;
    }
    c = menuStageDiscMask[gameDisplayState->missionSlot];
    if (c == 3 || r == 3) {
        titleMenuState->group = 6;
        titleMenuState->groupStep = 0;
        return;
    }
    if (r == 4 || r == -1) {
        if (c == 1) {
            setMenuScriptCondition(1, titleMenuState->discPromptOffset + 0x46);
        }
        if (menuStageDiscMask[gameDisplayState->missionSlot] == 2) {
            setMenuScriptCondition(1, titleMenuState->discPromptOffset + 0x47);
        }
        beginCdStop();
        pushMenuHistoryCode(0x25);
        titleMenuState->pageStep++;
        return;
    }
    if (r == 1) {
        if (c == 1) {
            titleMenuState->group = 6;
            titleMenuState->groupStep = 0;
            return;
        }
        setMenuScriptCondition(1, titleMenuState->discPromptOffset + 0x47);
        beginCdStop();
        pushMenuHistoryCode(0x25);
        titleMenuState->pageStep++;
    }
    if (r == 2) {
        if (menuStageDiscMask[gameDisplayState->missionSlot] == 2) {
            titleMenuState->group = 6;
            titleMenuState->groupStep = 0;
            return;
        }
        setMenuScriptCondition(1, titleMenuState->discPromptOffset + 0x46);
        beginCdStop();
        pushMenuHistoryCode(0x25);
        titleMenuState->pageStep++;
    }
}

void waitForFileDiscLidOpen(void)
{
    setMenuPageMask(0x400036);
    setMenuScriptCondition(4, 4);
    titleMenuState->useFileQuadPosition = 0;
    if (getCdRecoveryPhase() == 3) {
        *(u16 *)&titleMenuState->pageStep += 1;
    }
}

void retryFileDiscCheck(void) {
    if (getCdRecoveryPhase() == 1) {
        setMenuScriptCondition(1, 0x49);
        pushMenuHistoryCode(0x26);
        {
            TitleMenuState *a = titleMenuState;
            unsigned short t = a->pageStep;
            a->discPromptOffset = 0x1F;
            a->pageStep = t - 2;
        }
    }
}

void initSecondaryMenu(void) {
    char *p = (char *)titleMenuState;

    ((TitleMenuState *)p)->stepTimer = 0;
    ((TitleMenuState *)p)->groupStep = 1;
    ((TitleMenuState *)p)->page = 0;
    ((TitleMenuState *)p)->pageStep = 0;
    *(char *)(p + 0xD3) = 0;
    setAccountNameDisplay(0x6F, 0x94, 0, 0);
    pushMenuHistoryCode(3);
}

void dispatchSecondaryMenuPage(void)
{
    if (titleMenuState->useFileQuadPosition == 1) {
        titleMenuState->packetCursor = queueCounterRotatingTitleMenuQuads(0x33, 0x18D, (gameDisplayState->vsyncTick % 64) << 6, titleMenuState->packetCursor);
    } else if (titleMenuState->useFileQuadPosition == 0) {
        titleMenuState->packetCursor = queueCounterRotatingTitleMenuQuads(0x46, 0x19A, (gameDisplayState->vsyncTick % 64) << 6, titleMenuState->packetCursor);
    }
    secondaryMenuPages[titleMenuState->page][titleMenuState->pageStep]();
    drawWorkingAccountNameIfVisible();
    drawAccountList(0, 0);
    setMenuScriptCondition(0x11, titleMenuState->cardNoticeActive);
    if (titleMenuState->overridePortCondition == 1) {
        setMenuScriptCondition(0x10, 2);
    } else {
        setMenuScriptCondition(0x10, titleMenuState->cardPort);
    }
    setMenuScriptCondition(3, gameDisplayState->difficulty);
    if (gameDisplayState->input.deviceKind & 0x10) {
        setMenuScriptCondition(5, 1);
    } else {
        setMenuScriptCondition(5, 0);
    }
    if (syncStreamQueue(1) == 0) {
        enqueueStreamTrackList(&titleMenuState->streamTrack, 1, 0);
    }
}

int resetCardPorts(void)
{
    cardState->pollingEnabled = 1;
    cardState->port0PollStep = 1;
    cardState->statusReady[0] = 0;
    cardState->saveFileFound[0] = 0;
    cardState->loadEvent[0] = 0;
    cardState->f350 = 0;
    cardState->port1PollStep = 1;
    cardState->statusReady[1] = 0;
    cardState->saveFileFound[1] = 0;
    cardState->loadEvent[1] = 0;
    cardState->f351 = 0;
    cardState->pollingPort = 0;
    return 1;
}
