#include "common.h"
#include "ovl1/structs.h"

extern Ovl1Handler rankSteps[], menuIntroSteps[], menuPageSteps[];
extern Ovl1Handler secondaryMenuSteps[], menuGroup6Steps[];

Ovl1Handler *menuGroups[8] = {
    0, rankSteps, menuIntroSteps, menuPageSteps, secondaryMenuSteps, 0, menuGroup6Steps, 0
};
