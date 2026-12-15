/* z-ai/glm-5.3-flash, round 5 of 7: 9 word(s) differ */
#include "common.h"

extern char *D_80112DC0;
extern char *D_800BCE60;
extern short D_8010ADAC[];

void func_800E11F4(short a0, short a1)
{
    char *p;
    short *t;
    int x;
    int y;
    int v;
    unsigned short u0;
    unsigned short u1;

    p = D_80112DC0;
    *(short *)(p + 0x172) = a0;
    *(short *)(p + 0x170) = a1;
    t = D_8010ADAC + *(short *)((char *)D_800BCE60 + 0x38C);
    x = t[0];
    y = t[1];
    u0 = *(unsigned short *)t;
    v = *(int *)(p + x * 4 + 0xF0);
    u1 = *(unsigned short *)(t + 1);
    *(int *)(p + x * 4 + 0xF0) = v | (1 << y);
    *(unsigned short *)(p + 0x174) = u0;
    *(unsigned short *)(p + 0x176) = u1;
}
