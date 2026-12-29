#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "ovl2/panel.h"

void initControlCalibration(unsigned char *context)
{
    int t;
    int i;

    for (i = 0; i < 4; i++) {
        OVL2_DD->axisHigh[i] = 0x88;
        OVL2_DD->axisLow[i] = 0x80;
        (panelMenuState + i)[0xF4] = 0x10;
        (panelMenuState + i)[0xF8] = 0xF0;
    }
    panelMenuState[0x11A] = 0xF0;
    panelMenuState[0x11B] = 0x6E;
    panelMenuState[0x11C] = 0;
    panelMenuState[0x11E] = 0xF0;
    panelMenuState[0x11F] = 0x6E;
    panelMenuState[0x120] = 0;
    panelMenuState[0x11D] = panelMenuState[0x121] = 0;
    t = panelMenuState[1];
    OVL2_DD->calibrationStep = 0;
    panelMenuState[1] = t + 1;
}

extern POLY_G3 *emitMenuGouraudTriangle(Ovl2PolySrcG3 *, POLY_G3 *, u_long *);
/* Both calibration banks store lo, middle and high samples per axis. */
typedef struct { u8 lo, mid, hi, pad; } Ovl2CalRec;

static inline int calibrationOffset(int sample)
{
    return (sample - 0x80) * 70 / 128;
}

