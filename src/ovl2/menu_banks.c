#include "common.h"
#include "ovl2/functions.h"

/* Entries 3 and 4 of the outer table at 0x8010B1E8. */
void (*menuBank3Steps[4])(void) = {
    beginStageHandoff, waitForStageHandoffTrail, updateStageHandoffFade, requestSceneTwoOnConfirm
};
void (*menuBank4Steps[2])(void) = {
    armPictureListConfirm, enterPictureListOnConfirm
};
