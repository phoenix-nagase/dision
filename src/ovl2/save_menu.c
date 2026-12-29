#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "ovl2/panel.h"

extern unsigned char *saveMenuState;
#define SAVE_MENU ((SaveMenuState *)saveMenuState)

int selectSaveMenuReturnPage(int a)
{
    switch (a) {
    case 0:
        return 0x12;
    case 1:
        return 0x11;
    case 2:
        OVL2_CX->reopenFlags &= ~1;
        OVL2_GS->sceneResult = 0x60000004;
        saveMenuState[2] = 1;
        return 0;
    case 3:
        OVL2_CX->menuEntryMode = a;
        OVL2_CX->menuModeFlags |= 0x10;
        saveMenuState[2] = 1;
        return 0x12;
    }
    return 0;
}

extern const char emptyCardLabel[];
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/save_menu", emptyCardLabel);

void drawAccountSlotNames(int a, int b)
{
    int mask;
    int one;

    mask = menuOccupiedAccountMask();
    one = 1;
    if (a == one) {
        mask &= ~(one << saveMenuState[5]);
    }
    selectOverlayFont(4);
    setOverlayTextBlend(2);
    configureOverlayTextTween(1, 10, 20);
    setOverlayTextTweenTime(getMenuRampValue(15));
    if (b == 0) {
        setOverlayTextPosition(0x51, 0xD6);
    } else if (b == one) {
        setOverlayTextPosition(0x38, 0xD6);
    }
    if (mask & 1) {
        setOverlayTextColor(0x80, 0x80, 0x80);
        printOverlayQuadText(saveSlotName(1));
    } else {
        setOverlayTextColor(0x40, 0x40, 0x40);
        printOverlayQuadText(emptyCardLabel);
    }
    if (b == 0) {
        setOverlayTextPosition(0x51, 0x10B);
    } else if (b == 1) {
        setOverlayTextPosition(0x38, 0x10B);
    }
    if ((mask >> 1) & 1) {
        setOverlayTextColor(0x80, 0x80, 0x80);
        printOverlayQuadText(saveSlotName(2));
    } else {
        setOverlayTextColor(0x40, 0x40, 0x40);
        printOverlayQuadText(emptyCardLabel);
    }
    if (b == 0) {
        setOverlayTextPosition(0x51, 0x140);
    } else if (b == 1) {
        setOverlayTextPosition(0x38, 0x140);
    }
    if ((mask >> 2) & 1) {
        setOverlayTextColor(0x80, 0x80, 0x80);
        printOverlayQuadText(saveSlotName(3));
    } else {
        setOverlayTextColor(0x40, 0x40, 0x40);
        printOverlayQuadText(emptyCardLabel);
    }
}

extern const char cardSlotNoDataLabel[];
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/save_menu", cardSlotNoDataLabel);
extern const char cardSlotLevelLabel[];
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/save_menu", cardSlotLevelLabel);
extern const char cardSlotTimeLabel[];
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/save_menu", cardSlotTimeLabel);
extern const char cardSlotUnitLabel[];
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/save_menu", cardSlotUnitLabel);
extern const char cardSlotControlLabel[];
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/save_menu", cardSlotControlLabel);


void drawSaveSlotDetails(u8 a, u8 b, int c)
{
    int mask;
    int one;

    mask = workingAccountSaveMask();
    selectOverlayFont(4);
    setOverlayTextBlend(2);
    configureOverlayTextTween(1, 10, 20);
    setOverlayTextTweenTime(getMenuRampValue(15));
    setOverlayTextColor(0x80, 0x80, 0x80);
    selectOverlayFont(3);
    one = 1;
    if (c != one && (mask & (one << a))) {
        setOverlayTextPosition(0x5E, 0x126);
        printOverlayQuadText(saveMissionLabel(a));
        setOverlayTextPosition(0x5E, 0x13D);
        printOverlayQuadText(cardSlotLevelLabel);
        setOverlayTextPosition(0x8C, 0x13D);
        printOverlayQuadText(saveDifficultyLabel(a));
        setOverlayTextPosition(0x5E, 0x14E);
        printOverlayQuadText(cardSlotTimeLabel);
        setOverlayTextPosition(0x8C, 0x14E);
        printOverlayQuadText(formatMenuSaveTime(a));
        setOverlayTextPosition(0x5E, 0x160);
        printOverlayQuadText(cardSlotUnitLabel);
        setOverlayTextPosition(0x8C, 0x161);
        printOverlayQuadText(saveFactionLabel(a));
        setOverlayTextPosition(0x5E, 0x171);
        printOverlayQuadText(cardSlotControlLabel);
        setOverlayTextPosition(0x8C, 0x171);
        printOverlayQuadText(shortDifficultyLabel(b));
    } else {
        setOverlayTextPosition(0x8C, 0x14B);
        printOverlayQuadText(cardSlotNoDataLabel);
    }
}

POLY_FT4 *queueCounterRotatingMenuQuads(short x, short y, u_long *ot, int a, POLY_FT4 *prim)
{
    POLY_FT4 *q;

    q = prim;
    prim++;
    setlen(q, 9);
    setcode(q, 0x2C);
    q->tpage = 0x1F;
    q->clut = 0x298;
    q->r0 = 0x80;
    q->g0 = 0x80;
    q->b0 = 0x80;
    setUV4(q, 0x10, 0xF0, 0x17, 0xF0, 0x10, 0xFF, 0x17, 0xFF);
    q->x0 = x + (rcos(a) * -8 / 4096 + rsin(a) * -8 / 4096) / 2;
    q->y0 = y + (-rsin(a) * -8 / 4096 + rcos(a) * -8 / 4096);
    q->x1 = x + (rcos(a) * 8 / 4096 + rsin(a) * -8 / 4096) / 2;
    q->y1 = y + (-rsin(a) * 8 / 4096 + rcos(a) * -8 / 4096);
    q->x2 = x + (rcos(a) * -8 / 4096 + rsin(a) * 8 / 4096) / 2;
    q->y2 = y + (-rsin(a) * -8 / 4096 + rcos(a) * 8 / 4096);
    q->x3 = x + (rcos(a) * 8 / 4096 + rsin(a) * 8 / 4096) / 2;
    q->y3 = y + (-rsin(a) * 8 / 4096 + rcos(a) * 8 / 4096);
    addPrim(ot, q);
    q = prim;
    prim++;
    setlen(q, 9);
    setcode(q, 0x2C);
    q->tpage = 0x1F;
    q->clut = 0x298;
    q->r0 = 0x80;
    q->g0 = 0x80;
    q->b0 = 0x80;
    setUV4(q, 0, 0xE4, 0xD, 0xE4, 0, 0xFF, 0xD, 0xFF);
    q->x0 = x + (rcos(-a) * -0xF / 4096 + rsin(-a) * -0xF / 4096) / 2;
    q->y0 = y + (-rsin(-a) * -0xF / 4096 + rcos(-a) * -0xF / 4096);
    q->x1 = x + (rcos(-a) * 0xF / 4096 + rsin(-a) * -0xF / 4096) / 2;
    q->y1 = y + (-rsin(-a) * 0xF / 4096 + rcos(-a) * -0xF / 4096);
    q->x2 = x + (rcos(-a) * -0xF / 4096 + rsin(-a) * 0xF / 4096) / 2;
    q->y2 = y + (-rsin(-a) * -0xF / 4096 + rcos(-a) * 0xF / 4096);
    q->x3 = x + (rcos(-a) * 0xF / 4096 + rsin(-a) * 0xF / 4096) / 2;
    q->y3 = y + (-rsin(-a) * 0xF / 4096 + rcos(-a) * 0xF / 4096);
    addPrim(ot, q);
    return prim;
}

