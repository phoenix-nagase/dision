/* claude-sonnet-5-5, round 1 of 4: size differs: retail 496, built 544 (132 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern int func_800319C8(void *a, void *b, void *c);

void func_80069A9C(int *p) {
    char *c = (char *)p;
    int s0 = *(int *)(c + 0x50);
    int a0 = 1;
    int *u, *w;
    int v[3];
    int lim, x, y, t;
    if (s0 != 0) {
        a0 = (*(int *)(c + 0x68) << 12) / s0;
    }
    w = *(int **)(c + 0x78);
    v[0] = (*(int **)(c + 0x74))[0] + w[0] * a0;
    v[1] = (*(int **)(c + 0x74))[1] + w[1] * a0;
    v[2] = (*(int **)(c + 0x74))[2] + w[2] * a0;
    *(int *)(c + 0x68) = func_800319C8(c + 0x1C, v, c + 0x58);
    *(short *)(c + 0x5C) = 0;
    lim = *(short *)(c + 0x7C);
    x = *(short *)(c + 0x58);
    if (x < -lim) x = -lim;
    else if (lim < x) x = lim;
    *(short *)(c + 0x58) = x;
    y = *(short *)(c + 0x5A);
    if (y < -lim) y = -lim;
    else if (lim < y) y = lim;
    *(short *)(c + 0x5A) = y;
    if (*(int *)(c + 0x50) < *(int *)(c + 0x80)) {
        *(int *)(c + 0x60) = *(int *)(c + 0x60) + *(int *)(c + 0x88);
    }
    *(int *)(c + 0x50) = *(int *)(c + 0x60) + *(int *)(c + 0x64);
    p[0] |= 0x5000;
    if (p[0] & 8) {
        t = *(short *)(c + 0x30);
        lim = *(short *)(c + 0x7C) << 2;
        if (lim < (t < 0 ? -t : t)) {
            *(short *)(c + 0x5C) = lim;
            if (t >= 0) *(short *)(c + 0x5C) = -lim;
        } else {
            *(short *)(c + 0x5C) = -t;
            p[0] &= ~8;
        }
        p[0] |= 0x2000;
    }
}
