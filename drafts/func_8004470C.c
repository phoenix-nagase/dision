#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

s32 func_8004470C(s32 arg0, s32 arg1)
{
    Unk800BCEF8 *h = &D_800BCEF8[arg0];
    Unk800BCF24 *q = h->f14;
    s32 m = h->f18->f1 + 1;
    s32 s = (s16)q->f18;
    s16 lim = (s * 3 + ((s * m) >> 3)) >> 2;
    Unk800BCEC0 *p = &D_800BCEC0[arg0];

    if (arg1 >= 0) {
        u16 v = p->f8;
        if ((s16)v < -1) {
            p->f8 = (s16)v >> 1;
        } else if ((s16)v * 2 >= arg1) {
            p->f8 = arg1 >> 1;
        } else {
            if (arg1 >= lim)
                arg1 = lim;
            p->f8 = v + 1 + ((arg1 * m) >> 8);
        }
        if (lim < p->f8)
            p->f8 = lim;
    } else {
        u16 v = p->f8;
        if ((s16)v > 0) {
            p->f8 = (s16)v >> 1;
        } else if (arg1 >= (s16)v * 2) {
            p->f8 = arg1 >> 1;
        } else {
            s = -lim;
            if (s < arg1)
                s = arg1;
            p->f8 = v + ((s * m) >> 8);
        }
        if (p->f8 < -lim)
            p->f8 = -lim;
    }
    return p->f8;
}