void beginSaveMenuPrompt(void)
{
    setActiveDrawSlotMask(1, 0xC01);
    resetDrawSlotOffset(1, 0xB);
    resetDrawSlotOffset(1, 0);
    resetDrawSlotOffset(1, 0xA);
    setMenuRamp(1, 1, 0, 0x14);
    saveMenuState[3] = 0;
    saveMenuState[8] = 1;
    ((unsigned char *)*(int *)&((char *)menuGridState)[0x5C])[8] = 0;
    ((unsigned char *)*(int *)&((char *)menuGridState)[0x5C])[0x1E] = 0;
    saveMenuState[1] = saveMenuState[1] + 1;
}

void updateSaveMenuPrompt(void)
{
    int s0, s2;

    MENU_SELECTION_BYTES[1] = 0x2B;
    s0 = getMenuRampState(1);
    if (((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0) || s0 == 0) {
        if (s0 != 0 && s0 != 3) {
            setMenuRamp(1, 3, -1, -1);
            saveMenuState[3] = 1;
            playGameSample(0x3C);
        } else {
            s2 = saveMenuState[3];
            if (s2 == 1) {
                MENU_SELECTION_BYTES[1] = 0x2F;
                setMenuRamp(1, 0, 0, 0);
                saveMenuState[0] = s2;
                saveMenuState[1] = 0;
            }
        }
    }
    if (((OVL2_CX->pressed & 0x20) && (OVL2_CX->held & 0x5F) == 0) || s0 == 0) {
        if (s0 != 0 && s0 != 3) {
            setMenuRamp(1, 3, -1, -1);
            saveMenuState[3] = 2;
            playGameSample(0x3B);
        } else {
            if (saveMenuState[3] == 2) {
                MENU_SELECTION_BYTES[1] = 0;
                setMenuRamp(1, 0, 0, 0);
                saveMenuState[0] = selectSaveMenuReturnPage(OVL2_GS->saveMenuReturnMode);
                saveMenuState[1] = 0;
            }
        }
    }
}

void beginSaveCardScanWait(void)
{
    saveMenuState[8] = 1;
    setActiveDrawSlotMask(1, 0xC01);
    if (getMenuCardPortStatus(0) == 0 || getMenuCardPortStatus(1) == 0) {
        setMenuRamp(5, 1, 0, 0x14);
        saveMenuState[1] = saveMenuState[1] + 1;
    } else {
        saveMenuState[0] = 2;
    }
}

void waitForSaveCardStatuses(void)
{
    int s = getMenuRampState(5);

    if (getMenuCardPortStatus(0) != 0 && getMenuCardPortStatus(1) != 0) {
        if (s != 0) {
            if (s != 3) {
                setMenuRamp(5, 3, -1, -1);
            }
        } else {
            setMenuRamp(5, 0, 0, 0);
            saveMenuState[0] = 2;
            saveMenuState[1] = 0;
        }
    } else {
        ((unsigned char *)*(int *)&((char *)menuGridState)[0x5C])[1] = 0x2F;
    }
}

void beginSaveNoCardPrompt(void)
{
    int a;
    int b;
    unsigned char *p;
    char *q;

    a = getMenuCardPortStatus(0);
    b = getMenuCardPortStatus(1);
    if ((a == 2 || a == 6) && (b == 2 || b == 6)) {
        p = saveMenuState;
        p[1] = p[1] + 1;
        setMenuRamp(4, 1, 0, 0x14);
        q = *(char **)((char *)menuGridState + 0x5C);
        q[1] = 0x2C;
    } else {
        *(unsigned char *)saveMenuState = 3;
    }
}

void updateSaveNoCardPrompt(void)
{
    int s, r0, r1;

    s = getMenuRampState(4);
    r0 = getMenuCardPortStatus(0);
    r1 = getMenuCardPortStatus(1);
    if (!((r0 == 2 || r0 == 6) && (r1 == 2 || r1 == 6))) {
        if (s != 0 && s != 3) {
            setMenuRamp(4, 3, -1, -1);
            saveMenuState[3] = 3;
        } else {
            if (saveMenuState[3] == 3) {
                saveMenuState[0] = 1;
                saveMenuState[1] = 0;
                return;
            }
        }
    }
    if (((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0) || s == 0) {
        if (s != 0 && s != 3) {
            setMenuRamp(4, 3, -1, -1);
            saveMenuState[3] = 1;
        } else {
            if (saveMenuState[3] == 1) {
                setMenuRamp(4, 0, 0, 0);
                saveMenuState[0] = selectSaveMenuReturnPage(OVL2_GS->saveMenuReturnMode);
                saveMenuState[1] = 0;
                return;
            }
        }
    }
    if (((OVL2_CX->pressed & 0x20) && (OVL2_CX->held & 0x5F) == 0) || s == 0) {
        if (s != 0 && s != 3) {
            setMenuRamp(4, 3, -1, -1);
            saveMenuState[3] = 2;
        } else {
            if (saveMenuState[3] == 2) {
                setMenuRamp(4, 0, 0, 0);
                saveMenuState[0] = 0;
                saveMenuState[1] = 0;
            }
        }
    }
}

void beginSavePortSelection(void)
{
    int a;
    int b;
    unsigned char *p;

    saveMenuState[8] = 0;
    saveMenuState[9] = 0;
    a = getMenuCardPortStatus(0);
    b = getMenuCardPortStatus(1);
    if ((a == 2 || a == 6) && (b == 2 || b == 6)) {
        setActiveDrawSlotMask(1, 0xC01);
        resetDrawSlotOffset(1, 0);
        saveMenuState[0] = 1;
        saveMenuState[1] = 0;
        saveMenuState[8] = 1;
    } else {
        setActiveDrawSlotMask(1, 0xC04);
        resetDrawSlotOffset(1, 2);
        setMenuRamp(1, 1, 0, 0x14);
        p = saveMenuState;
        p[1] = p[1] + 1;
        MENU_SELECTION_BYTES[1] = 0x2E;
    }
    if (a != 5) {
        if (b == 5) {
            saveMenuState[4] = 1;
        }
    }
    MENU_SELECTION_BYTES[0x1E] = 0;
}

/* PROTO: the page dispatcher ignores the result register, live across the final input check. */
int updateMenuPage3(void)
{
    int state = getMenuRampState(1);
    int old = SAVE_MENU->port;
    int first = getMenuCardPortStatus(0);
    int second = getMenuCardPortStatus(1);

    if (OVL2_CX->pressedOrRepeat & 3)
        SAVE_MENU->port ^= 1;
    if (first == 2 || first == 6)
        SAVE_MENU->port = 1;
    if (second == 2 || second == 6)
        SAVE_MENU->port = 0;
    if ((first == 2 || first == 6) && (second == 2 || second == 6)) {
        setMenuRamp(1, 0, 0, 0);
        setActiveDrawSlotMask(1, 0xC01);
        resetDrawSlotOffset(1, 0);
        SAVE_MENU->page = 1;
        SAVE_MENU->step = 0;
        goto done; /* FAKE(goto): all page changes share the exit without setting a return value. */
    }
    if (first != 2 && first != 6) {
        if (SAVE_MENU->port == 0)
            MENU_SELECTION_BYTES[2] = 0;
        else
            MENU_SELECTION_BYTES[2] = 1;
    } else {
        MENU_SELECTION_BYTES[2] = 2;
    }
    if (second != 2 && second != 6) {
        if (SAVE_MENU->port == 1)
            MENU_SELECTION_BYTES[3] = 0;
        else
            MENU_SELECTION_BYTES[3] = 1;
    } else {
        MENU_SELECTION_BYTES[3] = 2;
    }
    if (((OVL2_CX->pressed & 0x10) && !(OVL2_CX->held & 0x2F)) || state == 0) {
        if (state != 0 && state != 3) {
            setMenuRamp(1, 3, -1, -1);
            SAVE_MENU->pendingChoice = 1;
            playGameSample(0x3C);
        } else if (SAVE_MENU->pendingChoice == 1) {
            setMenuRamp(1, 0, 0, 0);
            SAVE_MENU->page = 5;
            SAVE_MENU->step = 0;
            goto done;
        }
    }
    if (((OVL2_CX->pressed & 0x20) && !(OVL2_CX->held & 0x5F)) || state == 0) {
        if (state != 0 && state != 3) {
            setMenuRamp(1, 3, -1, -1);
            SAVE_MENU->pendingChoice = 2;
            playGameSample(0x3B);
        } else if (SAVE_MENU->pendingChoice == 2) {
            setMenuRamp(1, 0, 0, 0);
            SAVE_MENU->page = 0;
            SAVE_MENU->step = 0;
            goto done;
        }
    }
    if ((OVL2_CX->pressedOrRepeat & 3) && old != SAVE_MENU->port)
        playGameSample(0x3D);
done:
    ;
}

void checkSelectedCardAvailability(void)
{
    int r;
    unsigned char *p;

    r = getMenuCardPortStatus(saveMenuState[4]);

    if (r == 2 || r == 6)
    {
        p = saveMenuState;
        p[1] = p[1] + 1;
        setMenuRamp(4, 1, 0, 0x14);
        setActiveDrawSlotMask(1, 0xC01);
        resetDrawSlotOffset(1, 0);
        p = (unsigned char *)menuGridState[0x5C / 4];
        p[1] = 0x2C;
    }
    else
    {
        saveMenuState[0] = 6;
    }

    resetMenuAccountIndex();
    resetMenuAccountRecords();
}

void updateSelectedCardUnavailablePrompt(void)
{
    int s, r0, r1;

    s = getMenuRampState(4);
    r0 = getMenuCardPortStatus(0);
    r1 = getMenuCardPortStatus(1);
    if (r0 == 0 || r1 == 0) {
        if (s != 0 && s != 3) {
            setMenuRamp(4, 3, -1, -1);
            saveMenuState[3] = 3;
        } else {
            if (saveMenuState[3] == 3) {
                saveMenuState[0] = 5;
                saveMenuState[1] = 0;
                return;
            }
        }
    }
    if (((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0) || s == 0) {
        if (s != 0 && s != 3) {
            setMenuRamp(4, 3, -1, -1);
            saveMenuState[3] = 1;
        } else {
            if (saveMenuState[3] == 1) {
                setMenuRamp(4, 0, 0, 0);
                saveMenuState[0] = selectSaveMenuReturnPage(OVL2_GS->saveMenuReturnMode);
                saveMenuState[1] = 0;
            }
        }
    }
    if (((OVL2_CX->pressed & 0x20) && (OVL2_CX->held & 0x5F) == 0) || s == 0) {
        if (s != 0 && s != 3) {
            setMenuRamp(4, 3, -1, -1);
            saveMenuState[3] = 2;
        } else {
            if (saveMenuState[3] == 2) {
                setMenuRamp(4, 0, 0, 0);
                saveMenuState[0] = 3;
                saveMenuState[1] = 0;
            }
        }
    }
}

void beginSelectedCardWait(void)
{
    unsigned char *p;

    p = saveMenuState;
    p[1] = p[1] + 1;
    setMenuRamp(2, 1, 0, 20);
    MENU_SELECTION_BYTES[1] = 0x2F;
}

void waitForSelectedCardStatus(void)
{
    unsigned char **p = (unsigned char **)&saveMenuState;

    if (getMenuCardPortStatus((*p)[4])) {
        (*p)[0] = 6;
        (*p)[1] = 0;
    }
}

void checkSelectedCardError(void)
{
    if (getMenuCardPortStatus(saveMenuState[4]) == 1) {
        setActiveDrawSlotMask(1, 0xC01);
        resetDrawSlotOffset(1, 0);
        ((unsigned char *)*(int *)&((char *)menuGridState)[0x5C])[1] = 0x31;
        saveMenuState[1] = saveMenuState[1] + 1;
    } else {
        saveMenuState[0] = 7;
    }
}

int handleSelectedCardErrorInput(void)
{
    int r;
    char *p;

    r = getMenuCardPortStatus(saveMenuState[4]);
    if (r == 2 || r == 6) {
        saveMenuState[0] = 1;
        saveMenuState[1] = 0;
    } else if (r != 0) {
        p = gameDisplayState;
        if (((Ovl2Ctx *)p)->pressed & 0x10) {
            if ((((Ovl2Ctx *)p)->held & 0x2F) == 0) {
                saveMenuState[0] = selectSaveMenuReturnPage(menuGraphics[0xE0 / 4]);
                saveMenuState[1] = 0;
            }
        }
        p = gameDisplayState;
        if (((Ovl2Ctx *)p)->pressed & 0x20) {
            if ((((Ovl2Ctx *)p)->held & 0x5F) == 0) {
                saveMenuState[0] = 3;
                saveMenuState[1] = 0;
            }
        }
    }
}

void checkCardFormatRequired(void)
{
    unsigned char *p;
    int v;

    v = 8;
    if (getMenuCardPortStatus(saveMenuState[4]) == 3) {
        p = saveMenuState;
        p[1] = p[1] + 1;
        setActiveDrawSlotMask(1, 0xC02);
        resetDrawSlotOffset(1, 1);
        p = MENU_SELECTION_BYTES;
        p[1] = 0x33;
    } else {
        saveMenuState[0] = v;
    }
}

void transitionToCardFormatPrompt(void)
{
    int v;

    v = getMenuRampState(1);
    if (v != 0) {
        if (v != 3) {
            setMenuRamp(1, 3, -1, -1);
        }
    } else {
        setMenuRamp(2, 1, 0, 0x14);
        saveMenuState[1] = saveMenuState[1] + 1;
    }
}

int updateCardFormatPrompt(void)
{
    int s0, r;

    s0 = getMenuRampState(2);
    r = getMenuCardPortStatus(saveMenuState[4]);
    if (r == 2 || r == 6) {
        saveMenuState[0] = 1;
        saveMenuState[1] = 0;
        return;
    }
    if (r == 0) {
        return;
    }
    if ((OVL2_CX->pressed & 0x40) || s0 == 0) {
        if (s0 != 0 && s0 != 3) {
            setMenuRamp(2, 3, -1, -1);
            saveMenuState[3] = 1;
            playGameSample(0x3C);
            return;
        } else {
            if (saveMenuState[3] == 1) {
                setMenuRamp(2, 0, 0, 0);
                setMenuRamp(3, 1, 0, 0x14);
                saveMenuState[1]++;
                MENU_SELECTION_BYTES[1] = 0x35;
                return;
            }
        }
    }
    if (((OVL2_CX->pressed & 0x20) && (OVL2_CX->held & 0x5F) == 0) || s0 == 0) {
        if (s0 != 0 && s0 != 3) {
            setMenuRamp(2, 3, -1, -1);
            saveMenuState[3] = 2;
            playGameSample(0x3B);
        } else {
            if (saveMenuState[3] == 2) {
                setMenuRamp(2, 0, 0, 0);
                saveMenuState[0] = 3;
                saveMenuState[1] = 0;
            }
        }
    }
}

int formatSelectedCard(void)
{
    int r;

    if (getMenuRampState(3) == 2) {
        r = stepCardFormat(saveMenuState[4]);
        if (r != 0) {
            if (r == 1) {
                setMenuRamp(3, 3, -1, -1);
                saveMenuState[1] = saveMenuState[1] + 1;
                saveMenuState[9] = r;
            } else if (r == -1) {
                setMenuRamp(3, 3, -1, -1);
                saveMenuState[1] = saveMenuState[1] + 2;
                setActiveDrawSlotMask(1, 0xC01);
                ((unsigned char *)menuGridState[0x17])[1] = 0x50;
            }
        }
    }
}

int handleCardFormatSetupErrorInput(void)
{
    int r;
    char *p;

    r = getMenuCardPortStatus(saveMenuState[4]);
    MENU_SELECTION_BYTES[1] = 0x50;
    if (r == 2 || r == 6) {
        saveMenuState[0] = 1;
        saveMenuState[1] = 0;
    } else if (r != 0) {
        p = gameDisplayState;
        if (((Ovl2Ctx *)p)->pressed & 0x10) {
            if ((((Ovl2Ctx *)p)->held & 0x2F) == 0) {
                saveMenuState[0] = selectSaveMenuReturnPage(menuGraphics[0xE0 / 4]);
                saveMenuState[1] = 0;
            }
        }
        p = gameDisplayState;
        if (((Ovl2Ctx *)p)->pressed & 0x20) {
            if ((((Ovl2Ctx *)p)->held & 0x5F) == 0) {
                saveMenuState[0] = 0;
                saveMenuState[1] = 0;
            }
        }
    }
}

void checkSaveFileBeforeAccountRead(void)
{
    if (getMenuCardPortStatus(saveMenuState[4]) == 4) {
        saveMenuState[0] = 9;
        saveMenuState[1] = 0;
    } else {
        saveMenuState[1] = saveMenuState[1] + 1;
    }
}

void readMenuAccountIndex(void)
{
    int r = stepAccountIndexRead(saveMenuState[4], 0);

    if (r == -1) {
        ((unsigned char *)*(int *)&((char *)menuGridState)[0x5C])[1] = 0x50;
        saveMenuState[1] = 6;
    }
    if (r == 2) {
        ((unsigned char *)*(int *)&((char *)menuGridState)[0x5C])[1] = 0x51;
        saveMenuState[1] = 6;
    }
    if (r == 1) {
        saveMenuState[1] = saveMenuState[1] + 1;
    }
}

void readOccupiedMenuAccounts(void)
{
    int r = stepAccountReads(saveMenuState[4], 1);

    if (r == -1) {
        ((unsigned char *)*(int *)&((char *)menuGridState)[0x5C])[1] = 0x50;
        saveMenuState[1] = 6;
    }
    if (r == 2) {
        ((unsigned char *)*(int *)&((char *)menuGridState)[0x5C])[1] = 0x51;
        saveMenuState[1] = 6;
    }
    if (r == 1) {
        saveMenuState[1] = saveMenuState[1] + 1;
    }
}

void selectMatchingMenuAccount(void)
{
    int a = findCurrentPlayerAccount();

    if (a == -1) {
        saveMenuState[0] = 9;
        saveMenuState[1] = 0;
    } else {
        saveMenuState[5] = a;
        saveMenuState[1] = saveMenuState[1] + 1;
    }
}

void prepareMatchingMenuAccount(void)
{
    unsigned char *p;

    copyAccountToWorkingAccount(saveMenuState[5]);
    saveMenuState[0xA] = 0;
    if ((unsigned)(menuGraphics[0x38] - 2) < 3) {
        packAccountRecord();
        saveMenuState[0] = 0xC;
        saveMenuState[1] = 6;
        p = (unsigned char *)menuGridState[0x17];
        p[1] = 0x3B;
    } else {
        p = saveMenuState;
        p[1] = p[1] + 1;
    }
}

void readMenuAccountSaveSlots(void)
{
    int r = stepSaveRecordReads(saveMenuState[4], saveMenuState[5], 1);

    if (r == -1) {
        saveMenuState[1] = 6;
        ((unsigned char *)*(int *)&((char *)menuGridState)[0x5C])[1] = 0x50;
    }
    if (r == 2) {
        saveMenuState[1] = 6;
        ((unsigned char *)*(int *)&((char *)menuGridState)[0x5C])[1] = 0x51;
    }
    if (r == 1) {
        saveMenuState[0] = 0xD;
        saveMenuState[1] = 0;
        setMenuRamp(2, 0, 0, 0);
    }
}

int handleSaveReadErrorInput(void)
{
    setActiveDrawSlotMask(1, 0xC01);
    if ((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0) {
        saveMenuState[0] = selectSaveMenuReturnPage(OVL2_GS->saveMenuReturnMode);
        saveMenuState[1] = 0;
        playGameSample(0x3C);
    }
    if ((OVL2_CX->pressed & 0x20) && (OVL2_CX->held & 0x5F) == 0) {
        saveMenuState[0] = 0;
        playGameSample(0x3B);
    }
}

void showNewAccountPrompt(void)
{
    setActiveDrawSlotMask(1, 0xC02);
    resetDrawSlotOffset(1, 1);
    setMenuRamp(2, 0, 0, 0);
    setMenuRamp(3, 1, 0, 0x14);
    ((unsigned char *)*(int *)&((char *)menuGridState)[0x5C])[1] = 0x37;
    saveMenuState[9] = 1;
    saveMenuState[3] = 0;
    saveMenuState[1] = saveMenuState[1] + 1;
}

int updateNewAccountPrompt(void)
{
    int r, s;

    r = getMenuCardPortStatus(saveMenuState[4]);
    s = getMenuRampState(3);
    if (r == 2 || r == 6) {
        saveMenuState[0] = 1;
        saveMenuState[1] = 0;
        return 0;
    }
    if (r == 0) {
        return 0;
    }
    if ((OVL2_CX->pressed & 0x40) || s == 0) {
        if (s != 0 && s != 3) {
            setMenuRamp(3, 3, -1, -1);
            saveMenuState[3] = 1;
            playGameSample(0x3C);
        } else {
            if (saveMenuState[3] == 1) {
                setMenuRamp(3, 0, 0, 0);
                saveMenuState[0] = 0xA;
                saveMenuState[1] = 0;
                MENU_SELECTION_BYTES[1] = 0x2F;
            }
        }
    }
    if (((OVL2_CX->pressed & 0x20) && (OVL2_CX->held & 0x5F) == 0) || s == 0) {
        if (s != 0 && s != 3) {
            setMenuRamp(3, 3, -1, -1);
            saveMenuState[3] = 2;
            playGameSample(0x3B);
            return 0;
        } else {
            if (saveMenuState[3] == 2) {
                setMenuRamp(3, 0, 0, 0);
                saveMenuState[0] = 3;
                saveMenuState[1] = 0;
            }
        }
    }
    return 0;
}

void checkSaveFileBeforeAccountSelection(void)
{
    int r = getMenuCardPortStatus(saveMenuState[4]);

    if (r == 5) {
        saveMenuState[0] = 0xB;
        saveMenuState[1] = 0;
    } else if (r == 2 || r == 6) {
        saveMenuState[0] = 1;
        saveMenuState[1] = 0;
    } else if (r != 0) {
        saveMenuState[1] = saveMenuState[1] + 1;
    }
}

int checkSaveFileSpace(void)
{
    int r = scanMenuCardDirectory(saveMenuState[4]);

    if (r != -1) {
        if (r < 2) {
            saveMenuState[1] = saveMenuState[1] + 1;
            ((unsigned char *)*(int *)&((char *)menuGridState)[0x5C])[1] = 0x38;
            setActiveDrawSlotMask(1, 0xC01);
            resetMenuCardPorts();
        } else {
            saveMenuState[1] = saveMenuState[1] + 2;
        }
    }
}

int handleInsufficientSpaceInput(void)
{
    int r;
    char *p;

    r = getMenuCardPortStatus(saveMenuState[4]);
    if (r == 2 || r == 6) {
        saveMenuState[0] = 1;
        saveMenuState[1] = 0;
    }
    if (r == 0)
        return 0;
    p = gameDisplayState;
    if (((Ovl2Ctx *)p)->pressed & 0x10) {
        if ((((Ovl2Ctx *)p)->held & 0x2F) == 0) {
            saveMenuState[0] = selectSaveMenuReturnPage(menuGraphics[0xE0 / 4]);
            saveMenuState[1] = 0;
        }
    }
    p = gameDisplayState;
    if (((Ovl2Ctx *)p)->pressed & 0x20) {
        if ((((Ovl2Ctx *)p)->held & 0x5F) == 0) {
            saveMenuState[0] = 1;
            saveMenuState[1] = 0;
        }
    }
    return 0;
}

void createSaveFileBeforeAccountSelection(void)
{
    int r;

    r = stepSaveFileCreation(saveMenuState[4]);
    if (r == 1)
    {
        saveMenuState[1] = saveMenuState[1] + 1;
    }
    if (r == -1)
    {
        saveMenuState[1] = saveMenuState[1] + 3;
    }
}

int writeSaveHeaderBeforeAccountSelection(void)
{
    int r;

    r = stepSaveHeaderWrite(saveMenuState[4], 0);
    if (r == -1)
        saveMenuState[1] += 2;
    if (r == 1)
    {
        saveMenuState[1]++;
        return resetMenuAccountIndex();
    }
    return 1;
}

void writeEmptyAccountIndex(void)
{
    int a0;

    a0 = stepAccountIndexWrite(saveMenuState[4], -1, 1);
    if (a0 == -1)
    {
        saveMenuState[1] = saveMenuState[1] + 1;
    }
    if (a0 == 1)
    {
        saveMenuState[0] = 0xB;
        saveMenuState[1] = 0;
    }
}

int handleSaveFileSetupErrorInput(void)
{
    int r;
    char *p;

    r = getMenuCardPortStatus(saveMenuState[4]);
    saveMenuState[9] = 0;
    MENU_SELECTION_BYTES[1] = 0x50;
    if (r == 2 || r == 6) {
        saveMenuState[0] = 1;
        saveMenuState[1] = 0;
    }
    if (r == 0)
        return 1;
    p = gameDisplayState;
    if (((Ovl2Ctx *)p)->pressed & 0x10) {
        if ((((Ovl2Ctx *)p)->held & 0x2F) == 0) {
            saveMenuState[0] = selectSaveMenuReturnPage(menuGraphics[0xE0 / 4]);
            saveMenuState[1] = 0;
            playGameSample(0x3C);
        }
    }
    p = gameDisplayState;
    if (((Ovl2Ctx *)p)->pressed & 0x20) {
        if ((((Ovl2Ctx *)p)->held & 0x5F) == 0) {
            saveMenuState[0] = 0;
            playGameSample(0x3B);
        }
    }
    return 1;
}

void showAccountSlotMenu(void)
{
    char *p;

    setActiveDrawSlotMask(1, 0xC10);
    resetDrawSlotOffset(1, 4);
    setMenuRamp(1, 1, 0, 0x3C);

    p = *(char **)(*(int *)&menuGridState + 0x5C);
    p[1] = 0x39;

    *(char *)(*(int *)&saveMenuState + 9) = 1;

    SAVE_MENU->step =
        SAVE_MENU->step + 1;
}

int updateAccountSlotMenu(void)
{
    int i, r, a;

    r = getMenuCardPortStatus(saveMenuState[4]);
    if (r == 0) {
        ((char *)menuGridState[0x17])[1] = 0x2F;
    } else {
        ((char *)menuGridState[0x17])[1] = 0x39;
    }
    saveMenuState[0xA] = 0;
    for (i = 0; i < 3; i++) {
        if (saveMenuState[5] == i) {
            if (OVL2_CX->deviceKind & 0x10) {
                *(char *)(i + menuGridState[0x17] + 2) = 3;
            } else {
                *(char *)(i + menuGridState[0x17] + 2) = 0;
            }
        } else {
            *(char *)(i + menuGridState[0x17] + 2) = 1;
        }
    }
    if (r == 2 || r == 6) {
        saveMenuState[0] = 1;
        saveMenuState[1] = 0;
    }
    drawAccountSlotNames(saveMenuState[0xA], 0);
    if (r == 0) {
        return 0;
    }
    if ((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0) {
        saveMenuState[0] = 0xC;
        saveMenuState[1] = 0;
        a = 0x3C;
    } else if ((OVL2_CX->pressed & 0x20) && (OVL2_CX->held & 0x5F) == 0) {
        saveMenuState[0] = 0;
        saveMenuState[1] = 0;
        a = 0x3B;
    } else if (OVL2_CX->pressedOrRepeat & 2) {
        if (saveMenuState[5] >= 2) {
            saveMenuState[5] = 0;
        } else {
            saveMenuState[5] += 1;
        }
        a = 0x3D;
    } else if (OVL2_CX->pressedOrRepeat & 1) {
        if (saveMenuState[5] == 0) {
            saveMenuState[5] = 2;
        } else {
            saveMenuState[5] -= 1;
        }
        a = 0x3D;
    } else {
        return 0;
    }
    playGameSample(a);
    return 0;
}

void checkAccountSlotForOverwrite(void)
{
    int i;

    if (isMenuAccountOccupied(saveMenuState[5]) != 0) {
        saveMenuState[1] += 1;
        SAVE_MENU->accountNameLayout = 1;
        for (i = 0; i < 3; i++) {
            if (saveMenuState[5] == i) {
                if (OVL2_CX->deviceKind & 0x10) {
                    *(char *)(i + menuGridState[0x17] + 2) = 3;
                } else {
                    *(char *)(i + menuGridState[0x17] + 2) = 0;
                }
            } else {
                *(char *)(i + menuGridState[0x17] + 2) = 1;
            }
        }
        setActiveDrawSlotMask(1, 0xC20);
        resetDrawSlotOffset(1, 5);
        setMenuRamp(1, 1, 0, 0x3C);
        ((char *)menuGridState[0x17])[1] = 0x3A;
    } else {
        saveMenuState[1] += 2;
        SAVE_MENU->accountNameLayout = 0;
        setAccountNameAndClearSaveMask(saveMenuState[5]);
    }
    drawAccountSlotNames(saveMenuState[0xA], SAVE_MENU->accountNameLayout);
}

int handleAccountOverwriteInput(void)
{
    int r, i;

    r = getMenuCardPortStatus(saveMenuState[4]);
    drawAccountSlotNames(saveMenuState[0xA], 1);
    for (i = 0; i < 3; i++) {
        if (saveMenuState[5] == i) {
            if (OVL2_CX->deviceKind & 0x10) {
                *(char *)(i + menuGridState[0x17] + 2) = 3;
            } else {
                *(char *)(i + menuGridState[0x17] + 2) = 0;
            }
        } else {
            *(char *)(i + menuGridState[0x17] + 2) = 1;
        }
    }
    if (r == 2 || r == 6) {
        saveMenuState[0] = 3;
        saveMenuState[1] = 0;
        SAVE_MENU->accountNameLayout = 0;
    }
    if (r == 0) {
        return 0;
    }
    if (OVL2_CX->pressed & 0x40) {
        saveMenuState[1] += 1;
        playGameSample(0x3C);
        setAccountNameAndClearSaveMask(saveMenuState[5]);
    }
    if ((OVL2_CX->pressed & 0x20) && (OVL2_CX->held & 0x5F) == 0) {
        saveMenuState[0] = 0xB;
        saveMenuState[1] = 0;
        SAVE_MENU->accountNameLayout = 0;
        playGameSample(0x3B);
    }
    return 0;
}

void checkSaveFileBeforeAccountWrite(void)
{
    int r = getMenuCardPortStatus(saveMenuState[4]);

    drawAccountSlotNames(saveMenuState[0xA], SAVE_MENU->accountNameLayout);
    if (r == 4) {
        saveMenuState[1] = saveMenuState[1] + 1;
        ((unsigned char *)*(int *)&((char *)menuGridState)[0x5C])[1] = 0x3B;
    } else {
        saveMenuState[1] = saveMenuState[1] + 3;
    }
}

int createSaveFileForAccountWrite(void)
{
    int r;

    drawAccountSlotNames(saveMenuState[0xA], SAVE_MENU->accountNameLayout);
    r = stepSaveFileCreation(saveMenuState[4]);
    if (r == 0) {
        return 1;
    }
    if (r == -1) {
        saveMenuState[1] = saveMenuState[1] + 4;
    }
    if (r == 1) {
        saveMenuState[1] = saveMenuState[1] + 1;
    }
}

int writeSaveHeaderForAccountWrite(void)
{
    int r;

    drawAccountSlotNames(saveMenuState[0xA], SAVE_MENU->accountNameLayout);
    r = stepSaveHeaderWrite(saveMenuState[4], 0);
    if (r != 0) {
        if (r == -1) {
            saveMenuState[1] = saveMenuState[1] + 3;
        }
        if (r == 1) {
            saveMenuState[1] = saveMenuState[1] + 1;
            resetMenuAccountIndex();
        }
    }
}

void writeSelectedAccountIndex(void)
{
    int r;

    drawAccountSlotNames(saveMenuState[0xA], *(short *)&saveMenuState[0x1A]);
    r = stepAccountIndexWrite(saveMenuState[4], saveMenuState[5], 0);
    if (r == -1) {
        saveMenuState[1] = saveMenuState[1] + 2;
    }
    if (r == 1) {
        packAccountRecord();
        copyPlayerNameToMenuWorkingAccount();
        setAccountNameAndClearSaveMask(saveMenuState[5]);
        setAccountNameAndClearSaveMask(-1);
        saveMenuState[1] = saveMenuState[1] + 1;
    }
}

int writeMenuAccountRecord(void)
{
    unsigned char *p;
    int r;

    if ((unsigned)menuGraphics[56] < 2u) {
        drawAccountSlotNames(saveMenuState[0xA], SAVE_MENU->accountNameLayout);
        p = saveMenuState;
    } else {
        p = saveMenuState;
    }

    r = stepAccountWrite(p[4], p[5], -1, 1);
    if (r == -1) {
        saveMenuState[1] = saveMenuState[1] + 1;
    }
    if (r == 1) {
        if ((unsigned)(menuGraphics[56] - 2) < 3u) {
            saveMenuState[0] = 0x10;
        } else {
            saveMenuState[0] = 0xD;
        }
        saveMenuState[1] = 0;
    }
}

int handleAccountWriteErrorInput(void)
{
    int r;
    int one;

    r = getMenuCardPortStatus(saveMenuState[4]);
    one = 1;
    saveMenuState[9] = one;
    setMenuRamp(1, 2, 0x14, 0x14);
    setActiveDrawSlotMask(1, 0xC80);
    resetDrawSlotOffset(1, 7);
    MENU_SELECTION_BYTES[1] = 0x3D;
    if (r == 2 || r == 6) {
        saveMenuState[0] = one;
        saveMenuState[1] = 0;
    }
    if (r == 0)
        return 1;
    if (OVL2_CX->pressed != 0) {
        setMenuRamp(1, 0, 0, saveMenuState[9] = 0);
        saveMenuState[0] = 0;
        saveMenuState[1] = 0;
        playGameSample(0x3B);
    }
    return 1;
}

void showSaveSlotMenu(void)
{
    int i;

    setActiveDrawSlotMask(1, 0xD00);
    resetDrawSlotOffset(1, 8);
    resetDrawSlotOffset(1, 0xB);
    setMenuRamp(1, 1, 0, 0x14);
    setMenuRamp(0xF, 1, 0, 0x14);
    MENU_SELECTION_BYTES[1] = 0x3E;
    saveMenuState[9] = 1;
    for (i = 0; i < 6; i++) {
        if (saveMenuState[6] == i) {
            MENU_SELECTION_BYTES[2 + i] = 0;
        } else {
            MENU_SELECTION_BYTES[2 + i] = 1;
        }
    }
    saveMenuState[1]++;
}

int updateSaveSlotMenu(void)
{
    int i, r, m;

    m = getMenuRampState(1);
    r = getMenuCardPortStatus(saveMenuState[4]);
    for (i = 0; i < 6; i++) {
        if (saveMenuState[6] == i) {
            *(char *)(i + menuGridState[0x17] + 2) = 0;
        } else {
            *(char *)(i + menuGridState[0x17] + 2) = 1;
        }
    }
    drawSaveSlotDetails(saveMenuState[6], saveMenuState[5], saveMenuState[0xA]);
    ((char *)menuGridState[0x17])[0x1E] = 0;
    if (r == 2 || r == 6) {
        saveMenuState[0] = 3;
        saveMenuState[1] = 0;
    }
    if (r == 0) {
        return 0;
    }
    if (m == 2) {
        if (OVL2_CX->pressedOrRepeat & 8) {
            if (saveMenuState[6] < 5) {
                saveMenuState[6] += 1;
            } else {
                saveMenuState[6] = 0;
            }
            playGameSample(0x3D);
        }
        if (OVL2_CX->pressedOrRepeat & 4) {
            if (saveMenuState[6] == 0) {
                saveMenuState[6] = 5;
            } else {
                saveMenuState[6] -= 1;
            }
            playGameSample(0x3D);
        }
    }
    if (((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0) || m == 0) {
        if (m != 0 && m != 3) {
            setMenuRamp(1, 3, -1, -1);
            saveMenuState[3] = 1;
            playGameSample(0x3C);
        } else {
            if (saveMenuState[3] == 1) {
                setMenuRamp(1, 0, 0, 0);
                saveMenuState[0] = 0xE;
                saveMenuState[1] = 0;
            }
        }
    }
    if (((OVL2_CX->pressed & 0x20) && (OVL2_CX->held & 0x5F) == 0) || m == 0) {
        if (m != 0 && m != 3) {
            setMenuRamp(1, 3, -1, -1);
            saveMenuState[3] = 2;
            playGameSample(0x3B);
            return 0;
        } else {
            if (saveMenuState[3] == 2) {
                setMenuRamp(1, 0, 0, 0);
                saveMenuState[0] = 0;
                saveMenuState[1] = 0;
            }
        }
    }
    return 0;
}

void checkSaveSlotForOverwrite(void)
{
    int i;
    int r;
    int x;

    drawSaveSlotDetails(saveMenuState[6], saveMenuState[5], saveMenuState[0xA]);
    saveMenuState[3] = 0;
    r = 0;
    x = saveMenuState[0xA];
    if (x == 0) {
        r = isAccountSaveSlotOccupied(saveMenuState[5], saveMenuState[6]);
    } else if (x == 1) {
        r = isAccountSaveSlotOccupied(-1, saveMenuState[6]);
    }
    if (r == 1) {
        saveMenuState[1] += 2;
        setMenuRamp(2, 1, 0, 0x14);
    } else if (r == 0) {
        saveMenuState[1] += 1;
        setMenuRamp(2, 1, 0, 0x14);
    }
    setMenuRamp(4, 1, 0, 0x14);
    for (i = 0; i < 6; i++) {
        if (saveMenuState[6] == i) {
            MENU_SELECTION_BYTES[2 + i] = 0;
        } else {
            MENU_SELECTION_BYTES[2 + i] = 1;
        }
    }
}

int handleEmptySaveSlotInput(void)
{
    int i, r, m;

    r = getMenuCardPortStatus(saveMenuState[4]);
    drawSaveSlotDetails(saveMenuState[6], saveMenuState[5], saveMenuState[0xA]);
    m = getMenuRampState(2);
    ((char *)menuGridState[0x17])[1] = 0x3F;
    for (i = 0; i < 6; i++) {
        if (saveMenuState[6] == i) {
            if (OVL2_CX->deviceKind & 0x10) {
                *(char *)(i + menuGridState[0x17] + 2) = 3;
            } else {
                *(char *)(i + menuGridState[0x17] + 2) = 0;
            }
        } else {
            *(char *)(i + menuGridState[0x17] + 2) = 1;
        }
    }
    ((char *)menuGridState[0x17])[9] = saveMenuState[6] + 1;
    ((char *)menuGridState[0x17])[0x1E] = saveMenuState[6] + 1;
    if (r == 2 || r == 6) {
        saveMenuState[0] = 3;
        saveMenuState[1] = 0;
    }
    if (r == 0) {
        return 0;
    }
    if ((OVL2_CX->pressed & 0x40) || m == 0) {
        if (m != 0 && m != 3) {
            setMenuRamp(2, 3, -1, -1);
            setMenuRamp(4, 3, -1, -1);
            saveMenuState[3] = 1;
            playGameSample(0x3C);
        } else {
            if (saveMenuState[3] == 1) {
                setMenuRamp(2, 0, 0, 0);
                setMenuRamp(4, 0, 0, 0);
                saveMenuState[0] = 0xF;
                saveMenuState[1] = 0;
            }
        }
    }
    if (((OVL2_CX->pressed & 0x20) && (OVL2_CX->held & 0x5F) == 0) || m == 0) {
        if (m != 0 && m != 3) {
            setMenuRamp(2, 3, -1, -1);
            setMenuRamp(4, 3, -1, -1);
            saveMenuState[3] = 2;
            playGameSample(0x3B);
            return 0;
        } else {
            if (saveMenuState[3] == 2) {
                setMenuRamp(2, 0, 0, 0);
                setMenuRamp(4, 0, 0, 0);
                saveMenuState[0] = 0xD;
                saveMenuState[1] = 0;
            }
        }
    }
    return 0;
}

/* PROTO: the page dispatcher ignores the result. The live result register keeps the branch delay slot empty. */
int updateMenuPage14(void)
{
    int i, r, m;

    m = getMenuRampState(2);
    r = getMenuCardPortStatus(SAVE_MENU->port);
    drawSaveSlotDetails(SAVE_MENU->slot, SAVE_MENU->accountIndex, SAVE_MENU->suppressStoredDetails);
    MENU_SELECTION_BYTES[1] = 0x40;
    for (i = 0; i < 6; i++) {
        if (SAVE_MENU->slot == i) {
            if (OVL2_CX->deviceKind & 0x10) {
                MENU_SELECTION_BYTES[i + 2] = 3;
            } else {
                MENU_SELECTION_BYTES[i + 2] = 0;
            }
        } else {
            MENU_SELECTION_BYTES[i + 2] = 1;
        }
    }
    MENU_SELECTION_BYTES[9] = SAVE_MENU->slot + 1;
    MENU_SELECTION_BYTES[0x1E] = SAVE_MENU->slot + 1;
    if (r == 2 || r == 6) {
        SAVE_MENU->page = 3;
        SAVE_MENU->step = 0;
    } else if (r != 0) {
        if ((OVL2_CX->pressed & 0x40) || m == 0) {
            if (m != 0 && m != 3) {
                setMenuRamp(2, 3, -1, -1);
                setMenuRamp(4, 3, -1, -1);
                SAVE_MENU->pendingChoice = 1;
                playGameSample(0x3C);
            } else {
                if (SAVE_MENU->pendingChoice == 1) {
                    setMenuRamp(2, 0, 0, 0);
                    setMenuRamp(4, 0, 0, 0);
                    SAVE_MENU->page = 0xF;
                    SAVE_MENU->step = 0;
                }
            }
        }
        if (((OVL2_CX->pressed & 0x20) && (OVL2_CX->held & 0x5F) == 0) || m == 0) {
            if (m != 0 && m != 3) {
                setMenuRamp(2, 3, -1, -1);
                setMenuRamp(4, 3, -1, -1);
                SAVE_MENU->pendingChoice = 2;
                playGameSample(0x3B);
            } else {
                if (SAVE_MENU->pendingChoice == 2) {
                    setMenuRamp(2, 0, 0, 0);
                    setMenuRamp(4, 0, 0, 0);
                    SAVE_MENU->page = 0xD;
                    SAVE_MENU->step = 0;
                }
            }
        }
    }
}

void prepareSaveSlotWrite(void)
{
    int i;
    int m;

    m = workingAccountSaveMask();
    drawSaveSlotDetails(saveMenuState[6], saveMenuState[5], saveMenuState[0xA]);
    saveMenuState[1]++;
    MENU_SELECTION_BYTES[1] = 0x41;
    MENU_SELECTION_BYTES[0x1E] = 0;
    packAccountRecord();
    for (i = 0; i < 6; i++) {
        if (saveMenuState[6] == i) {
            MENU_SELECTION_BYTES[2 + i] = 0;
        } else {
            MENU_SELECTION_BYTES[2 + i] = 1;
        }
    }
    if ((m >> saveMenuState[6]) & 1) {
        saveMenuState[0xA] = 0;
    } else {
        saveMenuState[0xA] = 1;
    }
}

void writeSaveSlotAccount(void)
{
    int i;
    int r;

    drawSaveSlotDetails(saveMenuState[6], saveMenuState[5], saveMenuState[0xA]);
    r = stepAccountWrite(saveMenuState[4], saveMenuState[5], saveMenuState[6], 1);
    if (r == -1) {
        saveMenuState[1] += 2;
    }
    if (r == 1) {
        saveMenuState[1]++;
        packSaveRecord();
    }
    for (i = 0; i < 6; i++) {
        if (saveMenuState[6] == i) {
            MENU_SELECTION_BYTES[2 + i] = 0;
        } else {
            MENU_SELECTION_BYTES[2 + i] = 1;
        }
    }
}

void writeSaveSlotRecord(void)
{
    int i;
    int r;

    drawSaveSlotDetails(saveMenuState[6], saveMenuState[5], saveMenuState[0xA]);
    r = stepSaveRecordWrite(saveMenuState[4], saveMenuState[5], saveMenuState[6], 1);
    if (r == -1) {
        saveMenuState[1]++;
    }

    if (r == 1) {
        saveMenuState[0] = 0x10;
        saveMenuState[1] = 0;
    }
    for (i = 0; i < 6; i++) {
        if (saveMenuState[6] == i) {
            MENU_SELECTION_BYTES[2 + i] = 0;
        } else {
            MENU_SELECTION_BYTES[2 + i] = 1;
        }
    }
}

int handleSaveSlotWriteErrorInput(void)
{
    int r;

    r = getMenuCardPortStatus(saveMenuState[4]);
    setMenuRamp(1, 2, 0x14, 0x14);
    setActiveDrawSlotMask(1, 0xC80);
    resetDrawSlotOffset(1, 7);
    if (r == 2 || r == 6) {
        saveMenuState[0] = 1;
        saveMenuState[1] = 0;
    }
    if (r == 0)
        return 1;
    MENU_SELECTION_BYTES[1] = 0x43;
    if (OVL2_CX->pressed != 0) {
        setMenuRamp(1, 0, 0, 0);
        saveMenuState[0] = 0;
        saveMenuState[1] = 0;
        playGameSample(0x3B);
    }
    return 1;
}

void showSaveCompletion(void)
{
    setActiveDrawSlotMask(1, 0xE00);
    resetDrawSlotOffset(1, 9);
    saveMenuState[1] = saveMenuState[1] + 1;
    saveMenuState[7] = 0;
    saveMenuState[9] = 0;
    ((unsigned char *)*(int *)&((char *)menuGridState)[0x5C])[1] = 0x44;
    ((unsigned char *)*(int *)&((char *)menuGridState)[0x5C])[0x1E] = 0;
    OVL2_CX->selectedSaveSlot = saveMenuState[6];
}

void updateSaveCompletion(void)
{
    setOverlayTextPosition(0x4A, 0xD6);
    printOverlayQuadText(saveSlotName(0));

    if (((unsigned char *)saveMenuState)[7] >= 0x79 ||
        OVL2_CX->pressed != 0) {
        ((unsigned char *)saveMenuState)[0] = selectSaveMenuReturnPage(*(int *)((char *)menuGraphics + 0xE0));
        ((unsigned char *)saveMenuState)[1] = 0;
        ((unsigned char *)saveMenuState)[7] = 0;
    }

    ((unsigned char *)saveMenuState)[7] = ((unsigned char *)saveMenuState)[7] + 1;
}

void showSaveMenuDiscCheckPrompt(void)
{
    saveMenuState[8] = 1;
    setActiveDrawSlotMask(1, 0xC01);
    resetDrawSlotOffset(1, 0);
    setMenuRamp(2, 1, 0, 0x14);
    saveMenuState[1] = saveMenuState[1] + 1;
    ((unsigned char *)*(int *)&((char *)menuGridState)[0x5C])[1] = 0x45;
}

void updateSaveMenuDiscCheckPrompt(void)
{
    int s0;

    s0 = getMenuRampState(2);
    if (((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0) || s0 == 0) {
        if (s0 != 0 && s0 != 3) {
            setMenuRamp(2, 3, -1, -1);
            saveMenuState[3] = 1;
            playGameSample(0x3C);
        } else if (saveMenuState[3] == 1) {
            setMenuRamp(2, 0, 0, 0);
            saveMenuState[0] = 0x12;
            saveMenuState[1] = 0;
        }
    }
    if (((OVL2_CX->pressed & 0x20) && (OVL2_CX->held & 0x5F) == 0) || s0 == 0) {
        if (s0 != 0 && s0 != 3) {
            setMenuRamp(2, 3, -1, -1);
            saveMenuState[3] = 2;
            playGameSample(0x3B);
        } else {
            s0 = saveMenuState[3];
            if (s0 == 2) {
                setMenuRamp(2, 0, 0, 0);
                saveMenuState[2] = s0;
                OVL2_CX->menuModeFlags |= 2;
            }
        }
    }
}

/* PROTO: the result register stays live for delay slots. Callers ignore it. */
int checkStageDisc(void)
{
    int disc;
    int mask;

    OVL2_CX->pictureListIndex = 0;
    if (stopMenuCardPollingAndCheckIdle()) {
        disc = getDiscStatus();
        if (disc == 0) {
            ((u8 *)menuGridState[0x17])[1] = 0x49;
        } else {
            mask = stageDiscMask[OVL2_CX->missionSlot];
            if (mask == 3 || disc == 3) {
                saveMenuState[2] = 1;
            } else if (disc == 4 || disc == -1) {
                if (mask == 1)
                    ((u8 *)menuGridState[0x17])[1] = saveMenuState[0x18] + 0x46;
                mask = stageDiscMask[OVL2_CX->missionSlot];
                if (mask == 2)
                    ((u8 *)menuGridState[0x17])[1] = saveMenuState[0x18] + 0x47;
                beginCdStop();
                SAVE_MENU->discPromptOffset = 0x1F;
                saveMenuState[1]++;
            } else if (disc == 1 && mask == disc) {
                saveMenuState[2] = disc;
            } else {
                if (disc == 1) {
                    ((u8 *)menuGridState[0x17])[1] = saveMenuState[0x18] + 0x47;
                    beginCdStop();
                    SAVE_MENU->discPromptOffset = 0x1F;
                    saveMenuState[1]++;
                }
                if (disc == 2) {
                    if (stageDiscMask[OVL2_CX->missionSlot] == disc) {
                        saveMenuState[2] = 1;
                    } else {
                        ((u8 *)menuGridState[0x17])[1] = saveMenuState[0x18] + 0x46;
                        beginCdStop();
                        SAVE_MENU->discPromptOffset = 0x1F;
                        saveMenuState[1]++;
                    }
                }
            }
        }
    }
}

int waitForSaveMenuDiscLidOpen(void)
{
#ifdef REGION_JPN
    setActiveDrawSlotMask(1, 0x1C00);
    resetDrawSlotOffset(1, 12);
#endif
    if (getCdRecoveryPhase() == 3)
    {
        unsigned char **p = (unsigned char **)&saveMenuState;
        (*p)[1] = (*p)[1] + 1;
    }
}

int retrySaveMenuDiscCheck(void)
{
    if (getCdRecoveryPhase() == 1) {
        ((unsigned char *)*(int *)&((char *)menuGridState)[0x5C])[1] = 0x49;
        saveMenuState[1] -= 2;
    }
}

void initSaveMenu(void)
{
    int i, cursor;

    OVL2_GS->menuStep += 1;
    saveMenuState = (unsigned char *)allocResidentBytes(sizeof(SaveMenuState));
    for (i = 0; i < 2; i++) {
        SAVE_MENU->packetBuffers[i] = (int)allocResidentBytes(0x2000);
    }
    cursor = SAVE_MENU->packetBuffers[OVL2_CX->displayBufferIndex];
    SAVE_MENU->packetCursor = cursor;
    SAVE_MENU->page = 0;
    SAVE_MENU->step = 0;
    SAVE_MENU->exitRequest = 0;
    SAVE_MENU->pendingChoice = 0;
    SAVE_MENU->port = 0;
    SAVE_MENU->accountIndex = 0;
    SAVE_MENU->slot = 0;
    SAVE_MENU->fadeCountdown = 0;
    SAVE_MENU->hidePortSelection = 1;
    SAVE_MENU->hideRotatingQuads = 0;
    SAVE_MENU->suppressStoredDetails = 0;
    SAVE_MENU->discPromptOffset = 0;
    SAVE_MENU->accountNameLayout = 0;
    startSaveMenuTrails();
    setDrawScriptBank((s32 **)menuGraphics[0x158 / 4], 0xC, 1);
    setActiveDrawSlotMask(0, 0);
    setActiveDrawSlotMask(1, 0);
    setActiveDrawSlotMask(2, 0);
    uploadMenuTimBundle(menuGraphics[0xAC / 4]);
    uploadMenuTimBundle(*(int *)(menuGraphics[0x18 / 4] + 0x18));
    resetMenuCardState();
    openMenuCardEvents();
    resetMenuCardPorts();
    setMenuRamp(0xF, 1, 0, 0x14);
    setMenuTrailState(((MenuEffectState *)menuEffects)->ringState != 0 ? 3 : 0);
}

int waitForSaveMenuFadeStart(void)
{
    if (((MenuEffectState *)menuEffects)->ringState == 0) {
        OVL2_GS->menuStep = OVL2_GS->menuStep + 1;
        if (displayControl->clearR == 0x8F) {
            saveMenuState[7] = 0x20;
        } else {
            saveMenuState[7] = 1;
        }
    }
}

void fadeSaveMenuToBlack(void)
{
    if (--saveMenuState[7] == 0) {
        (*(unsigned short *)((char *)menuGraphics + 0x86))++;
    }
    displayControl->clearR = (saveMenuState[7] * 143) / 32;
    displayControl->clearG = (saveMenuState[7] * 135) / 32;
    displayControl->clearB = (saveMenuState[7] * 83) / 32;
    displayControl->requestFlags |= 8;
}
