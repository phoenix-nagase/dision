#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/international_menu.h"
#include "ovl2/international_controls.h"

#define PAGE menuControls
#define DISPLAY ((GameDisplayState *)gameDisplayState)

extern void applyMenuControlProfile(void);
extern void clearMenuLabels(void);
extern int playGameSample(int);

/* Reuse the packet variables across links. The PSX compiler keeps the
 * four bars in t1 and the eight stick triangles in t0. */
#define TWIST_BAR(bar, x, height) ( \
    bar = (POLY_G4 *)menuFrame->packet, \
    menuFrame->packet += sizeof(POLY_G4), \
    setPolyG4(bar), \
    bar->r0 = 240, bar->g0 = 110, bar->b0 = 0, \
    bar->r1 = 240, bar->g1 = 110, bar->b1 = 0, \
    bar->r2 = 64, bar->g2 = 55, bar->b2 = 0, \
    bar->r3 = 64, bar->g3 = 55, bar->b3 = 0, \
    setXYWH(bar, (x), 110, 20, (height)), \
    addPrim(menuFrame->ot, bar) \
)

#define GAUGE_TRIANGLE(p, _x0, _y0, _x1, _y1, _x2, _y2) ( \
    p = (POLY_G3 *)menuFrame->packet, \
    menuFrame->packet += sizeof(POLY_G3), \
    setPolyG3(p), \
    p->r0 = 240, p->g0 = 110, p->b0 = 0, \
    p->r1 = 64, p->g1 = 55, p->b1 = 0, \
    p->r2 = 64, p->g2 = 55, p->b2 = 0, \
    p->x0 = (_x0), p->y0 = (_y0), \
    p->x1 = (_x1), p->y1 = (_y1), \
    p->x2 = (_x2), p->y2 = (_y2), \
    addPrim(menuFrame->ot, p) \
)

static inline int calibrationOffset(int sample)
{
    return (sample - 128) * 70 / 128;
}

int calibrateMenuTwist(void)
{
    extern void enableMenuLabel(int, int);

    int raw = DISPLAY->padInput[0].axes[1];
    int low, high;
    POLY_G4 *bar;
    POLY_G3 *arrow;

    clearMenuLabels();
    high = low = 0;
    switch (PAGE->rangeStep) {
    case 0:
        enableMenuLabel(133, 1);
        if (raw >= 128) {
            high = calibrationOffset(raw);
            low = 0;
        } else {
            low = calibrationOffset(raw);
        }
        if ((DISPLAY->input.pressed & 64) && raw > 144) {
            playGameSample(60);
            PAGE->high[1] = raw;
            PAGE->rangeStep = 1;
        }
        break;
    case 1:
        enableMenuLabel(134, 1);
        if (raw >= 128) {
            high = calibrationOffset(PAGE->high[1]);
            low = 0;
        } else {
            high = calibrationOffset(PAGE->high[1]);
            low = calibrationOffset(raw);
        }
        if ((DISPLAY->input.pressed & 64) && raw < 112) {
            playGameSample(60);
            PAGE->low[1] = raw;
            PAGE->rangeStep = 2;
        }
        break;
    case 2:
        enableMenuLabel(135, 1);
        high = calibrationOffset(PAGE->high[1]);
        low = calibrationOffset(PAGE->low[1]);
        if (DISPLAY->input.pressed & 64) {
            playGameSample(60);
            return 1;
        }
        break;
    }

    /* The right gauge mirrors the left one. */
    TWIST_BAR(bar, 130, high);
    TWIST_BAR(bar, 130, low);
    TWIST_BAR(bar, 170, -low);
    TWIST_BAR(bar, 170, -high);
    raw = calibrationOffset(raw);
    GAUGE_TRIANGLE(arrow, 130, 110 + raw, 120, 100 + raw, 120, 120 + raw);
    GAUGE_TRIANGLE(arrow, 190, 110 - raw, 200, 100 - raw, 200, 120 - raw);
    return 0;
}

static inline void stickCursor(int axis, int center)
{
    short x = (DISPLAY->padInput[0].axes[axis + 1] - 128) * 35 / 128 + center;
    short y = calibrationOffset(DISPLAY->padInput[0].axes[axis]) + 110;
    POLY_F4 *cursor = (POLY_F4 *)menuFrame->packet;

    menuFrame->packet += sizeof(POLY_F4);
    setPolyF4(cursor);
    cursor->r0 = 128;
    cursor->g0 = 128;
    cursor->b0 = 128;
    setXY4(cursor, x, y - 6, x + 3, y, x - 3, y, x, y + 6);
    addPrim(menuFrame->ot, cursor);
}

