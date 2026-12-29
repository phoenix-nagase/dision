#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/international_menu.h"

extern int menuOptionOffset, menuOptionSlides[6];
extern int menuBarsPhase;
extern void clearMenuLabels(void);
extern void enableMenuLabel(int, int);
extern void setMenuDrawOffset(int, int, int);
extern int playGameSample(int);

/* Clamp each edge independently. A plain block lets the PSX compiler
 * reuse v0 for the packed Y coordinates after the color stores. */
#define MENU_TEST_BAR(x, color) { \
    left = offset + (x); \
    if (left < 0) left = 0; \
    right = offset + (x) + 5; \
    if (right < 0) right = 0; \
    p[1] = 0x38000000; \
    p[3] = 0; \
    p[5] = (color); \
    p[7] = (color); \
    p[2] = left | (182 << 16); \
    p[4] = right | (182 << 16); \
    p[6] = left | (350 << 16); \
    p[8] = right | (350 << 16); \
    if (left || right) { \
        p[0] = *ot | (8 << 24); \
        *ot = ((u_long)p << 8) >> 8; \
    } \
    p += 9; \
}

u_long *drawMenuTestBars(u_long *p, u_long *ot)
{
    int left, right;
    int offset = -(menuOptionSlides[0] * menuOptionSlides[0]);

    MENU_TEST_BAR(60, 0x0000FF);
    MENU_TEST_BAR(72, 0x00FF00);
    MENU_TEST_BAR(83, 0xFF0000);
    MENU_TEST_BAR(99, 0xFFFFFF);
    return p;
}

#undef MENU_TEST_BAR

int beginMenuBars(void)
{
    menuBarsPhase = 0;
    menuOptionSlides[0] = 17;
    menuOptionOffset = 17;
    selectMenuDrawList(29);
    clearMenuLabels();
    enableMenuLabel(144, 1);
    setMenuDrawOffset(2, -(menuOptionSlides[0] * menuOptionSlides[0]), 0);
    setMenuDrawOffset(11, menuOptionOffset * menuOptionOffset, 0);
    return 2;
}

int stepMenuBars(void)
{
    switch (menuBarsPhase) {
    case 0:
        menuBarsPhase = 1;
        break;
    case 1:
        menuBarsPhase = 2;
        break;
    case 2: {
        int packet;
        int slide;

        menuOptionSlides[0]--;
        if (menuOptionSlides[0] > 0)
            setMenuDrawOffset(2, -(menuOptionSlides[0] * menuOptionSlides[0]), 0);
        else
            setMenuDrawOffset(2, 0, 0);
        menuOptionOffset--;
        if (menuOptionOffset > 0)
            setMenuDrawOffset(11, menuOptionOffset * menuOptionOffset, 0);
        else
            setMenuDrawOffset(11, 0, 0);
        packet = (int)drawMenuTestBars((u_long *)menuFrame->packet, menuFrame->ot);
        slide = menuOptionSlides[0];
        menuFrame->packet = packet;
        if (slide <= 0) {
            enableMenuLabel(148, 1);
            enableMenuLabel(149, 1);
            menuBarsPhase = 3;
        }
        break;
    }
    case 3:
        menuFrame->packet = (int)drawMenuTestBars((u_long *)menuFrame->packet, menuFrame->ot);
        if (((GameDisplayState *)gameDisplayState)->input.pressed & 0x30) {
            playGameSample(59);
            menuBarsPhase = 4;
            clearMenuLabels();
            enableMenuLabel(144, 1);
        }
        break;
    case 4: {
        int packet;
        int slide;

        menuOptionSlides[0]++;
        if (menuOptionSlides[0] > 0)
            setMenuDrawOffset(2, -(menuOptionSlides[0] * menuOptionSlides[0]), 0);
        else
            setMenuDrawOffset(2, 0, 0);
        menuOptionOffset++;
        if (menuOptionOffset > 0)
            setMenuDrawOffset(11, menuOptionOffset * menuOptionOffset, 0);
        else
            setMenuDrawOffset(11, 0, 0);
        packet = (int)drawMenuTestBars((u_long *)menuFrame->packet, menuFrame->ot);
        slide = menuOptionSlides[0];
        menuFrame->packet = packet;
        if (slide >= 17)
            menuBarsPhase = 5;
        break;
    }
    case 5:
        menuBarsPhase = 6;
        break;
    case 6:
        return 3;
    default:
        return 0;
    }
    return 0;
}
