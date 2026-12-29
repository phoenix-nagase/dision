#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "ovl2/panel.h"

extern Ovl2TexRect panelLabelRects[];
extern Ovl2TexRect panelOptionRects[];
extern void setOverlayTextOrderingTable(int);

void initControlMenu(void)
{
    int i;

    panelMenuState[1] += 1;
    panelMenuState[2] = 0;
    setMenuRamp(1, 0, 0, 0);
    setMenuRamp(2, 0, 0, 0);
    setActiveDrawSlotMask(2, 0xC);
    setActiveDrawSlotMask(0, 1);
    resetDrawSlotOffset(2, 2);
    resetDrawSlotOffset(2, 3);
    uploadMenuTimBundle(*(int *)(menuGraphics[7] + 0xC));
    OVL2_DD->controlRow = 0;
    panelMenuState[0x14] = 0;
    for (i = 0; i < 4; i++) {
        (panelMenuState + i)[0x15] = 0;
    }
    OVL2_DD->deviceCheckPending = 1;
    MENU_SELECTION_BYTES[0xB] = 4;
    MENU_SELECTION_BYTES[0xA] = 0;
    setDrawSelectionByte(0x3E, 0);
    loadControlMenu();
}

void controlPage0TextNoOp(void) {
}

void setControlPage1TextStyle(void)
{
    selectOverlayFont(6);
    setOverlayTextColor(0x80, 0x80, 0x80);
}

void setControlPage2TextStyle(void)
{
    selectOverlayFont(6);
    setOverlayTextColor(0x80, 0x80, 0x80);
}

void setControlPage3TextStyle(void)
{
    int x;

    selectOverlayFont(6);
    x = 0x80;
    setOverlayTextColor(x, x, x);
}

void setControlPageTextStyle(void)
{
    if (OVL2_DD->controlPage == 0)
        controlPage0TextNoOp();
    if (OVL2_DD->controlPage == 1)
        setControlPage1TextStyle();
    if (OVL2_DD->controlPage == 2)
        setControlPage2TextStyle();
    if (OVL2_DD->controlPage == 3)
        setControlPage3TextStyle();
}

void enableOverlayTextHighlight(void)
{
    setOverlayTextHighlight(1);
}

int resolveControlButtonLabel(int arg)
{
    if (arg == 0x13) {
        if (OVL2_DD->tapHold19 == 1) {
            return 0x15;
        }
    }
    if (arg == 0xE) {
        if (OVL2_DD->tapHold14And15 == 1) {
            return 0x16;
        }
    }
    if (arg == 0xF) {
        if (OVL2_DD->tapHold14And15 == 1) {
            return 0x17;
        }
    }
    return arg;
}