int calibrateMenuSticks(void)
{
    /* PROTO: The PSX calls for labels 128 through 132 pass only a0.
     * The seventh triangle loads menuFrame->ot into a1. The last link and
     * clearMenuLabels preserve it, so the setter stores the address's low
     * byte. Omitting the second argument is undefined in portable C. */
    extern void enableMenuLabel();

    int i;
    short left, right, top, bottom;
    POLY_G3 *range;

    if (DISPLAY->input.pressed & 32) {
        playGameSample(59);
        return 2;
    }

    stickCursor(2, 105);
    stickCursor(0, 215);
    for (i = 0; i < 4; i++) {
        /* Pointer addition keeps the scaled axis index in a0. */
        short raw = *(DISPLAY->padInput[0].axes + i);

        if (raw < PAGE->low[i])
            PAGE->low[i] = raw;
        if (raw > PAGE->high[i])
            PAGE->high[i] = raw;
    }

    /* Emit the four triangles of each stick clockwise from the upper right. */
    bottom = PAGE->high[2] * 140 / 256 + 40;
    top = PAGE->low[2] * 140 / 256 + 40;
    right = PAGE->high[3] * 70 / 256 + 70;
    left = PAGE->low[3] * 70 / 256 + 70;
    GAUGE_TRIANGLE(range, 105, 110, 105, top, right, 110);
    GAUGE_TRIANGLE(range, 105, 110, 105, bottom, right, 110);
    GAUGE_TRIANGLE(range, 105, 110, 105, bottom, left, 110);
    GAUGE_TRIANGLE(range, 105, 110, 105, top, left, 110);

    bottom = PAGE->high[0] * 140 / 256 + 40;
    top = PAGE->low[0] * 140 / 256 + 40;
    right = PAGE->high[1] * 70 / 256 + 180;
    left = PAGE->low[1] * 70 / 256 + 180;
    GAUGE_TRIANGLE(range, 215, 110, 215, top, right, 110);
    GAUGE_TRIANGLE(range, 215, 110, 215, bottom, right, 110);
    GAUGE_TRIANGLE(range, 215, 110, 215, bottom, left, 110);
    GAUGE_TRIANGLE(range, 215, 110, 215, top, left, 110);

    clearMenuLabels();
    switch (PAGE->rangeStep) {
    case 0:
        if (PAGE->low[0] < 64 && PAGE->low[2] < 64)
            PAGE->rangeStep = 1;
        enableMenuLabel(128);
        break;
    case 1:
        if (PAGE->high[0] > 192 && PAGE->high[2] > 192)
            PAGE->rangeStep = 2;
        enableMenuLabel(129);
        break;
    case 2:
        if (PAGE->low[1] < 64 && PAGE->low[3] < 64)
            PAGE->rangeStep = 3;
        enableMenuLabel(130);
        break;
    case 3:
        if (PAGE->high[1] > 192 && PAGE->high[3] > 192)
            PAGE->rangeStep = 4;
        enableMenuLabel(131);
        break;
    case 4:
        enableMenuLabel(132);
        if (DISPLAY->input.pressed & 64) {
            playGameSample(60);
            return 1;
        }
        break;
    }
    return 0;
}

int beginMenuControlRange(void)
{
    int i;
    int kind = DISPLAY->input.deviceKind;

    PAGE->rangeStep = 0;
    if (kind & 5)
        return 2;
    switch (PAGE->profile) {
    case 1:
        selectMenuDrawList(25);
        break;
    case 0:
        selectMenuDrawList(33);
        break;
    case 3:
        selectMenuDrawList(26);
        break;
    case 2:
        break;
    }
    for (i = 0; i < 4; i++) {
        PAGE->high[i] = 136;
        PAGE->low[i] = 128;
        PAGE->f60[i] = 16;
        PAGE->f64[i] = 240;
    }
    return 1;
}

int stepMenuControlRange(void)
{
    int result;

    if (PAGE->profile == 1)
        result = calibrateMenuTwist();
    else
        result = calibrateMenuSticks();
    if (result & 1)
        return 2;
    return (result << 5) & 64;
}

int finishMenuControls(void)
{
    applyMenuControlProfile();
    return 16;
}

MenuControlStep menuControlRange[] = {beginMenuControlRange, stepMenuControlRange};
MenuControlStep menuControlEnd[] = {finishMenuControls};
