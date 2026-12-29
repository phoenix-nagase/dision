#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/international_menu.h"
#include "ovl2/international_pages.h"

extern MenuPage10 *menuPage10;
extern int drawMenuPanel(int, int, int);
extern int func_800E597C(MenuPage10 *);

int initMenuPage10(void)
{
    menuPage10->phase = 0;
    menuPage10->step = 0;
    menuPage10->selection = 0;
    menuPage10->flags = 0;
    menuFrame->packet = drawMenuPanel(menuFrame->packet, 3, 1);
    return 1;
}

int stepMenuPage10(void)
{
    int result = func_800E597C(menuPage10);

    if (!menuPage10->phase)
        menuFrame->packet = drawMenuPanel(menuFrame->packet, 3, 1);
    if (result)
        return result;
    return 0;
}

int (*menuPage10Steps[2])(void) = {initMenuPage10, stepMenuPage10};
