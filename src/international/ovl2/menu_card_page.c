#include "common.h"
#include "ovl2/variables.h"

typedef struct {
    int f0, flags;
    short phase, step;
    int portStatus, f10, f14, f18;
} MenuCardPage;

typedef int (*MenuPageStep)(void);
extern MenuCardPage *menuCardPage;
extern MenuPageStep *menuCardHandlers[];
extern void initMenuSaveState(s32 *, s32 *);
extern void enableMenuCardEvents(void);
extern void clearMenuLabels(void);
extern void updateMenuCardPortPolling(void);
extern int getMenuCardPortStatus(int);
extern void setSmallMenuEntryValue(int, int);
extern void closeMenuCardEventHandles(void);

#define DISPLAY ((GameDisplayState *)gameDisplayState)

int initMenuCardPage(void)
{
    menuCardPage->f0 = 0;
    menuCardPage->flags = 0;
    menuCardPage->phase = 0;
    menuCardPage->step = 0;
    menuCardPage->f14 = 0;
    menuCardPage->f18 = 0;
    initMenuSaveState(0, 0);
    enableMenuCardEvents();
    clearMenuLabels();
    if (DISPLAY->menuModeFlags & 0x10)
        menuCardPage->flags |= 1;
    else if (DISPLAY->menuModeFlags & 8)
        menuCardPage->flags |= 1;
    return 1;
}

int stepMenuCardPage(void)
{
    int result;

    updateMenuCardPortPolling();
    menuCardPage->portStatus = getMenuCardPortStatus(0);
    setSmallMenuEntryValue(1, DISPLAY->vsyncTick * 64);
    setSmallMenuEntryValue(2, -DISPLAY->vsyncTick * 64);
    result = menuCardHandlers[menuCardPage->phase][menuCardPage->step]();
    if (result & 1)
        menuCardPage->step++;
    else if (result & 0x40)
        menuCardPage->step += 2;
    else if (result & 2) {
        menuCardPage->step = 0;
        menuCardPage->phase++;
    } else if (result & 0x100) {
        menuCardPage->step = 0;
        menuCardPage->phase--;
    } else if (result & 0x10) {
        menuCardPage->phase = 3;
        menuCardPage->step = 0;
    } else if (result & 4) {
        menuCardPage->phase = 2;
        menuCardPage->step = 0;
    } else if (result & 0x20) {
        closeMenuCardEventHandles();
        return 0x100;
    } else if (result & 0x80) {
        menuCardPage->phase = 18;
        menuCardPage->step = 0;
    }
    return 0;
}

int (*menuPage9Steps[2])(void) = {initMenuCardPage, stepMenuCardPage};
