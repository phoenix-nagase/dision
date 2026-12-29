#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/international_menu.h"

typedef struct {
    int step, mode, f8, fC;
    short f10, f12;
    u8 f14[8];
} MenuPage12;

extern MenuPage12 *menuPage12;
extern int (*menuPage12Handlers[])(void);
extern void setMenuDrawOffset(int, int, int);
extern void clearMenuLabels(void);
extern void bindCommonMenuList(void);

int initMenuPage12(void)
{
    int i;

    menuPage12->mode = 0;
    if (((GameDisplayState *)gameDisplayState)->menuModeFlags & 0x10)
        menuPage12->mode = 1;
    menuPage12->step = 0;
    menuPage12->f8 = 0;
    setMenuEntryValue(2, 0);
    menuPage12->fC = 0;
    setMenuDrawOffset(1, 0, 0);
    menuPage12->f10 = 0;
    for (i = 0; i < 8; i++)
        menuPage12->f14[i] = 0;
    menuPage12->f12 = 0;
    clearMenuLabels();
    return 1;
}

int stepMenuPage12(void)
{
    int result = menuPage12Handlers[menuPage12->step]();

    if (result & 1)
        menuPage12->step++;
    else if (result & 2) {
        bindCommonMenuList();
        return 0x100;
    }
    return 0;
}

int (*menuPage12Steps[2])(void) = {initMenuPage12, stepMenuPage12};
