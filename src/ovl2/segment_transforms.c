#include "common.h"

extern int passSegmentUnchanged(void);
extern int expandSegmentWidthThenHeight(void);
extern int isSegmentRampComplete(void);
extern int expandSegmentWidth(void);
extern int offsetSegmentQuadratic(void);
extern int offsetSegmentLinear(void);

int (*segmentTransforms[6])(void) = {
    passSegmentUnchanged, expandSegmentWidthThenHeight, isSegmentRampComplete, expandSegmentWidth,
    offsetSegmentQuadratic, offsetSegmentLinear
};
