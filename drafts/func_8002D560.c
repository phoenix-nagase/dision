#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern Unk800B03AC D_800B03AC[];
extern Unk800B0488 D_800B0488[];

u_long *func_8002D560(u_long *ot, SPRT *p, s32 n)
{
    Unk800B03AC *e;
    Unk800B0488 *t;
    u_long *q;
    SPRT *s;

    setlen(p, 4);
    p->code = 0x64;
    s = p;
    e = &D_800B03AC[D_800BCE88->f0];
    p->code = e->f6 ? 0x66 : 0x64;
    s->r0 = e->f3;
    s->g0 = e->f4;
    s->b0 = e->f5;
    if (D_800BCE88->f0 == 0) {
        s->x0 = 0x84;
        s->y0 = 0x38;
    } else {
        s->x0 = e->f7 - 4;
        s->y0 = e->f8 - 6;
    }
    t = &D_800B0488[n];
    s->u0 = t->f0;
    s->v0 = t->f1;
    s->w = t->f2;
    s->clut = 0x7FD8;
    s->h = t->f3;
    addPrim(ot, s);
    q = (u_long *)(s + 1);
    setlen(q, 1);
    q[1] = 0xE1000236;
    addPrim(ot, q);
    return q + 2;
}
