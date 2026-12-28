#include "common.h"
#include "psyq/libapi.h"
#include "psyq/stdio.h"
#include "psyq/string.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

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
    p = (unsigned short *)((char *)titleMenuState + 0x4E);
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
        p[0x26] = 1;
        p[0x27] = 0;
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
    u16 *p = (u16 *)((char *)titleMenuState + 0x4E);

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

INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", fileNewLabel);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", fileSimulationLabel);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", fileLevelLabel);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", fileTimeLabel);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", fileUnitLabel);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", fileControlLabel);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", fileNoDataLabel);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", fileEasyLabel);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", fileNormalLabel);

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

    v = *(unsigned short *)((char *)titleMenuState + 0x4E);
    v = v + 1;
    *(unsigned short *)((char *)titleMenuState + 0x4E) = v;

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

INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", hardDifficultyLabel);

/* Save-screen labels in disc order. Some missions share a label. */
extern const char missionLabel59[], missionLabel58[], missionLabel57[];
extern const char missionLabel56[], missionLabel55[], missionLabel54[];
extern const char missionLabel53[], missionLabel52[], missionLabel51[];
extern const char missionLabel50[], missionLabel48[], missionLabel47[];
extern const char missionLabel46[], missionLabel45[], missionLabel44[];
extern const char missionLabel43[], missionLabel42[], missionLabel41[];
extern const char missionLabel40[], missionLabel39[], missionLabel38[];
extern const char missionLabel37[], missionLabel36[], missionLabel35[];
extern const char missionLabel34[], missionLabel33[], missionLabel32[];
extern const char missionLabel31[], missionLabel30[], missionLabel29[];
extern const char missionLabel28[], missionLabel27[], missionLabel26[];
extern const char missionLabel25[], missionLabel24[], missionLabel23[];
extern const char missionLabel22[], missionLabel21[], missionLabel20[];
extern const char missionLabel19[], missionLabel18[], missionLabel17[];
extern const char missionLabel16[], missionLabel15[], missionLabel14[];
extern const char missionLabel13[], missionLabel12[], missionLabel11[];
extern const char missionLabel10[], missionLabel9[], missionLabel8[];
extern const char missionLabel7[], missionLabel6[], missionLabel5[];
extern const char missionLabel4[], missionLabel3[], missionLabel2[];
extern const char missionLabel1[], missionLabel0[], unitLabel5[];
extern const char unitLabel4[], unitLabel3[], unitLabel2[];
extern const char unitLabel1[], unitLabel0[];

INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel59);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel58);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel57);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel56);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel55);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel54);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel53);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel52);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel51);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel50);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel48);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel47);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel46);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel45);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel44);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel43);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel42);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel41);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel40);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel39);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel38);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel37);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel36);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel35);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel34);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel33);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel32);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel31);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel30);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel29);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel28);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel27);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel26);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel25);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel24);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel23);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel22);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel21);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel20);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel19);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel18);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel17);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel16);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel15);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel14);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel13);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel12);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel11);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel10);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel9);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel8);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel7);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel6);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel5);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel4);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel3);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel2);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel1);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", missionLabel0);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", unitLabel5);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", unitLabel4);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", unitLabel3);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", unitLabel2);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", unitLabel1);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", unitLabel0);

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
    cardState->f348[0] = 0;
    cardState->f34A[0] = 0;
    cardState->f30[0] = 0;
    cardState->f350 = 0;
    cardState->port1PollStep = 1;
    cardState->f348[1] = 0;
    cardState->f34A[1] = 0;
    cardState->f30[1] = 0;
    cardState->f351 = 0;
    cardState->pollingPort = 0;
    return 1;
}

s32 requestCardPollingStop(void)
{
    Unk800DDA48 *p = cardState;

    p->pollingEnabled = 0;
    if (p->port0PollStep != 0) {
        return 0;
    }
    return p->port1PollStep == 0;
}

s32 getCardPortStatus(s32 i)
{
    if (cardState->f348[i] == 0) {
        if (cardState->f2C[i] != 2) {
            return 0;
        }
        return 6;
    }
    switch (cardState->f2C[i]) {
    case 1:
        return 1;
    case 2:
        return 2;
    case 0:
    case 3:
        switch (cardState->f30[i]) {
        case 0:
            if (cardState->f34A[i] == 1) {
                return 5;
            }
            if (cardState->f34A[i] == 0) {
                return 4;
            }
            /* fallthrough */
        case 1:
            return 1;
        case 2:
            return 2;
        case 3:
            return 3;
        }
        break;
    }
    return -1;
}

