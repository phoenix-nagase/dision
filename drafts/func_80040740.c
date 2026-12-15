#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern Unk800B10CC D_800B10CC[];

void func_80040740(u8 arg0, s32 arg1, s32 arg2)
{
    Unk800B10CC *t;
    Unk800BCFBC_1008 *p;
    Unk800BCFBC *b;
    int *q;

    if (arg0 != 0) {
        t = &D_800B10CC[arg0];
        q = D_800BCFB8;
        b = (Unk800BCFBC *)D_800BCFBC;
        p = &b->f1008[q[4]];
        p->fA = arg2;
        p->f8 = arg1 - t->f2 - 2;
        p->fC = t->f0;
        p->fD = t->f1;
        p->f10 = t->f2;
        p->f12 = t->f3;
        switch (arg0) {
        case 1:
            p->f4 = 0x83;
            p->f5 = 0;
            p->f6 = 0;
            break;
        case 2:
            p->f4 = 0x83;
            p->f5 = 0x83;
            p->f6 = 0;
            break;
        case 3:
            p->f4 = 0;
            p->f5 = 0x23;
            p->f6 = 0x83;
            break;
        }
        D_800BCFB8[4]++;
    }
}
