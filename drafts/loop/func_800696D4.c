/* claude-sonnet-5-5, round 7 of 7: 6 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

void func_800696D4(Unk800BD080_C8 *p)
{
    char *q = (char *)p;
    Unk800BCE54 *g;
    Unk800BCE54_244 *t;
    int x, y, z, a, b, s, v, m, prod, h;
    int *lim;
    u16 *tab;
    s32 *arr;

    func_800694CC(p);
    if (p->f68 <= 0x1000)
        return;
    v = *(s16 *)(q + 0x30);
    if (v < 0)
        v = -v;
    if (v >= 0xE3)
        return;
    x = *(s32 *)(q + 0x38) * 20 + *(s32 *)(q + 0x1C);
    y = *(s32 *)(q + 0x3C) * 20 + *(s32 *)(q + 0x20);
    g = D_800BCE54;
    t = &g->f244;
    tab = (u16 *)t->f4;
    z = *(s32 *)(q + 0x40) * 20 + *(s32 *)(q + 0x24);
    *(s16 *)(q + 0x58) = 0;
    lim = (int *)((char *)g + 0x2A0);
    if (x < lim[0]) x = lim[0];
    if (lim[1] < x) x = lim[1];
    if (y < lim[2]) y = lim[2];
    if (lim[3] < y) y = lim[3];
    if (z < lim[4]) z = lim[4];
    if (lim[5] < z) z = lim[5];
    a = (x >> 23) + 0x80;
    b = (z >> 23) + 0x80;
    if (a < 0) a &= 7;
    if (b < 0) b &= 7;
    if (a >= 0x100) a = (a & 7) + 0xF8;
    if (b >= 0x100) b = (b & 7) + 0xF8;
    v = tab[a + (b << 8)] & 0x1FF;
    if (v == 0)
        return;
    arr = (s32 *)t->f8;
    s = *(s16 *)(q + 0x7C);
    h = (y >> 12) + 0x190;
    m = s * 4;
    prod = (h - ((Unk800BCE54_28 *)arr[v])->f16) * m;
    v = prod / 200;
    *(s16 *)(q + 0x58) = v;
    if ((s16)v < -m * 4)
        *(s16 *)(q + 0x58) = -m * 4;
    if (s * 16 < *(s16 *)(q + 0x58))
        *(s16 *)(q + 0x58) = s * 16;
}
