#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/international_menu.h"

extern int menuOptionOffset, menuOptionSlides[6];
extern int menuLanguageFlash, menuLanguageOriginal, menuLanguageRow, menuLanguagePhase;
extern int menuLanguageItems[5], menuLanguageIds[5];
extern void clearMenuLabels(void);
extern void enableMenuLabel(int, int);
extern void setMenuDrawValue(int, int);
extern void setMenuDrawOffset(int, int, int);
extern int playGameSample(int);

#define DISPLAY ((GameDisplayState *)gameDisplayState)

void resetMenuLanguageItems(void)
{
    int items[] = {1, 2, 3, 4, 5, 6, 7, -1};
    int i;

    for (i = 0; items[i] != -1; i++)
        setMenuDrawValue(items[i], 2);
}

int beginMenuLanguage(void)
{
    int i;

    menuLanguagePhase = 0;
    menuLanguageRow = 0;
    menuLanguageOriginal = 0;
    for (i = 0; i < 5; i++) {
        if (DISPLAY->languageId == menuLanguageIds[i])
            menuLanguageOriginal = menuLanguageRow = i;
    }
    selectMenuDrawList(31);
    resetMenuLanguageItems();
    setMenuDrawValue(menuLanguageRow + 1, 1);
    menuOptionSlides[0] = 22;
    menuOptionSlides[1] = 19;
    menuOptionSlides[2] = 23;
    menuOptionSlides[3] = 20;
    menuOptionSlides[4] = 17;
    for (i = 0; i < 5; i++)
        setMenuDrawOffset(menuLanguageItems[i], -(menuOptionSlides[i] * menuOptionSlides[i]), 0);
    menuOptionOffset = 17;
    setMenuDrawOffset(11, 289, 0);
    enableMenuLabel(1, 1);
    enableMenuLabel(2, 1);
    enableMenuLabel(3, 1);
    enableMenuLabel(4, 1);
    enableMenuLabel(5, 1);
    return 2;
}

extern void resetMenuGameItems(void);

int chooseMenuLanguage(void)
{
    int repeat = DISPLAY->input.pressedOrRepeat;
    int pressed = DISPLAY->input.pressed;
    int held = DISPLAY->input.held;

    switch (menuLanguagePhase) {
    case 0:
        menuLanguagePhase = 1;
        break;
    case 1:
        menuLanguagePhase = 2;
        break;
    case 2: {
        int i, done;

        for (i = 0, done = 0; i < 5; i++) {
            int t = --menuOptionSlides[i];
            if (t > 0)
                setMenuDrawOffset(menuLanguageItems[i], -(t * t), 0);
            else {
                setMenuDrawOffset(menuLanguageItems[i], 0, 0);
                done++;
            }
        }
        if (done >= 5)
            menuLanguagePhase = 3;
        menuOptionOffset--;
        if (menuOptionOffset > 0)
            setMenuDrawOffset(11, menuOptionOffset * menuOptionOffset, 0);
        else
            setMenuDrawOffset(11, 0, 0);
        break;
    }
    case 3:
        resetMenuLanguageItems();
        setMenuDrawValue(menuLanguageRow + 1, 1);
        if (held & 1)
            setMenuDrawValue(6, 1);
        if (held & 2)
            setMenuDrawValue(7, 1);
        if (repeat & 1) {
            playGameSample(61);
            menuLanguageRow--;
            if (menuLanguageRow < 0)
                menuLanguageRow = 4;
        } else if (repeat & 2) {
            playGameSample(61);
            menuLanguageRow++;
            if (menuLanguageRow >= 5)
                menuLanguageRow = 0;
        } else if (pressed & 16) {
            playGameSample(60);
            menuLanguageFlash = 0;
            DISPLAY->languageId = menuLanguageIds[menuLanguageRow];
            menuLanguagePhase = 5;
            return 0;
        } else if (pressed & 32) {
            playGameSample(59);
            DISPLAY->languageId = menuLanguageIds[menuLanguageOriginal];
            menuLanguagePhase = 6;
            return 0;
        }
        break;
    case 5:
        /* Retail resets the twelve game settings items during this flash. */
        resetMenuGameItems();
        if (!(menuLanguageFlash % 6))
            setMenuDrawValue(menuLanguageRow + 1, 1);
        menuLanguageFlash++;
        if (menuLanguageFlash >= 13)
            menuLanguagePhase = 6;
        break;
    case 6: {
        int i, done;

        for (i = 0, done = 0; i < 5; i++) {
            int t = ++menuOptionSlides[i];
            if (t > 0)
                setMenuDrawOffset(menuLanguageItems[i], -(t * t), 0);
            else
                setMenuDrawOffset(menuLanguageItems[i], 0, 0);
            if (t >= 17)
                done++;
        }
        if (done >= 5)
            menuLanguagePhase = 4;
        menuOptionOffset++;
        if (menuOptionOffset > 0)
            setMenuDrawOffset(11, menuOptionOffset * menuOptionOffset, 0);
        else
            setMenuDrawOffset(11, 0, 0);
        break;
    }
    case 4:
        menuLanguagePhase = 7;
        break;
    case 7:
        return 3;
    }
    return 0;
}

