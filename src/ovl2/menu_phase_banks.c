#include "common.h"
#include "ovl2/menu_phases.h"

/* f7C selects a bank object and f7D selects a phase within it. */
const void *menuPhaseBanks[6] = {
    &menuChoicePhases, &menuPhases1, &menuPhases2,
    &menuPhases3, &menuPhases4, &menuPhases5
};
