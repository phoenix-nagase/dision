#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/international_menu.h"
#include "ovl2/international_controls.h"

#define PAGE menuControls
#define DISPLAY ((GameDisplayState *)gameDisplayState)

extern void setMenuDrawValue(int, int);
extern int playGameSample(int);
extern MenuControlStep *menuAxisHandlers[], *menuButtonHandlers[];
extern void (*menuControlDefaults[])(void);
extern void updateMenuControlTabs(void);
extern void setMenuDrawOffset(int, int, int);
extern int drawMenuControlIcon(int, int, int, int);
extern void moveMenuButtonCursor(int);

int stepMenuAxisEdit(void)
{
    int result, value, state, i;
    MenuControls *page;

    updateMenuControlTabs();
    if (!PAGE->selection) {
        result = menuAxisHandlers[PAGE->subphase][PAGE->substep]();
        if (PAGE->flags & 128)
            setMenuDrawOffset(2, 40, 0);
        else if (PAGE->flags & 64)
            setMenuDrawOffset(2, -40, 0);
        else
            setMenuDrawOffset(2, 0, 0);
        if (result & 64)
            return 16;
        if (result & 1) {
            PAGE->selection = 3;
            setMenuDrawOffset(2, 0, 0);
        } else if (result & 2) {
            PAGE->selection = 1;
            setMenuDrawOffset(2, 0, 0);
        } else if (result & 4) {
            PAGE->subphase++;
            PAGE->substep = 0;
        } else if (result & 16) {
            PAGE->substep++;
        } else if (result & 8) {
            PAGE->subphase--;
            PAGE->substep = 0;
        } else if (result & 32) {
            PAGE->subphase = PAGE->substep = 0;
        }
    } else {
        if ((DISPLAY->input.pressed & 64) && PAGE->selection != 3) {
            playGameSample(61);
            PAGE->selection = 3;
            PAGE->flags &= ~16;
        } else if (DISPLAY->input.pressed & 16) {
            if (PAGE->selection == 3) {
                playGameSample(60);
                if (PAGE->flags & 16)
                    menuControlDefaults[PAGE->profile]();
                else
                    return 64;
            }
        } else if (DISPLAY->input.pressed & 32) {
            playGameSample(59);
            return 16;
        } else if (DISPLAY->input.pressedOrRepeat & 2) {
            PAGE->selection++;
            playGameSample(61);
            if (!(PAGE->flags & 4) && PAGE->selection == 2)
                PAGE->selection++;
            if (PAGE->selection > 3)
                PAGE->selection = 0;
            page = PAGE;
            if (page->selection == 0) {
                if (page->profile == 1) {
                    page->axis = 3;
                } else {
                    page->axis = 0;
                }
            }
        } else if (DISPLAY->input.pressedOrRepeat & 1) {
            PAGE->selection--;
            playGameSample(61);
            if (!(PAGE->flags & 4) && PAGE->selection == 2)
                PAGE->selection--;
            if (PAGE->selection < 0)
                PAGE->selection = 3;
            page = PAGE;
            if (page->selection == 0) {
                page->axis = 3;
            }
        } else if (DISPLAY->input.pressed & 8) {
            switch (PAGE->selection) {
            case 1:
                break;
            case 2:
                playGameSample(46);
                return 2;
            case 3:
                if (!(PAGE->flags & 16)) {
                    PAGE->flags |= 16;
                    playGameSample(46);
                }
                break;
            }
        } else if (DISPLAY->input.pressed & 4) {
            switch (PAGE->selection) {
            case 1:
                playGameSample(46);
                return 64;
            case 2:
                break;
            case 3:
                if (PAGE->flags & 16) {
                    PAGE->flags &= ~16;
                    playGameSample(46);
                }
                break;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (!PAGE->selection && PAGE->axis == i) {
            value = 31;
            state = 1;
        } else {
            value = 1;
            state = 2;
        }
        setMenuDrawValue(21 + 2 * i, PAGE->axes[i] + PAGE->reversed[i] + value);
        setMenuDrawValue(22 + 2 * i, PAGE->axes[i] + (1 - PAGE->reversed[i]) + value);
        {
            u8 highlight = state;

            setMenuDrawValue(11 + 2 * i, highlight);
            setMenuDrawValue(12 + 2 * i, highlight);
        }
    }
    return 0;
}

int beginMenuButtonEdit(void)
{
    switch (PAGE->profile) {
    case 0:
        selectMenuDrawList(18);
        break;
    case 1:
        selectMenuDrawList(20);
        break;
    case 3:
        selectMenuDrawList(22);
        break;
    case 2:
        selectMenuDrawList(24);
        break;
    }
    PAGE->subphase = PAGE->substep = 0;
    PAGE->button = PAGE->layouts[PAGE->profile][0].binding;
    setMenuEntryValue(1, 0);
    setMenuEntryValue(2, 0);
    setMenuEntryValue(3, 0);
    setMenuEntryValue(4, 0);
    setMenuEntryValue(5, 0);
    setMenuEntryValue(6, 0);
    setMenuEntryValue(7, 10);
    setMenuEntryValue(8, 0);
    setMenuEntryValue(9, 10);
    /* This call reserves v0 as for an implicit int result. */
    ((int (*)(int, int))setMenuEntryValue)(10, 0);
    PAGE->flags |= 32;
    return 1;
}

int stepMenuButtonEdit(void)
{
    int result, i;
    int icon, binding, index = 0;
    short target = 21;
    MenuControlCell *layout = PAGE->layouts[PAGE->profile];

    updateMenuControlTabs();
    if (!PAGE->selection) {
        result = menuButtonHandlers[PAGE->subphase][PAGE->substep]();
        for (i = 0; i < menuControlCounts[PAGE->profile]; i++) {
            binding = layout[i].binding;
            icon = PAGE->buttons[binding];
            if (icon == 14 && (PAGE->options & 4))
                icon = 21;
            else if (icon == 15 && (PAGE->options & 4))
                icon = 22;
            else if (icon == 19 && (PAGE->options & 2))
                icon = 23;
            if (binding == PAGE->button) {
                setMenuDrawValue(binding + 11, 1);
                menuFrame->packet = drawMenuControlIcon(menuFrame->packet, i, icon, 1);
            } else {
                setMenuDrawValue(binding + 11, 2);
                menuFrame->packet = drawMenuControlIcon(menuFrame->packet, i, icon, 0);
            }
        }
        if (PAGE->flags & 128)
            setMenuDrawOffset(2, 40, 0);
        else if (PAGE->flags & 64)
            setMenuDrawOffset(2, -40, 0);
        else
            setMenuDrawOffset(2, 0, 0);
        if (result & 64)
            return 16;
        if (result & 1) {
            PAGE->selection = 3;
            setMenuDrawOffset(2, 0, 0);
        } else if (result & 2) {
            PAGE->selection = 1;
            setMenuDrawOffset(2, 0, 0);
        } else if (result & 4) {
            PAGE->subphase++;
            PAGE->substep = 0;
        } else if (result & 16) {
            PAGE->substep++;
        } else if (result & 8) {
            PAGE->subphase--;
            PAGE->substep = 0;
        } else if (result & 32) {
            PAGE->subphase = PAGE->substep = 0;
        }
    } else {
        for (i = 0; i < menuControlCounts[PAGE->profile]; i++) {
            binding = layout[i].binding;
            icon = PAGE->buttons[binding];
            if (icon == 14 && (PAGE->options & 4))
                icon = 21;
            else if (icon == 15 && (PAGE->options & 4))
                icon = 22;
            else if (icon == 19 && (PAGE->options & 2))
                icon = 23;
            setMenuDrawValue(layout[i].binding + 11, 2);
            menuFrame->packet = drawMenuControlIcon(menuFrame->packet, i, icon, 0);
        }
        if (DISPLAY->input.pressed & 32) {
            playGameSample(59);
            return 16;
        }
        if ((DISPLAY->input.pressed & 64) && PAGE->selection != 3) {
            playGameSample(61);
            PAGE->selection = 3;
            PAGE->flags &= ~16;
        } else if (DISPLAY->input.pressed & 16) {
            if (PAGE->selection == 3) {
                playGameSample(60);
                if (PAGE->flags & 16)
                    menuControlDefaults[PAGE->profile]();
                else
                    return 64;
            }
        } else if (DISPLAY->input.pressed & 2) {
            PAGE->selection++;
            playGameSample(61);
            if (!(PAGE->flags & 4) && PAGE->selection == 2)
                PAGE->selection++;
            if (PAGE->selection > 3) {
                for (i = 0; i < menuControlCounts[PAGE->profile]; i++) {
                    if (PAGE->layouts[PAGE->profile][i].binding == PAGE->button) {
                        index = i;
                    }
                }
                target = PAGE->layouts[PAGE->profile][index].fromTop;
                PAGE->selection = 0;
            }
        } else if (DISPLAY->input.pressed & 1) {
            PAGE->selection--;
            playGameSample(61);
            if (!(PAGE->flags & 4) && PAGE->selection == 2)
                PAGE->selection--;
            if (PAGE->selection == 0) {
                for (i = 0; i < menuControlCounts[PAGE->profile]; i++) {
                    if (PAGE->layouts[PAGE->profile][i].binding == PAGE->button) {
                        index = i;
                    }
                }
                target = PAGE->layouts[PAGE->profile][index].fromBottom;
            }
        } else if (DISPLAY->input.pressed & 8) {
            switch (PAGE->selection) {
            case 1:
                break;
            case 2:
                break;
            case 3:
                if (!(PAGE->flags & 16)) {
                    PAGE->flags |= 16;
                    playGameSample(46);
                }
                break;
            }
        } else if (DISPLAY->input.pressed & 4) {
            switch (PAGE->selection) {
            case 1:
                playGameSample(46);
                return 64;
            case 2:
                playGameSample(46);
                return 128;
            case 3:
                if (PAGE->flags & 16) {
                    PAGE->flags &= ~16;
                    playGameSample(46);
                }
                break;
            }
        }
        moveMenuButtonCursor(target);
        if ((target & 31) == 22)
            return 1;
        if ((target & 31) == 23)
            return 2;
        if ((target & 31) != 21)
            PAGE->button = target & 31;
    }
    return 0;
}

extern int beginMenuAxisEdit(void);
MenuControlStep menuControlEdit[] = {beginMenuAxisEdit, stepMenuAxisEdit};
MenuControlStep menuControlLayout[] = {beginMenuButtonEdit, stepMenuButtonEdit};
