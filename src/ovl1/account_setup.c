#include "ovl1/account_setup.h"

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

    ((TitlePageStepView *)p)->pageStep = ((TitlePageStepView *)p)->pageStep + 1;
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
                state->inputPanelEnabled = 1;
                state->input.flags |= 1;
                state->input.flags &= ~4;
            }
            gameDisplayState->radarMapDisabled = 0;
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
    h = *(u16 *)&p->pageStep;
    p->stepTimer = 0;
    *(u16 *)&p->pageStep = h + 1;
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

    ((TitlePageStepView *)v)->pageStep = ((TitlePageStepView *)v)->pageStep + 1;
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
    TitlePageStepView *v1;

    v1 = (TitlePageStepView *)titleMenuState;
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
