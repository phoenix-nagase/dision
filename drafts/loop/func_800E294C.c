/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 224, built 232 (53 word(s) differ word by word) */
#include "common.h"

extern volatile int **D_80112DF0;
extern int func_800AF358();

int func_800E294C(int idx, char val)
{
    int r;

    if (func_800AF358((*D_80112DF0)[5]) == 1) {
        r = 0;
    } else if (func_800AF358((*D_80112DF0)[6]) == 1) {
        r = 1;
    } else if (func_800AF358((*D_80112DF0)[7]) == 1) {
        r = 2;
    } else if (func_800AF358((*D_80112DF0)[8]) == 1) {
        r = 3;
    } else {
        return -1;
    }

    *(char *)((char *)*D_80112DF0 + idx + 0x34C) = val;
    return r;
}
