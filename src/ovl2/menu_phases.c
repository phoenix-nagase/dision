#include "common.h"
#include "ovl2/functions.h"
#include "ovl2/menu_phases.h"

extern int initPictureMenu(void);
extern void updatePictureMenuSelection(void);
extern void reloadPictureMenu(void);
extern void dispatchPictureMenuOpenDiscCheck(void);
extern void dispatchPictureMenuCancelDiscCheck(void);
extern int func_800DE188(void);
extern void func_800DE3CC(void);
extern void func_800DE4BC(void);
extern void func_800DE540(void);

MenuPhases3 menuPhases3 = {
    initPictureMenu, updatePictureMenuSelection, dispatchSinglePictureStep,
    reloadPictureMenu, dispatchPictureMenuOpenDiscCheck, dispatchPictureMenuCancelDiscCheck
};

MenuPhases4 menuPhases4 = {
    func_800DE188, func_800DE3CC, func_800DE4BC, func_800DE540
};
