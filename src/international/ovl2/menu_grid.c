#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/international_menu.h"
#include "ovl2/international_card.h"
#include "ovl2/international_pages.h"

extern MenuPage10 *menuPage10;
extern void setMenuDrawOffset(int, int, int);
extern void clearMenuLabels(void);
extern void enableMenuLabel(int, int);
extern void setMenuDrawValue(int, int);
extern void setMenuClearColor(int, int, int);
extern void setMenuTrailState(int);
extern void setMenuPathSpriteState(int);
extern void retractMenuPathSprites(void);
extern int playGameSample(int);

#define PAGE menuPage10
#define DISPLAY ((GameDisplayState *)gameDisplayState)

void slideMenuItemLeft(int id, int t)
{
    if (t > 0)
        setMenuDrawOffset(id, -t * t, 0);
    else
        setMenuDrawOffset(id, 0, 0);
}

void slideMenuItemRight(int id, int t)
{
    if (t > 0)
        setMenuDrawOffset(id, t * t, 0);
    else
        setMenuDrawOffset(id, 0, 0);
}

void slideMenuItemDown(int id, int t)
{
    if (t > 0)
        setMenuDrawOffset(id, 0, t * t);
    else
        setMenuDrawOffset(id, 0, 0);
}

void positionMenuGrid(int t)
{
    if (PAGE->flags & 1)
        slideMenuItemLeft(2, t + 8);
    if (PAGE->flags & 4)
        slideMenuItemDown(1, t + 8);
    else
        setMenuDrawValue(PAGE->selection + 5, 1);
    slideMenuItemLeft(3, t);
    slideMenuItemLeft(4, t + 8);
    slideMenuItemLeft(5, t + 4);
    slideMenuItemLeft(6, t + 8);
    slideMenuItemLeft(7, t + 4);
    slideMenuItemRight(8, t + 8);
    clearMenuLabels();
    enableMenuLabel(PAGE->selection + 159, 1);
}

int beginMenuGrid(void)
{
    int i;

    selectMenuDrawList(14);
    if (DISPLAY->menuReopenFlags & 64) {
        DISPLAY->menuReopenFlags &= ~64;
        PAGE->selection = 3;
        DISPLAY->menuModeFlags &= ~64;
        setMenuDrawOffset(1, 0, 0);
        setMenuTrailState(2);
        setMenuPathSpriteState(2);
        setMenuClearColor(143, 135, 83);
    }
    for (i = 1; i < 5; i++)
        setMenuDrawValue(i, 4);
    setMenuDrawValue(menuFrame->selection + 1, 3);
    if (PAGE->flags & 1) {
        playGameSample(90);
        setMenuDrawOffset(2, -324, 0);
    }
    PAGE->slide = 18;
    for (i = 5; i < 9; i++)
        setMenuDrawValue(i, 2);
    setMenuDrawValue(9, 1);
    if (!(MENU_RECORDS->flags & 2))
        setMenuDrawValue(8, 3);
    for (i = 3; i < 9; i++)
        setMenuDrawOffset(i, -324, 0);
    return 2;
}

int openMenuGrid(void)
{
    positionMenuGrid(PAGE->slide);
    if (PAGE->slide >= -7) {
        PAGE->slide--;
    } else {
        if (PAGE->flags & 1)
            playGameSample(92);
        return 2;
    }
    return 1;
}

int closeMenuGrid(void)
{
    positionMenuGrid(PAGE->slide);
    if (PAGE->slide < 18) {
        PAGE->slide++;
    } else {
        if (PAGE->flags & 2)
            return 32;
        return 16;
    }
    return 1;
}

int chooseMenuGridItem(void)
{
    int unlocked = MENU_RECORDS->flags & 2;
    int selection = PAGE->selection;
    int moved = 0, i;

    clearMenuLabels();
    enableMenuLabel(PAGE->selection + 159, 1);
    if (((DISPLAY->input.pressed & 64) && selection == 2) ||
        ((DISPLAY->input.pressed & 16) && selection != 2)) {
        playGameSample(60);
        if (PAGE->selection != 3) {
            PAGE->flags |= 1;
            playGameSample(91);
        } else {
            PAGE->flags &= ~1;
        }
        if (PAGE->selection == 2)
            PAGE->flags |= 4;
        setMenuDrawValue(9, 0);
        setMenuDrawValue(7, 2);
        return 2;
    }
    if (DISPLAY->input.pressed & 32) {
        PAGE->flags &= ~1;
        PAGE->flags |= 2;
        playGameSample(59);
        return 2;
    }
    if (DISPLAY->input.pressedOrRepeat & 12) {
        if (!(selection & 2) || unlocked) {
            selection ^= 1;
            moved++;
        }
    } else if (DISPLAY->input.pressedOrRepeat & 3) {
        if (!(selection & 1) || unlocked) {
            selection ^= 2;
            moved++;
        }
    }
    selection &= 3;
    PAGE->selection = selection;
    if (moved)
        playGameSample(61);
    for (i = 5; i < 9; i++)
        setMenuDrawValue(i, 2);
    setMenuDrawValue(selection + 5, 1);
    if (!unlocked)
        setMenuDrawValue(8, 3);
    return 1;
}

int waitMenuGridClose(void)
{
    int result = closeMenuGrid();

    if (result != 1)
        return 2;
    return 1;
}

int beginMenuGridFade(void)
{
    PAGE->slide = 50;
    setMenuTrailState(3);
    retractMenuPathSprites();
    setMenuClearColor(143, 135, 83);
    return 2;
}

int stepMenuGridFade(void)
{
    int t = PAGE->slide;

    if (t > 0) {
        setMenuClearColor(143 * t / 50, 135 * t / 50, 83 * t / 50);
        PAGE->slide--;
        return 0;
    }
    setMenuClearColor(0, 0, 0);
    return 64;
}

int hideMenuGrid(void)
{
    int i;

    if (closeMenuGrid() != 1) {
        PAGE->slide = 3;
        setMenuTrailState(0);
        setMenuPathSpriteState(0);
        setMenuDrawOffset(2, -330, 0);
        setMenuDrawOffset(1, -330, 0);
        for (i = 3; i < 9; i++)
            setMenuDrawValue(i, 0);
        setMenuClearColor(0, 0, 0);
        return 2;
    }
    return 1;
}

int waitMenuGridExit(void)
{
    PAGE->slide--;
    if (!PAGE->slide)
        return 128;
    return 1;
}

extern MenuPage10 menuChoiceGridState;
MenuPage10 *menuPage10 = &menuChoiceGridState;
typedef int (*MenuGridStep)(void);
MenuGridStep menuGridExitSteps[] = {waitMenuGridClose, beginMenuGridFade, stepMenuGridFade};
MenuGridStep menuGridHideSteps[] = {hideMenuGrid, waitMenuGridExit};
MenuGridStep menuGridSteps[] = {beginMenuGrid, openMenuGrid, chooseMenuGridItem, closeMenuGrid};