s32 pollCardEvent(s32 arg0, s32 arg1)
{
    if (TestEvent(cardState->events[0]) == 1) {
        ((u8 *)cardState + arg0)[0x34C] = arg1;
        return 0;
    }
    if (TestEvent(cardState->events[1]) == 1) {
        ((u8 *)cardState + arg0)[0x34C] = arg1;
        return 1;
    }
    if (TestEvent(cardState->events[2]) == 1) {
        ((u8 *)cardState + arg0)[0x34C] = arg1;
        return 2;
    }
    if (TestEvent(cardState->events[3]) == 1) {
        ((u8 *)cardState + arg0)[0x34C] = arg1;
        return 3;
    }
    return -1;
}


void drainCardEvents(void) {
    Unk800DDA48 *p;

    p = cardState;
    TestEvent(p->events[0]);
    p = cardState;
    TestEvent(p->events[1]);
    p = cardState;
    TestEvent(p->events[2]);
    p = cardState;
    TestEvent(p->events[3]);
}

void drainCardClearEvents(void)
{
    Unk800DDA48 *p = cardState;

    TestEvent(p->events[4]);
    p = cardState;
    TestEvent(p->events[5]);
    p = cardState;
    TestEvent(p->events[6]);
    p = cardState;
    TestEvent(p->events[7]);
}

s32 pollCardClearEvent(s32 arg0, s32 arg1)
{
    if (TestEvent(cardState->events[4]) == 1) {
        ((u8 *)cardState + arg0)[0x34C] = arg1;
        return 0;
    }
    if (TestEvent(cardState->events[5]) == 1) {
        ((u8 *)cardState + arg0)[0x34C] = arg1;
        return 1;
    }
    if (TestEvent(cardState->events[6]) == 1) {
        ((u8 *)cardState + arg0)[0x34C] = arg1;
        return 2;
    }
    if (TestEvent(cardState->events[7]) == 1) {
        ((u8 *)cardState + arg0)[0x34C] = arg1;
        return 3;
    }
    return -1;
}


s32 getSaveIdFromVSync(void)
{
    return gameDisplayState->vsyncTick;
}

void copyWorkingAccountNameToPlayer(void)
{
    strcpy(gameDisplayState->playerName, cardState->workingAccount + 8);
}

void copyPlayerNameToWorkingAccount(void)
{
    strcpy(cardState->workingAccount + 8, gameDisplayState->playerName);
}

extern void setStreamMono(s32);
extern void applyStreamMix(void);
extern DisplayControl *displayControl;

/* The game context's fields this file reads that GameDisplayState leaves unnamed. */
typedef struct {
    u16 buttons[0x20]; /* Unk800BCE60_15C's f16 is entry 0xB onwards */
    Str24 options;
    s32 flags;
} Ovl1Pilot;

typedef struct {
    char pad0[0x15C];
    Ovl1Pilot profiles[6];
} Ovl1Context;

/* The bit-packed runs of a slot record that Unk800DDA48_Slot leaves as padding. */
typedef struct {
    char pad0[0x18];
    u8 stageOptionBits[2];    /* one bit per entry of the context's f58 */
    u8 stageEntryBits[8];    /* one bit per entry of f18 */
    char pad22[0x258];
    u8 packedDetailStatus[0x14]; /* two bits per entry of detailStatus */
    u8 packedPictureStatus[0x2D]; /* two bits per entry of f43C */
} Ovl1SlotBits;

#define BITS(slot) ((Ovl1SlotBits *)(slot))
#define CTX ((Ovl1Context *)gameDisplayState)

