/* z-ai/glm-5.3-flash, round 4 of 7: 25 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"

extern int *D_800BCFE0;
extern int *D_800BCFE4;
extern int *D_800BCE54;

void func_80043E0C(int a0, int a1, int a2, int a3)
{
    int n = D_800BCFE0[2];
    unsigned char *p = (unsigned char *)D_800BCFE4 + n * 24;
    int v = D_800BCE54[3];

    p[4] = 0;
    p[6] = 0;
    *(int *)(p + 8) = a0;
    *(int *)(p + 0xC) = a1;
    *(int *)(p + 0x10) = a2;
    p[5] = ((v + a3) & 0xF) << 4;
    D_800BCFE0[2] = n + 1;
}
