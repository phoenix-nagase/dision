/* claude-sonnet-5-5, round 4 of 7: size differs: retail 492, built 504 (79 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

struct T17 { short a, b; };
struct TT { struct T17 e[17]; };
struct P { char pad0[2]; short s2; char pad4[2]; unsigned char b6; char pad7[0x31]; int i38; };
extern struct P *D_800BCBE0;
extern char D_800239A0[];
extern int func_80036824();
extern int func_800847A8();

int func_80036E84(int a, int b)
{
    short rect[4];
    struct TT t;
    int a3, s0, r, idx;
    short w, h;
    struct T17 *e;

    t = *(struct TT *)D_800239A0;
    if (D_800BCBE0->b6 == 1)
        a3 = D_800BCBE0->s2;
    else
        a3 = (D_800BCBE0->b6 == 2) << 12;
    if (a3 > 0x1000)
        a3 = 0x1000;
    s0 = 0x1000 - a3;
    r = func_80036824(a, a3);
    idx = D_800BCBE0->i38;
    if (idx < 0)
        idx = 0;
    if (idx > 16)
        idx = 16;
    e = &t.e[idx];
    w = e->a * 320 / 4096;
    rect[2] = w;
    h = e->b * 240 / 4096;
    rect[0] = (320 - w) >> 1;
    rect[1] = (240 - h) >> 1;
    rect[3] = h;
    func_800847A8(a, r, rect, s0 * 2);
    D_800BCBE0->i38 = D_800BCBE0->i38 + 1;
}
