/* claude-sonnet-5-5, round 4 of 7: size differs: retail 636, built 536 (135 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern short D_800B7106[];
extern void func_8008591C(void *a, void *b);

void func_800860A4(int *ctx, short *p, int *q)
{
    char *c = (char *)ctx;
    char *s0;
    int w = *q;
    int hi, lo, d, a, t, v, q4, r, sh, x, y, f, g;

    s0 = *(char **)(c + 4);
    hi = w >> 16;
    lo = (short)w;

    *(short *)(c + 0x20) = (lo + hi) & 2;
    *(short *)(c + 0x22) = (hi & 1) * 64 + 0x80;
    if (hi == 0)
        hi = 1;
    d = (lo << 12) / hi;
    if (d < 0x800)
        a = 0x1000 - *(short *)((char *)D_800B7106 + ((d * 2) & 0x3FFC));
    else
        a = *(short *)((char *)D_800B7106 + (((d - 0x800) * 2) & 0x3FFC));
    t = p[3];
    if (d < 0x800)
        r = t * (d + 0x2AA) / 0x1000;
    else
        r = t;
    v = t * (a + 0x2AA);
    q4 = v / 4096;
    *(short *)(c + 0x14) = r;
    *(short *)(c + 0x16) = q4;
    *(short *)(c + 0x1A) = ((v >> 15) - q4) >> 1;
    *(short *)(c + 0x18) = 0;
    *(int *)(c + 0x1C) = *(int *)p;
    *(short *)(s0 + 0xE) = 0x40D6;
    *(short *)(s0 + 0x16) = 0x37;
    sh = q4 < 0x11;
    *(char *)(s0 + 0x15) = 0;
    *(char *)(s0 + 0xD) = 0;
    *(char *)(s0 + 0x25) = (0x40 >> sh) - 1;
    *(char *)(s0 + 0x1D) = (0x40 >> sh) - 1;
    f = *(short *)(c + 0x20);
    g = *(short *)(c + 0x22);
    if (f != 0) {
        x = g >> sh;
        y = ((g + 0x40) >> sh) - 1;
    } else {
        x = ((g + 0x40) >> sh) - 1;
        y = g >> sh;
    }
    *(char *)(s0 + 0x1C) = x;
    *(char *)(s0 + 0xC) = x;
    *(char *)(s0 + 0x24) = y;
    *(char *)(s0 + 0x14) = y;
    func_8008591C(ctx, s0);
    *(int *)s0 = *(int *)(*(int *)c + p[2] * 4) | 0x9000000;
    *(int *)(*(int *)c + p[2] * 4) = (unsigned)s0 & 0xFFFFFF;
    *(char **)(c + 4) = s0 + 0x28;
}
