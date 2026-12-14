/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 76, built 68 (18 word(s) differ word by word) */
#include "common.h"

extern int *func_80027410(int a0);
extern void *D_800D1518;

void func_800CD734(void)
{
    int *p = func_80027410(0x18);

    p[3] = 0x3FFF;
    p[1] = 0xFF;
    p[2] = 0;
    p[0] = 0;
    p[4] = 0xFF;
    p[5] = 0;

    D_800D1518 = p;
}
