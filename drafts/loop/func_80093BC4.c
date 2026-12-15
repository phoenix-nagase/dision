/* z-ai/glm-5.3-flash, round 5 of 7: 31 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern int *D_800BCF90;
extern int func_80093B2C(int a0, int a1, int a2, int a3);

int func_80093BC4(int a0, int a1, int a2, int a3)
{
    int t0 = a1;
    int v;

    if (a3 >= 0x1000)
        return t0;

    v = 0xF00140;
    a3 = 0x1000 - a3;
    *(u32 *)0x1F800000 = 0;
    *(u32 *)0x1F800004 = v;
    if (a2 == 0)
        a3 = -a3;

    D_800BCF90[0x172] = 1;
    t0 = func_80093B2C(a0, t0, 0x1F800000, a3);

    *(u32 *)t0 = 0x1000000;
    *(u32 *)(t0 + 4) = 0xE6000001;
    *(u32 *)t0 = (*(u32 *)t0 & 0xFF000000) | (*(u32 *)a0 & 0xFFFFFF);
    *(u32 *)a0 = (*(u32 *)a0 & 0xFF000000) | ((t0 + 8) & 0xFFFFFF);

    return t0 + 8;
}