/* Pack the game context into the working memory-card slot. */
void packWorkingAccount(void)
{
    Unk800DDA48_Slot *slot = (Unk800DDA48_Slot *)cardState->workingAccount;
    GameDisplayState *ctx = gameDisplayState;
    MenuRecordBlock *q = &ctx->menuRecordBlock;
    s32 i;
    s32 j;

    slot->saveId = gameDisplayState->menuRecordBlock.saveId;
    for (j = 0; j < 6; j++) {
        Unk800DDA48_Slot2C4 *dst = &slot->f2C4[j];

        for (i = 0xB; i < 0x1F; i++) {
            dst->savedButtons[i - 0xB] = CTX->profiles[j].buttons[i];
        }
        dst->options = CTX->profiles[j].options;
        dst->flags = CTX->profiles[j].flags;
        if (gameDisplayState->input.flags & 4) {
            slot->f464 = 0;
        } else {
            slot->f464 = 1;
        }
    }
    for (i = 0; i < 8; i++) {
        BITS(slot)->stageEntryBits[i] = 0;
        for (j = 0; j < 8; j++) {
            BITS(slot)->stageEntryBits[i] |= (q->stageEntryFlags[i * 8 + j] & 1) << j;
        }
    }
    for (i = 0; i < 2; i++) {
        BITS(slot)->stageOptionBits[i] = 0;
        for (j = 0; j < 8; j++) {
            BITS(slot)->stageOptionBits[i] |= (q->stageOptionFlags[i * 8 + j] & 1) << j;
        }
    }
    for (i = 0; i < 0x3C; i++) {
        slot->f22[i] = q->bestFrames[0][i];
        slot->f9A[i] = q->bestFrames[1][i];
        slot->f112[i] = q->bestFrames[2][i];
        slot->f18A[i] = q->bestFrames[3][i];
    }
    for (i = 0; i < 0x1E; i++) {
        slot->f202[i] = (q->bestRank[0][i * 2] & 0xF) | ((q->bestRank[0][i * 2 + 1] & 0xF) << 4);
        slot->f220[i] = (q->bestRank[1][i * 2] & 0xF) | ((q->bestRank[1][i * 2 + 1] & 0xF) << 4);
        slot->f23E[i] = (q->bestRank[2][i * 2] & 0xF) | ((q->bestRank[2][i * 2 + 1] & 0xF) << 4);
        slot->f25C[i] = (q->bestRank[3][i * 2] & 0xF) | ((q->bestRank[3][i * 2 + 1] & 0xF) << 4);
    }
    for (i = 0; i < 0x14; i++) {
        BITS(slot)->packedDetailStatus[i] = 0;
        for (j = 0; j < 4; j++) {
            BITS(slot)->packedDetailStatus[i] |= (q->detailStatus[i * 4 + j] & 3) << (j * 2);
        }
    }
    for (i = 0; i < 0x2D; i++) {
        BITS(slot)->packedPictureStatus[i] = 0;
        for (j = 0; j < 4; j++) {
            BITS(slot)->packedPictureStatus[i] |= (q->pictureStatus[i * 4 + j] & 3) << (j * 2);
        }
    }
    slot->f460 = ((s32 *)displayControl)[2];
    slot->f462 = ((s32 *)displayControl)[3];
    slot->f45D = gameDisplayState->voiceVolume;
    slot->f45E = gameDisplayState->cdVolume;
    slot->f45C = gameDisplayState->audioFlags;
    slot->f2C0 = q->totalDebriefEvents;
    slot->f2C2 = q->totalCrashes;
    slot->fileCursor = q->selectedSaveSlot;
    slot->f468 = 0;
    if (gameDisplayState->f39C & 1) {
        slot->f468 = 1;
    }
    if (gameDisplayState->input.flags & 1) {
        slot->f468 |= 2;
    }
    if (gameDisplayState->input.flags & 2) {
        slot->f468 |= 4;
    }
    if (gameDisplayState->f95A == 1) {
        slot->f468 |= 8;
    }
    {
        u8 *p; /* walks back from the slot's byte 0x10; f46C is at 0x46C of it */

        for (j = 0x10, p = (u8 *)slot + j; j >= 0; j--, p--) {
            p[0x46C] = 0;
        }
    }
}

void packWorkingSaveRecord(void)
{
    s32 i;
    McSaveRecord *dst = cardState->workingSave;
    MenuRecordBlock *q = &gameDisplayState->menuRecordBlock;

#ifndef REGION_JPN
    printf("pMcrd->my_data : %8x\n", (u32)dst);
#endif
    dst->frames = q->totalMissionFrames;
    dst->missionSlot = gameDisplayState->missionSlot;
    dst->difficulty = gameDisplayState->difficulty;
    for (i = 0; i < 0x3C; i++) {
        dst->lastFrames[i] = q->lastFrames[i];
        dst->lastDebriefEventCount[i] = q->lastDebriefEventCount[i];
        dst->fD6[i] = q->missionCrashes[i];
        dst->stageEntryId = gameDisplayState->stageEntryId;
        dst->gunId = gameDisplayState->gunId;
        dst->primaryWeaponId = gameDisplayState->primaryWeaponId;
        dst->alternateWeaponId = gameDisplayState->alternateWeaponId;
    }
    for (i = 0; i < 0x1E; i++) {
        dst->packedLastRank[i] = (q->lastRank[i * 2] & 0xF) | ((q->lastRank[i * 2 + 1] & 0xF) << 4);
    }
    for (i = 0; i < 100; i++) {
        dst->f11C[i] = 0;
    }
}

void copyTitleAccountToWorkingAccount(int arg0)
{
    *(Unk800DDA48_Slot *)cardState->workingAccount = *(Unk800DDA48_Slot *)cardState->accounts[arg0];
}


