#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
int func_80068454(int arg0, int arg1, int arg2, int arg3);
void func_8006A978(Unk8006A978 *p, int range)
{
    int i;
    int limit = range * 3;
    s32 px = p->f1C.vx;
    s32 py = p->f1C.vy;
    s32 pz = p->f1C.vz;
    s32 mask = p->f6C & 0x1C0;
    Unk800BCE4C *e;
    s32 flags;
    s32 dx, dy, dz, d;
    for (i = 0; i < 64; i++) {
        e = D_800BCE5C[i];
        flags = e->f0;
        if ((flags & 0x4200) != 0x4200 || (flags & mask))
            continue;
        dx = (e->f8.vx - px) >> 12;
        dy = (e->f8.vy - py) >> 12;
        dz = (e->f8.vz - pz) >> 12;
        if (dx < 0) dx = -dx;
        if (dy < 0) dy = -dy;
        if (dz < 0) dz = -dz;
        if (dx + dy + dz + e->f4A > limit)
            continue;
        d = func_80083DFC(&e->f8, &p->f1C);
        if (range < d)
            continue;
        func_80068454(p->f6C, flags, p->f1A, d / p->fA0);
    }
}
