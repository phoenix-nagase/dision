/* z-ai/glm-5.3-flash, round 5 of 7: 36 word(s) differ */
#include "common.h"

struct S_80112DDC {
    unsigned char b[0xB6];
};

extern struct S_80112DDC *D_80112DDC;

void func_800D1A3C(void)
{
    struct S_80112DDC *p;
    unsigned char *q;

    p = (struct S_80112DDC *)(*(volatile int *)&D_80112DDC);
    p->b[0x54] = 0x14;
    q = (unsigned char *)p + 0x54;
    q[2] = 0x8;
    q[3] = 0xB;
    q[4] = 0xA;
    q[5] = 0x9;
    q[9] = 0x10;
    q[0xB] = 0xE;
    q[0xA] = 0xD;
    q[0xC] = 0xC;
    q[1] = 0x14;
    q[6] = 0x14;
    q[7] = 0x14;
    q[8] = 0x14;
    q[0xD] = 0x14;
    q[0xE] = 0x13;

    p = (struct S_80112DDC *)(*(volatile int *)&D_80112DDC);
    p->b[0x90] = 0x6;
    q = (unsigned char *)p + 0x90;
    q[1] = 0x4;
    q[2] = 0x0;
    q[3] = 0x2;

    p = (struct S_80112DDC *)(*(volatile int *)&D_80112DDC);
    p->b[0xA8] = 0x0;
    q = (unsigned char *)p + 0xA8;
    q[1] = 0x0;
    q[2] = 0x1;
    q[3] = 0x0;

    p = (struct S_80112DDC *)(*(volatile int *)&D_80112DDC);
    p->b[0xB5] = 0x1;
    p = (struct S_80112DDC *)(*(volatile int *)&D_80112DDC);
    p->b[0xB4] = 0x1;
}