/* Unpack the loaded memory-card slot into the game context. */
void unpackWorkingAccount(u8 *arg0)
{
    Unk800DDA48_Slot *slot = (Unk800DDA48_Slot *)cardState->workingAccount;
    GameDisplayState *ctx = gameDisplayState;
    MenuRecordBlock *q = &ctx->menuRecordBlock;
    s32 i;
    s32 j;

    *arg0 = slot->fileCursor;
    strcpy(gameDisplayState->playerName, cardState->workingAccount + 8);
    gameDisplayState->menuRecordBlock.saveId = ((Unk800DDA48_Slot *)cardState->workingAccount)->saveId;
    for (i = 0; i < 0x3C; i++) {
        q->bestFrames[0][i] = slot->f22[i];
        q->bestFrames[1][i] = slot->f9A[i];
        q->bestFrames[2][i] = slot->f112[i];
        q->bestFrames[3][i] = slot->f18A[i];
    }
    for (i = 0; i < 0x1E; i++) {
        for (j = 0; j < 2; j++) {
            q->bestRank[0][i * 2 + j] = (slot->f202[i] >> (j * 4)) & 0xF;
            q->bestRank[1][i * 2 + j] = (slot->f220[i] >> (j * 4)) & 0xF;
            q->bestRank[2][i * 2 + j] = (slot->f23E[i] >> (j * 4)) & 0xF;
            q->bestRank[3][i * 2 + j] = (slot->f25C[i] >> (j * 4)) & 0xF;
        }
    }
    q->totalDebriefEvents = slot->f2C0;
    q->totalCrashes = slot->f2C2;
    q->selectedSaveSlot = slot->fileCursor;
    for (j = 0; j < 6; j++) {
        Unk800DDA48_Slot2C4 *src = &slot->f2C4[j];

        for (i = 0xB; i < 0x1F; i++) {
            CTX->profiles[j].buttons[i] = src->savedButtons[i - 0xB];
        }
        CTX->profiles[j].options = src->options;
        CTX->profiles[j].flags = src->flags;
    }
    if (slot->f464 == 0) {
        gameDisplayState->input.flags |= 4;
    } else {
        gameDisplayState->input.flags &= ~4;
    }
    ((s32 *)displayControl)[2] = (s16)((Unk800DDA48_Slot *)cardState->workingAccount)->f460;
    ((s32 *)displayControl)[3] = (s16)((Unk800DDA48_Slot *)cardState->workingAccount)->f462;
    gameDisplayState->voiceVolume = slot->f45D;
    gameDisplayState->cdVolume = slot->f45E;
    gameDisplayState->audioFlags = slot->f45C;
    if (gameDisplayState->audioFlags & 1) {
        setStreamMono(1);
    } else {
        setStreamMono(0);
    }
    applyStreamMix();
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++) {
            q->stageEntryFlags[i * 8 + j] = (BITS(slot)->stageEntryBits[i] >> j) & 1;
        }
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 8; j++) {
            q->stageOptionFlags[i * 8 + j] = (BITS(slot)->stageOptionBits[i] >> j) & 1;
        }
    }
    for (i = 0; i < 0x14; i++) {
        for (j = 0; j < 4; j++) {
            q->detailStatus[i * 4 + j] = (BITS(slot)->packedDetailStatus[i] >> (j * 2)) & 3;
        }
    }
    for (i = 0; i < 0x2D; i++) {
        for (j = 0; j < 4; j++) {
            q->pictureStatus[i * 4 + j] = (BITS(slot)->packedPictureStatus[i] >> (j * 2)) & 3;
        }
    }
    if (slot->f468 & 1) {
        gameDisplayState->f39C |= 1;
    } else {
        gameDisplayState->f39C &= ~1;
    }
    if (slot->f468 & 2) {
        gameDisplayState->input.flags |= 1;
    } else {
        gameDisplayState->input.flags &= ~1;
    }
    if (slot->f468 & 4) {
        gameDisplayState->input.flags |= 2;
    } else {
        gameDisplayState->input.flags &= ~2;
    }
    if (slot->f468 & 8) {
        gameDisplayState->f95A = 1;
    } else {
        gameDisplayState->f95A = 0;
    }
    displayControl->requestFlags |= 2;
}

char *clearOccupiedAccountMask(void)
{
    char *p;

    p = (char *)cardState->accountIndex;
    p[8] = 0;
    return p;
}

void setTitleAccountNameAndClearSaveMask(int idx)
{
    if (idx == -1)
    {
        ((Unk800DDA48_Slot *)cardState->workingAccount)->saveMask = 0;
        strcpy(cardState->workingAccount + 8, gameDisplayState->playerName);
    }
    else if (idx < 3)
    {
        ((Unk800DDA48_Slot *)cardState->accounts[idx])->saveMask = 0;
        strcpy((char *)cardState->accounts[idx] + 8, gameDisplayState->playerName);
    }
}

