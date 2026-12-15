#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

s32 func_80044884(s32 arg0, s32 arg1)
{
    Unk800BCEC0 *p = &D_800BCEC0[arg0];
    Unk800BCF24 *q = D_800BCEF8[arg0].f14;

    if (arg1 >= 0) {
        u16 s = p->f4;
        if ((s16)s < -1) {
            p->f4 = (s16)s >> 1;
        } else if ((s16)s * 2 >= arg1) {
            p->f4 = arg1 >> 1;
        } else {
            if (arg1 >= (s16)q->f1A)
                arg1 = (s16)q->f1A;
            if (D_800BCEF8[arg0].f18->f1 >= (*(s32 *)&D_800BCE54->fC & 3))
                p->f4 = (arg1 >> 4) + 1 + s;
        }
        if (p->f4 > (s16)q->f1A)
            p->f4 = q->f1A;
    } else {
        u16 s = p->f4;
        if ((s16)s > 0) {
            p->f4 = (s16)s >> 1;
        } else if (arg1 >= (s16)s * 2) {
            p->f4 = arg1 >> 1;
        } else {
            if (arg1 <= (s16)q->f1C)
                arg1 = (s16)q->f1C;
            if (D_800BCEF8[arg0].f18->f1 >= (*(s32 *)&D_800BCE54->fC & 3))
                p->f4 = s + (arg1 >> 4);
        }
        if (p->f4 < (s16)q->f1C)
            p->f4 = q->f1C;
    }
    return p->f4;
}
