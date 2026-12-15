/* z-ai/glm-5.3-flash, round 5 of 7: 5 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern int *D_800BCE5C;
extern int D_800C6FD0[];
extern char D_800C70D0[];

void func_80038320(int idx)
{
    int *p = &D_800BCE5C[idx];
    int *q = &D_800C6FD0[idx];

    *p &= ~0x200;
    *p &= ~0x400;
    *p &= 0xFFFF7FFF;
    *q &= 0xFF000000;
    *p &= ~0x10000;
    *q |= 0x4;
    D_800C70D0[idx] = 0x96;
}
