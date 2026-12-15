/* z-ai/glm-5.3-flash, round 2 of 5: 18 word(s) differ */
#include "common.h"

extern int rand(void);
extern int func_8007FDB4(int, int, int);
extern void *D_800BCF90;

void func_80082D80(int *a0, int a1)
{
    int size;
    int prim;
    int v1;   /* handwritten: mtc2 size,$30 ; mfc2 v1,$31 */
    int mask;
    int half;
    int t;

    t = a1 + (rand() & 0x3F);
    size = t - 0x20;
    if (size <= 0)
        return;

    prim = func_8007FDB4((int)((char *)D_800BCF90 + 0x600), 3, 7);
    if (prim == 0)
        return;

    *(int *)(prim + 0x00) = (((size >> 4) + 4) << 16) | 1;
    *(int *)(prim + 0x18) = (size << 16) | 0x130;
    *(short *)(prim + 0x16) = 0;

    v1 = clz(size); /* mtc2 $s0, $30 ; mfc2 $v1, $31 */

    mask = (1 << (31 - v1)) - 1;
    half = 1 << (30 - v1);

    *(int *)(prim + 0x4) = a0[0] + (((rand() & mask) - half) << 10);
    *(int *)(prim + 0xC) = a0[2] + (((rand() & mask) - half) << 10);
    *(int *)(prim + 0x8) = a0[1];
}
