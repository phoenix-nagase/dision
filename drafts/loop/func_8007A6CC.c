/* claude-sonnet-5-5, round 3 of 6: size differs: retail 504, built 500 (120 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern short D_800104AC[];
extern int func_80079F2C();

int func_8007A6CC(int *a0, int *a1, int a2)
{
    int s3;
    int t, a, b, v, x, y, f;
    short vec[3];
    int *p = a1;

    s3 = 0;
    if (p[0] == 0) {
        p[7] = 0;
        p[0] = 1;
        if (a2 > 0) {
            p[8] = a2;
        } else {
            p[8] = 0x140;
        }
        p[9] = *(u8 *)((char *)D_800BCE60 + 0x24);
    } else if (p[0] != 1) {
        return s3;
    }
    v = p[8] >> 1;
    t = ((p[7] - v) << 12) / v;
    f = p[9];
    a = D_800104AC[((t < 0 ? -t : t) + 0x1000) & 0x3FFF];
    b = (0x4000 - a) * ((f & 3) + 1) + 0x1000;
    x = 0;
    y = 0;
    if (f & 0x80) {
        if (!(f & 0x40)) {
            x = -t;
            f = p[9];
        }
    }
    if (f & 0x20) {
        if (!(f & 0x10)) {
            y = -t;
        }
    }
    vec[0] = x;
    vec[1] = y;
    vec[2] = 0;
    func_80079F2C(a0, b, vec, p + 1);
    if (p[9] & 8) {
        if (p[9] & 4) {
            *(short *)(p + 6) = *(unsigned short *)(*(int *)a0 + 0x14);
        } else {
            *(short *)(p + 6) = -*(unsigned short *)(*(int *)a0 + 0x14);
        }
    }
    p[7]++;
    if (p[7] < p[8]) {
        return s3;
    }
    if (a2 > 0) {
        s3 = 1;
    } else {
        p[0] = 0;
    }
    return s3;
}
