/* z-ai/glm-5.3-flash, round 6 of 7: 11 word(s) differ */
#include "common.h"

extern void *D_800BCE60[];
extern int *D_800BCFEC;
extern int D_800BCFE8;

void func_8004C824(void)
{
    int *p = D_800BCFEC;

    p[0x43] = 0;
    p[0x42] = 0;
    D_800BCFE8 = p[*(int *)((void **)D_800BCE60 + 1)];
}
