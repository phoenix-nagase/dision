/* claude-sonnet-5-5, round 1 of 4: size differs: retail 524, built 520 (62 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

void func_80078FDC(char *p)
{
    MATRIX m;
    SVECTOR v;
    VECTOR o;
    int a2, cnt, x, y, z;
    short *q;

    if (*(int *)D_800BCE60 & 0x20000000)
        return;
    cnt = *(int *)(p + 0xD0);
    a2 = cnt << 7;
    if (a2 > 0x1000)
        a2 = 0x1000;
    if (cnt == 0) {
        *(int *)(p + 0xE4) = 0x190000 - (*(short *)(p + 0x30) << 6);
        *(short *)(p + 0xD6) = *(unsigned short *)(p + 0x16);
        *(short *)(p + 0xD8) = *(unsigned short *)(p + 0x18);
    }
    if (*(int *)(p + 0xE4) <= 0x3E7FFF)
        *(int *)(p + 0xE4) += (a2 * 10) / 4096 * 4096;
    if (*(short *)(p + 0xD8) > 0x10)
        *(short *)(p + 0xD8) -= 0x10;
    if (*(short *)(p + 0xD8) < -0x10)
        *(short *)(p + 0xD8) += 0x10;
    {
        int t = *(short *)(p + 0xD8);
        if (t < 0)
            t = -t;
        if (t < 0x10)
            *(short *)(p + 0xD8) = 0;
    }
    q = *(short **)(p + 0x34);
    x = *(short *)(p + 0xD4);
    y = *(short *)(p + 0xD6);
    z = *(short *)(p + 0xD8);
    *(int *)(p + 0xD0) = *(int *)(p + 0xD0) + 1;
    x -= q[8];
    y -= q[9];
    z -= q[10];
    v.vx = 0;
    v.vy = 0;
    v.vz = -*(int *)(p + 0xE4) >> 9;
    func_80030778((SVECTOR *)(p + 0xD4), &m);
    gte_SetRotMatrix(&m);
    gte_ldv0(&v);
    gte_rtv0();
    gte_stlvnl(&o);
    *(int *)(p + 0x38) = o.vx << 9;
    *(int *)(p + 0x3C) = o.vy << 9;
    *(short *)(p + 0x48) = x;
    *(short *)(p + 0x4A) = y;
    *(short *)(p + 0x4C) = z;
    *(int *)(p + 0x40) = o.vz << 9;
}
