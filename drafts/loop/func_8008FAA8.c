/* claude-sonnet-5-5, round 4 of 7: size differs: retail 500, built 452 (124 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

int func_8008FAA8(unsigned int *a0, unsigned int *a1, unsigned int *a2, int a3)
{
    unsigned int *p;
    unsigned int *last;
    int x;
    int v0;
    unsigned int t;
    unsigned int c;

    v0 = 0x1000 - a3;
    if (v0 < 0)
        v0 = 0;
    c = (0x7F * v0) >> 12;
    c = c | (c << 8) | (c << 16);
    t = (((int *)D_800BCE60)[1] == 0) << 8;
    a1[0] = (((unsigned int)(a1 + 2)) & 0xFFFFFF) | 0x1000000;
    a1[1] = 0xE6000001;
    p = a1 + 2;
    if (a2) {
        p = a1 + 5;
        a1[2] = (((unsigned int)p) & 0xFFFFFF) | 0x2000000;
        a1[3] = (((t + 0x100) & 0x100) << 11) | 0xE5000000;
        a1[4] = 0;
    }
    for (x = 0; x < 0x140; x += 0x100) {
        p[0] = (((unsigned int)(p + 10)) & 0xFFFFFF) | 0x9000000;
        p[1] = (((x & 0x3FF) >> 6) | 0x140) | ((t & 0x100) >> 4) | ((t & 0x200) << 2) | 0xE1000200;
        p[2] = c | 0x62000000;
        p[3] = x;
        p[4] = ((((x & 0x3FF) >> 6) | 0x120) | ((t & 0x100) >> 4) | ((t & 0x200) << 2) | 0xE1000200);
        p[5] = x ? 0xF00040 : 0xF00100;
        p += 10;
    }
    last = p - 10;
    if (a2) {
        unsigned int v = *a2;
        last = p;
        p[0] = 0x2000000;
        p[2] = 0;
        p[1] = (v & 0x7FF) | (((v << 5) >> 21) << 11) | 0xE5000000;
        p += 3;
    }
    *last = (*last & 0xFF000000) | ((unsigned int)a1 & 0xFFFFFF);
    *a0 = (*a0 & 0xFF000000) | ((unsigned int)a1 & 0xFFFFFF);
    return (int)p;
}
