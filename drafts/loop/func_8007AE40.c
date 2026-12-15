/* claude-sonnet-5-5, round 1 of 4: size differs: retail 444, built 436 (99 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

void func_8007AE40(short *a0, short *a1)
{
    int x1 = a1[8];
    int y1 = a1[9];
    int y0 = a0[9];
    int z1 = a1[10];
    int x0 = a0[8];
    int z0 = a0[10];
    int d, t2, t3, t4;

    if (y1 - y0 < -0x2000) y1 += 0x4000;
    if (y1 - y0 > 0x2000) y1 -= 0x4000;
    if (z1 - z0 < -0x2000) z1 += 0x4000;
    if (z1 - z0 > 0x2000) z1 -= 0x4000;

    d = x1 - x0;
    if (d < 0) d = x0 - x1;
    t2 = (d + 1) >> 4;
    d = y1 - y0;
    if (d < 0) d = y0 - y1;
    t3 = (d + 1) >> 3;
    d = z1 - z0;
    if (d < 0) d = z0 - z1;
    t4 = (d + 1) >> 4;

    if (x1 < x0) x1 += t2;
    if (x0 < x1) x1 -= t2;
    if (y1 < y0) y1 += t3;
    if (y0 < y1) y1 -= t3;
    if (z1 < z0) z1 += t4;
    if (z0 < z1) z1 -= t4;

    d = x1 - x0;
    if (d < 0 ? (x0 - x1 < t2) : (d < t2)) x1 = t2;
    d = y1 - y0;
    if (d < 0 ? (y0 - y1 < t3) : (d < t3)) y1 = t3;
    d = z1 - z0;
    if (d < 0 ? (z0 - z1 < t4) : (d < t4)) z1 = t4;

    a1[8] = x1;
    a1[9] = y1;
    a1[10] = z1;
    ((int *)a1)[0] = ((int *)a0)[0];
    ((int *)a1)[1] = ((int *)a0)[1];
    ((int *)a1)[2] = ((int *)a0)[2];
}
