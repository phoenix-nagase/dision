/* z-ai/glm-5.3-flash, round 2 of 5: 29 word(s) differ */
#include "common.h"
#include "ace3/variables.h"

extern int *D_800BCEF4;
extern char *D_800BCEEC;
extern int D_800C6FD0[];

void func_8004BDA8(int idx)
{
    int off = idx * 12;
    int *p1 = (int *)((char *)D_800BCEF4 + off);
    unsigned char *p2 = (unsigned char *)(D_800BCEEC + off);
    int n;
    int i;

    *p1 &= ~1;

    n = *(unsigned short *)(p2 + 2);
    for (i = 0; i < n; i++) {
        D_800C6FD0[p2[4 + i]] &= 0xFFEFFFFF;
    }
}
