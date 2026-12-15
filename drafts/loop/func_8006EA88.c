/* claude-sonnet-5-5, round 1 of 4: size differs: retail 488, built 480 (118 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern short D_800104AC[];

int func_8006EA88(int a0, int a1, int *a2, int *a3, int *p4, int *p5)
{
    int t0, t6, t4, t3, a, t5, t7;
    int t1, a1n, b, c, m, d, x, y, z, w, r, lo, hi, q, v1;
    int *p = a2;

    t0 = p[0x2C / 4];
    t6 = p[0x30 / 4];
    t4 = p[0x34 / 4];
    t3 = p[0x38 / 4];
    a = p[0x3C / 4];
    t5 = p[0x40 / 4];
    t7 = p[0x44 / 4];

    t1 = a0 >> 12;
    if (t1 <= 0)
        t1 = 0;
    if (t1 > t0)
        t1 = t0;
    if (a1 < 0)
        a1 = 0;
    a1n = (-((t1 - t0) << 14)) / t0;
    b = a - t4;
    c = b * a1n;
    m = (t1 << 14) / t0;
    x = D_800104AC[((a1n * 5) >> 2) & 0x7FFE / 2] * (b >> 2);
    y = (t6 - t3) >> 2;
    z = D_800104AC[(m & 0x7FFE) / 2] * y;
    w = y * m;
    lo = ((c >> 14) + t4) + (x >> 13);
    t1 = (w >> 12) + t3 - (z >> 14);
    hi = t1 + (t5 - t3);
    if (hi < lo)
        lo = hi;
    q = t0 >> 2;
    v1 = ((t1 - (t0 - q)) << 12) / q;
    *a3 = t1;
    *p5 = lo;
    *p4 = ((((t6 + t4) >> 1) - t7) >> 2) * m >> 12;
    *p4 += t7;
    r = 0x1000 - v1;
    if (r > 0x1000)
        r = 0x1000;
    if (r < 0)
        r = 0;
    return r;
}
