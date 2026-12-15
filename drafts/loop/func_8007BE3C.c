/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 244, built 264 (64 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern int *D_800BD0B0;

int func_8007BE3C(int idx, int *src)
{
    int *base;
    int *p;
    int n;

    base = D_800BD0B0;
    if (idx < 0)
        return -1;
    if ((~*base & (1 << idx)) == 0)
    {
        p = (int *)((char *)base + idx * 0x908 + 4);
        n = (p[0] - 1) & 0x1F;
        p = (int *)((char *)p + n * 0x40 + 0x108);
        p[0] = src[0];
        p[1] = src[1];
        p[2] = src[2];
        p[4] = src[4];
        p[5] = src[5];
        p[6] = src[6];
        p[7] = src[7];
        p[8] = src[8];
        p[9] = src[9];
        p[10] = src[10];
        p[11] = src[11];
        p[12] = src[12];
        p[13] = src[13];
        p[14] = src[14];
        return idx;
    }
    return -1;
}
