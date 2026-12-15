#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

Unk800BCF90 *D_800BCF90;
Unk800BCEB0 *D_800BCEB0;


void func_80088254(s32 x, s32 y, s32 z)
{
    Unk800BCF90_1098 *e;
    s32 r;
    s32 i;
    s32 a, b, c, d;

    e = (Unk800BCF90_1098 *)func_8007FDB4((s32 *)&D_800BCF90->f600, 3, 7);
    i = 0;
    if (e != 0) {
        r = rand();
        e->f0 = ~(r & 3);
        e->f2 = (r & 0x1F) + 0x20;
        e->f4 = x + (((r & 0xFF) - 0x80) << 12);
        e->f8 = y + ((((r >> 3) & 0xFF) - 0x80) << 12);
        e->fC = z + ((((r >> 6) & 0xFF) - 0x80) << 12);
        r = rand();
        e->f10 = (r & 0x7F) - 0x40;
        e->f12 = ((r >> 3) & 0x7F) - 0x140;
        e->f14 = ((r >> 6) & 0x7F) - 0x40;
        e->f16 = 0x84;
        e->f18 = 0x210;
        e->f1A = (r & 0xFF) + 0x258;
    }
    do {
        e = (Unk800BCF90_1098 *)func_8007FDB4(&D_800BCF90->f1098, 10, 7);
        if (e == 0)
            break;
        r = rand();
        i++;
        a = (r & 0x1F) + 0x30;
        b = x + (((r & 0xFF) - 0x80) << 12);
        c = y + ((((r >> 3) & 0xFF) - 0x80) << 12);
        d = z + ((((r >> 6) & 0xFF) - 0x80) << 12);
        r = (r >> 8) | (r << 7);
        e->f0 = 8;
        e->f10 = (r & 0x7F) - 0x40;
        e->f12 = ((r >> 3) & 0x7F) - 0x230;
        e->f14 = ((r >> 6) & 0x7F) - 0x40;
        e->f16 = 0x8D;
        e->f18 = 0x1804;
        e->f1A = (r & 0xFF) + 0x2BC;
        e->f2 = a;
        e->f4 = b;
        e->f8 = c;
        e->fC = d;
    } while (i < 3);
}
