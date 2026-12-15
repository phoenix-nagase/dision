#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

Unk800BCF90 *D_800BCF90;
Unk800BCEB0 *D_800BCEB0;

void func_80080A94(s32 x, s32 y, s32 z)
{
    Unk800BCF90_33C0 *g;
    Unk800BCF90_1098 *e;
    s32 r;
    s32 i;
    s32 k;
    s32 px, py, pz;

    g = func_8007FDB4(&D_800BCF90->f33C0, 1, 6);
    if (g != 0) {
        g->f0 = 0x29000A;
        g->f4 = x;
        g->f8 = y;
        g->fC = z;
        *(s32 *)&g->f14 = 0x3200002;
    }
    k = 0x320;
    for (i = 0; i < 20;) {
        e = (Unk800BCF90_1098 *)func_8007FDB4(&D_800BCF90->f1098, 10, 7);
        if (e == 0)
            break;
        e->f0 = 0;
        e->f2 = (i & 3) + 0x3C;
        r = rand();
        px = x + (((r & 0xFF) - 0x80) << 8);
        py = y + ((((r >> 3) & 0xFF) - 0x80) << 8);
        pz = z + ((((r >> 6) & 0xFF) - 0x80) << 8);
        r = (r >> 8) | (r << 7);
        e->f1A = k;
        k += 2;
        i++;
        e->f10 = ((r & 0xFF) - 0x80) << 1;
        e->f12 = ((r >> 2) & 0x1FE) - 0x180;
        e->f14 = (((r >> 6) & 0xFF) - 0x80) << 1;
        e->f16 = 0x18E;
        e->f18 = 0x1A02;
        e->f4 = px;
        e->f8 = py;
        e->fC = pz;
    }
}
