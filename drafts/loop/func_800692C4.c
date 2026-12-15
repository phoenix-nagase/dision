/* claude-sonnet-5-5, round 1 of 4: size differs: retail 520, built 544 (99 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

typedef struct Obj {
    unsigned flags;        /* 0x00 */
    char p1[0x1C - 4];
    int v1c[3];            /* 0x1C */
    short s30;             /* 0x28.. placeholder */
} ObjDummy;

extern int func_800319C8(void *a, void *b, void *c);

void func_800692C4(char *q)
{
    int a;
    int v[3];
    int d;
    int *r;
    int *t;
    int lim;
    short x, y;

    a = 1;
    if (*(int *)(q + 0x50) != 0)
        a = (*(int *)(q + 0x68) << 12) / *(int *)(q + 0x50);
    if (*(unsigned *)q & 0x100)
        a = 0;
    r = *(int **)(q + 0x78);
    v[0] = (*(int **)(q + 0x74))[0] + r[0] * a;
    v[1] = (*(int **)(q + 0x74))[1] + r[1] * a;
    v[2] = (*(int **)(q + 0x74))[2] + r[2] * a;
    *(int *)(q + 0x68) = func_800319C8(q + 0x1C, v, q + 0x58);
    *(short *)(q + 0x5C) = 0;
    lim = *(short *)(q + 0x7C);
    x = *(short *)(q + 0x58);
    if (x < -lim)
        x = -lim;
    else if (lim < x)
        x = lim;
    *(short *)(q + 0x58) = x;
    y = *(short *)(q + 0x5A);
    if (y < -lim)
        y = -lim;
    else if (lim < y)
        y = lim;
    *(short *)(q + 0x5A) = y;
    if (*(int *)(q + 0x50) < *(int *)(q + 0x80))
        *(int *)(q + 0x60) += *(int *)(q + 0x88);
    *(unsigned *)q |= 0x5000;
    *(int *)(q + 0x50) = *(int *)(q + 0x60) + *(int *)(q + 0x64);
    if (*(unsigned *)q & 8) {
        int l4 = *(short *)(q + 0x7C) << 2;
        short s = *(short *)(q + 0x30);
        int m = s < 0 ? -s : s;
        if (l4 < m) {
            if (s < 0)
                *(short *)(q + 0x5C) = -l4;
            else
                *(short *)(q + 0x5C) = l4;
        } else {
            *(short *)(q + 0x5C) = -s;
            *(unsigned *)q &= ~8;
        }
        *(unsigned *)q |= 0x2000;
    }
}
