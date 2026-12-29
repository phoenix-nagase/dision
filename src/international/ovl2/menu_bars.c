#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/international_menu.h"

extern int menuOptionOffset, menuOptionSlides[6];
extern int menuBarsPhase;
extern void clearMenuLabels(void);
extern void enableMenuLabel(int, int);
extern void setMenuDrawOffset(int, int, int);
extern int playGameSample(int);

INCLUDE_ASM(INTL_OVL2_ASM "/menu_bars", drawMenuTestBars);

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

extern u_long *drawMenuTestBars(u_long *, u_long *);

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
