/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 80, built 92 (23 word(s) differ word by word) */
#include "common.h"
#include "ace3/variables.h"

extern char D_800B1880[];
extern struct { int w[4]; } D_800B17F0[];

void func_8004BD18(int a0, int a1, void *a2)
{
    struct { int w[4]; } *p;

    p = (void *)(D_800B17F0 + (D_800B1880[(a0 - 2) * 8 + a1] * 16));
    *(int *)a2 = p->w[0];
    ((int *)a2)[1] = p->w[1];
    ((int *)a2)[2] = p->w[2];
    ((int *)a2)[3] = p->w[3];
}
