/* z-ai/glm-5.3-flash, round 6 of 7: 21 word(s) differ */
#include "common.h"

extern int *D_800BCE60;
extern int **D_80112DA8;
extern void func_800A8680(int, int);

void func_800FF100(int *dst)
{
    int **t;
    int *p;
    int m1, m2;

    t = D_80112DA8;
    func_800A8680((int)(t[2] = t[D_800BCE60[1]]), 0x100);
    t = D_80112DA8;
    m1 = 0xFFFFFF;
    m2 = 0xFF000000;
    p = t[2];
    *p = (*dst & m1) | (*p & m2);
    *dst = (*dst & m2) | (((int)t[2] + 0x3FC) & m1);
}