void unpackTitleSaveRecord(u8 arg0)
{
    s32 i;
    McSaveRecord *src = cardState->f2FC[arg0];
    MenuRecordBlock *q = &gameDisplayState->menuRecordBlock;

    q->selectedSaveSlot = arg0;
    q->totalMissionFrames = src->frames;
    gameDisplayState->missionSlot = src->missionSlot;
    gameDisplayState->difficulty = src->difficulty;
    for (i = 0; i < 0x3C; i++) {
        q->lastFrames[i] = src->lastFrames[i];
        /* This first pass spans f7C and part of f9A. The next loop unpacks f7C. */
        q->lastRank[i] = ((u8 *)src + i)[0x7C];
        q->lastDebriefEventCount[i] = src->lastDebriefEventCount[i];
        q->missionCrashes[i] = src->fD6[i];
        gameDisplayState->stageEntryId = src->stageEntryId;
        gameDisplayState->gunId = src->gunId;
        gameDisplayState->primaryWeaponId = src->primaryWeaponId;
        gameDisplayState->alternateWeaponId = src->alternateWeaponId;
    }
    for (i = 0; i < 0x1E; i++) {
        q->lastRank[i * 2] = src->packedLastRank[i] & 0xF;
        q->lastRank[i * 2 + 1] = src->packedLastRank[i] >> 4;
    }
}

void allocateCardBuffers(void)
{
    s32 i;
    McSaveRecord *p;

    cardState = allocResidentBytes(sizeof(Unk800DDA48));
    cardState->accountIndex = allocResidentBytes(sizeof(McAccountIndex));
    for (i = 0; i < 4; i++) {
        if (i < 3) {
            cardState->accounts[i] = allocResidentBytes(sizeof(Unk800DDA48_Slot));
        } else {
            cardState->workingAccount = allocResidentBytes(sizeof(Unk800DDA48_Slot));
        }
    }
    for (i = 0; i < 7; i++) {
        p = allocResidentBytes(sizeof(McSaveRecord));
        if (i < 6) {
            cardState->f2FC[i] = p;
        } else {
            cardState->workingSave = p;
        }
    }
}


#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(Unk800DDA48) == 0x360, "card state extent");
_Static_assert(sizeof(McSaveRecord) == 0x180, "preview extent");
_Static_assert(sizeof(CardHeader) == 0x280, "card header extent");
_Static_assert(__builtin_offsetof(CardHeader, palette) == 0x60, "icon palette");
_Static_assert(__builtin_offsetof(CardHeader, frames) == 0x80, "icon frames");
_Static_assert(__builtin_offsetof(CardHeader, extra) == 0x200, "trailing record");
_Static_assert(sizeof(Unk800DDA48_Slot) == 0x480, "slot extent");
_Static_assert(__builtin_offsetof(Unk800DDA48_Slot, f2C4) == 0x2C4, "pilot records");
#endif

void buildCardHeader(s32 **icons, s32 *extra)
{
    s32 *tab[4];
    s32 n;
    s32 i;
    s32 j;

    cardHeader = allocResidentBytes(sizeof(CardHeader));
    strcpy((char *)cardHeader, "SC");
    cardHeader->iconMode = 0x13;
    cardHeader->blocks = 2;
    strcpy(cardHeader->title, "\203G\201[\203X\203R\203\223\203o\203b\203g\202R\201@\203G\203\214\203N\203g\203\215\203X\203t\203B\203A");
    for (j = 2; j >= 0; j--) {
        cardHeader->f44[j] = 0;
    }
    cardHeader->f50 = 1;
    strcpy(cardHeader->marker, "CRD0");
    cardHeader->marker[4] = 0;
    cardHeader->f57 = 0;
    cardHeader->f58 = 0;
    cardHeader->f5C = 0;
    n = resolveCardIconFrames(icons, tab);
    cardHeader->iconMode = n + 0x10;
    /* Copy the shared palette, then one 128-byte image per icon frame. */
    for (j = 0; j < 8; j++) {
        *(s32 *)((u8 *)cardHeader + (j * 4 + 0x60)) = tab[0][j + 5];
    }
    for (i = 0; i < n; i++) {
        for (j = 0; j < 0x20; j++) {
            *(s32 *)((u8 *)cardHeader + i * 0x80 + (j * 4 + 0x80)) = tab[i][j + 0x10];
        }
    }
    for (i = 0; i < 0x20; i++) {
        cardHeader->extra[i] = extra[i];
    }
}

void initializeCardIndex(void)
{
    s32 i;

    cardState->accountIndex->fields.tag = 0x990426;
    cardState->accountIndex->fields.occupied = 0;
    cardState->accountIndex->fields.unk09 = 0;
    for (i = 0; i < 0x70; i++) {
        cardState->accountIndex->fields.unk10[i] = 0;
    }
    cardState->accountIndex->fields.writeCount = 0;
}


void resetCardIndex(void)
{
    initializeCardIndex();
}

extern const char accountInitialName[5] __attribute__((aligned(4)));

INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", accountInitialName);

