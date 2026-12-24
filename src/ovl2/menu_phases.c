#include "common.h"
#include "ovl2/functions.h"
#include "ovl2/menu_phases.h"

extern int initPictureMenu(void);
extern void updatePictureMenuSelection(void);
extern void reloadPictureMenu(void);
extern void dispatchPictureMenuOpenDiscCheck(void);
extern void dispatchPictureMenuCancelDiscCheck(void);
extern int initPanelMenu(void);
extern void updatePanelMenu(void);
extern void startPanelMenuReload(void);
extern void reloadPanelMenuForRecordConfirm(void);

MenuPhases3 menuPhases3 = {
    initPictureMenu, updatePictureMenuSelection, dispatchSinglePictureStep,
    reloadPictureMenu, dispatchPictureMenuOpenDiscCheck, dispatchPictureMenuCancelDiscCheck
};

MenuPhases4 menuPhases4 = {
    initPanelMenu, updatePanelMenu, startPanelMenuReload, reloadPanelMenuForRecordConfirm
};
