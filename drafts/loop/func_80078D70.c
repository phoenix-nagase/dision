/* claude-sonnet-5-5, round 1 of 4: size differs: retail 620, built 616 (63 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

void func_80078D70(char *p)
{
    int a2;
    int s0, s1, s2;
    MATRIX m;
    SVECTOR v;
    VECTOR o;
    short *q;

    if (*(unsigned *)D_800BCE60 & 0x20000000)
        return;
    a2 = *(int *)(p + 0xD0) << 7;
    if (a2 > 0x1000)
        a2 = 0x1000;
    if (*(int *)(p + 0xD0) == 0) {
        *(int *)(p + 0xE4) = 0x190000 - (*(short *)(p + 0x30) << 6);
        *(short *)(p + 0xD6) = *(unsigned short *)(p + 0x16);
        *(short *)(p + 0xD8) = *(unsigned short *)(p + 0x18);
    }
    if (*(int *)(p + 0xE4) <= 0xAEFFFF)
        *(int *)(p + 0xE4) += (a2 * 5 * 4) / 4096 * 4096;
    if (*(short *)(p + 0xD4) >= -0x7FF)
        *(short *)(p + 0xD4) -= a2 / 128;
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
    *(short *)(p + 0xD6) += a2 / 128;
    if (*(short *)(p + 0xD6) > 0x2000)
        *(short *)(p + 0xD6) -= 0x4000;
    q = *(short **)(p + 0x34);
    s0 = *(short *)(p + 0xD4);
    s1 = *(short *)(p + 0xD6);
    s2 = *(short *)(p + 0xD8);
    *(int *)(p + 0xD0) += 1;
    v.vx = 0;
    v.vy = 0;
    v.vz = -*(int *)(p + 0xE4) >> 9;
    s0 -= q[8];
    s1 -= q[9];
    s2 -= q[10];
    func_80030778((SVECTOR *)(p + 0xD4), &m);
    gte_SetRotMatrix(&m);
    gte_ldv0(&v);
    gte_rtv0();
    gte_stlvnl((VECTOR *)&o);
    *(int *)(p + 0x38) = o.vx << 9;
    *(int *)(p + 0x3C) = o.vy << 9;
    *(short *)(p + 0x48) = s0;
    *(short *)(p + 0x4A) = s1;
    *(short *)(p + 0x4C) = s2;
    *(int *)(p + 0x40) = o.vz << 9;
}