void initializeCardSlots(void)
{
    Unk800DDA48_Slot *p;
    s32 k;
    s32 i;
    s32 j;

    /* Three accounts and the working copy. */
    for (k = 0; k < 4; k++) {
        if (k < 3) {
            p = (Unk800DDA48_Slot *)cardState->accounts[k];
        } else {
            p = (Unk800DDA48_Slot *)cardState->workingAccount;
        }
        memcpy(p->playerName, accountInitialName, sizeof(accountInitialName));
        p->fileCursor = 0;
        p->saveMask = 0;
        /* Four overlapping 60-byte clears also reach the packed fields at 0x27A. */
        for (i = 0; i < 0x3C; i++) {
            p->f18A[i] = 0;
            p->f112[i] = 0;
            p->f9A[i] = 0;
            p->f22[i] = 0;
            ((u8 *)p + i)[0x202] = 0;
            ((u8 *)p + i)[0x220] = 0;
            ((u8 *)p + i)[0x23E] = 0;
            ((u8 *)p + i)[0x25C] = 0;
        }
        p->f2C0 = 0;
        p->f2C2 = 0;
        for (i = 0; i < 6; i++) {
            Unk800DDA48_Slot2C4 *dst = &p->f2C4[i];

            for (j = 0; j < 20; j++) {
                dst->savedButtons[j] = CTX->profiles[i].buttons[j + 11];
            }
            dst->options = CTX->profiles[i].options;
            dst->flags = CTX->profiles[i].flags;
        }
        p->f45C = 0;
        p->f45D = 0xCC;
        p->f45E = 0xCC;
        p->f462 = 0;
        p->f460 = 0;
        p->saveMask = 0;
        if (gameDisplayState->input.flags & 4) {
            p->f464 = 0;
        } else {
            p->f464 = 1;
        }
        p->f468 = 0;
        if (gameDisplayState->f39C & 1) {
            p->f468 = 1;
        }
        if (gameDisplayState->input.flags & 1) {
            p->f468 |= 2;
        }
        if (gameDisplayState->input.flags & 2) {
            p->f468 |= 4;
        }
        if (gameDisplayState->f95A == 1) {
            p->f468 |= 8;
        }
        {
            unsigned long cursor;

            i = 0x10;
            cursor = (unsigned long)p + i;
            for (; i >= 0; i--) {
                *(u8 *)(cursor + 0x46C) = 0;
                cursor--;
            }
        }
    }
}

void resetCardSlots(void)
{
    initializeCardSlots();
}

void cardResetNoOp(void) {
}

void resetCardState(void)
{
    Unk800DDA48 *p;
    s16 i;

    cardState->retryCount = 0;
    cardState->retryCountInitialized = 0;
    cardState->f35C = 0;
    initializeCardIndex();
    initializeCardSlots();
    cardResetNoOp();
    resetCardPorts();
    cardState->f320 = 0;
    cardState->f4C = 0;
    cardState->f4E = 0;
    cardState->readSlot = 0;
    cardState->f52 = 0;
    cardState->transferPending = 0;
    cardState->f334 = 0;
    strcpy(cardState->f338, "empty account");
    strcpy(cardState->saveFilePaths[0], "bu00:BISLPSP02020AC3ES");
    strcpy(cardState->saveFilePaths[1], "bu10:BISLPSP02020AC3ES");
    p = cardState;
    for (i = 0; i < 2; i++) {
        p->f2C[i] = 2;
        p->f30[i] = 2;
    }
}


void openTitleCardEvents(void)
{
    EnterCriticalSection();
    cardState->events[0] = OpenEvent(0xF4000001, 4, 0x2000, 0);
    cardState->events[1] = OpenEvent(0xF4000001, 0x8000, 0x2000, 0);
    cardState->events[2] = OpenEvent(0xF4000001, 0x100, 0x2000, 0);
    cardState->events[3] = OpenEvent(0xF4000001, 0x2000, 0x2000, 0);
    cardState->events[4] = OpenEvent(0xF0000011, 4, 0x2000, 0);
    cardState->events[5] = OpenEvent(0xF0000011, 0x8000, 0x2000, 0);
    cardState->events[6] = OpenEvent(0xF0000011, 0x100, 0x2000, 0);
    EnableEvent(cardState->events[0]);
    EnableEvent(cardState->events[1]);
    EnableEvent(cardState->events[2]);
    EnableEvent(cardState->events[3]);
    EnableEvent(cardState->events[4]);
    EnableEvent(cardState->events[5]);
    EnableEvent(cardState->events[6]);
    ExitCriticalSection();
}

void disableCardPolling(void)
{
    cardState->pollingEnabled = 0;
}

void initializeCardState(void)
{
    allocateCardBuffers();
    openTitleCardEvents();
    resetCardState();
}

