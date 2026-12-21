#include "common.h"

extern int func_800DEFEC(void);
extern int func_800DEFF4(void);
extern int func_800DF2B0(void);
extern int func_800DF2E8(void);
extern int offsetSegmentQuadratic(void);
extern int func_800DF45C(void);

int (*segmentTransforms[6])(void) = {
    func_800DEFEC, func_800DEFF4, func_800DF2B0, func_800DF2E8,
    offsetSegmentQuadratic, func_800DF45C
};
