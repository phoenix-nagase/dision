#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/international_menu.h"

typedef struct {
    short phase, f2, f4, f6, f8;
} MenuPage10;

extern MenuPage10 *menuPage10;
extern int drawMenuPanel(int, int, int);
extern int func_800E597C(MenuPage10 *);

int initMenuPage10(void)
{
    menuPage10->phase = 0;
    menuPage10->f2 = 0;
    menuPage10->f4 = 0;
    menuPage10->f8 = 0;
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