void updateAxisCalibration(void)
{
    /* Retail leaves line.abe at sp+0x1B untouched. emitMenuLinePair reads
       the existing byte for both packets. See docs/runtime.md. */
    Ovl2PrimSrc2 line;
    int high;
    int low;
    Ovl2CalRec *saved;
    Ovl2PolySrcG4 *g;
    int axis;

    g = &OVL2_DD->gradient;
    axis = OVL2_CX->rawAxes[1];
    /* Mode 1 starts at step 0 and advances only to 1 and 2. */
    switch (OVL2_DD->calibrationStep) {
    case 0:
        if (axis >= 0x80) {
            high = calibrationOffset(axis);
            low = 0;
        } else {
            high = 0;
            low = calibrationOffset(axis);
        }
        if ((OVL2_CX->pressed & 0x40) && axis > 0x90) {
            playGameSample(0x3C);
            OVL2_DD->axisHigh[1] = axis;
            OVL2_DD->calibrationStep = 1;
        }
        break;
    case 1:
        if (axis >= 0x80) {
            high = calibrationOffset(OVL2_DD->axisHigh[1]);
            low = 0;
        } else {
            high = calibrationOffset(OVL2_DD->axisHigh[1]);
            low = calibrationOffset(axis);
        }
        if ((OVL2_CX->pressed & 0x40) && axis < 0x70) {
            playGameSample(0x3C);
            OVL2_DD->axisLow[1] = axis;
            OVL2_DD->calibrationStep = 2;
        }
        break;
    case 2:
        high = calibrationOffset(OVL2_DD->axisHigh[1]);
        low = calibrationOffset(OVL2_DD->axisLow[1]);
        if (OVL2_CX->pressed & 0x40) {
            playGameSample(0x3C);
            saved = (Ovl2CalRec *)(gameDisplayState + 0x30C);
            saved[1].lo = OVL2_DD->axisLow[1];
            saved[1].mid = gameDisplayState[0x64];
            saved[1].hi = OVL2_DD->axisHigh[1];
            panelMenuState[0] = 0;
            panelMenuState[1] = 0;
            resetDrawSlotOffset(2, 0);
            initDrawSlotMotion(0, 1);
        }
        break;
    }

    MENU_SELECTION_BYTES[0x14] = panelMenuState[0xFC] + 0x4A;

    line.r = 0x80;
    line.g = 0x80;
    line.b = 0x80;
    line.x0 = 0x82;
    line.y0 = 0x28;
    line.x1 = 0x96;
    line.y1 = 0x28;
    OVL2_DD->packetCursor = emitMenuLinePair(&line, OVL2_DD->packetCursor, OVL2_GS->activeOrderingTable);
    line.x0 = 0x82;
    line.y0 = 0x6E;
    line.x1 = 0x96;
    line.y1 = 0x6E;
    OVL2_DD->packetCursor = emitMenuLinePair(&line, OVL2_DD->packetCursor, OVL2_GS->activeOrderingTable);
    line.x0 = 0x82;
    line.y0 = 0xB4;
    line.x1 = 0x96;
    line.y1 = 0xB4;
    OVL2_DD->packetCursor = emitMenuLinePair(&line, OVL2_DD->packetCursor, OVL2_GS->activeOrderingTable);
    line.x0 = 0x82;
    line.y0 = 0x28;
    line.x1 = 0x82;
    line.y1 = 0xB4;
    OVL2_DD->packetCursor = emitMenuLinePair(&line, OVL2_DD->packetCursor, OVL2_GS->activeOrderingTable);
    line.x0 = 0x96;
    line.y0 = 0x28;
    line.x1 = 0x96;
    line.y1 = 0xB4;
    OVL2_DD->packetCursor = emitMenuLinePair(&line, OVL2_DD->packetCursor, OVL2_GS->activeOrderingTable);

    line.x0 = 0xAA;
    line.y0 = 0x28;
    line.x1 = 0xBE;
    line.y1 = 0x28;
    OVL2_DD->packetCursor = emitMenuLinePair(&line, OVL2_DD->packetCursor, OVL2_GS->activeOrderingTable);
    line.x0 = 0xAA;
    line.y0 = 0x6E;
    line.x1 = 0xBE;
    line.y1 = 0x6E;
    OVL2_DD->packetCursor = emitMenuLinePair(&line, OVL2_DD->packetCursor, OVL2_GS->activeOrderingTable);
    line.x0 = 0xAA;
    line.y0 = 0xB4;
    line.x1 = 0xBE;
    line.y1 = 0xB4;
    OVL2_DD->packetCursor = emitMenuLinePair(&line, OVL2_DD->packetCursor, OVL2_GS->activeOrderingTable);
    line.x0 = 0xAA;
    line.y0 = 0x28;
    line.x1 = 0xAA;
    line.y1 = 0xB4;
    OVL2_DD->packetCursor = emitMenuLinePair(&line, OVL2_DD->packetCursor, OVL2_GS->activeOrderingTable);
    line.x0 = 0xBE;
    line.y0 = 0x28;
    line.x1 = 0xBE;
    line.y1 = 0xB4;
    OVL2_DD->packetCursor = emitMenuLinePair(&line, OVL2_DD->packetCursor, OVL2_GS->activeOrderingTable);

    g->x0 = 0x82;
    g->y0 = 0x6E;
    g->x1 = 0x96;
    g->y1 = 0x6E;
    g->x2 = 0x82;
    g->y2 = high + 0x6E;
    g->x3 = 0x96;
    g->y3 = high + 0x6E;
    g->r2 = 0x40;
    g->g2 = 0x37;
    g->b2 = 0;
    g->r3 = 0x40;
    g->g3 = 0x37;
    g->b3 = 0;
    OVL2_DD->packetCursor = emitMenuGouraudQuad(g, OVL2_DD->packetCursor, OVL2_GS->activeOrderingTable);

    g->x0 = 0x82;
    g->y0 = 0x6E;
    g->x1 = 0x96;
    g->y1 = 0x6E;
    g->x2 = 0x82;
    g->y2 = low + 0x6E;
    g->x3 = 0x96;
    g->y3 = low + 0x6E;
    OVL2_DD->packetCursor = emitMenuGouraudQuad(g, OVL2_DD->packetCursor, OVL2_GS->activeOrderingTable);

    g->x0 = 0xAA;
    g->y0 = 0x6E;
    g->x1 = 0xBE;
    g->y1 = 0x6E;
    g->x2 = 0xAA;
    g->y2 = -low + 0x6E;
    g->y3 = -low + 0x6E;
    g->x3 = 0xBE;
    OVL2_DD->packetCursor = emitMenuGouraudQuad(g, OVL2_DD->packetCursor, OVL2_GS->activeOrderingTable);

    g->x0 = 0xAA;
    g->y0 = 0x6E;
    g->x1 = 0xBE;
    g->y1 = 0x6E;
    g->x2 = 0xAA;
    g->y2 = -high + 0x6E;
    g->y3 = -high + 0x6E;
    g->x3 = 0xBE;
    OVL2_DD->packetCursor = emitMenuGouraudQuad(g, OVL2_DD->packetCursor, OVL2_GS->activeOrderingTable);

    axis = calibrationOffset(OVL2_CX->rawAxes[1]);

    g->x0 = 0x82;
    g->y0 = axis + 0x6E;
    g->x1 = 0x78;
    g->y1 = axis + 0x64;
    g->x2 = 0x78;
    g->y2 = axis + 0x78;
    OVL2_DD->packetCursor = emitMenuGouraudTriangle((Ovl2PolySrcG3 *)g, OVL2_DD->packetCursor, OVL2_GS->activeOrderingTable);

    g->x0 = 0xBE;
    g->y0 = 0x6E - axis;
    g->x1 = 0xC8;
    g->y1 = 0x64 - axis;
    g->x2 = 0xC8;
    g->y2 = 0x78 - axis;
    OVL2_DD->packetCursor = emitMenuGouraudTriangle((Ovl2PolySrcG3 *)g, OVL2_DD->packetCursor, OVL2_GS->activeOrderingTable);
}

