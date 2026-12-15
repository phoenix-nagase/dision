/* z-ai/glm-5.3-flash, round 4 of 7: size differs: retail 216, built 212 (53 word(s) differ word by word) */
#include "common.h"

extern char *D_80112DC0;
extern char *D_80112DC4;

void func_800E1040(int a, short b, int c, int d, unsigned char e)
{
    char *p;
    char *t;
    char *r;
    char *tab;
    char *o;
    int ac;
    int cc;
    int i;
    int u;
    int v;
    int m1;
    int m2;

    p = D_80112DC4;
    ac = a;
    t = *(char **)(p + 0x274);
    cc = c;
    *(char **)(p + 0x274) = t + 0x10;
    r = *(char **)(p + 8);
    t[3] = 3;
    t[7] = 0x60;
    tab = r + 0x20;
    t[7] = e ? 0x62 : 0x60;
    t[4] = 0x60;
    t[5] = 0x60;
    t[6] = 0x60;
    o = D_80112DC0;
    m1 = 0xFFFFFF;
    *(short *)(t + 8) = ac;
    *(short *)(t + 0xA) = b;
    *(short *)(t + 0xC) = cc;
    *(short *)(t + 0xE) = d;
    m2 = 0xFF000000;
    i = *(short *)(*(char **)(o + 0x3C) + 0xE);
    u = *(int *)t;
    v = *(int *)(tab + i * 4 + 4);
    *(int *)t = (u & m2) | (v & m1);
    i = *(short *)(*(char **)(o + 0x3C) + 0xE);
    v = *(int *)(tab + i * 4 + 4);
    *(int *)(tab + i * 4 + 4) = (v & m2) | ((int)t & m1);
}
