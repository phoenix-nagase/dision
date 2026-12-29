#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/international_menu.h"
#include "ovl2/international_controls.h"

#define PAGE menuControls
#define DISPLAY ((GameDisplayState *)gameDisplayState)

extern void clearMenuLabels(void);
extern void enableMenuLabel(int, int);
extern void setMenuDrawValue(int, int);
extern int playGameSample(int);

void updateMenuControlTabs(void)
{
    if (PAGE->selection)
        clearMenuLabels();
    if (PAGE->selection == 1) {
        setMenuDrawValue(7, 1);
        enableMenuLabel(56, 1);
    } else {
        setMenuDrawValue(7, 2);
    }
    if (PAGE->flags & 4) {
        if (PAGE->selection == 2) {
            setMenuDrawValue(1, 1);
            if (PAGE->flags & 32) {
                setMenuDrawValue(2, 2);
                setMenuDrawValue(3, 4);
                enableMenuLabel(58, 1);
            } else {
                setMenuDrawValue(2, 4);
                setMenuDrawValue(3, 2);
                enableMenuLabel(57, 1);
            }
        } else {
            setMenuDrawValue(1, 2);
            if (PAGE->flags & 32) {
                setMenuDrawValue(2, 2);
                setMenuDrawValue(3, 1);
            } else {
                setMenuDrawValue(2, 1);
                setMenuDrawValue(3, 2);
            }
        }
    } else {
        setMenuDrawValue(1, 3);
        setMenuDrawValue(2, 3);
        setMenuDrawValue(3, 3);
    }
    if (PAGE->flags & 16) {
        setMenuDrawValue(5, 2);
        if (PAGE->selection == 3) {
            setMenuDrawValue(6, 4);
            enableMenuLabel(59, 1);
        } else {
            setMenuDrawValue(6, 1);
        }
    } else {
        if (PAGE->selection == 3) {
            setMenuDrawValue(5, 4);
#ifdef REGION_USA
            if (DISPLAY->input.deviceKind & 16)
                enableMenuLabel(55, 1);
            else
#endif
                enableMenuLabel(54, 1);
        } else {
            setMenuDrawValue(5, 1);
        }
        setMenuDrawValue(6, 2);
    }
}

int selectMenuAxis(void)
{
    PAGE->flags &= ~192;
    PAGE->axisChoice = PAGE->axes[PAGE->axis] / 2;
    setMenuDrawValue(PAGE->axisChoice + 31, 4);
    clearMenuLabels();
    if (PAGE->axisChoice < 6)
        enableMenuLabel(PAGE->axisChoice + 62, 1);
    else
        enableMenuLabel(124, 1);
    switch (PAGE->profile) {
    case 0:
    case 3:
        if (PAGE->axis < 2)
            PAGE->flags |= 128;
        else if (PAGE->axis == 2 || PAGE->axis == 3)
            PAGE->flags |= 64;
        if (DISPLAY->input.pressed & 32) {
            PAGE->flags &= ~192;
            playGameSample(59);
            return 64;
        }
        if (DISPLAY->input.pressed & 64) {
            playGameSample(61);
            PAGE->flags &= ~16;
            return 1;
        }
        if (DISPLAY->input.pressed & 16) {
            playGameSample(60);
            return 4;
        }
        if (DISPLAY->input.pressedOrRepeat & 2) {
            playGameSample(61);
            if (PAGE->axis < 3)
                PAGE->axis++;
            else
                return 2;
        } else if (DISPLAY->input.pressedOrRepeat & 1) {
            playGameSample(61);
            if (PAGE->axis)
                PAGE->axis--;
            else
                return 1;
        }
        break;
    case 1:
        PAGE->flags |= 128;
        if (DISPLAY->input.pressed & 32) {
            PAGE->flags &= ~192;
            playGameSample(59);
            return 64;
        }
        if (DISPLAY->input.pressed & 64) {
            playGameSample(61);
            PAGE->flags &= ~16;
            return 1;
        }
        if (DISPLAY->input.pressed & 16) {
            playGameSample(60);
            return 4;
        }
        if (DISPLAY->input.pressedOrRepeat & 2) {
            playGameSample(61);
            return 2;
        } else if (DISPLAY->input.pressedOrRepeat & 1) {
            playGameSample(61);
            return 1;
        }
        break;
    case 2:
        break;
    }
    return 0;
}

