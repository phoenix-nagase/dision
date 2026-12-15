/* claude-sonnet-5-5, round 1 of 4: size differs: retail 696, built 700 (163 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern char *D_800BCF90;

void func_8007FE28(void *p, int t, int unused)
{
    int *v = (int *)p;
    int x = v[0], y = v[1], z = v[2];
    s16 *r;
    int *w;
    int n, rn, s1;

    if ((unsigned)t >= 6) return;
    w = (int *)func_8007FDB4((s32 *)(D_800BCF90 + 0x600), 3, 7);
    if (w) {
        int base = 0x32;
        w[0] = 0x8FFFF;
        w[1] = x; w[2] = y; w[3] = z;
        ((s16 *)w)[0x16/2] = 0;
        if (t == 2) base = 0x64;
        ((s16 *)w)[0x18/2] = 0x100;
        ((s16 *)w)[0x1A/2] = base + (rand() & 0x1F);
    }
    n = 2;
    if (t == 2) n = 5;
    for (; n > 0; n--) {
        w = (int *)func_8007FDB4((s32 *)(D_800BCF90 + 0x1098), 10, 7);
        if (!w) break;
        r = (s16 *)w;
        r[0] = 0;
        r[1] = n + 0x1D;
        rn = rand();
        s1 = (rn >> 8) | (rn << 7);
        w[1] = x + (((rn & 0x7F) - 0x40) << 10);
        w[2] = y + ((((rn >> 3) & 0x7F) - 0x40) << 10);
        w[3] = z + ((((rn >> 6) & 0x7F) - 0x40) << 10);
        r[8] = (s1 & 0x7F) - 0x40;
        r[9] = ((s1 >> 3) & 0x7F) - 0x50;
        r[10] = ((s1 >> 6) & 0x7F) - 0x40;
        if (n == 1) {
            r[12] = 0x1604;
            r[13] = (s1 & 0x3F) + 0x6E;
            r[11] = 0;
            r[11] = 0x91;
        } else {
            r[13] = n + (s1 & 3) + 0xB;
            r[12] = 0;
            r[11] = 0x188;
        }
    }
    if (t < 3) return;
    w = (int *)func_8007FDB4((s32 *)(D_800BCF90 + 0x1098), 10, 7);
    if (!w) return;
    r = (s16 *)w;
    if (t == 4) {
        w[0] = 0x120001;
        r[12] = 0xC00;
        r[13] = (rand() & 0x1F) + 0xB8;
    } else if (t == 3) {
        w[0] = 0xE0001;
        r[12] = 0x801;
        r[13] = (rand() & 0x1F) + 0x90;
    } else {
        w[0] = 0x120001;
        r[12] = 0xC03;
        r[13] = (rand() & 0x1F) + 0xB8;
    }
    w[1] = x; w[2] = y; w[3] = z;
    rn = rand();
    r[8] = (rn & 0x3F) - 0x20;
    r[9] = ((rn >> 3) & 0x3F) - 0x84;
    r[10] = ((rn >> 6) & 0x3F) - 0x20;
    r[11] = 0x90;
}
