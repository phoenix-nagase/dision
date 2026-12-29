#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/international_menu.h"

extern void setMenuDrawOffset(int, int, int);
extern void setMenuDrawValue(int, int);
extern int playGameSample(int);
extern void setMenuClearColor(int, int, int);
#define DISPLAY ((GameDisplayState *)gameDisplayState)
#ifdef REGION_USA
#define SLIDE_FRAMES 30
#else
#define SLIDE_FRAMES 25
#endif

extern void retractMenuPathSprites(void);

int slideInMenuPage0(void)
{
    int frame = menuPage0->frames;
    int i;

    if (!(menuPage0->flags & 1)) {
        menuPage0->frames = 0;
        return 1;
    }
    if (DISPLAY->input.pressed & 16) {
        menuPage0->flags |= 4;
    } else if (DISPLAY->input.pressed & 8) {
        if (menuPage0->selection >= 3)
            menuPage0->selection = 0;
        else
            menuPage0->selection++;
        playGameSample(61);
    } else if (DISPLAY->input.pressed & 4) {
        if (menuPage0->selection <= 0)
            menuPage0->selection = 3;
        else
            menuPage0->selection--;
        playGameSample(61);
    }
    for (i = 1; i < 5; i++)
        setMenuDrawValue(i, 2);
    setMenuDrawValue(menuPage0->selection + 1, 1);
    if (menuPage0->flags & 4) {
        frame = menuPage0->frames = 0;
        setMenuDrawOffset(1, 0, 0);
        setMenuDrawOffset(2, 0, 0);
        setMenuClearColor(143, 135, 83);
    }
    if (frame > 0) {
        if (menuPage0->previous == 2 || (DISPLAY->menuModeFlags & 64)) {
            setMenuDrawOffset(1, 0, frame * frame);
            if (DISPLAY->menuModeFlags & 64) {
                int tick = SLIDE_FRAMES - frame;
                setMenuClearColor(143 * tick / SLIDE_FRAMES, 135 * tick / SLIDE_FRAMES,
                                  83 * tick / SLIDE_FRAMES);
            }
        }
        if (menuPage0->flags & 1)
            setMenuDrawOffset(2, -frame * frame, 0);
        menuPage0->frames--;
        return 0;
    }
    DISPLAY->menuModeFlags &= ~64;
    menuPage0->flags &= ~1;
    playGameSample(92);
    menuPage0->frames = 0;
    return 1;
}

int revealMenuPage0(void)
{
    int i;

    if (DISPLAY->input.pressed & 16) {
        menuPage0->flags |= 4;
    } else if (DISPLAY->input.pressed & 8) {
        if (menuPage0->selection >= 3)
            menuPage0->selection = 0;
        else
            menuPage0->selection++;
        playGameSample(61);
    } else if (DISPLAY->input.pressed & 4) {
        if (menuPage0->selection <= 0)
            menuPage0->selection = 3;
        else
            menuPage0->selection--;
        playGameSample(61);
    }
    for (i = 1; i < 5; i++)
        setMenuDrawValue(i, 2);
    setMenuDrawValue(menuPage0->selection + 1, 1);
    if (menuPage0->flags & 4) {
        setMenuEntryValue(1, 10);
        setMenuDrawValue(5, 1);
        menuPage0->revealFrame = 120;
        menuPage0->flags &= ~4;
        return 1;
    }
    if (menuPage0->revealFrame < 60) {
        menuPage0->revealFrame++;
        if (menuPage0->revealFrame <= 10)
            setMenuEntryValue(1, menuPage0->revealFrame);
        if (menuPage0->revealFrame == 30)
            setMenuDrawValue(5, 1);
        return 0;
    }
    return 1;
}

int chooseMenuPage0(void)
{
    int i;

    if (DISPLAY->input.pressed & 16) {
        menuFrame->selection = menuPage0->selection;
        if (DISPLAY->menuModeFlags & 16) {
            if (menuPage0->selection == 1 || menuPage0->selection == 2)
                menuPage0->flags |= 2;
        } else if (menuPage0->selection != 3) {
            menuPage0->flags |= 2;
        }
#ifdef REGION_USA
        if (menuPage0->selection == 0 || menuPage0->selection == 2)
            retractMenuPathSprites();
#endif
        playGameSample(60);
        if (menuPage0->flags & 2)
            playGameSample(91);
        return 1;
    } else if (DISPLAY->input.pressed & 8) {
        if (menuPage0->selection >= 3)
            menuPage0->selection = 0;
        else
            menuPage0->selection++;
        playGameSample(61);
    } else if (DISPLAY->input.pressed & 4) {
        if (menuPage0->selection <= 0)
            menuPage0->selection = 3;
        else
            menuPage0->selection--;
        playGameSample(61);
    }
    for (i = 1; i < 5; i++)
        setMenuDrawValue(i, 2);
    setMenuDrawValue(menuPage0->selection + 1, 1);
    return 0;
}

int slideOutMenuPage0(void)
{
    int frame = menuPage0->frames;

    if (frame < SLIDE_FRAMES) {
        menuPage0->scrollX = -frame * frame;
        frame = ++menuPage0->frames;
        if (menuPage0->selection == 2)
            setMenuDrawOffset(1, 0, frame * frame);
        if (menuPage0->flags & 2) {
            setMenuDrawOffset(2, -frame * frame, 0);
        }
        setMenuDrawOffset(3, -frame * frame, 0);
        return 0;
    }
    menuPage0->flags &= ~2;
    return 2;
}

extern MenuPage0 menuPage0State;
MenuPage0 *menuPage0 = &menuPage0State;

int (*menuPage0Handlers[])(void) = {
    slideInMenuPage0, revealMenuPage0, chooseMenuPage0, slideOutMenuPage0,
};
