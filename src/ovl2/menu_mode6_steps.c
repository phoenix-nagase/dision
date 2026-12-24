#include "common.h"
#include "ovl2/menu_modes.h"

extern void beginPanelSaveMenu(void);
extern void stepPanelSaveMenu(void);
extern void fadePanelBackFromSaveMenu(void);
extern int finishPanelSaveReturn(void);

MenuMode6Steps menuMode6Steps = {
    beginPanelSaveMenu, stepPanelSaveMenu, fadePanelBackFromSaveMenu, finishPanelSaveReturn
};
