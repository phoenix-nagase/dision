#include "common.h"

int bootInitialDrawHeight = 0;

/* Four phases shift the rows horizontally before the stripe effect. */
int bootCurveTargets[4] = {-48, 92, -8, 0};
int bootCurveSteps[4] = {-6, 14, -10, 2};
