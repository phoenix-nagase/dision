/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 104, built 100 (4 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"

extern int *D_800C6ED0[];

int func_8003B2E4(int a0)
{
    int *p;
    int v;

    p = D_800C6ED0[a0];
    if (p == 0)
        return a0;
    v = p[0];
    if (v & 1)
        return a0;
    if (v & 2)
        a0 += 0x400000;
    a0 += (0x8000 - p[1]) << 6;
    return a0;
}
