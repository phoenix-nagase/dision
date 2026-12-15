/* z-ai/glm-5.3-flash, round 1 of 4: 4 word(s) differ */
#include "common.h"

extern void func_80087520(int);
extern int *func_8007FDB4(int *, int, int);
extern int D_800BCF90;
extern void func_80089378(void);

void func_80089488(int a0, int a1, int a2)
{
    int *p;

    func_80087520(a0);
    p = func_8007FDB4((int *)((char *)&D_800BCF90 + 0x36C4), 1, 5);
    if (p != 0) {
        *p = 0x5DFFFF;
        p[1] = a0;
        p[2] = a1;
        p[3] = a2;
        p[4] = (int)func_80089378;
    }
}
