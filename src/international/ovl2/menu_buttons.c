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

extern char *menuLanguageText(int, s32 *);
extern int drawMenuText(int, char *, u_long *, int, int, int, int);

void labelMenuButton(int action)
{
    clearMenuLabels();
    if (PAGE->options & 4) {
        if (action == 14)
            action = 21;
        else if (action == 15)
            action = 22;
    }
    if ((PAGE->options & 2) && action == 19)
        action = 23;
    enableMenuLabel(action + 104, 1);
}

void moveMenuButtonCursor(int direction)
{
    if (direction & 256) {
        PAGE->horizontal = -10;
        PAGE->flags &= ~512;
        PAGE->flags |= 256;
    } else if (direction & 512) {
        PAGE->horizontal = 10;
        PAGE->flags &= ~256;
        PAGE->flags |= 512;
    } else if (direction & 1024) {
        PAGE->vertical = -10;
        PAGE->flags &= ~2048;
        PAGE->flags |= 1024;
    } else if (direction & 2048) {
        PAGE->vertical = 10;
        PAGE->flags &= ~1024;
        PAGE->flags |= 2048;
    }
    if (PAGE->flags & 256) {
        if (PAGE->horizontal < 0) {
            PAGE->horizontal++;
            setMenuEntryValue(8, PAGE->horizontal > 0 ? PAGE->horizontal : -PAGE->horizontal);
        } else if (PAGE->horizontal < 10) {
            PAGE->horizontal++;
            setMenuEntryValue(7, PAGE->horizontal);
        } else {
            PAGE->flags &= ~256;
        }
    } else if (PAGE->flags & 512) {
        if (PAGE->horizontal > 0) {
            PAGE->horizontal--;
            setMenuEntryValue(7, PAGE->horizontal);
        } else if (PAGE->horizontal > -10) {
            PAGE->horizontal--;
            setMenuEntryValue(8, PAGE->horizontal > 0 ? PAGE->horizontal : -PAGE->horizontal);
        } else {
            PAGE->flags &= ~512;
        }
    }
    if (PAGE->flags & 1024) {
        if (PAGE->vertical < 0) {
            PAGE->vertical++;
            setMenuEntryValue(10, PAGE->vertical > 0 ? PAGE->vertical : -PAGE->vertical);
        } else if (PAGE->vertical < 10) {
            PAGE->vertical++;
            setMenuEntryValue(9, PAGE->vertical);
        } else {
            PAGE->flags &= ~1024;
        }
    } else if (PAGE->flags & 2048) {
        if (PAGE->vertical > 0) {
            PAGE->vertical--;
            setMenuEntryValue(9, PAGE->vertical);
        } else if (PAGE->vertical > -10) {
            PAGE->vertical--;
            setMenuEntryValue(10, PAGE->vertical > 0 ? PAGE->vertical : -PAGE->vertical);
        } else {
            PAGE->flags &= ~2048;
        }
    }
}

int selectMenuButton(void)
{
    MenuControlCell *cells = PAGE->layouts[PAGE->profile];
    MenuControlCell *current = cells;
    int pressed = DISPLAY->input.pressed;
    int count = menuControlCounts[PAGE->profile];
    short target = 21;
    int i;

    for (i = 0; i < count; i++) {
        if (cells[i].binding == PAGE->button)
            current = &cells[i];
    }
    if (pressed & 32) {
        playGameSample(59);
        return 64;
    }
    if (pressed & 64) {
        playGameSample(61);
        PAGE->flags &= ~16;
        return 1;
    }
    if (pressed & 16) {
        playGameSample(60);
        return 4;
    }
    if (pressed & 1) {
        target = current->up;
        playGameSample(61);
    } else if (pressed & 2) {
        target = current->down;
        playGameSample(61);
    } else if (pressed & 4) {
        target = current->left;
        playGameSample(61);
    } else if (pressed & 8) {
        target = current->right;
        playGameSample(61);
    }
    moveMenuButtonCursor(target);
    if ((target & 31) == 22)
        return 1;
    if ((target & 31) == 23)
        return 2;
    if ((target & 31) != 21)
        PAGE->button = target & 31;
    labelMenuButton(PAGE->buttons[PAGE->button]);
    setMenuDrawValue(91, 0);
    setMenuDrawValue(92, 0);
    return 0;
}

int beginMenuButtonList(void)
{
    PAGE->buttonChoice = PAGE->buttons[PAGE->button];
    if (PAGE->editing & 2)
        return 16;
    else {
        if (PAGE->profile == 3 && PAGE->button - 2U < 4) {
            PAGE->flags |= 4096;
            setMenuDrawValue(92, 1);
        } else {
            PAGE->flags &= ~4096;
            setMenuDrawValue(91, 1);
        }
        PAGE->slide = 0;
        playGameSample(100);
    }
    return 16;
}

