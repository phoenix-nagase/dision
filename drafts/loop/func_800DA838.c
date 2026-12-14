/* z-ai/glm-5.3-flash, round 4 of 7: size differs: retail 96, built 108 (20 word(s) differ word by word) */
#include "common.h"
#include "ovl1/structs.h"

extern int *volatile D_800DD9DC;

void func_800DA838(int idx, short a, short b, short c)
{
    int *p;

    if ((unsigned)idx >= 0x10)
        return;

    p = D_800DD9DC;
    *(short *)(p[0x12] + idx * 2) = a;
    if (b >= 0)
        *(short *)(p[0x11] + idx * 2) = b;
    if (c >= 0)
    {
        p = D_800DD9DC;
        *(short *)(p[0x10] + idx * 2) = c;
    }
}
