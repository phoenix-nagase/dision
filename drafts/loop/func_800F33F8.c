/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 184, built 180 (46 word(s) differ word by word) */
#include "common.h"

extern unsigned char * volatile D_80112E00;

void func_800F33F8(int arg)
{
    unsigned char *p;
    int a;
    unsigned char b;
    unsigned short h6;
    unsigned short h4;
    int r;

    a = (short)arg;
    if (a == -1) {
        p = D_80112E00 + 0x8000;
        p[0x2908] = 0;
        p = D_80112E00 + 0x8000;
        p[0x2909] = 0;
    } else {
        p = D_80112E00 + 0x8000;
        p[0x2908] = 1;
        p = D_80112E00 + 0x8000;
        p[0x2909] = arg;
    }
    p = D_80112E00 + 0x8000;
    b = p[0x2909];
    h6 = *(unsigned short *)(p + 0x28F6);
    h4 = *(unsigned short *)(p + 0x28F4);
    r = (b & 3) << 5;
    r |= ((h6 & 0x100) << 16) >> 20;
    r |= (h4 & 0x3FF) >> 6;
    r |= (h6 & 0x200) << 2;
    *(unsigned short *)(p + 0x28EC) = r;
}
