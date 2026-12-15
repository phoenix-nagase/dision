/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 104, built 96 (16 word(s) differ word by word) */
#include "common.h"

extern void *D_800BCE50;
extern void *D_80112DC4;
int func_80027338(int arg);

void func_800CE6EC(void)
{
    int *p;
    int *q;

    q = (int *)D_800BCE50;
    p = (int *)D_80112DC4;
    p[9] = func_80027338(q[0x18]);
    p[0x2E] = *(int *)p[9];
    p[0x3D] = func_80027338(((int *)p[9])[1]);
    *(short *)((char *)p + 0x1C6) = 3;
}
