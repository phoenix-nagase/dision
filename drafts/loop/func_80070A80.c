/* claude-sonnet-5-5, round 4 of 7: 94 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern s32 D_800BD0C4;

void func_80070A80(Unk800BCE4C *a0, s32 *a1)
{
    s32 dx, dy, dz;
    s32 t, u;
    s32 r, r2, cx, cy, cz;
    s32 i;
    Unk800BCE4C *o;
    s32 ox, oy, oz, rad;

    dx = *(s32 *)((char *)a0 + 0x38);
    dy = *(s32 *)((char *)a0 + 0x3C);
    dz = *(s32 *)((char *)a0 + 0x40);
    t = dx;
    if (t < 0) t = -t;
    u = dy;
    if (u < 0) u = -u;
    t = t + u;
    u = dz;
    if (u < 0) u = -u;
    r = (t + u) >> 12;
    r2 = (r * r) / 9;
    cy = (a0->f8.vz + dy) >> 12;
    cx = (a0->f8.vx + dx) >> 12;
    cz = (a0->f8.vy ? 0 : 0, 0);
    cz = (*(s32 *)((char *)a0 + 0x10) + dz) >> 12;

    for (i = 0; i < 0x40; i++) {
        o = D_800BCE5C[i];
        if ((*(s32 *)o & 0x4400) != 0x4400)
            continue;
        rad = o->f4C;
        ox = (o->f8.vx >> 12) - cx;
        oz = (o->f8.vy >> 12) - cy;
        oy = (o->f8.vz >> 12) - cz;
        t = ox;
        if (t < 0) t = -t;
        u = oz;
        if (u < 0) u = -u;
        t = t + u;
        u = oy;
        if (u < 0) u = -u;
        if (rad * 3 + r < t + u)
            continue;
        if (rad * rad + r2 < ox * ox + oz * oz + oy * oy)
            continue;
        if ((*(s32 *)o & 0x1020) == 0x1020 && (~o->f5 & 2)) {
            if (func_8009B4EC(&a0->f8, (char *)a0 + 0x38, o, a1 + 7, 0x1F800000) > 0x7FFFFFFE)
                continue;
            a1[11] = D_800BD0C4;
            a1[4] |= 0x20;
        } else {
            a1[4] |= 0x20;
            a1[7] = a0->f8.vx;
            a1[8] = a0->f8.vy;
            a1[9] = a0->f8.vz;
            a1[11] = 0;
        }
    }
}
