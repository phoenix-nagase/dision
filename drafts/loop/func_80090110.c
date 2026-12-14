/* z-ai/glm-5.3-flash, round 2 of 5: 6 word(s) differ */
#include "common.h"

extern int *D_800BCF90;

void func_80090110(int x)
{
    int *p;

    p = D_800BCF90;
    p[0xE52 / 4] = x;
    p[0xE51 / 4] = 1;
    func_8007EFBC(x & 0xF, x >> 16);
}
