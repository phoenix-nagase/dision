/* z-ai/glm-5.3-flash, round 2 of 5: 12 word(s) differ */
#include "common.h"

extern int D_800DDA20;
extern int D_800DDA24;
extern int D_800DDA2C;

void func_800CD930(unsigned int a0)
{
    int v;

    v = D_800DDA20;
    D_800DDA24 = v;
    a0 = ((a0 + 3) >> 2) << 2;
    D_800DDA20 = v + a0;
    D_800DDA2C = D_800DDA2C + a0;
}
