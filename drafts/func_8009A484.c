#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/inline_c.h"
#include "psyq/libetc.h"

Unk800BCE54 *D_800BCE54;
int func_80099894(VECTOR *, VECTOR *, int, int, void *);
int func_8009A484(VECTOR *a0, VECTOR *a1, VECTOR *out, int a3, int a4)
{
    Unk8009A484 s;
    VECTOR v;
    int r;
    int x;
    int y;
    int z;
    Unk8009A484 *p;
    Unk8009A484 *q;

    if (a4 != 0)
    {
        p = &s;
        q = p;
        x = a0->vx >> 12;
        z = a0->vz >> 12;
        x &= 0x7FF;
        z &= 0x7FF;
        p->f0 = -x + 0x400;
        y = a0->vy;
        p->f4 = -z + 0x400;
        p->f8 = a4;
        p->f2 = -y >> 12;
        s.f14 = 0x200000;
        v.vx = (a1->vx - a0->vx) >> 12;
        v.vy = (a1->vy - a0->vy) >> 12;
        v.vz = (a1->vz - a0->vz) >> 12;
        r = func_80099894(&v, out, a3, D_800BCE54->f244.f8, q);
        out->vx += a0->vx;
        out->vy += a0->vy;
        out->vz += a0->vz;
        return r;
    }
    out->vx = a0->vx;
    out->vy = a0->vy;
    out->vz = a0->vz;
    return 0x7FFFFFFF;
}
