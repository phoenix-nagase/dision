#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/international_menu.h"

typedef struct {
    short phase, step;
    int f4, f8, fC, f10;
    char pad14[26];
    short f2E;
    u8 profile;
    u8 pad31[3];
    int deviceKind;
    char pad38[16];
    u8 *layouts[4];
    u8 f58[4], f5C[4], f60[4], f64[4], f68;
} MenuControls;

extern MenuControls *menuControls;
extern u8 menuControlLayout0[], menuControlLayout1[], menuControlLayout2[], menuControlLayout3[];
typedef int (*MenuOptionStep)(void);
extern MenuOptionStep *menuControlHandlers[];
extern void startMenuPathSprites(void);
extern void retractMenuPathSprites(void);

#define PAGE menuControls
#define DISPLAY ((GameDisplayState *)gameDisplayState)

int beginMenuControls(void)
{
    PAGE->phase = PAGE->step = 0;
    PAGE->f8 = PAGE->fC = PAGE->f10 = 0;
    PAGE->f2E = 1;
    initMenuTimBatch(menuFrame->f200C0, 0x9000, 6);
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

extern MenuOptionStep menuControlCheck[], menuControlImage[], menuControlSelect[];
extern MenuOptionStep menuControlEdit[], menuControlLayout[], menuControlRange[], menuControlEnd[];

MenuOptionStep *menuControlHandlers[] = {
    menuControlCheck, menuControlImage, menuControlSelect, menuControlEdit,
    menuControlLayout, menuControlRange, menuControlEnd,
};
