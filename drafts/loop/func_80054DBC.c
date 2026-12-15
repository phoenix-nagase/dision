/* z-ai/glm-5.3-flash, round 3 of 6: size differs: retail 256, built 260 (18 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern unsigned char D_800BCEB4[];

int func_80054DBC(void)
{
    unsigned char *p = D_800BCEB4;
    unsigned char c = p[0x34];

    if (c == 0xFF)
        return 5;
    if (c == 0)
        return 4;

    if (c == 2)
    {
        int a0;
        if (p[0x37] < p[0xB] + p[0x21])
            return 3;
        a0 = p[0x2E] + p[0x2D];
        if (a0 < p[0x36])
            return 3;
        if (a0 < p[0x35])
            return 2;
        return 1;
    }

    if (c == 1)
    {
        int a0 = *(int *)(p + 0xC);
        if (a0 < *(short *)(p + 0x38))
            return 1;
        if (a0 < *(short *)(p + 0x3A))
            return 2;
        return 3;
    }

    if (c == 4)
    {
        int a0 = *(int *)(p + 4);
        if (a0 < *(short *)(p + 0x38))
        {
            if (a0 < *(short *)(p + 0x3A))
                return 3;
            return 2;
        }
        return 1;
    }

    return 4;
}