void drawControlPage0ButtonLabels(void)
{
    unsigned char *p;
    unsigned char *q;
    int m;
    int i;

    p = OVL2_DD->buttonBindings[0];
    q = OVL2_DD->axes.bindings[0];
    m = 0;
    if (OVL2_DD->buttonEditStep != 0) {
        for (i = 0xA; i < 0x20; i++) {
            MENU_SELECTION_BYTES[i] = 0;
        }
        for (i = 0; i < 0xF; i++) {
            MENU_SELECTION_BYTES[p[i] + 0xA] = 1;
        }
        for (i = 0; i < 4; i++) {
            if (q[i] < 8) {
                MENU_SELECTION_BYTES[q[i] + 0xA] = 1;
                MENU_SELECTION_BYTES[q[i] + 0xB] = 1;
            }
        }
    } else {
        for (i = 0xA; i < 0x20; i++) {
            MENU_SELECTION_BYTES[i] = 0;
        }
    }
    m |= 1 << OVL2_DD->buttonRow;
    OVL2_DD->packetCursor = appendTexturedPanelQuad(0x28, 0x95, &panelLabelRects[resolveControlButtonLabel(p[0])], ((m >> 1) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad(0x28, 0xB7, &panelLabelRects[resolveControlButtonLabel(p[1])], ((m >> 2) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad(0x28, 0xD8, &panelLabelRects[resolveControlButtonLabel(p[2])], ((m >> 3) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad(0x28, 0xF9, &panelLabelRects[resolveControlButtonLabel(p[3])], ((m >> 4) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad(0x28, 0x11A, &panelLabelRects[resolveControlButtonLabel(p[4])], ((m >> 5) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad(0x28, 0x13B, &panelLabelRects[resolveControlButtonLabel(p[5])], ((m >> 6) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad(0x28, 0x15C, &panelLabelRects[resolveControlButtonLabel(p[6])], ((m >> 7) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad(0xFC, 0x8A, &panelLabelRects[resolveControlButtonLabel(p[7])], ((m >> 8) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad(0xFC, 0xA9, &panelLabelRects[resolveControlButtonLabel(p[8])], ((m >> 9) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad(0xFC, 0xC7, &panelLabelRects[resolveControlButtonLabel(p[9])], ((m >> 10) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad(0xFC, 0xE5, &panelLabelRects[resolveControlButtonLabel(p[10])], ((m >> 11) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad(0xFC, 0x103, &panelLabelRects[resolveControlButtonLabel(p[11])], ((m >> 12) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad(0xFC, 0x121, &panelLabelRects[resolveControlButtonLabel(p[12])], ((m >> 13) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad(0xFC, 0x13F, &panelLabelRects[resolveControlButtonLabel(p[13])], ((m >> 14) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad(0xFC, 0x15D, &panelLabelRects[resolveControlButtonLabel(p[14])], ((m >> 15) & 1) + 1, OVL2_DD->packetCursor);
}

void drawControlPage1ButtonLabels(void)
{
    unsigned char *p;
    int m;

    p = OVL2_DD->buttonBindings[1];
    m = 1 << OVL2_DD->buttonRow;
    OVL2_DD->packetCursor = appendTexturedPanelQuad(0x28, 0xB7, &panelLabelRects[resolveControlButtonLabel(p[1])], ((m >> 1) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad(0x28, 0xD8, &panelLabelRects[resolveControlButtonLabel(p[2])], ((m >> 2) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad(0x28, 0xF9, &panelLabelRects[resolveControlButtonLabel(p[3])], ((m >> 3) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad(0x28, 0x11A, &panelLabelRects[resolveControlButtonLabel(p[4])], ((m >> 4) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad(0x28, 0x13B, &panelLabelRects[resolveControlButtonLabel(p[5])], ((m >> 5) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad(0xFC, 0xB7, &panelLabelRects[resolveControlButtonLabel(p[8])], ((m >> 6) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad(0xFC, 0xD8, &panelLabelRects[resolveControlButtonLabel(p[9])], ((m >> 7) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad(0xFC, 0xF9, &panelLabelRects[resolveControlButtonLabel(p[10])], ((m >> 8) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad(0xFC, 0x11A, &panelLabelRects[resolveControlButtonLabel(p[11])], ((m >> 9) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad(0xFC, 0x13B, &panelLabelRects[resolveControlButtonLabel(p[12])], ((m >> 10) & 1) + 1, OVL2_DD->packetCursor);
}

void drawControlPage2ButtonLabels(void)
{
    unsigned char *p;
    int m;

    p = OVL2_DD->buttonBindings[2];
    m = 1 << OVL2_DD->buttonRow;
    OVL2_DD->packetCursor = appendTexturedPanelQuad(0x28, 0xA0, &panelLabelRects[resolveControlButtonLabel(p[0])], ((m >> 1) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad(0x28, 0xC1, &panelLabelRects[resolveControlButtonLabel(p[1])], ((m >> 2) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad(0x28, 0xE2, &panelLabelRects[resolveControlButtonLabel(p[2])], ((m >> 3) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad(0x28, 0x103, &panelLabelRects[resolveControlButtonLabel(p[3])], ((m >> 4) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad(0x28, 0x124, &panelLabelRects[resolveControlButtonLabel(p[4])], ((m >> 5) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad(0x28, 0x145, &panelLabelRects[resolveControlButtonLabel(p[5])], ((m >> 6) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad(0xFC, 0x95, &panelLabelRects[resolveControlButtonLabel(p[7])], ((m >> 7) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad(0xFC, 0xB4, &panelLabelRects[resolveControlButtonLabel(p[8])], ((m >> 8) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad(0xFC, 0xD3, &panelLabelRects[resolveControlButtonLabel(p[9])], ((m >> 9) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad(0xFC, 0xF2, &panelLabelRects[resolveControlButtonLabel(p[10])], ((m >> 10) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad(0xFC, 0x111, &panelLabelRects[resolveControlButtonLabel(p[11])], ((m >> 11) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad(0xFC, 0x130, &panelLabelRects[resolveControlButtonLabel(p[12])], ((m >> 12) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad(0xFC, 0x14F, &panelLabelRects[resolveControlButtonLabel(p[14])], ((m >> 13) & 1) + 1, OVL2_DD->packetCursor);
}

void drawControlPage3ButtonLabels(void)
{
    unsigned char *p;
    int m;

    p = OVL2_DD->buttonBindings[3];
    m = 1 << OVL2_DD->buttonRow;
    OVL2_DD->packetCursor = appendTexturedPanelQuad(0x29, 0x96, &panelLabelRects[resolveControlButtonLabel(p[1])], ((m >> 1) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad(0x29, 0xB5, &panelLabelRects[resolveControlButtonLabel(p[8])], ((m >> 2) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad(0x29, 0xEE, &panelLabelRects[resolveControlButtonLabel(p[0])], ((m >> 3) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad(0x29, 0x10C, &panelLabelRects[resolveControlButtonLabel(p[7])], ((m >> 4) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad(0x29, 0x154, &panelLabelRects[resolveControlButtonLabel(p[14])], ((m >> 5) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad(0x90, 0x91, &panelLabelRects[resolveControlButtonLabel(p[2])], ((m >> 6) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad(0x90, 0xB1, &panelLabelRects[resolveControlButtonLabel(p[3])], ((m >> 7) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad(0x90, 0xD0, &panelLabelRects[resolveControlButtonLabel(p[4])], ((m >> 8) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad(0x90, 0xF1, &panelLabelRects[resolveControlButtonLabel(p[5])], ((m >> 9) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad(0xFC, 0x96, &panelLabelRects[resolveControlButtonLabel(p[11])], ((m >> 10) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad(0xFC, 0xB5, &panelLabelRects[resolveControlButtonLabel(p[12])], ((m >> 11) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad(0xFC, 0xEE, &panelLabelRects[resolveControlButtonLabel(p[10])], ((m >> 12) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad(0xFC, 0x10C, &panelLabelRects[resolveControlButtonLabel(p[9])], ((m >> 13) & 1) + 1, OVL2_DD->packetCursor);
    if (getMenuRampState(6) == 2) {
        setOverlayTextOrderingTable((int)OVL2_GS->activeOrderingTable);
    }
    setOverlayTextOrderingTable(-1);
}

void drawControlButtonLabels(void)
{
    if (OVL2_DD->controlPage == 0)
        drawControlPage0ButtonLabels();
    if (OVL2_DD->controlPage == 1)
        drawControlPage1ButtonLabels();
    if (OVL2_DD->controlPage == 2)
        drawControlPage2ButtonLabels();
    if (OVL2_DD->controlPage == 3)
        drawControlPage3ButtonLabels();
}

void drawControlPage0AxisLabels(void)
{
    unsigned short pos[4];
    int d[4];
    unsigned char *p;
    unsigned char *q;
    int m;

    p = OVL2_DD->axes.bindings[0];
    q = OVL2_DD->axes.reversed[0];
    m = 0;
    switch (p[0]) {
    case 0:
    case 6:
    case 8:
        d[0] = q[0];
        break;
    default:
        d[0] = 0;
        break;
    }
    switch (p[1]) {
    case 0:
    case 6:
    case 8:
        d[1] = q[1];
        break;
    default:
        d[1] = 0;
        break;
    }
    switch (p[2]) {
    case 0:
    case 6:
    case 8:
        d[2] = q[2];
        break;
    default:
        d[2] = 0;
        break;
    }
    switch (p[3]) {
    case 0:
    case 6:
    case 8:
        d[3] = q[3];
        break;
    default:
        d[3] = 0;
        break;
    }
    m |= 1 << OVL2_DD->axisRow;
    getDrawSlotOffset(2, 9, pos);
    OVL2_DD->packetCursor = appendTexturedPanelQuad((short)(pos[0] + 0x2D), 0x9B, &panelOptionRects[p[0] + d[0]], ((m >> 1) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad((short)(pos[0] + 0x2D), 0x130, &panelOptionRects[p[0] + (1 - d[0])], ((m >> 1) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad((short)(pos[0] - 1), 0xE7, &panelOptionRects[p[1] + d[1]], ((m >> 2) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad((short)(pos[0] + 0x52), 0xE7, &panelOptionRects[p[1] + (1 - d[1])], ((m >> 2) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad((short)(pos[0] + 0xEB), 0x9B, &panelOptionRects[p[2] + d[2]], ((m >> 3) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad((short)(pos[0] + 0xEB), 0x130, &panelOptionRects[p[2] + (1 - d[2])], ((m >> 3) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad((short)(pos[0] + 0xBC), 0xE7, &panelOptionRects[p[3] + d[3]], ((m >> 4) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad((short)(pos[0] + 0x10F), 0xE7, &panelOptionRects[p[3] + (1 - d[3])], ((m >> 4) & 1) + 1, OVL2_DD->packetCursor);
}

void drawControlPage1AxisLabels(void)
{
    unsigned char *options;
    unsigned char *direction;
    int mask;
    int other;
    int swap;
    void *next;
    int style;

    options = OVL2_DD->axes.bindings[1];
    direction = OVL2_DD->axes.reversed[1];
    mask = 0;
    switch (options[3]) {
    case 0:
    case 6:
    case 8:
        swap = direction[0];
        break;
    default:
        swap = 0;
        break;
    }
    mask |= 1U << OVL2_DD->axisRow;
    style = ((mask >> 4) & 1) + 1;
    next = appendTexturedPanelQuad(0x28, 0x14F, panelOptionRects + (options[3] + swap), style, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = next;
    other = options[3] + 1;
    other -= swap;
    next = appendTexturedPanelQuad(0x7A, 0x14F, panelOptionRects + other, style, next);
    OVL2_DD->packetCursor = next;
}

void drawControlPage3AxisLabels(void)
{
    unsigned short pos[4];
    int d[4];
    unsigned char *p;
    unsigned char *q;
    int m;

    p = OVL2_DD->axes.bindings[3];
    q = OVL2_DD->axes.reversed[3];
    m = 0;
    switch (p[0]) {
    case 0:
    case 6:
    case 8:
        d[0] = q[0];
        break;
    default:
        d[0] = 0;
        break;
    }
    switch (p[1]) {
    case 0:
    case 6:
    case 8:
        d[1] = q[1];
        break;
    default:
        d[1] = 0;
        break;
    }
    switch (p[2]) {
    case 0:
    case 6:
    case 8:
        d[2] = q[2];
        break;
    default:
        d[2] = 0;
        break;
    }
    switch (p[3]) {
    case 0:
    case 6:
    case 8:
        d[3] = q[3];
        break;
    default:
        d[3] = 0;
        break;
    }
    m |= 1 << OVL2_DD->axisRow;
    getDrawSlotOffset(2, 0xB, pos);
    OVL2_DD->packetCursor = appendTexturedPanelQuad((short)(pos[0] + 0x2D), 0x9B, &panelOptionRects[p[0] + d[0]], ((m >> 1) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad((short)(pos[0] + 0x2D), 0x130, &panelOptionRects[p[0] + (1 - d[0])], ((m >> 1) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad((short)(pos[0] - 1), 0xE7, &panelOptionRects[p[1] + d[1]], ((m >> 2) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad((short)(pos[0] + 0x52), 0xE7, &panelOptionRects[p[1] + (1 - d[1])], ((m >> 2) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad((short)(pos[0] + 0xEB), 0x9B, &panelOptionRects[p[2] + d[2]], ((m >> 3) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad((short)(pos[0] + 0xEB), 0x130, &panelOptionRects[p[2] + (1 - d[2])], ((m >> 3) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad((short)(pos[0] + 0xBC), 0xE7, &panelOptionRects[p[3] + d[3]], ((m >> 4) & 1) + 1, OVL2_DD->packetCursor);
    OVL2_DD->packetCursor = appendTexturedPanelQuad((short)(pos[0] + 0x10F), 0xE7, &panelOptionRects[p[3] + (1 - d[3])], ((m >> 4) & 1) + 1, OVL2_DD->packetCursor);
}

void drawControlAxisLabels(void) {
    if (OVL2_DD->controlPage == 0) {
        drawControlPage0AxisLabels();
    }
    if (OVL2_DD->controlPage == 1) {
        drawControlPage1AxisLabels();
    }
    if (OVL2_DD->controlPage == 3) {
        drawControlPage3AxisLabels();
    }
}

void openControlBindingEditor(void)
{
    int i;

    OVL2_DD->bindingEditorActive = 1;
    OVL2_DD->axisRow = 0;
    OVL2_DD->buttonRow = 0;
    for (i = 0; i < 0xF; i++) {
        (*(char **)((char *)menuGridState + 0x5C))[i + 8] = 0;
    }
    if (OVL2_DD->controlPage == 0) {
        resetDrawSlotOffset(2, 4);
        if (OVL2_DD->buttonView == 0) {
            resetDrawSlotOffset(2, 9);
            setActiveDrawSlotMask(2, 0x210);
        } else {
            resetDrawSlotOffset(2, 5);
            setActiveDrawSlotMask(2, 0x30);
        }
    }
    if (OVL2_DD->controlPage == 1) {
        resetDrawSlotOffset(2, 4);
        if (OVL2_DD->buttonView == 0) {
            resetDrawSlotOffset(2, 0xA);
            setActiveDrawSlotMask(2, 0x410);
        } else {
            resetDrawSlotOffset(2, 6);
            setActiveDrawSlotMask(2, 0x50);
        }
    }
    if (OVL2_DD->controlPage == 2) {
        resetDrawSlotOffset(2, 4);
        resetDrawSlotOffset(2, 7);
        setActiveDrawSlotMask(2, 0x90);
        OVL2_DD->buttonView = 1;
    }
    if (OVL2_DD->controlPage == 3) {
        resetDrawSlotOffset(2, 4);
        if (OVL2_DD->buttonView == 0) {
            resetDrawSlotOffset(2, 0xB);
            setActiveDrawSlotMask(2, 0x810);
        } else {
            resetDrawSlotOffset(2, 8);
            setActiveDrawSlotMask(2, 0x110);
        }
        setMenuRamp(4, 2, 0xA, 0xA);
        setMenuRamp(5, 2, 0xA, 0xA);
        setMenuRamp(6, 0, 0, 0);
        setMenuRamp(7, 0, 0, 0);
        setMenuRamp(2, 0, 0, 0);
    }
    setMenuRamp(1, 0, 0, 0);
}

/* PROTO: integer result for retail branch scheduling. Callers must ignore fallthrough. */
int handleControlOptionsInput(void)
{
    int n;

    n = OVL2_DD->controlPage;
    if (n == 2 && (unsigned short)(OVL2_DD->controlRow - 2) < 2) {
        OVL2_DD->controlRow = 0;
    }
    if ((OVL2_CX->pressed & 0x40) && (OVL2_CX->held & 0x2F) == 0 && OVL2_DD->controlRow != 4) {
        playGameSample(0x3C);
        OVL2_CX->pressed = 0;
        OVL2_DD->controlRow = 4;
        OVL2_DD->axisRow = 0;
        OVL2_DD->buttonRow = 0;
    }
    if (n < 4) {
        if (OVL2_CX->pressedOrRepeat & 2) {
            playGameSample(0x3D);
            if (OVL2_DD->controlRow < 4) {
                OVL2_DD->controlRow++;
            } else {
                OVL2_DD->controlRow = 0;
            }
            if (n == 2 && OVL2_DD->controlRow == 2) {
                OVL2_DD->controlRow += 2;
            }
        }
        if (OVL2_CX->pressedOrRepeat & 1) {
            playGameSample(0x3D);
            if (OVL2_DD->controlRow > 0) {
                OVL2_DD->controlRow--;
            } else {
                OVL2_DD->controlRow = 4;
            }
            if (n == 2 && OVL2_DD->controlRow == 3) {
                OVL2_DD->controlRow -= 2;
            }
        }
    } else {
        OVL2_DD->controlRow = 0;
    }
    if (OVL2_CX->pressedOrRepeat & 8) {
        if (OVL2_DD->controlRow < 4) {
            playGameSample(0x3D);
        }
        if (OVL2_DD->controlRow == 0 && n < 4) {
            openControlBindingEditor();
        }
        if (OVL2_DD->controlRow == 1) {
            panelMenuState[0x14] = 1 - panelMenuState[0x14];
        }
        if (OVL2_DD->controlRow == 2) {
            if ((panelMenuState + n)[0x15] < 2) {
                (panelMenuState + n)[0x15]++;
            } else {
                (panelMenuState + n)[0x15] = 0;
            }
        }
        if (OVL2_DD->controlRow == 3) {
            if (panelMenuState[0x1B] < 2) {
                panelMenuState[0x1B]++;
            } else {
                panelMenuState[0x1B] = 0;
            }
        }
    }
    if (OVL2_CX->pressedOrRepeat & 4) {
        if (OVL2_DD->controlRow < 4) {
            playGameSample(0x3D);
        }
        if (OVL2_DD->controlRow == 0 && n < 4) {
            openControlBindingEditor();
        }
        if (OVL2_DD->controlRow == 1) {
            panelMenuState[0x14] = 1 - panelMenuState[0x14];
        }
        if (OVL2_DD->controlRow == 2) {
            if ((panelMenuState + n)[0x15] != 0) {
                (panelMenuState + n)[0x15]--;
            } else {
                (panelMenuState + n)[0x15] = 2;
            }
        }
        if (OVL2_DD->controlRow == 3) {
            if (panelMenuState[0x1B] != 0) {
                panelMenuState[0x1B]--;
            } else {
                panelMenuState[0x1B] = 2;
            }
        }
    }
    if ((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0 && OVL2_DD->controlRow == 4) {
        applyControlMenu();
        playGameSample(0x3C);
        if (n == 0 || n == 2) {
            initDrawSlotMotion(0, 1);
            panelMenuState[0] = 0;
        }
        if (n == 1 || n == 3) {
            setActiveDrawSlotMask(2, 8);
            panelMenuState[0] = 2;
        }
        panelMenuState[1] = 0;
    }
    if ((OVL2_CX->pressed & 0x20) && (OVL2_CX->held & 0x5F) == 0) {
        playGameSample(0x3B);
        initDrawSlotMotion(0, 1);
        panelMenuState[0] = 0;
        panelMenuState[1] = 0;
        OVL2_CX->pressed = 0;
    }
    MENU_SELECTION_BYTES[1] = OVL2_DD->controlRow;
    if (panelMenuState[0x14] == 0) {
        if (OVL2_DD->controlRow == 1) {
            MENU_SELECTION_BYTES[2] = 2;
        } else {
            MENU_SELECTION_BYTES[2] = 0;
        }
    } else {
        MENU_SELECTION_BYTES[2] = 1;
    }
    if (panelMenuState[0x14] == 1) {
        if (OVL2_DD->controlRow == 1) {
            MENU_SELECTION_BYTES[3] = 2;
        } else {
            MENU_SELECTION_BYTES[3] = 0;
        }
    } else {
        MENU_SELECTION_BYTES[3] = 1;
    }
    if ((panelMenuState + n)[0x15] == 0) {
        if (OVL2_DD->controlRow == 2) {
            MENU_SELECTION_BYTES[4] = 2;
        } else {
            MENU_SELECTION_BYTES[4] = 0;
        }
    } else {
        MENU_SELECTION_BYTES[4] = 1;
    }
    if ((panelMenuState + n)[0x15] == 1) {
        if (OVL2_DD->controlRow == 2) {
            MENU_SELECTION_BYTES[5] = 2;
        } else {
            MENU_SELECTION_BYTES[5] = 0;
        }
    } else {
        MENU_SELECTION_BYTES[5] = 1;
    }
    if ((panelMenuState + n)[0x15] == 2) {
        if (OVL2_DD->controlRow == 2) {
            MENU_SELECTION_BYTES[6] = 2;
        } else {
            MENU_SELECTION_BYTES[6] = 0;
        }
    } else {
        MENU_SELECTION_BYTES[6] = 1;
    }
    if (panelMenuState[0x1B] == 0) {
        if (OVL2_DD->controlRow == 3) {
            MENU_SELECTION_BYTES[7] = 2;
        } else {
            MENU_SELECTION_BYTES[7] = 0;
        }
    } else {
        MENU_SELECTION_BYTES[7] = 1;
    }
    if (panelMenuState[0x1B] == 1) {
        if (OVL2_DD->controlRow == 3) {
            MENU_SELECTION_BYTES[0x22] = 2;
        } else {
            MENU_SELECTION_BYTES[0x22] = 0;
        }
    } else {
        MENU_SELECTION_BYTES[0x22] = 1;
    }
    if (panelMenuState[0x1B] == 2) {
        if (OVL2_DD->controlRow == 3) {
            MENU_SELECTION_BYTES[9] = 2;
        } else {
            MENU_SELECTION_BYTES[9] = 0;
        }
    } else {
        MENU_SELECTION_BYTES[9] = 1;
    }
    if (OVL2_DD->controlRow == 4) {
        MENU_SELECTION_BYTES[0xA] = 2;
    } else {
        MENU_SELECTION_BYTES[0xA] = 0;
    }
    if (n == 0 || n == 1 || n == 3) {
        MENU_SELECTION_BYTES[0xC] = 0;
        MENU_SELECTION_BYTES[0xD] = 0;
        MENU_SELECTION_BYTES[0xE] = 0;
    }
    if (n == 2) {
        MENU_SELECTION_BYTES[0xC] = 0;
        MENU_SELECTION_BYTES[0xD] = 1;
        MENU_SELECTION_BYTES[0xE] = 1;
        MENU_SELECTION_BYTES[4] = 1;
        MENU_SELECTION_BYTES[5] = 1;
        MENU_SELECTION_BYTES[6] = 1;
        MENU_SELECTION_BYTES[7] = 1;
        MENU_SELECTION_BYTES[0x22] = 1;
        MENU_SELECTION_BYTES[9] = 1;
    }
    if (n == 4 || n == 5) {
        MENU_SELECTION_BYTES[0xC] = 1;
        MENU_SELECTION_BYTES[0xD] = 1;
        MENU_SELECTION_BYTES[0xE] = 1;
        MENU_SELECTION_BYTES[2] = 1;
        MENU_SELECTION_BYTES[3] = 1;
        MENU_SELECTION_BYTES[4] = 1;
        MENU_SELECTION_BYTES[5] = 1;
        MENU_SELECTION_BYTES[6] = 1;
        MENU_SELECTION_BYTES[7] = 1;
        MENU_SELECTION_BYTES[0x22] = 1;
        MENU_SELECTION_BYTES[9] = 1;
    }
    if (n < 4) {
        if (OVL2_DD->controlRow == 0) {
            MENU_SELECTION_BYTES[0x14] = 0;
        }
        if (OVL2_DD->controlRow == 1) {
            MENU_SELECTION_BYTES[0x14] = panelMenuState[0x14] + 1;
        }
        if (OVL2_DD->controlRow == 2) {
            MENU_SELECTION_BYTES[0x14] = (panelMenuState + n)[0x15] + 3;
        }
        if (OVL2_DD->controlRow == 3) {
            MENU_SELECTION_BYTES[0x14] = panelMenuState[0x1B] + 0x65;
        }
        if (OVL2_DD->controlRow == 4) {
            if (n == 1) {
                MENU_SELECTION_BYTES[0x14] = 9;
            } else {
                MENU_SELECTION_BYTES[0x14] = 8;
            }
        }
    } else {
        if (n == 4) {
            MENU_SELECTION_BYTES[0x14] = 0x56;
        } else if (n == 5) {
            MENU_SELECTION_BYTES[0x14] = 0x57;
        }
    }
}

void switchControlBindingView(void)
{
    switch (OVL2_DD->controlPage) {
    case 0:
        if (OVL2_DD->buttonView == 0) {
            resetDrawSlotOffset(2, 5);
            setActiveDrawSlotMask(2, 0x30);
        }
        if (OVL2_DD->buttonView == 1) {
            resetDrawSlotOffset(2, 9);
            setActiveDrawSlotMask(2, 0x210);
        }
        break;
    case 1:
        if (OVL2_DD->buttonView == 0) {
            resetDrawSlotOffset(2, 6);
            setActiveDrawSlotMask(2, 0x50);
        }
        if (OVL2_DD->buttonView == 1) {
            resetDrawSlotOffset(2, 0xA);
            setActiveDrawSlotMask(2, 0x410);
        }
        break;
    case 2:
        OVL2_DD->buttonView = 0;
        break;
    case 3:
        if (OVL2_DD->buttonView == 0) {
            resetDrawSlotOffset(2, 8);
            setActiveDrawSlotMask(2, 0x110);
        }
        if (OVL2_DD->buttonView == 1) {
            resetDrawSlotOffset(2, 0xB);
            setActiveDrawSlotMask(2, 0x810);
        }
        break;
    }
    OVL2_DD->buttonView = 1 - OVL2_DD->buttonView;
}
