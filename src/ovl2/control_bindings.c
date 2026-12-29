#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "ovl2/panel.h"

extern unsigned char panelLineCounts[];
typedef struct { int p0, p1, p2; u8 r, g, b, abe, f10; } Ovl2GLine3Src;
typedef struct { int p0, p1, p2, p3; u8 r, g, b, abe, f14; } Ovl2GLine4Src;
extern Ovl2GLine4 panelExtraLines[];

void handleButtonTapHoldChoice(void)
{
    int i;
    int j;

    switch (OVL2_DD->buttonAction) {
    case 0xE:
    case 0xF:
        if ((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x6F) == 0) {
            OVL2_DD->tapHold14And15 = 1;
            playGameSample(0x3C);
        }
        if ((OVL2_CX->pressed & 0x20) && (OVL2_CX->held & 0x5F) == 0) {
            playGameSample(0x3C);
            OVL2_DD->tapHold14And15 = 0;
        }
        break;
    case 0x13:
        if ((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x6F) == 0) {
            OVL2_DD->tapHold19 = 1;
            playGameSample(0x3C);
        }
        if ((OVL2_CX->pressed & 0x20) && (OVL2_CX->held & 0x5F) == 0) {
            playGameSample(0x3C);
            OVL2_DD->tapHold19 = 0;
        }
        break;
    }
    if (((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x6F) == 0) || ((OVL2_CX->pressed & 0x20) && (OVL2_CX->held & 0x5F) == 0)) {
        OVL2_DD->buttonEditStep = 0;
        setMenuRamp(1, 3, -1, -1);
        setMenuRamp(2, 3, -1, -1);
        OVL2_CX->pressed = 0;
    }
    for (i = 0xA; i < 0x1F; i++) {
        MENU_SELECTION_BYTES[i] = 0;
    }
    MENU_SELECTION_BYTES[0x21] = 0;
    MENU_SELECTION_BYTES[0x23] = 0;
    /* Page 1 spans two padding bytes and the first three entries of page 2. */
    for (i = 0; i < 0xF; i++) {
        j = OVL2_DD->buttonBindings[OVL2_DD->controlPage][OVL2_DD->buttonRowOrder[OVL2_DD->controlPage][i]] + 0xA;
        if (j == 0x15) {
            j = 0x21;
        }
        if (j == 0xB) {
            j = 0x23;
        }
        MENU_SELECTION_BYTES[j] = 1;
    }
    for (i = 0; i < 4; i++) {
        if (OVL2_DD->axes.bindings[OVL2_DD->controlPage][i] < 8) {
            j = OVL2_DD->axes.bindings[OVL2_DD->controlPage][i] + 0xA;
            if (j == 0xA) {
                MENU_SELECTION_BYTES[0xA] = 1;
                MENU_SELECTION_BYTES[0x23] = 1;
            } else {
                MENU_SELECTION_BYTES[j] = 1;
                MENU_SELECTION_BYTES[j + 1] = 1;
            }
        }
    }
}

void handleControlButtonAssignment(void)
{
    unsigned char *p;
    unsigned char *q;
    int i;
    int j;

    p = OVL2_DD->buttonBindings[OVL2_DD->controlPage];
    q = OVL2_DD->axes.bindings[OVL2_DD->controlPage];
    if ((OVL2_CX->pressed & 0x20) && (OVL2_CX->held & 0x5F) == 0) {
        playGameSample(0x3B);
        OVL2_DD->buttonEditStep = 0;
        setMenuRamp(1, 3, -1, -1);
        setMenuRamp(2, 3, -1, -1);
        OVL2_CX->pressed = 0;
    }
    if (OVL2_CX->pressedOrRepeat & 2) {
        playGameSample(0x3D);
        if (OVL2_DD->buttonAction < 0x14) {
            OVL2_DD->buttonAction++;
        } else {
            OVL2_DD->buttonAction = 0;
        }
    }
    if (OVL2_CX->pressedOrRepeat & 1) {
        playGameSample(0x3D);
        if (OVL2_DD->buttonAction != 0) {
            OVL2_DD->buttonAction--;
        } else {
            OVL2_DD->buttonAction = 0x14;
        }
    }
    if ((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x6F) == 0) {
        playGameSample(0x3C);
        for (i = 0; i < 0xF; i++) {
            if (p[i] == OVL2_DD->buttonAction) {
                p[i] = 0x14;
            }
        }
        for (i = 0; i < 4; i++) {
            if (q[i] == (OVL2_DD->buttonAction & 0xFE) && q[i] < 8) {
                q[i] = 0xC;
            }
        }
        p[OVL2_DD->buttonRowOrder[OVL2_DD->controlPage][OVL2_DD->buttonRow - 1]] = OVL2_DD->buttonAction;
        if (OVL2_DD->buttonAction == 0xE || OVL2_DD->buttonAction == 0x13 || OVL2_DD->buttonAction == 0xF) {
            OVL2_DD->buttonEditStep = 2;
        } else {
            OVL2_DD->buttonEditStep = 0;
            setMenuRamp(1, 3, -1, -1);
            setMenuRamp(2, 3, -1, -1);
        }
    }
    if (OVL2_DD->buttonEditStep != 0) {
        MENU_SELECTION_BYTES[9] = OVL2_DD->buttonAction + 1;
    } else {
        MENU_SELECTION_BYTES[9] = 0;
    }
    MENU_SELECTION_BYTES[7] = OVL2_DD->buttonAction + 0x30;
    for (i = 0xA; i < 0x1F; i++) {
        MENU_SELECTION_BYTES[i] = 0;
    }
    MENU_SELECTION_BYTES[0x21] = 0;
    MENU_SELECTION_BYTES[0x23] = 0;
    /* Page 1 spans two padding bytes and the first three entries of page 2. */
    for (i = 0; i < 0xF; i++) {
        j = OVL2_DD->buttonBindings[OVL2_DD->controlPage][OVL2_DD->buttonRowOrder[OVL2_DD->controlPage][i]] + 0xA;
        if (j == 0x15) {
            j = 0x21;
        }
        if (j == 0xB) {
            j = 0x23;
        }
        MENU_SELECTION_BYTES[j] = 1;
    }
    for (i = 0; i < 4; i++) {
        if (OVL2_DD->axes.bindings[OVL2_DD->controlPage][i] < 8) {
            j = OVL2_DD->axes.bindings[OVL2_DD->controlPage][i] + 0xA;
            if (j == 0xA) {
                MENU_SELECTION_BYTES[0xA] = 1;
                MENU_SELECTION_BYTES[0x23] = 1;
            } else {
                MENU_SELECTION_BYTES[j] = 1;
                MENU_SELECTION_BYTES[j + 1] = 1;
            }
        }
    }
}

