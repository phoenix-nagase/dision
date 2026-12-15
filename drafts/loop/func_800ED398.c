/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 208, built 188 (50 word(s) differ word by word) */
#include "common.h"

typedef struct {
    short f0;
    unsigned short f2, f4, f6;
    char pad8[0xC];
    int f14;
} S1_800ED398;

typedef struct {
    short f0, f2, f4, f6, f8, fA, fC, fE, f10, f12, f14, f16;
} S2_800ED398;

extern S1_800ED398 *D_80112DB0;

void func_800ED398(void)
{
    S1_800ED398 *p;
    S2_800ED398 *q;
    short t, u;
    int a, b;

    p = D_80112DB0;
    p->f14 += 0x10;
    q = (S2_800ED398 *)((char *)p + p->f0 * 32 + 0x1450);
    q->f0 = 4;
    q->f2 = p->f2;
    q->f4 = p->f4;
    q->f6 = p->f6;
    a = q->f10;
    u = q->f16;
    b = q->f12;
    t = q->f14;
    q->fE = u;
    q->f8 = a;
    q->fA = b;
    q->fC = t;
    q->f14 = 1;
    q->f16 = 2;
    q->f10 = a + t / 2;
    q->f12 = b + u / 2 - 1;
}
