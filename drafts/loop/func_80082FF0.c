/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 100, built 96 (21 word(s) differ word by word) */
#include "common.h"

extern char D_800BCF90[];

int func_80082FF0(void)
{
    int *p = (int *)(D_800BCF90 + 0x3964);
    int v = *p;
    int mask;
    int m = 1;
    int r = (int)(D_800BCF90 + 0x3968);

    if (v < 0)
        return 0;

    mask = v & ((unsigned)v >> 16);

    while (mask & m)
    {
        m <<= 1;
        r += 0x1C;
    }

    *p = (v | m) | (m << 16);
    return r;
}