int beginMenuAxisList(void)
{
    PAGE->axisChoice = PAGE->axes[PAGE->axis] / 2;
    if (PAGE->editing & 1) {
        PAGE->slide = 10;
    } else {
        PAGE->slide = 0;
        setMenuEntryValue(1, 0);
        setMenuEntryValue(2, 0);
        setMenuEntryValue(3, 0);
        setMenuEntryValue(4, 0);
    }
    return 16;
}

int openMenuAxisList(void)
{
    if (PAGE->slide < 10) {
        PAGE->slide++;
        if (PAGE->flags & 64) {
            setMenuEntryValue(1, PAGE->slide);
            setMenuEntryValue(3, PAGE->slide);
        } else if (PAGE->flags & 128) {
            setMenuEntryValue(2, PAGE->slide);
            setMenuEntryValue(4, PAGE->slide);
        }
    } else {
        PAGE->slide = 10;
        if (PAGE->flags & 64) {
            setMenuEntryValue(1, 10);
            setMenuEntryValue(3, 10);
        } else if (PAGE->flags & 128) {
            setMenuEntryValue(2, 10);
            setMenuEntryValue(4, 10);
        }
        return 16;
    }
    return 0;
}

int chooseMenuAxis(void)
{
    u8 *axes = PAGE->axes;
    u8 *buttons = PAGE->buttons;
    int i;

    for (i = 0; i < 7; i++)
        setMenuDrawValue(i + 31, 2);
    for (i = 0; i < 4; i++) {
        int action = PAGE->axes[i];

        if (action < 12)
            setMenuDrawValue(action / 2 + 31, 1);
    }
    for (i = 0; i < menuControlCounts[PAGE->profile]; i++) {
        int action = PAGE->buttons[PAGE->layouts[PAGE->profile][i].binding];

        if (action < 8)
            setMenuDrawValue(action / 2 + 31, 1);
    }
    setMenuDrawValue(PAGE->axisChoice + 31, 4);
    clearMenuLabels();
    if (PAGE->axisChoice < 6)
        enableMenuLabel(PAGE->axisChoice + 62, 1);
    else
        enableMenuLabel(124, 1);
    if (DISPLAY->input.pressed & 32) {
        PAGE->editing &= ~1;
        playGameSample(59);
        return 16;
    }
    if (DISPLAY->input.pressed & 64)
        return 0;
    if (DISPLAY->input.pressedOrRepeat & 2) {
        playGameSample(61);
        if (PAGE->axisChoice < 6)
            PAGE->axisChoice++;
        else
            PAGE->axisChoice = 0;
    } else if (DISPLAY->input.pressedOrRepeat & 1) {
        playGameSample(61);
        if (PAGE->axisChoice)
            PAGE->axisChoice--;
        else
            PAGE->axisChoice = 6;
    } else if (DISPLAY->input.pressed & 16) {
        playGameSample(60);
        if (PAGE->axisChoice == 0 || PAGE->axisChoice == 3 || PAGE->axisChoice == 4) {
            PAGE->editing |= 1;
            PAGE->previousAxis = axes[PAGE->axis];
            axes[PAGE->axis] = PAGE->axisChoice * 2;
            return 16;
        }
        for (i = 0; i < 4; i++) {
            if (axes[i] == PAGE->axisChoice * 2)
                axes[i] = 12;
        }
        for (i = 0; i < menuControlCounts[PAGE->profile]; i++) {
            if (PAGE->axisChoice * 2 < 8) {
                if (buttons[PAGE->layouts[PAGE->profile][i].binding] == PAGE->axisChoice * 2)
                    buttons[PAGE->layouts[PAGE->profile][i].binding] = 20;
                if (buttons[PAGE->layouts[PAGE->profile][i].binding] == PAGE->axisChoice * 2 + 1)
                    buttons[PAGE->layouts[PAGE->profile][i].binding] = 20;
            }
        }
        PAGE->editing &= ~1;
        axes[PAGE->axis] = PAGE->axisChoice * 2;
        return 16;
    }
    return 0;
}

