/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 124, built 128 (22 word(s) differ word by word) */
#include "common.h"

extern int func_80087520();
extern void func_800891EC();
extern void *D_800BCF90;

void func_800892FC(int a0, int a1, int a2)
{
    int *p;

    func_80087520(a0, a1, a2);
    p = (int *)((char *)func_8007FDB4((char *)D_800BCF90 + 0x36C4, 1, 5));
    if (p != 0) {
        p[0] = 0x5DFFFF;
        p[1] = a0;
        p[2] = a1;
        p[3] = a2;
        p[4] = (int)func_800891EC;
    }
}