int openMenuButtonList(void)
{
    int a, b;

    if (PAGE->editing & 2) {
        PAGE->editing &= ~2;
        return 16;
    }
    if (PAGE->flags & 4096) {
        a = 2;
        b = 5;
    } else {
        a = 1;
        b = 4;
    }
    if (PAGE->slide < 10) {
        setMenuEntryValue(a, PAGE->slide);
        setMenuEntryValue(b, PAGE->slide);
        PAGE->slide++;
        return 0;
    }
    PAGE->editing &= ~2;
    setMenuEntryValue(a, PAGE->slide);
    setMenuEntryValue(b, PAGE->slide);
    return 16;
}

int chooseMenuButton(void)
{
    u8 *buttons = PAGE->buttons;
    u8 *axes = PAGE->axes;
    int repeat = DISPLAY->input.pressedOrRepeat;
    int i;
    int action;

    for (i = 0; i < 21; i++)
        setMenuDrawValue(i + 51, 2);
    for (i = 0; i < menuControlCounts[PAGE->profile]; i++) {
        int used = PAGE->buttons[PAGE->layouts[PAGE->profile][i].binding];
        if (used != 20)
            setMenuDrawValue(used + 51, 1);
    }
    for (i = 0; i < 4; i++) {
        action = PAGE->axes[i];
        if (action < 8) {
            setMenuDrawValue(action + 51, 1);
            setMenuDrawValue(action + 52, 1);
        }
    }
    setMenuDrawValue(PAGE->buttonChoice + 51, 4);
    labelMenuButton(PAGE->buttonChoice);
    if (repeat & 32) {
        playGameSample(59);
        playGameSample(101);
        return 16;
    }
    if (repeat & 64)
        return 0;
    if (repeat & 16) {
        playGameSample(60);
        if (PAGE->buttonChoice == 14 || PAGE->buttonChoice == 19 || PAGE->buttonChoice == 15) {
            PAGE->editing |= 2;
            return 4;
        }
        playGameSample(101);
        for (i = 0; i < 15; i++) {
            if (buttons[i] == PAGE->buttonChoice)
                buttons[i] = 20;
        }
        for (i = 0; i < 4; i++) {
            if (axes[i] == (PAGE->buttonChoice & 0xFE) && axes[i] < 8)
                axes[i] = 12;
        }
        buttons[PAGE->button] = PAGE->buttonChoice;
        return 16;
    }
    if (repeat & 2) {
        playGameSample(61);
        if (PAGE->buttonChoice == 10)
            PAGE->buttonChoice = 0;
        else if (PAGE->buttonChoice == 20)
            PAGE->buttonChoice = 11;
        else
            PAGE->buttonChoice++;
    } else if (repeat & 1) {
        playGameSample(61);
        if (PAGE->buttonChoice == 0)
            PAGE->buttonChoice = 10;
        else if (PAGE->buttonChoice == 11)
            PAGE->buttonChoice = 20;
        else
            PAGE->buttonChoice--;
    } else if (repeat & 8) {
        if (PAGE->buttonChoice < 10) {
            PAGE->buttonChoice += 11;
            playGameSample(61);
        } else if (PAGE->buttonChoice == 10) {
            PAGE->buttonChoice = 20;
            playGameSample(61);
        }
    } else if (repeat & 4) {
        if (PAGE->buttonChoice >= 11) {
            PAGE->buttonChoice -= 11;
            playGameSample(61);
        }
    }
    return 0;
}

int closeMenuButtonList(void)
{
    int a, b;

    if (PAGE->flags & 4096) {
        a = 2;
        b = 5;
    } else {
        a = 1;
        b = 4;
    }
    if (PAGE->slide > 0) {
        PAGE->slide--;
        setMenuEntryValue(a, PAGE->slide);
        setMenuEntryValue(b, PAGE->slide);
        return 0;
    }
    setMenuEntryValue(a, PAGE->slide);
    setMenuEntryValue(b, PAGE->slide);
    return 8;
}

int beginMenuButtonVariant(void)
{
    PAGE->alternateSlide = 0;
    PAGE->alternate = 0;
    setMenuEntryValue(3, 0);
    setMenuEntryValue(6, 0);
    clearMenuLabels();
    if (PAGE->buttonChoice == 14 || PAGE->buttonChoice == 15)
        enableMenuLabel(139, 1);
    else if (PAGE->buttonChoice == 19)
        enableMenuLabel(141, 1);
    if (PAGE->alternate == 0) {
        setMenuDrawValue(81, 1);
        setMenuDrawValue(82, 2);
    } else if (PAGE->alternate == 1) {
        setMenuDrawValue(81, 2);
        setMenuDrawValue(82, 1);
    }
    playGameSample(100);
    return 16;
}

int openMenuButtonVariant(void)
{
    if (PAGE->alternateSlide < 10) {
        setMenuEntryValue(3, PAGE->alternateSlide);
        setMenuEntryValue(6, PAGE->alternateSlide);
        PAGE->alternateSlide++;
        return 0;
    }
    setMenuEntryValue(3, PAGE->alternateSlide);
    setMenuEntryValue(6, PAGE->alternateSlide);
    return 16;
}

