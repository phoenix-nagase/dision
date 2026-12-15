/* z-ai/glm-5.3-flash, round 2 of 5: 15 word(s) differ */
#include "common.h"
#include "ace3/variables.h"

extern int *D_800BCF18;
extern unsigned char *D_800BCF0C;
extern int D_800C6FD0[];

void func_8004C338(int idx)
{
    int *pp;
    int v;
    unsigned char *q;

    pp = &D_800BCF18[idx];
    v = *pp;
    if (v & 1) {
        *pp = v & -2;
        q = &D_800BCF0C[idx];
        D_800C6FD0[q[2]] &= ~0x200000;
        D_800C6FD0[q[3]] &= ~0x400000;
    }
}
