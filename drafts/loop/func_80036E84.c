/* Earlier trial before updating the packet types. claude-sonnet-5-5, round 4 of 7: size differs: retail 492, built 504 (79 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

struct T17 { short a, b; };
struct TT { struct T17 e[17]; };
FadeState *D_800BCBE0;
extern char D_800239A0[];

u_long *func_80036E84(u_long *ot, u_long *prim)
{
    RECT rect;
    struct TT t;
    int a3, s0, idx;
    short w, h;
    struct T17 *e;

    t = *(struct TT *)D_800239A0;
    if (D_800BCBE0->f6 == 1)
        a3 = D_800BCBE0->f2;
    else
        a3 = (D_800BCBE0->f6 == 2) << 12;
    if (a3 > 0x1000)
        a3 = 0x1000;
    s0 = 0x1000 - a3;
    prim = func_80036824(ot, prim);
    idx = D_800BCBE0->f38;
    if (idx < 0)
        idx = 0;
    if (idx > 16)
        idx = 16;
    e = &t.e[idx];
    w = e->a * 320 / 4096;
    rect.w = w;
    h = e->b * 240 / 4096;
    rect.x = (320 - w) >> 1;
    rect.y = (240 - h) >> 1;
    rect.h = h;
    prim = func_800847A8(ot, prim, &rect, s0 * 2);
    D_800BCBE0->f38 = D_800BCBE0->f38 + 1;
    return prim;
}
