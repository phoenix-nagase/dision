#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/international_menu.h"
#include "ovl2/international_controls.h"

extern MenuControlStep *menuControlHandlers[];
extern void startMenuPathSprites(void);
extern void retractMenuPathSprites(void);

#define PAGE menuControls
#define DISPLAY ((GameDisplayState *)gameDisplayState)

int beginMenuControls(void)
{
    PAGE->phase = PAGE->step = 0;
    PAGE->editing = PAGE->flags = PAGE->options = 0;
    PAGE->selection = 1;
    initMenuTimBatch(menuFrame->controlTimBatch, 0x9000, 6);
    /* The PSX caller reserves v0 as for an implicit int return. The
     * sprite routine has no result and nothing reads that register. */
    ((int (*)(void))retractMenuPathSprites)();
    PAGE->layouts[0] = menuControlLayout0;
    PAGE->layouts[1] = menuControlLayout1;
    PAGE->layouts[2] = menuControlLayout2;
    PAGE->layouts[3] = menuControlLayout3;
    return 2;
}

int waitMenuControls(void)
{
    if (stepMenuTimBatch() == 1)
        return 2;
    return 1;
}

int runMenuControls(void)
{
    int result;

    if (PAGE->phase >= 2) {
        if (DISPLAY->input.status & 11) {
            PAGE->phase = 0;
            PAGE->step = 0;
        }
        if (PAGE->deviceKind != DISPLAY->input.deviceKind) {
            PAGE->phase = 0;
            PAGE->step = 0;
        }
    }
    result = menuControlHandlers[PAGE->phase][PAGE->step]();
    if (result & 1) {
        PAGE->step++;
    } else if (result & 2) {
        PAGE->phase++;
        PAGE->step = 0;
    } else if (result & 128) {
        PAGE->phase--;
        PAGE->step = 0;
    } else if (result & 16) {
        startMenuPathSprites();
        return 8;
    } else if (result & 4) {
        PAGE->phase = 0;
        PAGE->step = 0;
    } else if (result & 32) {
        PAGE->phase = 5;
        PAGE->step = 0;
    } else if (result & 64) {
        PAGE->phase = 2;
        PAGE->step = 0;
    }
    return 1;
}

extern MenuControlStep menuControlCheck[], menuControlImage[], menuControlSelect[];
extern MenuControlStep menuControlEdit[], menuControlLayout[], menuControlRange[], menuControlEnd[];

MenuControlStep *menuControlHandlers[] = {
    menuControlCheck, menuControlImage, menuControlSelect, menuControlEdit,
    menuControlLayout, menuControlRange, menuControlEnd,
};
