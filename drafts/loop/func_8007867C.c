/* claude-sonnet-5-5, round 1 of 4: size differs: retail 736, built 672 (104 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"


void func_8007867C(Unk800BCE54_28 *arg0) {
    Unk800BCE54_28 *g;
    int x = 0, y = 0, z = 0;
    int dx, dy, dz;
    int d;
    u32 m;

    g = (Unk800BCE54_28 *)D_800BCE60;
    if (g->f138 & 0x10) {
        x = -g->f14C;
    }
    if (g->f138 & 0x20) {
        y = g->f150;
    }
    m = g->f128;
    if (m & 0x100000) y += 0x2000;
    if (m & 0x10000) x += 0x1000;
    if (m & 0x20000) x -= 0x1000;
    if (m & 0x40000) y -= 0x1000;
    if (m & 0x80000) y += 0x1000;

    if (arg0->fB6 - y < -0x2000) arg0->fB6 += 0x4000;
    if (arg0->fB6 - y > 0x2000) arg0->fB6 -= 0x4000;

    g = (Unk800BCE54_28 *)D_800BCE60;
    if ((g->f12C & 0x100000) || (g->f134 & 0x100000)) {
        arg0->fB4 = x;
        arg0->fB6 = y;
        arg0->fB8 = z;
        func_8007786C(arg0);
    } else {
        d = arg0->fB4 - x;
        if (d < 0) d = x - arg0->fB4;
        dx = (d + 2) >> 2;
        d = arg0->fB6 - y;
        if (d < 0) d = y - arg0->fB6;
        dy = (d + 2) >> 2;
        d = arg0->fB8 - z;
        if (d < 0) d = z - arg0->fB8;
        dz = (d + 2) >> 2;

        if (arg0->fB4 < x) arg0->fB4 += dx;
        if (x < arg0->fB4) arg0->fB4 -= dx;
        if (arg0->fB6 < y) arg0->fB6 += dy;
        if (y < arg0->fB6) arg0->fB6 -= dy;
        if (arg0->fB8 < z) arg0->fB8 += dz;
        if (z < arg0->fB8) arg0->fB8 -= dz;

        d = arg0->fB4 - x;
        if (d < 0) {
            if (x - arg0->fB4 < dx) arg0->fB4 = x;
        } else if (d < dx) {
            arg0->fB4 = x;
        }
        d = arg0->fB6 - y;
        if (d < 0) {
            if (y - arg0->fB6 < dy) arg0->fB6 = y;
        } else if (d < dy) {
            arg0->fB6 = y;
        }
        d = arg0->fB8 - z;
        if (d < 0) {
            if (z - arg0->fB8 < dz) arg0->fB8 = z;
        } else if (d < dz) {
            arg0->fB8 = z;
        }
    }
    func_800313A8((SVECTOR *)&arg0->f14, (SVECTOR *)&arg0->fB4, (SVECTOR *)&arg0->f14);
}
