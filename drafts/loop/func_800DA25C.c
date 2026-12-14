/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 76, built 68 (18 word(s) differ word by word) */
#include "common.h"
#include "ovl1/structs.h"

extern int *func_80027410(int arg);
extern int *D_800DDA60;

void func_800DA25C(void)
{
    int *p;

    p = (int *)func_80027410(0x101C);
    p[3] = 0x3FFF;
    p[1] = 0;
    p[2] = 0;
    p[0] = 0;
    p[4] = 0xFF;
    p[5] = 0;
    D_800DDA60 = p;
}
