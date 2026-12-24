#include "ovl2/map_steps.h"
#include "ovl2/menu_banks.h"
#include "ovl2/picture_banks.h"

extern MenuAction statPanelHandlers[2];
extern MenuAction menuBank3Steps[4];
extern MenuAction menuBank4Steps[2];

/* +0x84 selects a bank. +0x86 selects a callback within that bank. */
const void *menuViewerBanks[9] = {
    mapIntroSteps, &mapScreenSteps, statPanelHandlers,
    menuBank3Steps, menuBank4Steps, &pictureListBank,
    &menuBank6, &stagePictureBank, &recordViewerSteps
};
