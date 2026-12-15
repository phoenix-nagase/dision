/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 144, built 148 (35 word(s) differ word by word) */
#include "common.h"

extern int *D_80112DC4;

int func_800FB2A0(int x)
{
    if (x == 0)
    {
        D_80112DC4[32] = 1;
        return 1;
    }
    if (x < 0x14)
        return 0;
    if (x < 0x23)
        return 1;
    if (x < 0x28)
        return 3;
    if (x < 0x2D)
        return 2;
    if (x < 0x31)
        return 3;
    if (x < 0x36)
        return 2;
    if (x == 0x36)
        return 1;
    if (x < 0x39)
        return 3;
    if (x < 0x3B)
        return 3;
    return 0;
}
