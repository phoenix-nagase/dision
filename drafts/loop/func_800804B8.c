/* z-ai/glm-5.3-flash, round 2 of 5: 7 word(s) differ */
#include "common.h"

extern int *func_8007ECE8(int, int);
extern void func_80080140(int, int, int);

void func_800804B8(int x, int a1, int a2)
{
    int *p;
    int t;

    t = a1 & 0xF;
    p = func_8007ECE8(1, x);
    p[2] = (p[2] & ~0xFF0) | ((a2 & 0xFF) << 4);
    p[2] = (p[2] & ~0xF) | t;
    func_80080140(x, t, a2);
}
