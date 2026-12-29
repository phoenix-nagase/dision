#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/international_menu.h"

extern int menuScreenPhase, menuPreviousX, menuPreviousY;
extern void clearMenuLabels(void);
extern void enableMenuLabel(int, int);
extern void setMenuDrawValue(int, int);
extern void setMenuClearColor(int, int, int);
extern int playGameSample(int);

#define DISPLAY ((GameDisplayState *)gameDisplayState)

void resetMenuScreenItems(void)
{
    int items[] = {1, 2, 4, 3, -1};
    int i;

    for (i = 0; items[i] != -1; i++)
        setMenuDrawValue(items[i], 2);
}

int beginMenuScreen(void)
{
    menuScreenPhase = 0;
    menuPreviousX = displayControl->screenX;
    menuPreviousY = displayControl->screenY;
    setMenuClearColor(0, 0, 0);
    selectMenuDrawList(28);
    resetMenuScreenItems();
    clearMenuLabels();
    enableMenuLabel(150, 1);
    if (DISPLAY->input.deviceKind & 16)
        enableMenuLabel(163, 1);
    else
        enableMenuLabel(151, 1);
    return 2;
}

int adjustMenuScreen(void)
{
    int repeat = DISPLAY->input.pressedOrRepeat;
    int held = DISPLAY->input.held;
#ifdef REGION_USA
    int moved = 0;
#define SCREEN_CENTER_Y 0
#else
#define SCREEN_CENTER_Y 16
#endif

    if (GetODE())
        displayControl->requestFlags |= 2;
    clearMenuLabels();
    enableMenuLabel(150, 1);
    if (DISPLAY->input.deviceKind & 16)
        enableMenuLabel(163, 1);
    else
        enableMenuLabel(151, 1);
    switch (menuScreenPhase) {
    case 0:
        menuScreenPhase = 1;
        break;
    case 1:
        menuScreenPhase = 2;
        break;
    case 2:
        resetMenuScreenItems();
        if (held & 1)
            setMenuDrawValue(1, 1);
        if (held & 2)
            setMenuDrawValue(2, 1);
        if (held & 8)
            setMenuDrawValue(4, 1);
        if (held & 4)
            setMenuDrawValue(3, 1);
#ifdef REGION_USA
        if ((repeat & 8) && displayControl->screenX < 12) {
            displayControl->screenX++;
            playGameSample(46);
            moved = 1;
        } else if ((repeat & 4) && displayControl->screenX > -12) {
            displayControl->screenX--;
            playGameSample(46);
            moved = 1;
        }
        if ((repeat & 2) && displayControl->screenY < 8) {
            displayControl->screenY++;
            playGameSample(46);
            return 0;
        } else if ((repeat & 1) && displayControl->screenY > 0) {
            displayControl->screenY--;
            playGameSample(46);
            return 0;
        }
        if (moved == 1)
            break;
#else
        if ((repeat & 8) && displayControl->screenX < 12) {
            displayControl->screenX++;
            playGameSample(46);
            return 0;
        } else if ((repeat & 4) && displayControl->screenX > -12) {
            displayControl->screenX--;
            playGameSample(46);
            return 0;
        }
        if ((repeat & 2) && displayControl->screenY < 24) {
            displayControl->screenY++;
            playGameSample(46);
            return 0;
        } else if ((repeat & 1) && displayControl->screenY > 8) {
            displayControl->screenY--;
            playGameSample(46);
            return 0;
        }
#endif
        if (DISPLAY->input.pressed & 16) {
            playGameSample(60);
            menuScreenPhase = 3;
        } else if (DISPLAY->input.pressed & 32) {
            playGameSample(59);
            menuScreenPhase = 3;
            displayControl->screenX = menuPreviousX;
            displayControl->screenY = menuPreviousY;
            return 0;
        } else if ((DISPLAY->input.deviceKind & 16) ?
                   DISPLAY->padInput[0].axes[3] > 128 : (DISPLAY->padInput[0].pressed & 0x2000)) {
            if (displayControl->screenX != -2 || displayControl->screenY != SCREEN_CENTER_Y) {
                displayControl->screenX = -2;
                displayControl->screenY = SCREEN_CENTER_Y;
                playGameSample(48);
            }
        }
        break;
    case 3:
        setMenuClearColor(143, 135, 83);
        clearMenuLabels();
        menuScreenPhase = 4;
        break;
    case 4:
        return 3;
    }
    return 0;
}