int chooseMenuButtonVariant(void)
{
    int pressed = DISPLAY->input.pressed;

    if (pressed & 32) {
        playGameSample(59);
        playGameSample(101);
        PAGE->alternate = 2;
        PAGE->alternateSlide = 10;
        return 16;
    }
    if (!(pressed & 64)) {
        if (pressed & 16) {
            PAGE->alternateSlide = 10;
            playGameSample(60);
            playGameSample(101);
            switch (PAGE->buttonChoice) {
            case 14:
            case 15:
                if (!PAGE->alternate)
                    PAGE->options |= 4;
                else if (PAGE->alternate == 1)
                    PAGE->options &= ~4;
                break;
            case 19:
                if (!PAGE->alternate)
                    PAGE->options |= 2;
                else if (PAGE->alternate == 1)
                    PAGE->options &= ~2;
                break;
            }
            return 16;
        }
        if (pressed & 2) {
            if (PAGE->alternate == 0) {
                PAGE->alternate = 1;
                playGameSample(61);
            }
        } else if (pressed & 1) {
            if (PAGE->alternate == 1) {
                PAGE->alternate = 0;
                playGameSample(61);
            }
        }
    }
    {
        u8 first[] = {2, 4, 3, 5, 5};
        u8 second[] = {4, 0, 2, 4, 4};
        int x1 = first[DISPLAY->languageId] + 121;
        int x2 = second[DISPLAY->languageId] + 121;
        int font1, font2;
        char *text;

        if (PAGE->alternate == 0) {
            font1 = 12;
            font2 = 14;
        } else {
            font1 = 14;
            font2 = 12;
        }
        text = menuLanguageText(42, menuFrame->f200B4);
        menuFrame->packet = drawMenuText(font1, text, menuFrame->ot, menuFrame->packet, x1, 294, 0x808080);
        text = menuLanguageText(43, menuFrame->f200B4);
        menuFrame->packet = drawMenuText(font2, text, menuFrame->ot, menuFrame->packet, x2, 323, 0x808080);
    }
    if (!PAGE->alternate) {
        setMenuDrawValue(81, 1);
        setMenuDrawValue(82, 2);
    } else if (PAGE->alternate == 1) {
        setMenuDrawValue(81, 2);
        setMenuDrawValue(82, 1);
    }
    return 0;
}

int closeMenuButtonVariant(void)
{
    u8 *buttons = PAGE->buttons;
    u8 *axes = PAGE->axes;
    int a, b, i;

    if (PAGE->flags & 4096) {
        a = 2;
        b = 5;
    } else {
        a = 1;
        b = 4;
    }
    if (PAGE->alternate == 0 || PAGE->alternate == 1) {
        if (PAGE->alternateSlide > 0) {
            setMenuEntryValue(3, PAGE->alternateSlide);
            setMenuEntryValue(6, PAGE->alternateSlide);
            setMenuEntryValue(a, PAGE->alternateSlide);
            setMenuEntryValue(b, PAGE->alternateSlide);
            PAGE->alternateSlide--;
        } else {
            PAGE->editing &= ~2;
            setMenuEntryValue(3, PAGE->alternateSlide);
            setMenuEntryValue(6, PAGE->alternateSlide);
            setMenuEntryValue(a, PAGE->alternateSlide);
            setMenuEntryValue(b, PAGE->alternateSlide);
            for (i = 0; i < 15; i++) {
                if (buttons[i] == PAGE->buttonChoice)
                    buttons[i] = 20;
            }
            for (i = 0; i < 4; i++) {
                if (axes[i] == (PAGE->buttonChoice & 0xFE) && axes[i] < 8)
                    axes[i] = 12;
            }
            buttons[PAGE->button] = PAGE->buttonChoice;
            return 32;
        }
    } else if (PAGE->alternate == 2) {
        if (PAGE->alternateSlide > 0) {
            setMenuEntryValue(3, PAGE->alternateSlide);
            setMenuEntryValue(6, PAGE->alternateSlide);
            PAGE->alternateSlide--;
        } else {
            setMenuEntryValue(3, PAGE->alternateSlide);
            setMenuEntryValue(6, PAGE->alternateSlide);
            return 8;
        }
    }
    return 0;
}

MenuControlStep menuButtonSelect[] = {selectMenuButton};
MenuControlStep menuButtonList[] = {beginMenuButtonList, openMenuButtonList, chooseMenuButton, closeMenuButtonList};
MenuControlStep menuButtonVariant[] = {
    beginMenuButtonVariant, openMenuButtonVariant, chooseMenuButtonVariant, closeMenuButtonVariant,
};
MenuControlStep *menuButtonHandlers[] = {menuButtonSelect, menuButtonList, menuButtonVariant};
