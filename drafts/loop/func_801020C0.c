/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 52, built 44 (12 word(s) differ word by word) */
#include "common.h"

extern int *func_80027410(int);
extern int D_80112DAC;

void func_801020C0(void)
{
    int *ret;

    ret = func_80027410(0xA7C);
    ret[0x271] = -1;
    D_80112DAC = (int)ret;
}
