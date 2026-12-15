/* claude-sonnet-5-5, round 1 of 4: size differs: retail 520, built 540 (105 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern int func_800319C8();

void func_800694CC(Unk8006A978 *p) {
    int a0;
    int v[3];
    int d;
    int *q;
    int *r;
    int m;
    int s;
    int t;
    int lim;
    short x;
    short y;

    a0 = 1;
    d = *(int *)((char *)p + 0x50);
    if (d != 0) {
        a0 = (p->f68 << 12) / d;
    }
    if (*(unsigned *)p & 0x100) {
        a0 = 0;
    }
    r = *(int **)((char *)p + 0x78);
    q = *(int **)((char *)p + 0x74);
    v[0] = q[0] + r[0] * a0;
    v[1] = q[1] + r[1] * a0;
    v[2] = q[2] + r[2] * a0;
    p->f68 = func_800319C8((char *)p + 0x1C, v, (char *)p + 0x58);
    m = *(short *)((char *)p + 0x7C);
    x = *(short *)((char *)p + 0x58);
    *(short *)((char *)p + 0x5C) = 0;
    if (x < -m) s = -m;
    else if (m < x) s = m;
    else s = x;
    *(short *)((char *)p + 0x58) = s;
    y = *(short *)((char *)p + 0x5A);
    if (y < -m) t = -m;
    else if (m < y) t = m;
    else t = y;
    *(short *)((char *)p + 0x5A) = t;
    if (*(int *)((char *)p + 0x50) < *(int *)((char *)p + 0x80)) {
        *(int *)((char *)p + 0x60) += *(int *)((char *)p + 0x88);
    }
    *(unsigned *)p |= 0x5000;
    *(int *)((char *)p + 0x50) = *(int *)((char *)p + 0x60) + *(int *)((char *)p + 0x64);
    if (*(unsigned *)p & 8) {
        short c = *(short *)((char *)p + 0x30);
        lim = *(short *)((char *)p + 0x7C) << 2;
        if (lim < (c < 0 ? -c : c)) {
            *(short *)((char *)p + 0x5C) = lim;
            if (c >= 0) *(short *)((char *)p + 0x5C) = -lim;
        } else {
            *(short *)((char *)p + 0x5C) = -c;
            *(unsigned *)p &= ~8;
        }
        *(unsigned *)p |= 0x2000;
    }
}
