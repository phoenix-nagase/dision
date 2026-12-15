/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 36, built 40 (9 word(s) differ word by word) */
#include "common.h"

extern volatile char *D_80112DC4;

int func_800DE718(void)
{
    volatile char *p;

    p = D_80112DC4;
    p[0x7E] = 0;
    p = D_80112DC4;
    *(volatile int *)(p + 0x50) = 0;
    p[0x7D] = 1;
    return 1;
}
