#include "common.h"
#include "ovl2/international_storage.h"
#include "ovl2/variables.h"
#include "ovl2/international_menu.h"

extern MenuPage3 *menuPage3;
extern void setMenuDrawValue(int, int);
extern void setMenuDrawOffset(int, int, int);
extern void setMenuTrailState(int);
extern void retractMenuPathSprites(void);
extern void setMenuClearColor(int, int, int);
#define DISPLAY ((GameDisplayState *)gameDisplayState)

int initMenuPage3(void)
{
    selectMenuDrawList(6);
    setMenuDrawValue(1, 1);
    setMenuTrailState(3);
    retractMenuPathSprites();
    {
        /* FAKE(asm): retail keeps the menu flags in v1 across this update. */
        register int flags __asm__("$3");

        menuPage3->frame = 0;
        flags = DISPLAY->menuModeFlags;
        DISPLAY->menuModeFlags = flags | 4;
    }
    return 1;
}

int stepMenuPage3(void)
{
    int frame = menuPage3->frame;

    if (DISPLAY->input.pressed & 0x10) {
        setMenuDrawOffset(1, 0, 625);
        setMenuDrawOffset(2, 0, -625);
        setMenuDrawValue(1, 0);
        setMenuClearColor(0, 0, 0);
        frame = 75;
    }
    if (frame < 25) {
        frame = menuPage3->frame;
        setMenuDrawOffset(1, 0, frame * frame);
        setMenuDrawOffset(2, 0, -frame * frame);
        setMenuClearColor(143 * (25 - frame) / 25, 135 * (25 - frame) / 25, 83 * (25 - frame) / 25);
    } else if (frame < 50) {
        setMenuClearColor(0, 0, 0);
        setMenuDrawValue(1, 0);
    } else if (frame < 75)
        return 0x80;
    menuPage3->frame++;
    return 0;
}

extern MenuPage3 menuPage3State;
MenuPage3 *menuPage3 = &menuPage3State;

int (*menuPage3Steps[2])(void) = {initMenuPage3, stepMenuPage3};
