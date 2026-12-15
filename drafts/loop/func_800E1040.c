/* claude-sonnet-5-5, round 2 of 5: 24 word(s) differ */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "psyq/libgpu.h"

void func_800E1040(int a, int b, int c, int d, unsigned char e)
{
    char *p;
    char *t;
    int *tab;
    int *o;
    int idx;
    unsigned m1;
    unsigned m2;
    short sa = a;
    short sc = c;

    p = (char *)D_80112DC4;
    t = *(char **)(p + 0x274);
    *(char **)(p + 0x274) = t + 0x10;
    tab = (int *)(*(char **)(p + 8) + 0x20);
    t[3] = 3;
    t[7] = 0x60;
    t[7] = e ? 0x62 : 0x60;
    t[4] = 0x60;
    t[5] = 0x60;
    t[6] = 0x60;
    o = (int *)D_80112DC0;
    *(short *)(t + 8) = sa;
    *(short *)(t + 0xA) = b;
    *(short *)(t + 0xC) = sc;
    *(short *)(t + 0xE) = d;
    m1 = 0xFFFFFF;
    m2 = 0xFF000000;
    idx = *(short *)(*(char **)((char *)o + 0x3C) + 0xE);
    *(unsigned *)t = (*(unsigned *)t & m2) | ((unsigned)tab[idx + 1] & m1);
    idx = *(short *)(*(char **)((char *)o + 0x3C) + 0xE);
    tab[idx + 1] = (tab[idx + 1] & m2) | ((unsigned)t & m1);
}
