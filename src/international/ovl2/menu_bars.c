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

INCLUDE_ASM(INTL_OVL2_ASM "/menu_bars", stepMenuBars);
