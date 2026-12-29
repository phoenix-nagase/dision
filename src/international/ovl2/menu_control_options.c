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

extern int readMenuBindings(void);
extern void uploadMenuTim(s32 **, int, int, RECT *, int);
extern void setMenuDrawOffset(int, int, int);

int resetMenuControlCheck(void)
{
    int i;

    clearMenuLabels();
    selectMenuDrawList(16);
    PAGE->flags = 0;
    for (i = 0; i < 12; i++)
        setMenuDrawValue(i + 1, 3);
    if ((short)DISPLAY->input.status == 0) {
        if (DISPLAY->input.deviceKind & 32) {
            clearMenuLabels();
            enableMenuLabel(138, 1);
            return 1;
        }
        return 2;
    } else if ((short)DISPLAY->input.status & 2) {
        clearMenuLabels();
        enableMenuLabel(136, 1);
        return 1;
    }
    enableMenuLabel(137, 1);
    return 0;
}

int waitMenuControlCheck(void)
{
    return (DISPLAY->input.status & 11) ? 4 : 0;
}

int loadMenuControlProfile(void)
{
    if (DISPLAY->input.deviceKind & 32)
        return 4;
    if (DISPLAY->input.deviceKind & 4)
        PAGE->profile = 0;
    if (DISPLAY->input.deviceKind & 2)
        PAGE->profile = 0;
    if (DISPLAY->input.deviceKind & 16)
        PAGE->profile = 1;
    if (DISPLAY->input.deviceKind & 1)
        PAGE->profile = 2;
    if (DISPLAY->input.deviceKind & 8)
        PAGE->profile = 3;

    PAGE->deviceKind = DISPLAY->input.deviceKind;
    readMenuBindings();
    PAGE->flags = (PAGE->flags & ~15) | 8;
    switch (PAGE->profile) {
    case 0:
    case 1:
    case 3:
        PAGE->flags |= 7;
        break;
    case 2:
        break;
    }
    return 1;
}

int uploadMenuControlImage(void)
{
    uploadMenuTim(menuFrame->f200A0, PAGE->profile, 0x5528, 0, 1);
    setMenuDrawValue(121, PAGE->profile);
    return 2;
}

void drawMenuControlOptions(void)
{
    clearMenuLabels();
    if (PAGE->selection == 1) {
        setMenuDrawValue(1, 4);
        enableMenuLabel(45, 1);
    } else {
        setMenuDrawValue(1, 1);
    }
    if (PAGE->options & 1) {
        if (PAGE->selection == 2) {
            setMenuDrawValue(2, 4);
            enableMenuLabel(46, 1);
        } else {
            setMenuDrawValue(2, 1);
        }
        setMenuDrawValue(3, 2);
    } else {
        setMenuDrawValue(2, 2);
        if (PAGE->selection == 2) {
            setMenuDrawValue(3, 4);
            enableMenuLabel(47, 1);
        } else {
            setMenuDrawValue(3, 1);
        }
    }
    if (PAGE->flags & 1) {
        if (PAGE->mode == 0) {
            if (PAGE->selection == 3) {
                setMenuDrawValue(5, 4);
                enableMenuLabel(50, 1);
            } else {
                setMenuDrawValue(5, 1);
            }
            setMenuDrawValue(6, 2);
            setMenuDrawValue(7, 2);
        } else if (PAGE->mode == 1) {
            setMenuDrawValue(5, 2);
            if (PAGE->selection == 3) {
                setMenuDrawValue(6, 4);
                enableMenuLabel(49, 1);
            } else {
                setMenuDrawValue(6, 1);
            }
            setMenuDrawValue(7, 2);
        } else if (PAGE->mode == 2) {
            setMenuDrawValue(5, 2);
            setMenuDrawValue(6, 2);
            if (PAGE->selection == 3) {
                setMenuDrawValue(7, 4);
                enableMenuLabel(48, 1);
            } else {
                setMenuDrawValue(7, 1);
            }
        }
        if (PAGE->selection == 3)
            setMenuDrawValue(4, 1);
        else
            setMenuDrawValue(4, 2);
    } else {
        setMenuDrawValue(5, 3);
        setMenuDrawValue(6, 3);
        setMenuDrawValue(7, 3);
        setMenuDrawValue(4, 3);
    }
    if (PAGE->flags & 2) {
        if (PAGE->sensitivity == 0) {
            if (PAGE->selection == 4) {
                setMenuDrawValue(9, 4);
                enableMenuLabel(51, 1);
            } else {
                setMenuDrawValue(9, 1);
            }
            setMenuDrawValue(10, 2);
            setMenuDrawValue(11, 2);
        } else if (PAGE->sensitivity == 1) {
            setMenuDrawValue(9, 2);
            if (PAGE->selection == 4) {
                setMenuDrawValue(10, 4);
                enableMenuLabel(52, 1);
            } else {
                setMenuDrawValue(10, 1);
            }
            setMenuDrawValue(11, 2);
        } else if (PAGE->sensitivity == 2) {
            setMenuDrawValue(9, 2);
            setMenuDrawValue(10, 2);
            if (PAGE->selection == 4) {
                setMenuDrawValue(11, 4);
                enableMenuLabel(53, 1);
            } else {
                setMenuDrawValue(11, 1);
            }
        }
        if (PAGE->selection == 4)
            setMenuDrawValue(8, 1);
        else
            setMenuDrawValue(8, 2);
    } else {
        setMenuDrawValue(9, 3);
        setMenuDrawValue(10, 3);
        setMenuDrawValue(11, 3);
        setMenuDrawValue(8, 3);
    }
    if (PAGE->selection == 5) {
        setMenuDrawValue(12, 1);
#ifdef REGION_USA
        if (DISPLAY->input.deviceKind & 16)
            enableMenuLabel(55, 1);
        else
#endif
            enableMenuLabel(54, 1);
    } else {
        setMenuDrawValue(12, 2);
    }
}

