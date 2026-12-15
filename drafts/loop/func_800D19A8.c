/* z-ai/glm-5.3-flash, round 2 of 5: 28 word(s) differ */
#include "common.h"

extern char *D_80112DDC;

void func_800D19A8(void)
{
    char *p;
    int one;
    int twenty;

    p = D_80112DDC;
    p[0x44] = 4;
    one = 1;
    p += 0x44;
    twenty = 0x14;
    p[0x1] = 7;
    p[0x3] = 3;
    p[0x4] = 2;
    p[0x7] = 5;
    p[0x8] = 6;
    p[0x9] = 0xE;
    p[0xB] = 0xC;
    p[0xA] = 0x10;
    p[0xC] = 0xD;
    p[0x2] = one;
    p[0x5] = 0;
    p[0x6] = twenty;
    p[0xD] = twenty;
    p[0xE] = 0x13;
    D_80112DDC[0xB5] = one;
    D_80112DDC[0xB4] = one;
}
