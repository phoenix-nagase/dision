/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 108, built 104 (22 word(s) differ word by word) */
#include "common.h"

extern int func_800D3D90(int);
extern int func_800DA9A8(int, int);
extern void *D_800DD9D0;

void func_800CFD60(void)
{
    int r;
    short *p;

    r = func_800D3D90(0);
    if (r == 0 || r == 6)
        return;
    r = func_800D3D90(1);
    if (r == 0 || r == 6)
        return;

    p = (short *)D_800DD9D0;
    p[0x26] = 0xA;
    func_800DA9A8(4, 0x15);
    p[0x27] = 0;
}
