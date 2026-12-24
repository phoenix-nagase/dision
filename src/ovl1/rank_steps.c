#include "common.h"
#include "ovl1/structs.h"

void beginRankDisplay(void);
void updateRankDisplay(void);

Ovl1Handler rankSteps[] = {beginRankDisplay, updateRankDisplay};
