/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 228, built 204 (47 word(s) differ word by word) */
#include "common.h"

extern int *func_80084318();

int *func_800847A8(int *s2, int *s1, short *t0, int a3)
{
    int *v0;
    int x;

    if (t0[2] <= 0)
        return s1;

    if (t0[3] > 0) {
        x = 0x3000000;
        *(int *)s1 = ((int)(s1 + 4) & 0xFFFFFF) | x;
        *(int *)(s1 + 1) = 0xE1000218;
        *(int *)(s1 + 2) = 0xE20C4318;
        *(int *)(s1 + 3) = 0;
        /* mtc2 $t1, $6 ; 0x1000 - a3 -> mtc2 $8 (handwritten GTE instructions) */
        v0 = func_80084318(s1 + 4, 0x46D6, *(int *)&t0[0], *(int *)&t0[2]);
        *(int *)(v0 + 1) = 0xE1000220;
        *(int *)v0 = x;
        *(int *)(v0 + 2) = 0xE2000000;
        *(int *)(v0 + 3) = 0;
        *(short *)((short *)v0 + 1) = *(short *)((short *)s2 + 1);
        *(short *)((short *)s2 + 1) = (short)((unsigned)s1 << 8);
        v0 += 4;
    }
    return s1;
}
