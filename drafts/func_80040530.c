#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern s16 D_800104AC[];
extern Unk800C67A0 *D_800C67A0[0x40];
int *D_800BCFB8;
int D_800BCFBC;

s32 func_80040530(s32 arg0)
{
    Unk800C67A0 *o = D_800C67A0[arg0];
    s16 pt[6];
    s32 ang;
    s32 s;
    s32 c;
    s32 h;
    s32 i;
    s32 dx;
    s32 dy;
    s16 *q;
    s32 x;
    s32 y;
    Unk800BCFBC_8 *p;

    if (o == 0)
        return 1;
    ang = (u16)D_800BCE5C[arg0]->f18.vy - (u16)D_800BCE54->f28->f16;
    s = D_800104AC[ang & 0x3FFF];
    c = D_800104AC[(ang & 0x3FFF) + 0x1000];
    h = (s16)o->f6 >> 1;
    dx = ((c - s) * h) >> 14;
    dy = ((s + c) * h) >> 14;
    q = pt;
    pt[0] = 0;
    pt[1] = o->f6 - 4;
    pt[2] = 4;
    pt[3] = o->f6 + 4;
    pt[4] = -4;
    pt[5] = o->f6 + 4;
    for (i = 0; i < 3; i++) {
        x = q[i * 2];
        y = q[i * 2 + 1];
        q[i * 2] = o->f8 + ((c * x - s * y) >> 14) + dx;
        q[i * 2 + 1] = o->fA + ((s * x + c * y) >> 14) + dy;
    }
    p = &((Unk800BCFBC *)D_800BCFBC)->f8[D_800BCFB8[2]];
    p->f4 = 0;
    p->f5 = 0xFF;
    p->f6 = 0;
    p->f8 = pt[0];
    p->fA = pt[1];
    p->fC = pt[2];
    p->fE = pt[3];
    D_800BCFB8[2]++;
    p++;
    p->f4 = 0;
    p->f5 = 0xFF;
    p->f6 = 0;
    p->f8 = pt[0];
    p->fA = pt[1];
    p->fC = pt[4];
    p->fE = pt[5];
    D_800BCFB8[2]++;
    return 0;
}
