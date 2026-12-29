#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/international_menu.h"
#include "ovl2/international_pages.h"

typedef int (*MenuOptionStep)(void);

extern int menuOptionPhase, menuOptionOffset, menuOptionStep, menuOptionBrowsing, menuOptionIndex;
extern int menuOptionSlides[6];
extern int menuOptionItems[5], menuOptionLabels[5];
extern MenuOptionStep *menuOptionHandlers[], *menuGridHandlers[];
extern void clearMenuLabels(void);
extern void enableMenuLabel(int, int);
extern void setMenuDrawValue(int, int);
extern void setMenuDrawOffset(int, int, int);
extern int playGameSample(int);

#define DISPLAY ((GameDisplayState *)gameDisplayState)

int beginMenuOptions(void)
{
    menuOptionIndex = 0;
    menuOptionStep = 0;
    menuOptionPhase = 0;
    menuOptionBrowsing = 1;
    initMenuTimBatch(menuFrame->f200C4, 0x9000, 10);
    clearMenuLabels();
    return 2;
}

void positionMenuOptions(void)
{
    int i;

    selectMenuDrawList(27);
    setMenuDrawValue(6, 2);
    setMenuDrawValue(7, 2);
    setMenuDrawValue(1, 2);
    setMenuDrawValue(2, 2);
    setMenuDrawValue(3, 2);
    setMenuDrawValue(4, 2);
    setMenuDrawValue(5, 2);
    setMenuDrawValue(menuOptionIndex + 1, 1);
    menuOptionSlides[0] = 17;
    menuOptionSlides[1] = 20;
    menuOptionSlides[2] = 23;
    menuOptionSlides[3] = 19;
    menuOptionSlides[4] = 22;
    for (i = 0; i < 5; i++)
        setMenuDrawOffset(menuOptionItems[i], -(menuOptionSlides[i] * menuOptionSlides[i]), 0);
    menuOptionOffset = 17;
    setMenuDrawOffset(11, 289, 0);
    clearMenuLabels();
}

int waitMenuOptions(void)
{
    if (stepMenuTimBatch() == 1)
        return 2;
    return 1;
}

int chooseMenuOption(void)
{
    int repeat = DISPLAY->input.pressedOrRepeat;
    int held = DISPLAY->input.held;
    /* The US build keeps the option count in a register. */
#ifdef REGION_USA
    int count = 4;
#else
    enum { count = 5 };
#endif

    setMenuDrawValue(6, 2);
    setMenuDrawValue(7, 2);
    setMenuDrawValue(1, 2);
    setMenuDrawValue(2, 2);
    setMenuDrawValue(3, 2);
    setMenuDrawValue(4, 2);
    setMenuDrawValue(5, 2);
    setMenuDrawValue(menuOptionIndex + 1, 1);
    if (held & 1)
        setMenuDrawValue(6, 1);
    if (held & 2)
        setMenuDrawValue(7, 1);
    if (repeat & 2) {
        playGameSample(61);
        setMenuDrawValue(7, 1);
        menuOptionIndex++;
        if (menuOptionIndex == count)
            menuOptionIndex = 0;
        menuOptionStep = 0;
        return 1;
    } else if (repeat & 1) {
        playGameSample(61);
        setMenuDrawValue(6, 1);
        menuOptionIndex--;
        if (menuOptionIndex < 0)
            menuOptionIndex = count - 1;
        menuOptionStep = 0;
        return 1;
    }
    clearMenuLabels();
    enableMenuLabel(menuOptionLabels[menuOptionIndex], 1);
    if (DISPLAY->input.pressed & 16) {
        playGameSample(60);
        menuOptionBrowsing = 0;
    }
    return 1;
}

int stepMenuOption(void)
{
    int result = menuOptionHandlers[menuOptionIndex][menuOptionStep]();

    if (result == 2)
        menuOptionStep++;
    return result;
}