extern int menuGameItems[6], menuGameRow, menuGamePhase, menuGameFlash;
extern u8 menuGameFirst, menuGameInput, menuGameRadar;
extern u8 menuOldFirst, menuOldInput, menuOldRadar;

void resetMenuGameItems(void)
{
    int items[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, -1};
    int i;

    for (i = 0; items[i] != -1; i++)
        setMenuDrawValue(items[i], 2);
}

void highlightMenuGameItems(int show)
{
    int titles[] = {1, 4, 8};

    if (show)
        setMenuDrawValue(titles[menuGameRow], 1);
    if (menuGameRow == 0) {
        if (show)
            setMenuDrawValue(menuGameFirst + 2, 4);
        enableMenuLabel(menuGameFirst + 152, 1);
    } else if (show) {
        setMenuDrawValue(menuGameFirst + 2, 1);
    }
    if (menuGameRow == 1) {
        if (show)
            setMenuDrawValue(menuGameInput + 5, 4);
        enableMenuLabel(156 - menuGameInput, 1);
    } else if (show) {
        setMenuDrawValue(menuGameInput + 5, 1);
    }
    if (menuGameRow == 2) {
        if (show)
            setMenuDrawValue(menuGameRadar + 9, 4);
        enableMenuLabel(menuGameRadar + 157, 1);
    } else if (show) {
        setMenuDrawValue(menuGameRadar + 9, 1);
    }
}

int beginMenuGameOptions(void)
{
    int i;

    menuGamePhase = 0;
    menuGameRow = 0;
    if (DISPLAY->f39C == 1) {
        menuOldFirst = 0;
        menuGameFirst = 0;
    } else {
        menuOldFirst = 1;
        menuGameFirst = 1;
    }
    if (DISPLAY->input.flags & 1) {
        if (DISPLAY->input.flags & 2) {
            menuOldInput = 0;
            menuGameInput = 0;
        } else {
            menuOldInput = 1;
            menuGameInput = 1;
        }
    } else {
        menuOldInput = 2;
        menuGameInput = 2;
    }
    menuGameRadar = menuOldRadar = DISPLAY->radarMapDisabled;
    selectMenuDrawList(30);
    resetMenuGameItems();
    highlightMenuGameItems(1);
    menuOptionSlides[0] = 22;
    menuOptionSlides[1] = 17;
    menuOptionSlides[2] = 21;
    menuOptionSlides[3] = 19;
    menuOptionSlides[4] = 20;
    menuOptionSlides[5] = 18;
    for (i = 0; i < 6; i++)
        setMenuDrawOffset(menuGameItems[i], -(menuOptionSlides[i] * menuOptionSlides[i]), 0);
    menuOptionOffset = 17;
    setMenuDrawOffset(11, 289, 0);
    clearMenuLabels();
    return 2;
}

