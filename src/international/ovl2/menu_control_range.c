#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/international_menu.h"
#include "ovl2/international_controls.h"

#define PAGE menuControls
#define DISPLAY ((GameDisplayState *)gameDisplayState)

extern void applyMenuControlProfile(void);

extern int calibrateMenuTwist(void);
INCLUDE_ASM(INTL_OVL2_ASM "/menu_control_range", calibrateMenuTwist);

extern int calibrateMenuSticks(void);
INCLUDE_ASM(INTL_OVL2_ASM "/menu_control_range", calibrateMenuSticks);

int beginMenuControlRange(void)
{
    int i;
    int kind = DISPLAY->input.deviceKind;

    PAGE->rangeStep = 0;
    if (kind & 5)
        return 2;
    switch (PAGE->profile) {
    case 1:
        selectMenuDrawList(25);
        break;
    case 0:
        selectMenuDrawList(33);
        break;
    case 3:
        selectMenuDrawList(26);
        break;
    case 2:
        break;
    }
    for (i = 0; i < 4; i++) {
        PAGE->high[i] = 136;
        PAGE->low[i] = 128;
        PAGE->f60[i] = 16;
        PAGE->f64[i] = 240;
    }
    return 1;
}

int stepMenuControlRange(void)
{
    int result;

    if (PAGE->profile == 1)
        result = calibrateMenuTwist();
    else
        result = calibrateMenuSticks();
    if (result & 1)
        return 2;
    return (result << 5) & 64;
}

int finishMenuControls(void)
{
    applyMenuControlProfile();
    return 16;
}

MenuControlStep menuControlRange[] = {beginMenuControlRange, stepMenuControlRange};
MenuControlStep menuControlEnd[] = {finishMenuControls};
