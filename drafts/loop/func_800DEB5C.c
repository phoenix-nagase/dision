/* z-ai/glm-5.3-flash, round 2 of 5: 2 word(s) differ */
#include "common.h"

extern int *D_80112DC4;

void func_800DEB5C(int a0, int a1, short a2, short a3, short a4, short a5)
{
    int *p = D_80112DC4 + a0;
    short *q;

    q = (short *)(a1 * 12 + *(int *)((char *)p + 0x16C));
    q[5] = a2;
    q = (short *)(a1 * 12 + *(int *)((char *)p + 0x16C));
    q[2] = a3;
    q = (short *)(a1 * 12 + *(int *)((char *)p + 0x16C));
    q[3] = a4;
    q = (short *)(a1 * 12 + *(int *)((char *)p + 0x16C));
    q[4] = a5;
}