void handleControlButtonRowInput(void)
{
    switch (OVL2_DD->controlPage) {
    case 0:
        if ((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0) {
            playGameSample(0x3C);
            setMenuRamp(1, 1, 0, 0xA);
        }
        break;
    case 1:
        if ((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0) {
            setMenuRamp(1, 1, 0, 0xA);
            playGameSample(0x3C);
        }
        break;
    case 2:
        if ((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0) {
            playGameSample(0x3C);
            setMenuRamp(1, 1, 0, 0xA);
        }
        break;
    case 3:
        if (OVL2_CX->pressedOrRepeat & 2) {
            playGameSample(0x3D);
            if (OVL2_DD->buttonRow == 2) {
                setMenuRamp(4, 3, -1, -1);
                setMenuRamp(6, 1, 0, 0xA);
            }
            if (OVL2_DD->buttonRow == 4) {
                setMenuRamp(6, 3, -1, -1);
                setMenuRamp(4, 1, 0, 0xA);
            }
            if (OVL2_DD->buttonRow == 0xB) {
                setMenuRamp(5, 3, -1, -1);
                setMenuRamp(7, 1, 0, 0xA);
            }
            if (OVL2_DD->buttonRow == 0xD) {
                setMenuRamp(7, 3, -1, -1);
                setMenuRamp(5, 1, 0, 0xA);
            }
        }
        if (OVL2_CX->pressedOrRepeat & 1) {
            playGameSample(0x3D);
            if (OVL2_DD->buttonRow == 5) {
                setMenuRamp(4, 3, -1, -1);
                setMenuRamp(6, 1, 0, 0xA);
            }
            if (OVL2_DD->buttonRow == 3) {
                setMenuRamp(6, 3, -1, -1);
                setMenuRamp(4, 1, 0, 0xA);
            }
            if (OVL2_DD->buttonRow == 0xC) {
                setMenuRamp(7, 3, -1, -1);
                setMenuRamp(5, 1, 0, 0xA);
            }
        }
        if ((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0) {
            playGameSample(0x3C);
            if (OVL2_DD->buttonRow < 6 || OVL2_DD->buttonRow > 9) {
                setMenuRamp(1, 1, 0, 0x14);
            }
            if (OVL2_DD->buttonRow >= 6 && OVL2_DD->buttonRow <= 9) {
                setMenuRamp(2, 1, 0, 0x14);
            }
        }
        break;
    }
    if (OVL2_CX->pressedOrRepeat & 2) {
        if (OVL2_DD->buttonRow < panelLineCounts[OVL2_DD->controlPage]) {
            OVL2_DD->buttonRow++;
        } else {
            OVL2_DD->buttonRow = 0;
            OVL2_DD->controlRow = 0;
        }
        playGameSample(0x3D);
    }
    if (OVL2_CX->pressedOrRepeat & 1) {
        playGameSample(0x3D);
        if (OVL2_DD->buttonRow >= 2) {
            OVL2_DD->buttonRow--;
        } else {
            OVL2_DD->buttonRow = 0;
            OVL2_DD->controlRow = 2;
        }
    }
    if ((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0) {
        playGameSample(0x3C);
        OVL2_DD->buttonEditStep = 1;
        OVL2_DD->buttonAction = OVL2_DD->buttonBindings[OVL2_DD->controlPage][OVL2_DD->buttonRowOrder[OVL2_DD->controlPage][OVL2_DD->buttonRow - 1]];
    }
    MENU_SELECTION_BYTES[8] = OVL2_DD->buttonRow;
}

/* Address the entire panel when editing across a four-byte row boundary. */
#define CURRENT_AXIS_ROW(offset) ((u8 *)OVL2_DD + ((offset) + OVL2_DD->controlPage * sizeof(OVL2_DD->axes.bindings[0])))

int handleControlAxisReversal(void)
{
    unsigned char *p;
    int i;
    int j;

    p = CURRENT_AXIS_ROW(0x9C) + (OVL2_DD->axisRow - 1);
    if ((OVL2_CX->pressed & 0x20) && (OVL2_CX->held & 0x5F) == 0) {
        OVL2_DD->axisEditStep = 1;
        MENU_SELECTION_BYTES[0x3E] = 0;
        MENU_SELECTION_BYTES[0x3F] = 0;
        playGameSample(0x3C);
        OVL2_CX->pressed = 0;
        return 0;
    }
    if ((OVL2_CX->pressedOrRepeat & 3) && ((OVL2_DD->axisRow - 1) & 1) == 0) {
        playGameSample(0x3D);
        *p = 1 - *p;
        OVL2_CX->pressedOrRepeat = 0;
    }
    if ((OVL2_CX->pressedOrRepeat & 0xC) && (OVL2_DD->axisRow - 1) % 2 == 1) {
        playGameSample(0x3D);
        *p = 1 - *p;
        OVL2_CX->pressedOrRepeat = 0;
    }
    if (((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0) & ((OVL2_CX->held & 0x40) == 0)) {
        OVL2_DD->axisEditStep = 0;
        if (OVL2_DD->axisRow >= 1 && OVL2_DD->axisRow <= 2) {
            setMenuRamp(1, 3, -1, -1);
        }
        if (OVL2_DD->axisRow >= 3 && OVL2_DD->axisRow <= 4) {
            setMenuRamp(2, 3, -1, -1);
        }
        setMenuRamp(1, 3, -1, -1);
        setMenuRamp(2, 3, -1, -1);
        MENU_SELECTION_BYTES[0x3E] = 0;
        MENU_SELECTION_BYTES[0x3F] = 0;
        playGameSample(0x3C);
        return 0;
    }
    MENU_SELECTION_BYTES[7] = OVL2_DD->axisAction * 5 + 0x12;
    if (OVL2_DD->controlPage == 1) {
        if (*p == 0) {
            MENU_SELECTION_BYTES[0x3E] = 0xF;
            MENU_SELECTION_BYTES[0x3F] = OVL2_DD->axisAction + 0x10;
        } else {
            MENU_SELECTION_BYTES[0x3F] = 0xF;
            MENU_SELECTION_BYTES[0x3E] = OVL2_DD->axisAction + 0x10;
        }
    } else if (OVL2_DD->controlPage != 2) {
        if (*p == 0) {
            MENU_SELECTION_BYTES[0x3E] = (OVL2_DD->axisRow - 1) % 2 * 7 + 1;
            MENU_SELECTION_BYTES[0x3F] = OVL2_DD->axisAction + ((OVL2_DD->axisRow - 1) % 2 * 7 + 2);
        } else {
            MENU_SELECTION_BYTES[0x3F] = (OVL2_DD->axisRow - 1) % 2 * 7 + 1;
            MENU_SELECTION_BYTES[0x3E] = OVL2_DD->axisAction + ((OVL2_DD->axisRow - 1) % 2 * 7 + 2);
        }
    } else {
        if (*p == 0) {
            MENU_SELECTION_BYTES[0x3E] = 0xF;
            MENU_SELECTION_BYTES[0x3F] = OVL2_DD->axisAction + 0x10;
        } else {
            MENU_SELECTION_BYTES[0x3F] = 0xF;
            MENU_SELECTION_BYTES[0x3E] = OVL2_DD->axisAction + 0x10;
        }
    }
    for (i = 0xA; i < 0x12; i++) {
        MENU_SELECTION_BYTES[i] = 0;
    }
    if (OVL2_DD->controlPage == 1) {
        j = (OVL2_DD->axes.bindings[1][3] >> 1) + 0xA;
        if (j == 0xB) {
            j = 0x11;
        }
        MENU_SELECTION_BYTES[j] = 1;
    } else {
        for (i = 0; i < 4; i++) {
            j = (OVL2_DD->axes.bindings[OVL2_DD->controlPage][i] >> 1) + 0xA;
            if (j == 0xB) {
                j = 0x11;
            }
            MENU_SELECTION_BYTES[j] = 1;
        }
    }
    for (i = 0; i < panelLineCounts[OVL2_DD->controlPage]; i++) {
        j = OVL2_DD->buttonBindings[OVL2_DD->controlPage][OVL2_DD->buttonRowOrder[OVL2_DD->controlPage][i]];
        if (j < 8) {
            j = ((unsigned int)j >> 1) + 0xA;
            if (j == 0xB) {
                j = 0x23;
            }
            MENU_SELECTION_BYTES[j] = 1;
        }
    }
    return 1;
}

void handleControlAxisAssignment(void)
{
    unsigned char *q;
    unsigned char *p;
    int i;
    int j;

    /* Retail scans 15 bytes from the four-byte row. Use the whole record
       so the page 3 scan includes the first three reversal flags. */
    q = CURRENT_AXIS_ROW(0x84);
    p = OVL2_DD->buttonBindings[OVL2_DD->controlPage];
    if ((OVL2_CX->pressed & 0x20) && (OVL2_CX->held & 0x5F) == 0) {
        OVL2_DD->axisEditStep = 0;
        setMenuRamp(1, 3, -1, -1);
        setMenuRamp(2, 3, -1, -1);
        playGameSample(0x3B);
        OVL2_CX->pressed = 0;
    }
    if (OVL2_CX->pressedOrRepeat & 2) {
        playGameSample(0x3D);
        if (OVL2_DD->axisAction < 6) {
            OVL2_DD->axisAction++;
        } else {
            OVL2_DD->axisAction = 0;
        }
    }
    if (OVL2_CX->pressedOrRepeat & 1) {
        playGameSample(0x3D);
        if (OVL2_DD->axisAction != 0) {
            OVL2_DD->axisAction--;
        } else {
            OVL2_DD->axisAction = 6;
        }
    }
    if ((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x6F) == 0) {
        playGameSample(0x3C);
        for (i = 0; i < 0xF; i++) {
            if (q[i] == OVL2_DD->axisAction * 2) {
                q[i] = 0xC;
            }
        }
        for (i = 0; i < panelLineCounts[OVL2_DD->controlPage]; i++) {
            if (OVL2_DD->axisAction * 2 < 8) {
                if (p[OVL2_DD->buttonRowOrder[OVL2_DD->controlPage][i]] == OVL2_DD->axisAction * 2) {
                    p[OVL2_DD->buttonRowOrder[OVL2_DD->controlPage][i]] = 0x14;
                }
                if (p[OVL2_DD->buttonRowOrder[OVL2_DD->controlPage][i]] == OVL2_DD->axisAction * 2 + 1) {
                    p[OVL2_DD->buttonRowOrder[OVL2_DD->controlPage][i]] = 0x14;
                }
            }
        }
        q[OVL2_DD->axisRow - 1] = OVL2_DD->axisAction * 2;
        if (OVL2_DD->axisAction == 0 || OVL2_DD->axisAction == 3 || OVL2_DD->axisAction == 4) {
            OVL2_DD->axisEditStep = 2;
        } else {
            OVL2_DD->axisEditStep = 0;
            setMenuRamp(1, 3, -1, -1);
            setMenuRamp(2, 3, -1, -1);
        }
    }
    if (OVL2_DD->axisEditStep != 0) {
        MENU_SELECTION_BYTES[9] = OVL2_DD->axisAction + 1;
    } else {
        MENU_SELECTION_BYTES[9] = 0;
    }
    if (OVL2_DD->axisAction != 6) {
        MENU_SELECTION_BYTES[7] = OVL2_DD->axisAction * 5 + 0x11;
    } else {
        MENU_SELECTION_BYTES[7] = 0x44;
    }
    for (i = 0xA; i < 0x12; i++) {
        MENU_SELECTION_BYTES[i] = 0;
    }
    if (OVL2_DD->controlPage == 1) {
        j = (OVL2_DD->axes.bindings[1][3] >> 1) + 0xA;
        if (j == 0xB) {
            j = 0x11;
        }
        MENU_SELECTION_BYTES[j] = 1;
    } else {
        for (i = 0; i < 4; i++) {
            j = (OVL2_DD->axes.bindings[OVL2_DD->controlPage][i] >> 1) + 0xA;
            if (j == 0xB) {
                j = 0x11;
            }
            MENU_SELECTION_BYTES[j] = 1;
        }
    }
    for (i = 0; i < panelLineCounts[OVL2_DD->controlPage]; i++) {
        j = OVL2_DD->buttonBindings[OVL2_DD->controlPage][OVL2_DD->buttonRowOrder[OVL2_DD->controlPage][i]];
        if (j < 8) {
            j = ((unsigned int)j >> 1) + 0xA;
            if (j == 0xB) {
                j = 0x11;
            }
            MENU_SELECTION_BYTES[j] = 1;
        }
    }
}

void handleControlAxisRowInput(void)
{
    switch (OVL2_DD->controlPage) {
    case 0:
        if (OVL2_CX->pressedOrRepeat & 2) {
            playGameSample(0x3D);
            if (OVL2_DD->axisRow < 4) {
                OVL2_DD->axisRow++;
            } else {
                OVL2_DD->axisRow = 0;
                OVL2_DD->controlRow = 0;
            }
        }
        if (OVL2_DD->axisRow == 0) {
            setDrawSlotOffset(2, 9, 0, 0);
        }
        if (OVL2_DD->axisRow == 1) {
            setDrawSlotOffset(2, 9, 0x28, 0);
        }
        if (OVL2_DD->axisRow == 3) {
            setDrawSlotOffset(2, 9, -0x28, 0);
        }
        if (OVL2_CX->pressedOrRepeat & 1) {
            playGameSample(0x3D);
            if (OVL2_DD->axisRow >= 2) {
                OVL2_DD->axisRow--;
            } else {
                OVL2_DD->axisRow = 0;
                OVL2_DD->controlRow = 2;
            }
        }
        if (OVL2_DD->axisRow == 0) {
            setDrawSlotOffset(2, 9, 0, 0);
        }
        if (OVL2_DD->axisRow == 2) {
            setDrawSlotOffset(2, 9, 0x28, 0);
        }
        if (OVL2_DD->axisRow == 4) {
            setDrawSlotOffset(2, 9, -0x28, 0);
        }
        if ((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0) {
            playGameSample(0x3C);
            if (OVL2_DD->axisRow >= 1 && OVL2_DD->axisRow <= 2) {
                setMenuRamp(1, 1, 0, 0xA);
            }
            if (OVL2_DD->axisRow >= 3 && OVL2_DD->axisRow <= 4) {
                setMenuRamp(2, 1, 0, 0xA);
            }
            OVL2_DD->axisEditStep = 1;
            OVL2_DD->axisAction = OVL2_DD->axes.bindings[OVL2_DD->controlPage][OVL2_DD->axisRow - 1] >> 1;
        }
        break;
    case 1:
        if (OVL2_CX->pressedOrRepeat & 2) {
            playGameSample(0x3D);
            OVL2_DD->axisRow = 0;
            OVL2_DD->controlRow = 0;
        }
        if (OVL2_CX->pressedOrRepeat & 1) {
            playGameSample(0x3D);
            OVL2_DD->axisRow = 0;
            OVL2_DD->controlRow = 2;
        }
        if ((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0) {
            playGameSample(0x3C);
            setMenuRamp(1, 1, 0, 0xA);
            OVL2_DD->axisEditStep = 1;
            OVL2_DD->axisAction = OVL2_DD->axes.bindings[OVL2_DD->controlPage][OVL2_DD->axisRow - 1] >> 1;
        }
        break;
    case 2:
        break;
    case 3:
        if (OVL2_CX->pressedOrRepeat & 2) {
            playGameSample(0x3D);
            if (OVL2_DD->axisRow < 4) {
                OVL2_DD->axisRow++;
            } else {
                OVL2_DD->axisRow = 0;
                OVL2_DD->controlRow = 0;
            }
        }
        if (OVL2_DD->axisRow == 0) {
            setDrawSlotOffset(2, 0xB, 0, 0);
        }
        if (OVL2_DD->axisRow == 1) {
            setDrawSlotOffset(2, 0xB, 0x28, 0);
        }
        if (OVL2_DD->axisRow == 3) {
            setDrawSlotOffset(2, 0xB, -0x28, 0);
        }
        if (OVL2_CX->pressedOrRepeat & 1) {
            playGameSample(0x3D);
            if (OVL2_DD->axisRow >= 2) {
                OVL2_DD->axisRow--;
            } else {
                OVL2_DD->axisRow = 0;
                OVL2_DD->controlRow = 2;
            }
        }
        if (OVL2_DD->axisRow == 0) {
            setDrawSlotOffset(2, 0xB, 0, 0);
        }
        if (OVL2_DD->axisRow == 2) {
            setDrawSlotOffset(2, 0xB, 0x28, 0);
        }
        if (OVL2_DD->axisRow == 4) {
            setDrawSlotOffset(2, 0xB, -0x28, 0);
        }
        if ((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0) {
            playGameSample(0x3C);
            if (OVL2_DD->axisRow >= 1 && OVL2_DD->axisRow <= 2) {
                setMenuRamp(1, 1, 0, 0xA);
            }
            if (OVL2_DD->axisRow >= 3 && OVL2_DD->axisRow <= 4) {
                setMenuRamp(2, 1, 0, 0xA);
            }
            OVL2_DD->axisEditStep = 1;
            OVL2_DD->axisAction = OVL2_DD->axes.bindings[OVL2_DD->controlPage][OVL2_DD->axisRow - 1] >> 1;
        }
        break;
    }
    /* Leaving the list sets axisRow to zero. The PS1 then reads the byte
       before this row. A native implementation needs a panel byte offset. */
    if (OVL2_DD->axes.bindings[OVL2_DD->controlPage][OVL2_DD->axisRow - 1] != 0xC) {
        MENU_SELECTION_BYTES[7] = (OVL2_DD->axes.bindings[OVL2_DD->controlPage][OVL2_DD->axisRow - 1] >> 1) * 5 + 0x11;
    } else {
        MENU_SELECTION_BYTES[7] = 0x44;
    }
    if (OVL2_DD->controlPage == 1 && OVL2_DD->axisRow == 4) {
        MENU_SELECTION_BYTES[8] = 1;
    } else {
        MENU_SELECTION_BYTES[8] = OVL2_DD->axisRow;
    }
}

#undef CURRENT_AXIS_ROW

/* PROTO: integer result for retail branch scheduling. Callers must ignore fallthrough. */
int stepControlBindingEditor(void)
{
    Ovl2GLine3Src l3;
    Ovl2GLine4Src l4;
    Ovl2GLine3 *e3;
    Ovl2GLine4 *e4;
    int n;
    int i;
    int j;
    void *prim;
    u_long *ot;

    n = OVL2_DD->controlPage;
    if ((OVL2_CX->pressed & 0x40) && (OVL2_CX->held & 0x2F) == 0 && (OVL2_DD->controlRow != 2 || OVL2_DD->resetSelected == 1)) {
        if (OVL2_DD->axisEditStep == 0 && OVL2_DD->buttonEditStep == 0) {
            playGameSample(0x3C);
            OVL2_CX->pressed = 0;
            OVL2_DD->controlRow = 2;
            OVL2_DD->axisRow = 0;
            OVL2_DD->buttonRow = 0;
            OVL2_DD->resetSelected = 0;
            switch (OVL2_DD->controlPage) {
            case 0:
                setDrawSlotOffset(2, 9, 0, 0);
                break;
            case 3:
                setDrawSlotOffset(2, 0xB, 0, 0);
                break;
            }
            MENU_SELECTION_BYTES[8] = 0;
        }
    }
    if (OVL2_DD->controlRow < 3) {
        if (OVL2_CX->pressedOrRepeat & 2) {
            playGameSample(0x3D);
            OVL2_DD->controlRow++;
            if (OVL2_DD->controlRow == 3) {
                if (OVL2_DD->buttonView == 0) {
                    if (OVL2_DD->controlPage == 1) {
                        OVL2_DD->axisRow = 4;
                    } else {
                        OVL2_DD->axisRow = 1;
                    }
                } else {
                    OVL2_DD->buttonRow = 1;
                }
            }
        }
        if (OVL2_CX->pressedOrRepeat & 1) {
            playGameSample(0x3D);
            if (OVL2_DD->controlRow > 0) {
                OVL2_DD->controlRow--;
            } else {
                OVL2_DD->controlRow = 3;
                if (OVL2_DD->buttonView == 0) {
                    OVL2_DD->axisRow = 4;
                } else if (OVL2_DD->buttonView == 1) {
                    OVL2_DD->buttonRow = panelLineCounts[OVL2_DD->controlPage];
                    if (OVL2_DD->controlPage == 3) {
                        setMenuRamp(5, 3, -1, -1);
                        setMenuRamp(7, 1, 0, 0xA);
                    }
                }
            }
        }
        if (OVL2_DD->controlRow == 2 && OVL2_DD->resetSelected == 1 && ((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0) && (OVL2_CX->held & 0x40) == 0) {
            playGameSample(0x3C);
            if (OVL2_DD->controlPage == 0) {
                resetControlMenuPage0();
            }
            if (OVL2_DD->controlPage == 1) {
                resetControlMenuPage1();
            }
            if (OVL2_DD->controlPage == 2) {
                resetControlMenuPage2();
            }
            if (OVL2_DD->controlPage == 3) {
                resetControlMenuPage3();
            }
        } else if ((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0 && OVL2_DD->controlRow == 2) {
            playGameSample(0x3C);
            applyControlMenu();
            if (n == 0 || n == 2) {
                initDrawSlotMotion(0, 1);
                panelMenuState[0] = 0;
            }
            if (n == 1 || n == 3) {
                setActiveDrawSlotMask(2, 8);
                panelMenuState[0] = 2;
            }
            panelMenuState[1] = 0;
            OVL2_DD->bindingEditorActive = 0;
        }
    } else if (OVL2_DD->buttonView == 0) {
        if (OVL2_DD->axisEditStep == 0) {
            handleControlAxisRowInput();
        } else if (OVL2_DD->axisEditStep == 1) {
            handleControlAxisAssignment();
        } else if (OVL2_DD->axisEditStep == 2) {
            handleControlAxisReversal();
        }
    } else {
        if (OVL2_DD->buttonEditStep == 0) {
            handleControlButtonRowInput();
        } else if (OVL2_DD->buttonEditStep == 1) {
            handleControlButtonAssignment();
        } else if (OVL2_DD->buttonEditStep == 2) {
            handleButtonTapHoldChoice();
        }
        /* The original editor previews all three alternate labels during
         * assignment. Rev 1 also checks the tap/hold settings in that step. */
#ifdef REGION_JPN
        switch (OVL2_DD->buttonEditStep) {
        case 0:
            j = OVL2_DD->buttonBindings[OVL2_DD->controlPage][OVL2_DD->buttonRowOrder[OVL2_DD->controlPage][OVL2_DD->buttonRow - 1]] + 0x30;
            if (j == 0x3E && OVL2_DD->tapHold14And15 == 1) {
                j = 0x5B;
            }
            if (j == 0x3F && OVL2_DD->tapHold14And15 == 1) {
                j = 0x5C;
            }
            if (j == 0x43 && OVL2_DD->tapHold19 == 1) {
                j = 0x5A;
            }
            break;
        case 1:
            j = OVL2_DD->buttonAction + 0x30;
            if (j == 0x3E)
                j = 0x5B;
            if (j == 0x3F)
                j = 0x5C;
            if (j == 0x43)
                j = 0x5A;
            break;
        case 2:
            j = OVL2_DD->buttonBindings[OVL2_DD->controlPage][OVL2_DD->buttonRowOrder[OVL2_DD->controlPage][OVL2_DD->buttonRow - 1]] + 0x30;
            if (j == 0x3E) {
                j = 0x58;
                if (OVL2_CX->deviceKind & 0x10) {
                    j = 0x5D;
                }
            }
            if (j == 0x3F) {
                j = 0x58;
                if (OVL2_CX->deviceKind & 0x10) {
                    j = 0x5D;
                }
            }
            if (j == 0x43) {
                j = 0x59;
                if (OVL2_CX->deviceKind & 0x10) {
                    j = 0x5E;
                }
            }
            break;
        default:
            j = 0x30;
            break;
        }
#else
        /* Steps 0 and 2 share the lookup. On exit, step 0 reads the preceding zero.
         * The selector is cleared later in the same update. */
        switch (OVL2_DD->buttonEditStep) {
        case 0:
            j = OVL2_DD->buttonBindings[OVL2_DD->controlPage][OVL2_DD->buttonRowOrder[OVL2_DD->controlPage][OVL2_DD->buttonRow - 1]] + 0x30;
            break;
        case 1:
            j = OVL2_DD->buttonAction + 0x30;
            break;
        case 2:
            j = OVL2_DD->buttonBindings[OVL2_DD->controlPage][OVL2_DD->buttonRowOrder[OVL2_DD->controlPage][OVL2_DD->buttonRow - 1]] + 0x30;
            break;
        default:
            j = 0x30;
            break;
        }
        if (OVL2_DD->buttonEditStep == 2) {
            if (j == 0x3E) {
                j = 0x58;
                if (OVL2_CX->deviceKind & 0x10) {
                    j = 0x5D;
                }
            }
            if (j == 0x3F) {
                j = 0x58;
                if (OVL2_CX->deviceKind & 0x10) {
                    j = 0x5D;
                }
            }
            if (j == 0x43) {
                j = 0x59;
                if (OVL2_CX->deviceKind & 0x10) {
                    j = 0x5E;
                }
            }
        } else {
            if (j == 0x3E && OVL2_DD->tapHold14And15 == 1) {
                j = 0x5B;
            }
            if (j == 0x3F && OVL2_DD->tapHold14And15 == 1) {
                j = 0x5C;
            }
            if (j == 0x43 && OVL2_DD->tapHold19 == 1) {
                j = 0x5A;
            }
        }
#endif
        MENU_SELECTION_BYTES[7] = j;
    }
    if ((OVL2_CX->pressed & 0x20) && (OVL2_CX->held & 0x5F) == 0) {
        playGameSample(0x3B);
        initDrawSlotMotion(0, 1);
        panelMenuState[0] = 0;
        panelMenuState[1] = 0;
        OVL2_DD->bindingEditorActive = 0;
        OVL2_CX->pressed = 0;
    }
    if (OVL2_DD->buttonView == 1) {
        l3.r = 0;
        l3.g = 0;
        l3.b = 0;
        l3.abe = 0;
        l3.f10 = 0;
        for (i = 0; i < panelLineCounts[OVL2_DD->controlPage]; i++) {
            e3 = &OVL2_DD->buttonLines[OVL2_DD->controlPage][i];
            if (e3->gate == 0 || getMenuRampState(e3->gate) == 2) {
                prim = OVL2_DD->packetCursor;
                l3.p0 = e3->p0;
                l3.p1 = e3->p1;
                ot = OVL2_GS->activeOrderingTable + 1;
                l3.p2 = e3->p2;
                OVL2_DD->packetCursor = emitMenuThreePointLinePair((Ovl2LineSrc3 *)&l3, prim, ot);
            }
        }
        if (OVL2_DD->controlPage == 3) {
            l4.r = 0;
            l4.g = 0;
            l4.b = 0;
            l4.abe = 0;
            l4.f14 = 0;
            for (i = 0; i < 3; i++) {
                e4 = &panelExtraLines[i];
                if (e4->gate == 0 || getMenuRampState(e4->gate) == 2) {
                    prim = OVL2_DD->packetCursor;
                    l4.p0 = e4->p0;
                    l4.p1 = e4->p1;
                    l4.p2 = e4->p2;
                    ot = OVL2_GS->activeOrderingTable + 1;
                    l4.p3 = e4->p3;
                    OVL2_DD->packetCursor = emitMenuFourPointLinePair((Ovl2LineSrc4 *)&l4, prim, ot);
                }
            }
        }
    }
    if (OVL2_CX->pressedOrRepeat & 8) {
        if (OVL2_DD->controlRow < 3 && !(OVL2_DD->controlPage == 2 && OVL2_DD->controlRow == 1)) {
            playGameSample(0x3D);
        }
        if (OVL2_DD->controlRow == 0) {
            OVL2_DD->bindingEditorActive = 0;
            resetDrawSlotOffset(2, 2);
            resetDrawSlotOffset(2, 3);
            setActiveDrawSlotMask(2, 0xC);
            MENU_SELECTION_BYTES[7] = 0;
            MENU_SELECTION_BYTES[0x14] = 0;
        }
        if (OVL2_DD->controlRow == 1) {
            switchControlBindingView();
        }
        if (OVL2_DD->controlRow == 2) {
            OVL2_DD->resetSelected = 1 - OVL2_DD->resetSelected;
        }
    }
    if (OVL2_CX->pressedOrRepeat & 4) {
        if (OVL2_DD->controlRow < 3 && !(OVL2_DD->controlPage == 2 && OVL2_DD->controlRow == 1)) {
            playGameSample(0x3D);
        }
        if (OVL2_DD->controlRow == 0) {
            OVL2_DD->bindingEditorActive = 0;
            resetDrawSlotOffset(2, 2);
            resetDrawSlotOffset(2, 3);
            setActiveDrawSlotMask(2, 0xC);
            MENU_SELECTION_BYTES[7] = 0;
            MENU_SELECTION_BYTES[0x14] = 0;
        }
        if (OVL2_DD->controlRow == 1) {
            switchControlBindingView();
        }
        if (OVL2_DD->controlRow == 2) {
            OVL2_DD->resetSelected = 1 - OVL2_DD->resetSelected;
        }
    }
    if (OVL2_DD->controlRow != 2) {
        OVL2_DD->resetSelected = 0;
    }
    MENU_SELECTION_BYTES[1] = OVL2_DD->controlRow;
    if (OVL2_DD->controlPage == 2) {
        MENU_SELECTION_BYTES[0x3B] = 1;
    } else {
        MENU_SELECTION_BYTES[0x3B] = 0;
    }
    if (OVL2_DD->controlRow == 0) {
        MENU_SELECTION_BYTES[2] = 0;
    } else {
        MENU_SELECTION_BYTES[2] = 1;
    }
    if (OVL2_DD->buttonView == 0) {
        if (OVL2_DD->controlRow == 1) {
            MENU_SELECTION_BYTES[3] = 2;
        } else {
            MENU_SELECTION_BYTES[3] = 0;
        }
    } else {
        MENU_SELECTION_BYTES[3] = 1;
    }
    if (OVL2_DD->buttonView == 1) {
        if (OVL2_DD->controlRow == 1) {
            MENU_SELECTION_BYTES[4] = 2;
        } else {
            MENU_SELECTION_BYTES[4] = 0;
        }
    } else {
        MENU_SELECTION_BYTES[4] = 1;
    }
    if (OVL2_DD->resetSelected == 0) {
        if (OVL2_DD->controlRow == 2) {
            MENU_SELECTION_BYTES[5] = 2;
        } else {
            MENU_SELECTION_BYTES[5] = 0;
        }
    } else {
        MENU_SELECTION_BYTES[5] = 1;
    }
    if (OVL2_DD->resetSelected == 1) {
        if (OVL2_DD->controlRow == 2) {
            MENU_SELECTION_BYTES[6] = 2;
        } else {
            MENU_SELECTION_BYTES[6] = 0;
        }
    } else {
        MENU_SELECTION_BYTES[6] = 1;
    }
    MENU_SELECTION_BYTES[0x15] = 0;
    if (OVL2_DD->controlRow == 0) {
        MENU_SELECTION_BYTES[0x15] = 0xB;
    }
    if (OVL2_DD->controlRow == 1) {
        if (OVL2_DD->buttonView == 0) {
            MENU_SELECTION_BYTES[0x15] = 0xC;
        } else {
            MENU_SELECTION_BYTES[0x15] = 0xD;
        }
    }
    if (OVL2_DD->controlRow == 2) {
        if (OVL2_DD->resetSelected == 0) {
            if (OVL2_CX->deviceKind & 0x10) {
                MENU_SELECTION_BYTES[0x15] = 0xA;
            } else {
                MENU_SELECTION_BYTES[0x15] = 9;
            }
        } else {
            MENU_SELECTION_BYTES[0x15] = 0x10;
        }
    }
    if (OVL2_DD->controlRow < 3) {
        MENU_SELECTION_BYTES[7] = 0;
    }
}

/* PROTO: integer result for retail branch scheduling. Callers must ignore fallthrough. */
int stepControlMenu(void)
{
    if (((GameDisplayState *)gameDisplayState)->input.status & 0xB) {
        OVL2_DD->deviceCheckPending = 1;
        OVL2_DD->bindingEditorActive = 0;
        resetDrawSlotOffset(2, 2);
        resetDrawSlotOffset(2, 3);
        setActiveDrawSlotMask(2, 0xC);
    }
    if (OVL2_DD->bindingEditorActive == 0) {
        setControlPageTextStyle();
    }
    if (OVL2_DD->bindingEditorActive == 1) {
        if (OVL2_DD->buttonView == 0) {
            drawControlAxisLabels();
        }
        if (OVL2_DD->buttonView == 1) {
            drawControlButtonLabels();
        }
    }
    if (OVL2_DD->bindingEditorActive == 0) {
        handleControlOptionsInput();
    } else if (OVL2_DD->bindingEditorActive == 1) {
        stepControlBindingEditor();
    }
    if (OVL2_DD->deviceCheckPending != 0) {
        if (*(short *)(gameDisplayState + 0x156) == 0) {
            if (OVL2_CX->deviceKind & 4) {
                OVL2_DD->controlPage = 0;
            }
            if (OVL2_CX->deviceKind & 2) {
                OVL2_DD->controlPage = 0;
            }
            if (OVL2_CX->deviceKind & 0x10) {
                OVL2_DD->controlPage = 1;
            }
            if (OVL2_CX->deviceKind & 1) {
                OVL2_DD->controlPage = 2;
            }
            if (OVL2_CX->deviceKind & 8) {
                OVL2_DD->controlPage = 3;
            }
            if (OVL2_CX->deviceKind & 0x20) {
                OVL2_DD->controlPage = 5;
            }
            if (OVL2_DD->controlPage < 4) {
                OVL2_DD->pageReloadPending = 1;
                MENU_SELECTION_BYTES[0xB] = 4;
                OVL2_DD->deviceCheckPending = 0;
            }
            OVL2_DD->lastDeviceKind = OVL2_CX->deviceKind;
            if (OVL2_CX->deviceKind == 0) {
                OVL2_DD->controlPage = 4;
            }
            return 0;
        } else if (((GameDisplayState *)gameDisplayState)->input.status & 8) {
            MENU_SELECTION_BYTES[0xB] = 5;
        }
    } else {
        if (*(short *)(gameDisplayState + 0x156) != 0 || OVL2_CX->deviceKind != OVL2_DD->lastDeviceKind) {
            OVL2_DD->deviceCheckPending = 1;
        }
    }
    OVL2_DD->lastDeviceKind = OVL2_CX->deviceKind;
    if (OVL2_CX->deviceKind == 0) {
        OVL2_DD->controlPage = 4;
    }
    if (OVL2_DD->pageReloadPending != 0) {
        OVL2_DD->bindingEditorActive = 0;
        resetDrawSlotOffset(2, 2);
        resetDrawSlotOffset(2, 3);
        setActiveDrawSlotMask(2, 0xC);
        if (OVL2_DD->controlPage < 4) {
            uploadMenuTim(((int *)menuGraphics[0x6F])[OVL2_DD->controlPage]);
        }
        MENU_SELECTION_BYTES[0xB] = 4;
        OVL2_DD->pageReloadPending = 0;
        OVL2_DD->buttonRow = 0;
        OVL2_DD->axisRow = 0;
        OVL2_DD->axisEditStep = 0;
        OVL2_DD->buttonEditStep = 0;
        OVL2_DD->axisAction = 0;
        OVL2_DD->buttonAction = 0;
        OVL2_DD->controlRow = 0;
        loadControlMenu();
        MENU_SELECTION_BYTES[0x3E] = 0;
        MENU_SELECTION_BYTES[0x3F] = 0;
        setMenuRamp(1, 3, -1, -1);
        setMenuRamp(2, 3, -1, -1);
    } else {
        MENU_SELECTION_BYTES[0xB] = OVL2_DD->controlPage;
    }
}
