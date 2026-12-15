/* claude-sonnet-5-5, round 2 of 2: 40 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

int func_8004409C(int i)
{
    Unk800BCE4C *p;
    Unk800BCF24 *c;
    Unk800BCEC0 *q;
    int v;
    int lim;
    unsigned u;

    p = D_800BCE5C[i];
    c = D_800BCEF8[i].f14;
    q = &D_800BCEC0[i];
    q->f80.vz = 0;
    q->f80.vy = 0;
    q->f80.vx = 0;

    v = p->f18.vz;
    u = (unsigned short)p->f18.vz;
    if (v != 0) {
        v = -v;
        lim = (short)c->f18;
        if (lim < v)
            v = lim;
        lim = -lim;
        if (v < lim)
            v = lim;
        p->f18.vz = u + v;
        return 1;
    }

    v = p->f18.vx;
    u = (unsigned short)p->f18.vx;
    if (v == 0)
        return 0;
    v = -v;
    lim = (short)c->f1A;
    if (lim < v)
        v = lim;
    lim = (short)c->f1C;
    if (v < lim)
        v = lim;
    p->f18.vx = u + v;
    return 1;
}
