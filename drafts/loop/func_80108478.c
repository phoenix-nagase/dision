/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 88, built 92 (17 word(s) differ word by word) */
#include "common.h"

extern int D_80112DC4;
extern void func_800A8440();

void func_80108478(int arg)
{
    int p;

    if (arg == 0)
    {
        p = *(int *)D_80112DC4;
        func_800A8440(p + 0xD0 + 0xD8);
    }
    else if (arg == 1)
    {
        p = *(int *)D_80112DC4;
        func_800A8440(p + 0xD4 + 0xD8);
    }
}
