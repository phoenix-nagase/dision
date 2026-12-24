#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"

/* Indexed by the selected stage. A value of 3 accepts either disc. */
u8 stageDiscMask[60] = {
    3, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    2, 2, 2, 2, 2, 2, 2, 2, 2, 3,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    2, 2, 2, 2, 2, 2, 2, 2, 2, 3,
    2, 2, 2, 2, 1, 2, 2, 1, 1, 3,
};

DiscCheck *discCheck = &discCheckState;

int (*discCheckSteps[4])(void *) = {
    resetDiscCheck, checkRecordStageDisc, waitForDiscCheckStop, retryDiscCheckWhenBusy
};