int beginMenuControlOptions(void)
{
    PAGE->selection = 1;
    selectMenuDrawList(17);
    return 1;
}

int stepMenuControlOptions(void)
{
    if (DISPLAY->input.pressed & 32) {
        playGameSample(59);
        return 16;
    }
    if ((DISPLAY->input.pressed & 64) && PAGE->selection != 5) {
        playGameSample(61);
        PAGE->selection = 5;
    } else if ((DISPLAY->input.pressed & 16) && PAGE->selection == 5) {
        playGameSample(60);
        return 32;
    } else if (DISPLAY->input.pressed & 2) {
        PAGE->selection++;
        playGameSample(61);
        if (!(PAGE->flags & 1) && PAGE->selection == 3)
            PAGE->selection++;
        if (!(PAGE->flags & 2) && PAGE->selection == 4)
            PAGE->selection++;
        if (PAGE->selection > 5)
            PAGE->selection = 1;
    } else if (DISPLAY->input.pressed & 1) {
        PAGE->selection--;
        playGameSample(61);
        if (!(PAGE->flags & 2) && PAGE->selection == 4)
            PAGE->selection--;
        if (!(PAGE->flags & 1) && PAGE->selection == 3)
            PAGE->selection--;
        if (PAGE->selection <= 0)
            PAGE->selection = 5;
    } else if (DISPLAY->input.pressed & 8) {
        switch (PAGE->selection) {
        case 1:
            playGameSample(46);
            return 2;
        case 2:
            if (PAGE->options & 1) {
                PAGE->options &= ~1;
                playGameSample(46);
            }
            break;
        case 3:
            if (PAGE->mode < 2) {
                PAGE->mode++;
                playGameSample(46);
            }
            break;
        case 4:
            if (PAGE->sensitivity < 2) {
                PAGE->sensitivity++;
                playGameSample(46);
            }
            break;
        }
    } else if (DISPLAY->input.pressed & 4) {
        switch (PAGE->selection) {
        case 1:
            playGameSample(46);
            return 2;
        case 2:
            if (!(PAGE->options & 1)) {
                PAGE->options |= 1;
                playGameSample(46);
            }
            break;
        case 3:
            if (PAGE->mode) {
                PAGE->mode--;
                playGameSample(46);
            }
            break;
        case 4:
            if (PAGE->sensitivity) {
                PAGE->sensitivity--;
                playGameSample(46);
            }
            break;
        }
    }
    drawMenuControlOptions();
    return 0;
}

int beginMenuAxisEdit(void)
{
    if (PAGE->profile == 2)
        return 2;
    PAGE->flags &= ~32;
    switch (PAGE->profile) {
    case 0:
        selectMenuDrawList(19);
        break;
    case 1:
        selectMenuDrawList(21);
        break;
    case 3:
        selectMenuDrawList(23);
        break;
    case 2:
        break;
    }
    setMenuDrawOffset(2, 0, 0);
    setMenuEntryValue(1, 0);
    setMenuEntryValue(3, 0);
    setMenuEntryValue(2, 0);
    setMenuEntryValue(4, 0);
    PAGE->subphase = PAGE->substep = 0;
    return 1;
}

MenuControlStep menuControlCheck[] = {resetMenuControlCheck, waitMenuControlCheck};
MenuControlStep menuControlImage[] = {loadMenuControlProfile, uploadMenuControlImage};
MenuControlStep menuControlSelect[] = {beginMenuControlOptions, stepMenuControlOptions};
