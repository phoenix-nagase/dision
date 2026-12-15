/* z-ai/glm-5.3-flash, round 1 of 4: 10 word(s) differ */
#include "common.h"

extern int *D_80112DC0;
extern int *D_80112DC4;
extern void func_800AC7F8(int *arg, int a1, int a2, int a3, int a4);

void func_800E1118(int a)
{
    int *base;
    int *tbl;
    int *p;
    int *q;
    int z;

    base = D_80112DC0;
    tbl = (int *)((int *)D_80112DC4)[2];
    p = (int *)base[1];
    base[1] = (int)(p + 3);
    z = 0;
    func_800AC7F8(p, z, z, (a & 3) << 5, 0);
    q = D_80112DC0;
    *p = (*p & 0xFF000000) |
         (tbl[*(short *)(*(int *)((char *)q + 0x3C) + 0xE)] & 0xFFFFFF);
    tbl[*(short *)(*(int *)((char *)q + 0x3C) + 0xE)] =
        (tbl[*(short *)(*(int *)((char *)q + 0x3C) + 0xE)] & 0xFF000000) |
        ((int)p & 0xFFFFFF);
}
