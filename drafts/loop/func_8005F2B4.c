/* claude-sonnet-5-5, round 3 of 6: size differs: retail 604, built 588 (111 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

void func_8005F2B4(s32 *pa, s32 *pb, int w, int h)
{
    short *p0 = (short *)pa;
    short *p1 = (short *)pb;
    int c1, c2, i, t0, t, nw, nh, prod;
    short *s;

    c2 = 0;
    c1 = c2;
    nw = -w;
    nh = -h;
    if (p0[0] < nw) c1 = 1; else if (p0[0] > w) c1 = 2;
    if (p0[1] < nh) c1 |= 4; else if (p0[1] > h) c1 |= 8;
    if (p1[0] < nw) c2 |= 1; else if (p1[0] > w) c2 |= 2;
    if (p1[1] < nh) c2 |= 4; else if (p1[1] > h) c2 |= 8;
    i = 0;
    do {
        if (c1 & c2) return 0;
        if (!(c1 | c2)) return 1;
        if (c1 == 0) {
            s = p0; p0 = p1; p1 = s;
            c2 = 0;
        } else if (c1 & 3) {
            if (c1 & 1) t0 = nw; else t0 = w;
            prod = (p1[1] - p0[1]) * (t0 - p0[0]);
            t = prod / (p1[0] - p0[0]);
            p0[0] = t0;
            p0[1] = p0[1] + t;
        } else if (c1 & 0xC) {
            if (c1 & 4) t0 = nh; else t0 = h;
            prod = (p1[0] - p0[0]) * (t0 - p0[1]);
            t = prod / (p1[1] - p0[1]);
            p0[1] = t0;
            p0[0] = p0[0] + t;
        }
        c1 = 0;
        if (p0[0] < nw) c1 = 1; else if (p0[0] > w) c1 = 2;
        if (p0[1] < nh) c1 |= 4; else if (p0[1] > h) c1 |= 8;
    } while (++i < 8);
    return 1;
}
