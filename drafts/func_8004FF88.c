#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

Unk800BCEC0 *D_800BCEC0;
Unk800BCEAC *D_800BCEAC;
extern s16 D_800104AC[];

void func_8004FF88(s32 arg0)
{
    Unk800BCEC0 *p = &D_800BCEC0[arg0];
    Unk800BCE4C *o = D_800BCE5C[arg0];
    Unk800BCE4C *t = D_800BCE5C[p->f3F];
    if (p->f3E == 0) {
        p->f3E = 1;
        p->f63 = 4;
        p->f61 = 0;
    }
    if (p->f3E == 1) {
        p->f68.f0 = t->f8;
        if (p->f88 > 0x2000) {
            s32 s = D_800104AC[(*(s32 *)&D_800BCE54->fC << 7) & 0x3FFF];
            s32 x, z;
            x = (D_800104AC[o->f18.vy & 0x3FFF] * s) >> 14;
            o->f8.vx += x;
            z = (D_800104AC[(o->f18.vy & 0x3FFF) + 0x1000] * s) >> 14;
            o->f8.vz += z;
        }
        if (p->f88 < 0x200) {
            func_80054EBC(D_800BCEAC->f148[0]);
        }
    }
}
