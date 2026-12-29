#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "ovl2/panel.h"

#define ROW_D2568 (panelMenuState[4])
#define PAD_HELD_D2568 (*(u32 *)(gameDisplayState + 0x128))
#define PAD_TRIG_D2568 (*(u32 *)(gameDisplayState + 0x12C))
#define PAD_REP_D2568 (*(u32 *)(gameDisplayState + 0x130))

void handlePanelMenuInput(void)
{
    int lock;
    int moved;

    lock = *(u32 *)(gameDisplayState + 0x96C) & 0x10;
    setDrawSelectionByte(0x3E, 1);
    moved = 0;
    switch (ROW_D2568) {
    case 0:
        if ((PAD_REP_D2568 & 3) && !lock) {
            ROW_D2568 = 2;
            moved = 1;
        }
        if (PAD_REP_D2568 & 8) {
            ROW_D2568 = 1;
            moved = 1;
        }
        if (PAD_REP_D2568 & 4) {
            ROW_D2568 = 4;
            moved = 1;
        }
        break;
    case 1:
        if (PAD_REP_D2568 & 3) {
            ROW_D2568 = 3;
            moved = 1;
        }
        if (PAD_REP_D2568 & 8) {
            ROW_D2568 = 4;
            moved = 1;
        }
        if (PAD_REP_D2568 & 4) {
            ROW_D2568 = 0;
            moved = 1;
        }
        break;
    case 2:
        if (PAD_REP_D2568 & 3) {
            ROW_D2568 = 0;
            moved = 1;
        }
        if (PAD_REP_D2568 & 8) {
            ROW_D2568 = 3;
            moved = 1;
        }
        if (PAD_REP_D2568 & 4) {
            ROW_D2568 = 5;
            moved = 1;
        }
        break;
    case 3:
        if (PAD_REP_D2568 & 3) {
            ROW_D2568 = 1;
            moved = 1;
        }
        if (PAD_REP_D2568 & 8) {
            ROW_D2568 = 5;
            moved = 1;
        }
        if (PAD_REP_D2568 & 4) {
            moved = 1;
            if (lock)
                ROW_D2568 = 5;
            else
                ROW_D2568 = 2;
        }
        break;
    case 4:
        setDrawSelectionByte(0x3E, 0);
        if (PAD_REP_D2568 & 8) {
            ROW_D2568 = 0;
            moved = 1;
        }
        if (PAD_REP_D2568 & 4) {
            ROW_D2568 = 1;
            moved = 1;
        }
        break;
    case 5:
        setDrawSelectionByte(0x3E, 0);
        if (PAD_REP_D2568 & 8) {
            moved = 1;
            if (lock)
                ROW_D2568 = 3;
            else
                ROW_D2568 = 2;
        }
        if (PAD_REP_D2568 & 4) {
            ROW_D2568 = 3;
            moved = 1;
        }
        break;
    }
    if ((ROW_D2568 < 4 || ROW_D2568 > 5) && (PAD_REP_D2568 & 3) && moved)
        playGameSample(0x3D);
    if ((PAD_REP_D2568 & 0xC) && moved)
        playGameSample(0x3D);
    setDrawSelectionByte(5, ROW_D2568);
    if (ROW_D2568 >= 4 && ROW_D2568 <= 5) {
        if ((PAD_TRIG_D2568 & 0x40) && !(PAD_HELD_D2568 & 0x2F) && OVL2_GS->panelConfirmGuard != 5) {
            panelMenuState[1] = 3;
            panelMenuState[3] = 0;
            setMenuRamp(1, 3, -1, -1);
            reverseDrawSlotMotion(0, 1);
            setMenuRamp(2, 3, -1, -1);
            setMenuRamp(0xF, 3, -1, -1);
            playGameSample(0x3C);
            playGameSample(0x5B);
        }
    } else {
        if ((PAD_TRIG_D2568 & 0x10) && !(PAD_HELD_D2568 & 0x2F) && OVL2_GS->panelConfirmGuard != 5) {
            panelMenuState[1] = 3;
            panelMenuState[3] = 0;
            setMenuRamp(1, 3, -1, -1);
            if (ROW_D2568 == 2)
                OVL2_GS->loadStep = 1;
            if (ROW_D2568 == 3)
                setMenuRamp(0xF, 3, -1, -1);
            reverseDrawSlotMotion(0, 1);
            setMenuRamp(2, 3, -1, -1);
            playGameSample(0x3C);
            playGameSample(0x5B);
        }
    }
    if ((PAD_TRIG_D2568 & 0x20) && !(PAD_HELD_D2568 & 0x5F)) {
        panelMenuState[1] = 3;
        panelMenuState[3] = 1;
        setMenuRamp(1, 3, -1, -1);
        setMenuRamp(2, 3, -1, -1);
        playGameSample(0x3B);
        playGameSample(0x5B);
        PAD_TRIG_D2568 = 0;
    }
}

