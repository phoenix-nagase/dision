/* z-ai/glm-5.3-flash, round 4 of 7: 16 word(s) differ */
#include "common.h"

extern char D_80112DC0[];
extern char D_80112DC4[];

void func_800E0F88(short a0, short a1, short a2, short a3)
{
    char *base;
    int mask;
    char *p;
    char *tbl;
    char *q;
    unsigned *slot;

    base = *(char **)&D_80112DC4;
    mask = 0xFFFFFF;
    p = *(char **)(base + 0x274);
    tbl = *(char **)(base + 8);
    *(char **)(base + 0x274) = p + 0x10;
    p[3] = 3;
    p[7] = 0x40;
    p[4] = 0x60;
    p[5] = 0x60;
    p[6] = 0x60;
    q = *(char **)&D_80112DC0;
    tbl += 0x20;
    *(short *)(p + 8) = a0;
    *(short *)(p + 10) = a1;
    *(short *)(p + 12) = a2;
    *(short *)(p + 14) = a3;
    slot = (unsigned *)((*(short *)(*(char **)(q + 0x3C) + 0xE) << 2) + tbl);
    *(unsigned *)p = (*(unsigned *)p & 0xFF000000) | (slot[1] & mask);
    slot = (unsigned *)((*(short *)(*(char **)(q + 0x3C) + 0xE) << 2) + tbl);
    slot[1] = (slot[1] & 0xFF000000) | ((unsigned)p & mask);
}