void closeMenuCardEvents(void) {
    Unk800DDA48 *v;

    EnterCriticalSection();
    v = cardState;
    CloseEvent(v->events[0]);
    v = cardState;
    CloseEvent(v->events[1]);
    v = cardState;
    CloseEvent(v->events[2]);
    v = cardState;
    CloseEvent(v->events[3]);
    v = cardState;
    CloseEvent(v->events[4]);
    v = cardState;
    CloseEvent(v->events[5]);
    v = cardState;
    CloseEvent(v->events[6]);
    ExitCriticalSection();
}

void func_800D5968(void) {
}

char *getAccountDisplayName(s32 arg0)
{
    if (arg0 == 0) {
        return cardState->workingAccount + 8;
    }
    if (arg0 >= 4) {
        return "";
    }
    return cardState->accounts[arg0 - 1] + 8;
}

extern const char veryHardLabel[], hardLabel[], normalLabel[];
extern const char easyLabel[];

INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", veryHardLabel);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", hardLabel);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", normalLabel);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", easyLabel);

int isTitleAccountSaveSlotOccupied(int idx, int shift)
{
    if (idx == -1) {
        return (((Unk800DDA48_Slot *)cardState->workingAccount)->saveMask >> shift) & 1;
    }
    return (((Unk800DDA48_Slot *)cardState->accounts[idx])->saveMask >> shift) & 1;
}

int func_800D5A20(void)
{
    return cardState->f4E;
}


int getAccountSlotBit(int a0)
{
    u8 *p;

    if ((unsigned)a0 >= 3)
        return -1;
    p = (u8 *)cardState->accountIndex;
    return (p[8] >> a0) & 1;
}

char *saveDifficultyName(unsigned char idx)
{
    return (char *)saveDifficultyNames[cardState->f2FC[idx]->difficulty];
}

int workingTitleSaveDifficulty(void)
{
    return cardState->workingSave->difficulty;
}

/* PERFRAME(timer): frames is a count of steps, 30 to the second, written as
   hours, minutes and seconds and held below 1000 hours. */
char *formatSaveTime(u8 arg0)
{
    s32 t = cardState->f2FC[arg0]->frames;
    s32 i;

    if (t > 30 * 60 * 60 * 1000 - 1) {
        t = 30 * 60 * 60 * 1000 - 1;
    }
    if (t < 0) {
        t = 0;
    }
    sprintf(saveClock, "%3d:%2d:%2d", t / (30 * 60 * 60), t / (30 * 60) % 60, t / 30 % 60);
    for (i = 0; i < 12; i++) {
        if (saveClock[i] == ' ') {
            saveClock[i] = '0';
        }
    }
    return saveClock;
}

char *saveMissionName(unsigned char arg)
{
    return (char *)saveMissionNames[cardState->f2FC[arg]->missionSlot];
}

extern u8 missionUnits[];
extern const char *saveUnitNames[];

char *saveUnitName(u8 a0)
{
    int i = cardState->f2FC[a0]->missionSlot;
    return (char *)saveUnitNames[missionUnits[i]];
}

char *emptyTitleMenuText(void)
{
    return "";
}

int occupiedAccountMask(void)
{
    return cardState->accountIndex->fields.occupied;
}

int workingTitleAccountSaveMask(void) {
    return ((Unk800DDA48_Slot *)cardState->workingAccount)->saveMask;
}

char *saveControlName(int arg0)
{
    return (char *)saveControlNames[(u8)cardState->accounts[arg0][0x464]];
}


int workingTitleAccountAudioFlagsAddress(void)
{
    return (int)cardState->workingAccount + 0x45C;
}

int workingTitleAccountVoiceVolumeAddress(void)
{
    return ((int *)cardState)[0x2F8 / 4] + 0x45D;
}

int workingTitleAccountCdVolumeAddress(void)
{
    return (int)cardState->workingAccount + 0x45E;
}


char *workingTitleAccountScreenXAddress(void)
{
    return cardState->workingAccount + 0x460;
}

void setWorkingTitleSaveDifficulty(char arg0)
{
    cardState->workingSave->difficulty = (u8)arg0;
}

void setWorkingTitleAccountAudioFlags(char arg0)
{
    cardState->workingAccount[0x45C] = arg0;
}


void setWorkingTitleAccountVoiceVolume(char value)
{
    cardState->workingAccount[0x45D] = value;
}

void setWorkingTitleAccountCdVolume(int arg)
{
    *(char *)((*(int *)((char *)cardState + 0x2F8)) + 0x45E) = (char)arg;
}

s32 findCurrentPlayerTitleAccount(void)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        if (((cardState->accountIndex->fields.occupied >> i) & 1) != 0
            && strcmp(cardState->accounts[i] + 8, gameDisplayState->playerName) == 0
            && ((Unk800DDA48_Slot *)cardState->accounts[i])->saveId == gameDisplayState->menuRecordBlock.saveId) {
            return i;
        }
    }
    return -1;
}


