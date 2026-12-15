/* z-ai/glm-5.3-flash, round 1 of 4: 10 word(s) differ */
#include "common.h"

extern char *D_80112DDC;

void func_800D18E4(void)
{
    char *p;
    char *q;

    p = D_80112DDC;
    q = p + 0x34;
    p[0x34] = 0x14;
    q[1] = 0xE;
    q[3] = 5;
    q[4] = 4;
    q[8] = 0xD;
    q[9] = 0x10;
    q[0xA] = 7;
    q[2] = 1;
    q[5] = 0;
    q[6] = 0x14;
    q[7] = 0x14;
    q[0xB] = 0xC;
    q[0xC] = 6;
    q[0xD] = 0x14;
    q[0xE] = 0x14;

    p = D_80112DDC;
    q = p + 0x88;
    p[0x88] = 0xC;
    q[1] = 0xC;
    q[2] = 0xC;
    q[3] = 2;

    p = D_80112DDC;
    q = p + 0xA0;
    p[0xA0] = 0;
    q[1] = 0;
    q[2] = 0;
    q[3] = 0;

    D_80112DDC[0xB5] = 1;
    D_80112DDC[0xB4] = 1;
}
