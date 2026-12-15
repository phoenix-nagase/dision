/* z-ai/glm-5.3-flash, round 4 of 7: size differs: retail 144, built 148 (28 word(s) differ word by word) */
#include "common.h"

extern void *D_800BCE54;
extern void *D_800BCF90;
extern int func_80093C90(int a, int b);

void func_8008812C(int a0, unsigned short *a1)
{
    int t;

    t = (0x18 - a0) * 0x1400;
    if (t / 6 >= 0x100) {
        int *q = (int *)D_800BCE54;
        q[5] = func_80093C90(q[4] + 8, q[5]);
        *(int *)((char *)D_800BCF90 + 0x5C8) = 1;
    } else {
        a1[0] = a1[1];
    }
}