int stepTitleCardFormat(int a0) {
    int s;
    if (requestCardPollingStop() == 0) return 0;
    s = func_800AD808(a0 << 4);
    resetCardPorts();
    if (s == 1) return 1;
    return -1;
}

s32 stepTitleSaveFileCreation(s32 arg0)
{
    s32 fd;

    if (requestCardPollingStop() == 0) {
        return 0;
    }
    fd = open(cardState->saveFilePaths[arg0], 0x20200);
    cardState->fileDescriptor = fd;
    if (fd == -1) {
        close(-1);
        resetCardPorts();
        return -1;
    }
    close(fd);
    resetCardPorts();
    return 1;
}

/* Group 4 uses the same page and step fields as group 3. */
short newFileDifficulty = 0;
Ovl1Handler loadCardScanSteps[] = {beginLoadCardScanWait, waitForLoadCardStatuses};
Ovl1Handler loadCardPresenceSteps[] = {checkForLoadCards, updateNoLoadCardPrompt};
Ovl1Handler loadPortSelectionSteps[] = {beginLoadPortSelection, selectLoadCardPort};
Ovl1Handler loadCardErrorSteps[] = {checkLoadCardError, updateLoadCardErrorPrompt};
Ovl1Handler loadCardFormatSteps[] = {checkLoadCardFormat, updateUnformattedCardPrompt};
Ovl1Handler missingSaveFileSteps[] = {checkForMissingSaveFile, updateMissingSaveFilePrompt};
Ovl1Handler accountListReadSteps[] = {beginAccountListRead, updateAccountListIndexRead, updateAccountListRead, updateAccountListReadError};
Ovl1Handler accountSelectionSteps[] = {beginAccountSelection, updateAccountSelection};
Ovl1Handler selectedAccountLoadSteps[] = {beginSelectedAccountLoad, applySelectedAccount, updateSelectedAccountSaveReads, waitForSaveReadErrorExit};
Ovl1Handler fileSelectionSteps[] = {initFileSelection, updateFileSelection};
Ovl1Handler newFileDifficultySteps[] = {initNewFileDifficulty, updateNewFileDifficulty};
Ovl1Handler fileDiscCheckSteps[] = {initFileDiscCheck, checkFileStageDisc, waitForFileDiscLidOpen, retryFileDiscCheck};
Ovl1Handler *secondaryMenuPages[12] = {
    loadCardScanSteps, loadCardPresenceSteps, loadPortSelectionSteps, loadCardErrorSteps,
    loadCardFormatSteps, missingSaveFileSteps, accountListReadSteps, accountSelectionSteps,
    selectedAccountLoadSteps, fileSelectionSteps, newFileDifficultySteps, fileDiscCheckSteps,
};
Ovl1Handler secondaryMenuSteps[] = {initSecondaryMenu, dispatchSecondaryMenuPage};

const char *saveMissionNames[] = {
    missionLabel0, missionLabel1, missionLabel2, missionLabel3,
    missionLabel4, missionLabel5, missionLabel6, missionLabel7,
    missionLabel8, missionLabel9, missionLabel10, missionLabel11,
    missionLabel12, missionLabel13, missionLabel14, missionLabel15,
    missionLabel16, missionLabel17, missionLabel18, missionLabel19,
    missionLabel20, missionLabel21, missionLabel22, missionLabel23,
    missionLabel24, missionLabel25, missionLabel26, missionLabel27,
    missionLabel28, missionLabel29, missionLabel30, missionLabel31,
    missionLabel32, missionLabel33, missionLabel34, missionLabel35,
    missionLabel36, missionLabel37, missionLabel38, missionLabel39,
    missionLabel40, missionLabel41, missionLabel42, missionLabel43,
    missionLabel44, missionLabel45, missionLabel46, missionLabel47,
    missionLabel48, missionLabel19, missionLabel50, missionLabel51,
    missionLabel52, missionLabel53, missionLabel54, missionLabel55,
    missionLabel56, missionLabel57, missionLabel58, missionLabel59,
    missionLabel19,
};

const char *saveUnitNames[] = {
    unitLabel0, unitLabel1, unitLabel2, unitLabel3, unitLabel4, unitLabel5,
};

u8 missionUnits[] = {
    1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 5, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 3, 3, 3, 3, 3, 2, 2, 2, 2, 2, 3, 3, 3,
    3, 5, 2, 2, 2, 2, 1, 2, 2, 3, 3, 5, 5,
};

const char *saveDifficultyNames[] = {easyLabel, normalLabel, hardLabel, veryHardLabel};
const char *saveControlNames[] = {easyLabel, normalLabel};
