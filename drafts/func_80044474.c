#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

#define ABS(x) ((x) < 0 ? -(x) : (x))

s32 func_80044474(s32 arg0, VECTOR *arg1)
{
    Unk800BCF24 *q = D_800BCEF8[arg0].f14;
    Unk800BCE4C *e = D_800BCE5C[arg0];
    Unk800BCEC0 *p = &D_800BCEC0[arg0];
    s32 lim = q->f14;
    s32 d;
    u16 t;
    s32 u;
    s32 a;
    s32 st;
    s32 lo;
    s32 t1;
    s32 t2;

    if ((s16)q->f14 > 0x1000)
        lim = 0x1000;
    if (lim == 0)
        lim = 0x1000;
    t = (func_80030D54((arg1->vx - e->f8.vx) >> 12, (arg1->vz - e->f8.vz) >> 12) - (u16)e->f18.vy) & 0x3FFF;
    d = t;
    if (d == 0)
        return 0;
    if (t >= 0x2000)
        d |= 0xC000;
    a = (s16)d;
    if (a < -(s16)lim)
        d = -lim;
    else if ((s16)lim < a)
        d = lim;
    p->f80.vz = d - e->f18.vz;
    st = ((s16)q->f1A * e->f18.vz) >> 12;
    lo = (s16)st;
    if (ABS(lo) < (s16)q->f1E) {
        if (lo < 0)
            st = -q->f1E;
        else
            st = q->f1E;
    }
    t1 = (s16)d;
    if (t1 < 0)
        t1 = -t1;
    t2 = (s16)st;
    if (t2 < 0)
        t2 = -t2;
    if (t1 < t2)
        st = d;
    e->f18.vy += st;
    return 1;
}