#define G3_D9994 ((Ovl2PolySrcG3 *)g)

void updateFourAxisCalibration(void)
{
    struct { Ovl2LineSrc4 s; u8 f14; } l;
    u8 *d;
    Ovl2PolySrcG4 *g;
    int i;
    short v;
    Ovl2CalRec *r;

    d = panelMenuState;
    g = (Ovl2PolySrcG4 *)(d + 0x10A);
    g->r0 = 0x80;
    g->g0 = 0x80;
    g->b0 = 0x80;
    g->r1 = 0x80;
    g->g1 = 0x80;
    g->b1 = 0x80;
    g->r2 = 0x80;
    g->g2 = 0x80;
    g->b2 = 0x80;
    g->r3 = 0x80;
    g->g3 = 0x80;
    g->b3 = 0x80;
    {
        int sx, sy;
        int x;

        sx = (OVL2_CX->rawAxes[3] - 0x80) * 0x23 / 128;
        x = sx + 0x69;
        sy = (OVL2_CX->rawAxes[2] - 0x80) * 0x46 / 128;
        g->x0 = x;
        g->y0 = sy + 0x68;
        g->x1 = sx + 0x6c;
        g->y1 = sy + 0x6E;
        g->x2 = sx + 0x66;
        g->y2 = sy + 0x6E;
        g->x3 = x;
        g->y3 = sy + 0x74;
        OVL2_DD->packetCursor = emitMenuGouraudQuad(g, OVL2_DD->packetCursor, OVL2_GS->activeOrderingTable);
    }
    {
        int sx, sy;
        int x;

        sx = (OVL2_CX->rawAxes[1] - 0x80) * 0x23 / 128;
        x = sx + 0xD7;
        sy = (OVL2_CX->rawAxes[0] - 0x80) * 0x46 / 128;
        g->x0 = x;
        g->y0 = sy + 0x68;
        g->x1 = sx + 0xda;
        g->y1 = sy + 0x6E;
        g->x2 = sx + 0xd4;
        g->y2 = sy + 0x6E;
        g->x3 = x;
        g->y3 = sy + 0x74;
        OVL2_DD->packetCursor = emitMenuGouraudQuad(g, OVL2_DD->packetCursor, OVL2_GS->activeOrderingTable);
    }
    for (i = 0; i < 4; i++) {
        v = ((short *)gameDisplayState)[i + 0x31];
        if (v < OVL2_DD->axisLow[i])
            OVL2_DD->axisLow[i] = v;
        if (OVL2_DD->axisHigh[i] < v)
            OVL2_DD->axisHigh[i] = v;
    }
    G3_D9994->r0 = 0xF0;
    G3_D9994->g0 = 0x6E;
    G3_D9994->b0 = 0;
    G3_D9994->r1 = 0x40;
    G3_D9994->g1 = 0x37;
    G3_D9994->b1 = 0;
    G3_D9994->r2 = 0x40;
    G3_D9994->g2 = 0x37;
    G3_D9994->b2 = 0;
    G3_D9994->x0 = 0x69;
    G3_D9994->y0 = 0x6E;
    G3_D9994->x1 = 0x69;
    G3_D9994->y1 = OVL2_DD->axisLow[2] * 0x8C / 256 + 0x28;
    G3_D9994->x2 = OVL2_DD->axisHigh[3] * 0x46 / 256 + 0x46;
    G3_D9994->y2 = 0x6E;
    OVL2_DD->packetCursor = emitMenuGouraudTriangle(G3_D9994, OVL2_DD->packetCursor, OVL2_GS->activeOrderingTable);
    G3_D9994->x0 = 0x69;
    G3_D9994->y0 = 0x6E;
    G3_D9994->x1 = 0x69;
    G3_D9994->y1 = OVL2_DD->axisHigh[2] * 0x8C / 256 + 0x28;
    G3_D9994->x2 = OVL2_DD->axisHigh[3] * 0x46 / 256 + 0x46;
    G3_D9994->y2 = 0x6E;
    OVL2_DD->packetCursor = emitMenuGouraudTriangle(G3_D9994, OVL2_DD->packetCursor, OVL2_GS->activeOrderingTable);
    G3_D9994->x0 = 0x69;
    G3_D9994->y0 = 0x6E;
    G3_D9994->x1 = 0x69;
    G3_D9994->y1 = OVL2_DD->axisHigh[2] * 0x8C / 256 + 0x28;
    G3_D9994->x2 = OVL2_DD->axisLow[3] * 0x46 / 256 + 0x46;
    G3_D9994->y2 = 0x6E;
    OVL2_DD->packetCursor = emitMenuGouraudTriangle(G3_D9994, OVL2_DD->packetCursor, OVL2_GS->activeOrderingTable);
    G3_D9994->x0 = 0x69;
    G3_D9994->y0 = 0x6E;
    G3_D9994->x1 = 0x69;
    G3_D9994->y1 = OVL2_DD->axisLow[2] * 0x8C / 256 + 0x28;
    G3_D9994->x2 = OVL2_DD->axisLow[3] * 0x46 / 256 + 0x46;
    G3_D9994->y2 = 0x6E;
    OVL2_DD->packetCursor = emitMenuGouraudTriangle(G3_D9994, OVL2_DD->packetCursor, OVL2_GS->activeOrderingTable);
    G3_D9994->x0 = 0xD7;
    G3_D9994->y0 = 0x6E;
    G3_D9994->x1 = 0xD7;
    G3_D9994->y1 = OVL2_DD->axisLow[0] * 0x8C / 256 + 0x28;
    G3_D9994->x2 = OVL2_DD->axisHigh[1] * 0x46 / 256 + 0xB4;
    G3_D9994->y2 = 0x6E;
    OVL2_DD->packetCursor = emitMenuGouraudTriangle(G3_D9994, OVL2_DD->packetCursor, OVL2_GS->activeOrderingTable);
    G3_D9994->x0 = 0xD7;
    G3_D9994->y0 = 0x6E;
    G3_D9994->x1 = 0xD7;
    G3_D9994->y1 = OVL2_DD->axisHigh[0] * 0x8C / 256 + 0x28;
    G3_D9994->x2 = OVL2_DD->axisHigh[1] * 0x46 / 256 + 0xB4;
    G3_D9994->y2 = 0x6E;
    OVL2_DD->packetCursor = emitMenuGouraudTriangle(G3_D9994, OVL2_DD->packetCursor, OVL2_GS->activeOrderingTable);
    G3_D9994->x0 = 0xD7;
    G3_D9994->y0 = 0x6E;
    G3_D9994->x1 = 0xD7;
    G3_D9994->y1 = OVL2_DD->axisHigh[0] * 0x8C / 256 + 0x28;
    G3_D9994->x2 = OVL2_DD->axisLow[1] * 0x46 / 256 + 0xB4;
    G3_D9994->y2 = 0x6E;
    OVL2_DD->packetCursor = emitMenuGouraudTriangle(G3_D9994, OVL2_DD->packetCursor, OVL2_GS->activeOrderingTable);
    G3_D9994->x0 = 0xD7;
    G3_D9994->y0 = 0x6E;
    G3_D9994->x1 = 0xD7;
    G3_D9994->y1 = OVL2_DD->axisLow[0] * 0x8C / 256 + 0x28;
    G3_D9994->x2 = OVL2_DD->axisLow[1] * 0x46 / 256 + 0xB4;
    G3_D9994->y2 = 0x6E;
    OVL2_DD->packetCursor = emitMenuGouraudTriangle(G3_D9994, OVL2_DD->packetCursor, OVL2_GS->activeOrderingTable);
    l.s.r = 0x80;
    l.s.g = 0x80;
    l.s.b = 0x80;
    l.s.abe = 0;
    l.f14 = 0;
    l.s.x0 = 0x69;
    l.s.y0 = 0x28;
    l.s.x1 = 0x8C;
    l.s.y1 = 0x6E;
    l.s.x2 = 0x69;
    l.s.y2 = 0xB4;
    l.s.x3 = 0x46;
    l.s.y3 = 0x6E;
    OVL2_DD->packetCursor = emitMenuFourPointLinePair(&l.s, OVL2_DD->packetCursor, OVL2_GS->activeOrderingTable);
    l.s.x0 = 0x69;
    l.s.y0 = 0xB4;
    l.s.x1 = 0x69;
    l.s.y1 = 0x28;
    l.s.x2 = 0x46;
    l.s.y2 = 0x6E;
    l.s.x3 = 0x8C;
    l.s.y3 = 0x6E;
    OVL2_DD->packetCursor = emitMenuFourPointLinePair(&l.s, OVL2_DD->packetCursor, OVL2_GS->activeOrderingTable);
    l.s.x0 = 0xD7;
    l.s.y0 = 0x28;
    l.s.x1 = 0xFA;
    l.s.y1 = 0x6E;
    l.s.x2 = 0xD7;
    l.s.y2 = 0xB4;
    l.s.x3 = 0xB4;
    l.s.y3 = 0x6E;
    OVL2_DD->packetCursor = emitMenuFourPointLinePair(&l.s, OVL2_DD->packetCursor, OVL2_GS->activeOrderingTable);
    l.s.x0 = 0xD7;
    l.s.y0 = 0xB4;
    l.s.x1 = 0xD7;
    l.s.y1 = 0x28;
    l.s.x2 = 0xB4;
    l.s.y2 = 0x6E;
    l.s.x3 = 0xFA;
    l.s.y3 = 0x6E;
    OVL2_DD->packetCursor = emitMenuFourPointLinePair(&l.s, OVL2_DD->packetCursor, OVL2_GS->activeOrderingTable);
    switch (OVL2_DD->calibrationStep) {
    case 0:
        if (OVL2_DD->axisLow[0] < 0x40 && OVL2_DD->axisLow[2] < 0x40)
            OVL2_DD->calibrationStep = 1;
        break;
    case 1:
        if (OVL2_DD->axisHigh[0] > 0xC0 && OVL2_DD->axisHigh[2] > 0xC0)
            OVL2_DD->calibrationStep = 2;
        break;
    case 2:
        if (OVL2_DD->axisLow[1] < 0x40 && OVL2_DD->axisLow[3] < 0x40)
            OVL2_DD->calibrationStep = 3;
        break;
    case 3:
        if (OVL2_DD->axisHigh[1] > 0xC0 && OVL2_DD->axisHigh[3] > 0xC0)
            OVL2_DD->calibrationStep = 4;
        break;
    case 4:
        if (OVL2_CX->pressed & 0x40) {
            playGameSample(0x3C);
            r = (Ovl2CalRec *)(gameDisplayState + 0x2B0);
            for (i = 0; i < 4; i++) {
                r[i].lo = OVL2_DD->axisLow[i];
                r[i].mid = gameDisplayState[i * 2 + 0x62];
                r[i].hi = OVL2_DD->axisHigh[i];
            }
            panelMenuState[0] = 0;
            panelMenuState[1] = 0;
            resetDrawSlotOffset(2, 0);
            initDrawSlotMotion(0, 1);
        }
        break;
    }
    MENU_SELECTION_BYTES[0x14] = panelMenuState[0xFC] + 0x45;
}

void stepControlCalibration(unsigned char *context)
{
    if (OVL2_DD->controlPage == 1) {
        updateAxisCalibration();
    }
    if (OVL2_DD->controlPage == 3) {
        updateFourAxisCalibration();
    }
    if (*(short *)(gameDisplayState + 0x156) == 2 ||
        OVL2_CX->deviceKind != OVL2_DD->lastDeviceKind) {
        *panelMenuState = 1;
        panelMenuState[1] = 0;
    }
}
