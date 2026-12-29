#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/international_menu.h"

typedef struct {
    short phase, step;
    char pad4[0x30 - 4];
    int flags;
} MenuPage5;

typedef int (*MenuPageStep)(void);
extern MenuPage5 *menuPage5;
extern MenuPageStep *menuPage5Handlers[];
extern int drawMenuPanel(int, int, int);
extern void setMenuDrawValue(int, int);
extern void startMenuPathSprites(void);

int initMenuPage5(void)
{
    menuFrame->packet = drawMenuPanel(menuFrame->packet, 0, 1);
    menuPage5->step = 0;
    menuPage5->phase = 0;
    menuPage5->flags = 0;
    setMenuDrawValue(1, 3);
    setMenuDrawValue(2, 4);
    setMenuDrawValue(3, 4);
    setMenuDrawValue(4, 4);
    return 1;
}

int stepMenuPage5(void)
{
    int result;

    menuFrame->packet = drawMenuPanel(menuFrame->packet, 0, 1);
    result = menuPage5Handlers[menuPage5->phase][menuPage5->step]();
    if (result & 1) {
        menuPage5->step++;
    } else if (result & 2) {
        menuPage5->step = 0;
        menuPage5->phase++;
    } else if (result & 4) {
        if (menuPage5->flags & 1)
            return 0x100;
#ifdef REGION_USA
        startMenuPathSprites();
#endif
        return 0x200;
    }
    return 0;
}

int (*menuPage5Steps[2])(void) = {initMenuPage5, stepMenuPage5};
