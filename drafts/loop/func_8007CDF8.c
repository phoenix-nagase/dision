/* z-ai/glm-5.3-flash, round 5 of 7: 10 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern char *D_800BD0B0;

int func_8007CDF8(int arg, int *src)
{
    char *base;
    int m;
    char *d;

    base = D_800BD0B0;
    m = ~*(int *)(base + 0x12124);
    if (arg < 0)
        return -1;
    if (((1 << arg) & m) == 0)
    {
        d = base + (arg * 1288 + 0x12128);
        d += ((*(int *)d - 1) & 0x1F) * 32 + 0x108;
        *(int *)(d + 0) = src[0];
        *(int *)(d + 4) = src[1];
        *(int *)(d + 8) = src[2];
        *(int *)(d + 0x10) = src[4];
        *(int *)(d + 0x14) = src[5];
        *(int *)(d + 0x18) = src[6];
        return arg;
    }
    return -1;
}
