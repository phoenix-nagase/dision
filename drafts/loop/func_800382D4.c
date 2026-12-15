/* z-ai/glm-5.3-flash, round 1 of 4: 3 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern int D_800C6FD0[];

int func_800382D4(int index)
{
    int *p;
    int v;

    p = &D_800C6FD0[index];
    v = *p;
    v = v & ~1;
    v = v & ~0x2000;
    v = v & ~0x1000;
    v = v & ~0x4000;
    v = v & 0xFFEFFFFF;
    v = v | 2;
    *p = v;
    return v;
}
