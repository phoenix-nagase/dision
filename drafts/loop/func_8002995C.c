/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 64, built 60 (14 word(s) differ word by word) */
#include "common.h"
#include "ace3/functions.h"

extern void *D_800BCBA8; /* in scope via common.h if declared there */

void *func_8002995C(int a0)
{
    void *base = D_800BCBA8;

    if (a0 & 0x800)
        return *(void **)((char *)base + 0x1C) + (a0 & 0x7FF) * 8;
    return *(void **)((char *)base + 0x18) + (a0 & 0x7FF) * 8;
}
