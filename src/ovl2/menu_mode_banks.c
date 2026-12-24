#include "common.h"
#include "ovl2/menu_modes.h"

/* Context byte 0 selects a bank object and byte 1 selects its step. */
const void *menuModeBanks[11] = {
    &menuMode0Steps, &menuMode1Steps, &calibrationSteps, &menuMode3Steps,
    &menuMode4Steps, &resultsListSteps, &menuMode6Steps, &audioMeterSteps,
    &previewSteps, &recordConfirmSteps, &menuFadeSteps
};