int chooseMenuGameOptions(void)
{
    int repeat = DISPLAY->input.pressedOrRepeat;
    int pressed = DISPLAY->input.pressed;
    int held = DISPLAY->input.held;
    int i;

    clearMenuLabels();
    switch (menuGamePhase) {
    case 0:
        menuGamePhase = 1;
        break;
    case 1:
        menuGamePhase = 2;
        break;
    case 2:
        for (i = 0; i < 6; i++) {
            int t = --menuOptionSlides[i];
            if (t > 0)
                setMenuDrawOffset(menuGameItems[i], -(t * t), 0);
            else
                setMenuDrawOffset(menuGameItems[i], 0, 0);
        }
        if (menuOptionSlides[0] <= 0)
            menuGamePhase = 3;
        menuOptionOffset--;
        if (menuOptionOffset > 0)
            setMenuDrawOffset(11, menuOptionOffset * menuOptionOffset, 0);
        else
            setMenuDrawOffset(11, 0, 0);
        return 0;
    case 3:
        resetMenuGameItems();
        highlightMenuGameItems(1);
        if (held & 1)
            setMenuDrawValue(11, 1);
        if (held & 2)
            setMenuDrawValue(12, 1);
        if (pressed & 16) {
            playGameSample(60);
            if (menuGameFirst == 0)
                DISPLAY->f39C = 1;
            else
                DISPLAY->f39C = 0;
            switch (menuGameInput) {
            case 0:
                DISPLAY->input.flags |= 3;
                break;
            case 1:
                DISPLAY->input.flags |= 1;
                DISPLAY->input.flags &= ~2;
                break;
            case 2:
                DISPLAY->input.flags &= ~3;
                break;
            }
            DISPLAY->radarMapDisabled = menuGameRadar;
            menuGameFlash = 0;
            menuGamePhase = 4;
            return 0;
        }
        if (pressed & 32) {
            playGameSample(59);
            if (menuOldFirst == 0)
                DISPLAY->f39C = 1;
            else
                DISPLAY->f39C = 0;
            switch (menuOldInput) {
            case 0:
                DISPLAY->input.flags |= 3;
                break;
            case 1:
                DISPLAY->input.flags |= 1;
                DISPLAY->input.flags &= ~2;
                break;
            case 2:
                DISPLAY->input.flags &= ~3;
                break;
            }
            DISPLAY->radarMapDisabled = menuOldRadar;
            menuGamePhase = 5;
            return 0;
        }
        if (repeat & 1) {
            playGameSample(61);
            if (--menuGameRow < 0)
                menuGameRow = 2;
        } else if (repeat & 2) {
            playGameSample(61);
            if (++menuGameRow >= 3)
                menuGameRow = 0;
        } else {
            switch (menuGameRow) {
            case 0:
                if ((pressed & 8) && menuGameFirst == 0) {
                    playGameSample(46);
                    menuGameFirst = 1;
                } else if ((pressed & 4) && menuGameFirst == 1) {
                    playGameSample(46);
                    menuGameFirst = 0;
                }
                break;
            case 1:
                if ((pressed & 8) && menuGameInput < 2) {
                    playGameSample(46);
                    menuGameInput++;
                    return 0;
                } else if ((pressed & 4) && menuGameInput > 0) {
                    playGameSample(46);
                    menuGameInput--;
                    return 0;
                }
                return 0;
            case 2:
                if ((pressed & 8) && menuGameRadar == 0) {
                    playGameSample(46);
                    menuGameRadar = 1;
                } else if ((pressed & 4) && menuGameRadar == 1) {
                    playGameSample(46);
                    menuGameRadar = 0;
                }
                break;
            }
        }
        break;
    case 4:
        resetMenuGameItems();
        if (!(menuGameFlash % 6))
            highlightMenuGameItems(1);
        else
            highlightMenuGameItems(0);
        if (++menuGameFlash >= 13)
            menuGamePhase = 5;
        break;
    case 5:
        for (i = 0; i < 6; i++) {
            int t = ++menuOptionSlides[i];
            if (t > 0)
                setMenuDrawOffset(menuGameItems[i], -(t * t), 0);
            else
                setMenuDrawOffset(menuGameItems[i], 0, 0);
        }
        if (menuOptionSlides[1] >= 17)
            menuGamePhase = 6;
        menuOptionOffset++;
        if (menuOptionOffset > 0)
            setMenuDrawOffset(11, menuOptionOffset * menuOptionOffset, 0);
        else
            setMenuDrawOffset(11, 0, 0);
        return 0;
    case 6:
        menuGamePhase = 7;
        break;
    case 7:
        return 3;
    }
    return 0;
}

int menuLanguageItems[5] = {2, 3, 4, 5, 6};
int menuLanguageIds[5] = {0, 2, 1, 4, 3};
int menuGameItems[6] = {2, 3, 4, 5, 6, 7};
