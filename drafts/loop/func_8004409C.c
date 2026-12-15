/* deepseek/deepseek-v4.1-flash-1214, round 2 of 5: 6 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

int func_8004409C(int idx)
{
    Unk800BCE4C *p;
    s16 *c;
    Unk800BCEC0 *q;
    int v;
    int lim;
    u16 u;

    p = D_800BCE5C[idx];
    q = D_800BCEC0 + idx;
    c = (s16 *)D_800BCEF8[idx].f14;
    q->f80.vz = 0;
    q->f80.vy = 0;
    q->f80.vx = 0;

    v = p->f18.vz;
    u = *(u16 *)&p->f18.vz;
    if (v != 0) {
        v = -v;
        lim = c[0xC];
        if (lim < v)
            v = lim;
        lim = -lim;
        if (v < lim)
            v = lim;
        p->f18.vz = u + v;
        return 1;
    }

    v = p->f18.vx;
    u = *(u16 *)&p->f18.vx;
    if (v != 0) {
        v = -v;
        lim = c[0xD];
        if (lim < v)
            v = lim;
        lim = c[0xE];
        if (v < lim)
            v = lim;
        p->f18.vx = u + v;
        return 1;
    }
    return 0;
}