int runMenuOptions(void)
{
    switch (menuOptionPhase) {
    case 0:
        positionMenuOptions();
        enableMenuLabel(menuOptionLabels[menuOptionIndex], 1);
        menuOptionPhase = 1;
        break;
    case 1:
        menuOptionPhase = 2;
        break;
    case 2: {
        int i, done;

        for (i = 0, done = 0; i < 5; i++) {
            int t = --menuOptionSlides[i];
            if (t > 0)
                setMenuDrawOffset(menuOptionItems[i], -(t * t), 0);
            else {
                setMenuDrawOffset(menuOptionItems[i], 0, 0);
                done++;
            }
        }
        if (done >= 5)
            menuOptionPhase = 3;
        menuOptionOffset--;
        if (menuOptionOffset > 0)
            setMenuDrawOffset(11, menuOptionOffset * menuOptionOffset, 0);
        else
            setMenuDrawOffset(11, 0, 0);
        enableMenuLabel(menuOptionLabels[menuOptionIndex], 1);
        break;
    }
    case 3:
        if (menuOptionBrowsing) {
            chooseMenuOption();
            if (DISPLAY->input.pressed & 32) {
                playGameSample(59);
                menuOptionPhase = 4;
            } else if (DISPLAY->input.pressed & 16) {
                menuOptionPhase = 4;
            }
        } else if (stepMenuOption() == 3) {
            menuOptionBrowsing = 1;
            menuOptionStep = 0;
            menuOptionPhase = 0;
        }
        break;
    case 4: {
        int i, done;

        for (i = 0, done = 0; i < 5; i++) {
            int t = ++menuOptionSlides[i];
            if (t > 0)
                setMenuDrawOffset(menuOptionItems[i], -(t * t), 0);
            else
                setMenuDrawOffset(menuOptionItems[i], 0, 0);
            if (t >= 17)
                done++;
        }
        if (done >= 5) {
            if (menuOptionBrowsing)
                menuOptionPhase = 5;
            else
                menuOptionPhase = 3;
        }
        menuOptionOffset++;
        if (menuOptionOffset > 0)
            setMenuDrawOffset(11, menuOptionOffset * menuOptionOffset, 0);
        else
            setMenuDrawOffset(11, 0, 0);
        break;
    }
    case 5:
        menuOptionPhase = 6;
        break;
    case 6:
        return 8;
    }
    return 1;
}

int runMenuGrid(MenuPage10 *page)
{
    int result = menuGridHandlers[page->phase][page->step]();

    switch (result) {
    case 2:
        page->step++;
        break;
    case 16:
        page->step = 0;
        switch (page->selection) {
        case 0:
            page->phase = 1;
            break;
        case 1:
            page->phase = 2;
            break;
        case 2:
            page->phase = 3;
            break;
        case 3:
            page->phase = 4;
            break;
        }
        break;
    case 4:
    case 8:
        page->phase = 0;
        page->step = 0;
        break;
    case 32:
        return 512;
    case 64:
        DISPLAY->menuReopenFlags |= 4;
        DISPLAY->menuModeFlags &= ~16;
        return 32;
    case 128:
        DISPLAY->savedMissionSlot = DISPLAY->missionSlot;
        DISPLAY->savedStageEntryId = DISPLAY->stageEntryId;
        DISPLAY->menuReopenFlags |= 64;
        return 16;
    }
    return 0;
}

extern int beginMenuControls(void);
extern int waitMenuControls(void);
extern int runMenuControls(void);
extern int beginMenuSound(void);
extern int chooseMenuSound(void);
extern int beginMenuBars(void);
extern int stepMenuBars(void);
extern int beginMenuScreen(void);
extern int adjustMenuScreen(void);
extern int beginMenuGameOptions(void);
extern int chooseMenuGameOptions(void);
extern int beginMenuLanguage(void);
extern int chooseMenuLanguage(void);
extern MenuOptionStep menuGridSteps[], menuGridExitSteps[], menuGridHideSteps[];

MenuOptionStep menuControlSteps[] = {beginMenuControls, waitMenuControls, runMenuControls};
int menuOptionItems[5] = {2, 3, 4, 5, 6};
int menuOptionLabels[5] = {143, 144, 145, 146, 147};
MenuOptionStep menuSoundSteps[] = {beginMenuSound, chooseMenuSound};
MenuOptionStep menuBarSteps[] = {beginMenuBars, stepMenuBars};
MenuOptionStep menuScreenSteps[] = {beginMenuScreen, adjustMenuScreen};
MenuOptionStep menuGameSteps[] = {beginMenuGameOptions, chooseMenuGameOptions};
MenuOptionStep menuLanguageSteps[] = {beginMenuLanguage, chooseMenuLanguage};
MenuOptionStep *menuOptionHandlers[] = {
    menuSoundSteps, menuBarSteps, menuScreenSteps, menuGameSteps, menuLanguageSteps,
};
MenuOptionStep menuOptionSteps[] = {beginMenuOptions, waitMenuOptions, runMenuOptions};
MenuOptionStep *menuGridHandlers[] = {
    menuGridSteps, menuControlSteps, menuOptionSteps, menuGridExitSteps, menuGridHideSteps,
};
