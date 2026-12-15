/* z-ai/glm-5.3-flash, round 5 of 7: 32 word(s) differ */
#include "common.h"

extern int D_80112E00;

void func_800F34F4(int arg)
{
    char *p;
    char *q;
    int a;
    unsigned short w1, w2;

    if (arg != 0) {
        p = (char *)D_80112E00 + 0x8000;
        p[0x2908] = 1;
        q = (char *)D_80112E00 + 0x8000;
        *(short *)(p + 0x28FE) = 0x15;
        q[0x2909] = 2;
    } else {
        p = (char *)D_80112E00 + 0x8000;
        *(short *)(p + 0x28FE) = 0x13;
        p[0x2908] = 0;
    }

    q = (char *)D_80112E00 + 0x8000;
    a = q[0x2909] & 3;
    w2 = *(unsigned short *)(q + 0x28F6);
    w1 = *(unsigned short *)(q + 0x28F4);
    a = (a << 5) | (((w2 & 0x100) << 16) >> 20) | ((w1 & 0x3FF) >> 6) | ((w2 & 0x200) << 2);
    *(short *)(q + 0x28EC) = a;
    a = (*(unsigned short *)(q + 0x28FE) << 6) | ((*(unsigned short *)(q + 0x28FC) >> 4) & 0x3F);
    *(short *)(q + 0x28EE) = a;
}