int closeMenuAxisList(void)
{
    if (PAGE->editing & 1)
        return 4;
    if (PAGE->slide > 0) {
        PAGE->slide--;
        if (PAGE->flags & 64) {
            setMenuEntryValue(1, PAGE->slide);
            setMenuEntryValue(3, PAGE->slide);
        } else if (PAGE->flags & 128) {
            setMenuEntryValue(2, PAGE->slide);
            setMenuEntryValue(4, PAGE->slide);
        }
    } else {
        PAGE->slide = 0;
        if (PAGE->flags & 64) {
            setMenuEntryValue(1, 0);
            setMenuEntryValue(3, 0);
        } else if (PAGE->flags & 128) {
            setMenuEntryValue(2, 0);
            setMenuEntryValue(4, 0);
        }
        return 8;
    }
    return 0;
}

void labelMenuAxisDirection(void)
{
    int axis = PAGE->axis;
    int choice = PAGE->axisChoice;
    int reverse = PAGE->reversed[axis];

    clearMenuLabels();
    if (DISPLAY->input.deviceKind & 16) {
        enableMenuLabel(choice * 6 + 70 + reverse * 3, 1);
    } else {
        int group = choice * 6;
        int direction = 68 + axis % 2;

        enableMenuLabel(group + direction + reverse * 3, 1);
    }
}

int beginMenuAxisDirection(void)
{
    PAGE->previousReverse = PAGE->reversed[PAGE->axis];
    labelMenuAxisDirection();
    return 16;
}

int chooseMenuAxisDirection(void)
{
    u8 *axis = &PAGE->axes[PAGE->axis];
    u8 *reverse = &PAGE->reversed[PAGE->axis];
    u8 *buttons = PAGE->buttons;
    int i;

    labelMenuAxisDirection();
    if (DISPLAY->input.pressed & 32) {
        *reverse = PAGE->previousReverse;
        *axis = PAGE->previousAxis;
        playGameSample(60);
        return 8;
    }
    if (DISPLAY->input.pressed & 64)
        return 0;
    if ((DISPLAY->input.pressedOrRepeat & 3) && PAGE->axis % 2 == 0) {
        playGameSample(61);
        *reverse = 1 - *reverse;
    } else if ((DISPLAY->input.pressedOrRepeat & 12) && PAGE->axis % 2 == 1) {
        playGameSample(61);
        *reverse = 1 - *reverse;
    } else if (DISPLAY->input.pressed & 16) {
        playGameSample(60);
        *axis = PAGE->previousAxis;
        for (i = 0; i < 4; i++) {
            if (PAGE->axes[i] == PAGE->axisChoice * 2)
                PAGE->axes[i] = 12;
        }
        for (i = 0; i < menuControlCounts[PAGE->profile]; i++) {
            if (PAGE->axisChoice * 2 < 8) {
                if (buttons[PAGE->layouts[PAGE->profile][i].binding] == PAGE->axisChoice * 2)
                    buttons[PAGE->layouts[PAGE->profile][i].binding] = 20;
                if (buttons[PAGE->layouts[PAGE->profile][i].binding] == PAGE->axisChoice * 2 + 1)
                    buttons[PAGE->layouts[PAGE->profile][i].binding] = 20;
            }
        }
        *axis = PAGE->axisChoice * 2;
        return 16;
    }
    return 0;
}

int closeMenuAxisDirection(void)
{
    if (PAGE->slide > 0) {
        PAGE->slide--;
        if (PAGE->flags & 64) {
            setMenuEntryValue(1, PAGE->slide);
            setMenuEntryValue(3, PAGE->slide);
        } else if (PAGE->flags & 128) {
            setMenuEntryValue(2, PAGE->slide);
            setMenuEntryValue(4, PAGE->slide);
        }
    } else {
        PAGE->slide = 0;
        if (PAGE->flags & 64) {
            setMenuEntryValue(1, 0);
            setMenuEntryValue(3, 0);
        } else if (PAGE->flags & 128) {
            setMenuEntryValue(2, 0);
            setMenuEntryValue(4, 0);
        }
        PAGE->editing &= ~1;
        return 32;
    }
    return 0;
}

MenuControlStep menuAxisSelect[] = {selectMenuAxis};
MenuControlStep menuAxisList[] = {beginMenuAxisList, openMenuAxisList, chooseMenuAxis, closeMenuAxisList};
MenuControlStep menuAxisDirection[] = {beginMenuAxisDirection, chooseMenuAxisDirection, closeMenuAxisDirection};
MenuControlStep *menuAxisHandlers[] = {menuAxisSelect, menuAxisList, menuAxisDirection};
