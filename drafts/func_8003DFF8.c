#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

int *D_800BCFA8;
int D_800BCFAC;

s32 func_8003DFF8(Unk800C68E0 *arg0)
{
    Unk800BCFAC_C0C *o;
    u32 d;
    s32 k;

    if (~arg0->f0 & 1)
        return 0;
    o = &((Unk800BCFAC_18 *)D_800BCFAC)->f18[D_800BCFA8[2]];
    o->fE = 0x7F98;
    if (arg0->f0 & 8) {
        o->fC = 0x62;
        o->fD = 6;
        k = (arg0->f2 == 1) ? 3 : 2;
        o->f10 = k;
        o->f12 = k;
    } else if (arg0->f1 == 0) {
        if (arg0->f5 == 0) {
            o->fC = arg0->f4 * 4 + 0x3E;
            o->fD = 0x33;
            o->f10 = 4;
            o->f12 = 4;
        } else if (arg0->f5 == 1) {
            o->fC = arg0->f4 * 6;
            o->fD = 0xB;
            o->f10 = 6;
            o->f12 = 6;
        } else if (arg0->f5 == 2) {
            o->fC = arg0->f4 << 3;
            o->fD = 0x11;
            o->f10 = 8;
            o->f12 = 8;
        }
    } else if (arg0->f1 == 1) {
        o->fC = 0x62;
        o->fD = 6;
        k = arg0->f5 + 2;
        o->f10 = k;
        o->f12 = k;
    } else if (arg0->f1 == 2) {
        o->fC = 0x62;
        o->fD = 6;
        o->f10 = 1;
        o->f12 = 1;
    }
    d = 0x83;
    if (arg0->f0 & 0x10)
        d = arg0->f3;
    if (arg0->f0 & 4) {
        if (*(s32 *)&D_800BCE54->fC & 2)
            d >>= 3;
    }
    switch (arg0->f2) {
    case 0:
        o->f4 = d >> 1;
        o->f5 = d >> 1;
        o->f6 = d >> 1;
        break;
    case 1:
        o->f4 = d;
        o->f5 = 0;
        o->f6 = 0;
        break;
    case 2:
        o->f4 = 0;
        o->f5 = 0;
        o->f6 = d;
        break;
    case 3:
        o->f4 = d;
        o->f5 = d;
        o->f6 = 0;
        break;
    }
    o->f8 = arg0->f6 - (o->f10 >> 1);
    o->fA = arg0->f7 - (o->f12 >> 1);
    D_800BCFA8[2]++;
    return 0;
}
