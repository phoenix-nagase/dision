/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 76, built 84 (18 word(s) differ word by word) */
#include "common.h"

extern int *D_800DD9D0;

void func_800D061C(void)
{
    volatile int *p = (volatile int *)D_800DD9D0;
    if (func_800D5E74(*(unsigned char *)((int)*p + 0x5A))) {
        volatile short *q = (volatile short *)((int)*p);
        q[0x26] = 14;
        q[0x27] = 3;
    }
}