void finishPanelMenuSelection(void)
{
    if (getMenuRampState(1) != 0) {
        return;
    }
    if (OVL2_GS->loadStep != 0) {
        return;
    }
    if (panelMenuState[5] == 1) {
        panelMenuState[1] = 4;
        return;
    }
    switch (panelMenuState[3]) {
    case 0:
        if (panelMenuState[4] == 0) {
            panelMenuState[0] = 1;
        }
        if (panelMenuState[4] == 1) {
            panelMenuState[0] = 3;
        }
        if (panelMenuState[4] == 2) {
            panelMenuState[0] = 5;
        }
        if (panelMenuState[4] == 3) {
            OVL2_GS->menuStep = 0;
            panelMenuState[0] = 6;
            setActiveDrawSlotMask(2, 0);
            setActiveDrawSlotMask(0, 0x8000);
            initDrawSlotMotion(0, 0xF);
        }
        if ((unsigned char)(panelMenuState[4] - 4) < 2) {
            OVL2_GS->menuStep = 0;
            panelMenuState[0] = 0xA;
            setActiveDrawSlotMask(2, 0);
            setActiveDrawSlotMask(0, 0);
        }
        setMenuRamp(1, 1, 0, 0x28);
        panelMenuState[1] = 0;
        setMenuRamp(2, 1, 0, 0x28);
        playGameSample(0x5A);
        break;
    case 1:
        panelMenuState[2] = 1;
        break;
    }
}

void stepThreeWayChoiceOpening(void)
{
    if (getDrawSlotPhase(0, 1) == 0) {
        OVL2_GS->transitionTick++;
    }
    if (getMenuRampState(1) == 2) {
        *(char *)(*(int *)&panelMenuState + 1) = 5;
    }
    setDrawSelectionByte(5, *(unsigned char *)(*(int *)&panelMenuState + 5));
}

void stepThreeWayChoice(void)
{
    if (OVL2_CX->pressedOrRepeat & 8) {
        unsigned value = panelMenuState[5];
        panelMenuState[5] = value < 3U ? value + 1 : 1;
    }
    if (OVL2_CX->pressedOrRepeat & 4) {
        unsigned value = panelMenuState[5];
        panelMenuState[5] = value < 2U ? 3 : value - 1;
    }
    setDrawSelectionByte(5, panelMenuState[5]);
    if ((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0) {
        unsigned selected = panelMenuState[5];
        if (selected == 3) {
            OVL2_GS->loadStep = selected;
        }
        panelMenuState[1] = 6;
        setMenuRamp(1, 3, -1, -1);
        setMenuRamp(2, 3, -1, -1);
        reverseDrawSlotMotion(0, 1);
    }
    if ((OVL2_CX->pressed & 0x20) && (OVL2_CX->held & 0x5F) == 0) {
        panelMenuState[5] = 0;
        panelMenuState[1] = 6;
        setMenuRamp(1, 3, -1, -1);
        OVL2_CX->pressed = 0;
    }
}

int finishThreeWayChoice(void)
{
    unsigned char *p;
    unsigned char *q;
    int c;
    int d;

    if (getMenuRampState(1) != 0)
        return;
    if (OVL2_GS->loadStep != 0)
        return;

    p = panelMenuState;
    c = p[5];
    if (c == 0)
    {
        p[1] = 1;
        setMenuRamp(1, 1, 0, 0x28);
        setActiveDrawSlotMask(2, 1);
        return;
    }
    if (c == 1)
        p[0] = 7;

    q = panelMenuState;
    d = q[5];
    if (d == 2)
    {
        q[0] = 8;
        q = panelMenuState;
        d = q[5];
    }
    if (d == 3)
        q[0] = 9;

    panelMenuState[1] = 0;
}
