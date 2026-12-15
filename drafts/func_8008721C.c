#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

Unk800BCF90 *D_800BCF90;
Unk800BCEB0 *D_800BCEB0;


void func_8008721C(s32 x, s32 y, s32 z)
{
    Unk800BCF90_1098 *e;
    s32 r;
    s32 i;
    s32 k;
    s32 t;

    e = (Unk800BCF90_1098 *)func_8007FDB4((s32 *)&D_800BCF90->f600, 3, 7);
    k = -0x64;
    if (e != 0) {
        r = rand();
        *(s32 *)e = 0x28FFFF;
        e->f16 = 0x86;
        e->f10 = ((r >> 2) & 0x7F) - 0x40;
        e->f12 = -0xF0;
        e->f14 = ((r >> 5) & 0x7F) - 0x40;
        e->f18 = 0x210;
        e->f4 = x;
        e->f8 = y;
        e->fC = z;
        e->f1A = (r & 0x7F) + 0x1B4;
    }
    for (i = 0; i < 5;) {
        e = (Unk800BCF90_1098 *)func_8007FDB4((s32 *)&D_800BCF90->f600, 3, 7);
        if (e == 0)
            break;
        r = rand();
        e->f0 = -1;
        e->f2 = i + ((r & 1) + 0x12);
        e->f4 = x + (((r & 0xFF) - 0x80) << 11);
        e->f8 = y + ((((r >> 3) & 0xFF) - 0x80) << 11);
        e->fC = z + ((((r >> 6) & 0xFF) - 0x80) << 11);
        r = rand();
        e->f12 = k;
        k -= 0x50;
        i++;
        e->f10 = (r & 0xFF) - 0x80;
        e->f14 = ((r >> 7) & 0xFF) - 0x80;
        e->f16 = 0x85;
        e->f18 = 0x100;
        e->f1A = (((r >> 4) & 0x7F) + 0x74) + ((i - 1) << 6);
    }
}
