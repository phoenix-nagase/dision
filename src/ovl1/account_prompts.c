#include "ovl1/account_setup.h"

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
        v = *(unsigned short *)&p->pageStep;
        *(unsigned short *)&p->pageStep = v + 1;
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
        t = *(u16 *)&(*pp)->pageStep;
        *(u16 *)&(*pp)->pageStep = t + 1;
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
        *(u16 *)&titleMenuState->pageStep = *(u16 *)&titleMenuState->pageStep + 1;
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

    r = getCardPortStatus(((TitleCardPromptView *)titleMenuState)->cardPort);
    if (r == 2 || r == 6) {
        ((TitleCardPromptView *)titleMenuState)->page = 9;
        ((TitleCardPromptView *)titleMenuState)->pageStep = 0;
    } else if (r != 0) {
        w = ((TitleInputView *)gameDisplayState)->pressed;
        if (w & 0x40) {
            setMenuScriptCondition(1, 0x20);
            ((TitleCardPromptView *)titleMenuState)->pageStep = ((TitleCardPromptView *)titleMenuState)->pageStep + 1;
            playGameSample(0x59);
            pushMenuHistoryCode(0x1C);
        } else if (w & 0x20) {
            ((TitleCardPromptView *)titleMenuState)->page = 7;
            ((TitleCardPromptView *)titleMenuState)->pageStep = 0;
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
        v = ((TitlePageStepView *)p)->pageStep + 1;
        ((TitlePageStepView *)p)->pageStep = v;
        setMenuScriptCondition(1, 0x22);
        pushMenuHistoryCode(0x1E);
        setMenuPageMask(0x20016);
    } else {
        p = (char *)titleMenuState;
        ((TitlePageStepView *)p)->pageStep = ((TitlePageStepView *)p)->pageStep + 2;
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
        if (((TitleSaveView *)gameDisplayState)->pressed & 0x10) {
            titleMenuState->page = 0x13;
            titleMenuState->pageStep = 0;
            resetMenuRecords();
            ((TitleSaveView *)gameDisplayState)->menuEntryMode = two;
            ((TitleSaveView *)gameDisplayState)->saveId = getSaveIdFromVSync();
            copyWorkingAccountNameToPlayer();
            playGameSample(0x59);
        } else if (((TitleSaveView *)gameDisplayState)->pressed & 0x20) {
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
        ((TitlePageStepView *)p)->pageStep = ((TitlePageStepView *)p)->pageStep + 2;
        setMenuScriptCondition(1, 0x28);
        setMenuPageMask(0x20016);
        pushMenuHistoryCode(0x23);
        setAccountListMode(0);
    }
    if (r == 1) {
        copyWorkingAccountNameToPlayer();
        packWorkingAccount();
        p = (char *)titleMenuState;
        ((TitlePageStepView *)p)->pageStep = ((TitlePageStepView *)p)->pageStep + 1;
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
    n = *(unsigned short *)&p->pageStep;
    p->discPromptOffset = 0;
    *(unsigned short *)&p->pageStep = n + 1;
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
        ((TitleDiscPromptView *)titleMenuState)->group = 6;
        ((TitleDiscPromptView *)titleMenuState)->groupStep = 0;
    } else if (s == 4 || s == -1 || s == 2) {
        setMenuScriptCondition(1, ((TitleDiscPromptView *)titleMenuState)->discPromptOffset + 0x46);
        beginCdStop();
        ((TitleDiscPromptView *)titleMenuState)->pageStep = ((TitleDiscPromptView *)titleMenuState)->pageStep + 1;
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
