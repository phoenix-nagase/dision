/* claude-sonnet-5-5, round 4 of 7: 23 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern int rsin(int a);

void func_800791E8(char *p)
{
    int ang, s0, s1, s2, a;
    int v;
    short h;
    char *o;
    MATRIX m;
    SVECTOR in;
    int out[3];

    if (*(unsigned *)(*(int *)&D_800BCE60) & 0x20000000)
        return;
    ang = *(int *)(p + 0xD0) << 5;
    if (ang > 0x1000)
        ang = 0x1000;
    v = -(rsin(ang >> 1) << 9);
    a = ang >> 2;
    ang = v / 4096;
    ang -= 0xE00;
    a = 0x2000 - (rsin(a) << 1);
    *(short *)(p + 0xD4) = ang;
    h = *(unsigned short *)(*(char **)(p + 0x34) + 0x12) + a;
    *(short *)(p + 0xD6) = h;
    if (h < -0x2000)
        *(short *)(p + 0xD6) = h + 0x4000;
    if (*(short *)(p + 0xD6) > 0x2000)
        *(short *)(p + 0xD6) = *(unsigned short *)(p + 0xD6) - 0x4000;
    *(int *)(p + 0xE4) = (-*(short *)(p + 0x30) << 10) - (a << 9);
    s0 = *(short *)(p + 0xD4);
    s1 = *(short *)(p + 0xD6);
    s2 = *(short *)(p + 0xD8);
    *(int *)(p + 0xD0) = *(int *)(p + 0xD0) + 1;
    o = *(char **)(p + 0x34);
    {
        int x = *(short *)(o + 0x10);
        int y = *(short *)(o + 0x12);
        int z = *(short *)(o + 0x14);
        in.vx = 0;
        in.vy = 0;
        in.vz = -*(int *)(p + 0xE4) >> 9;
        s0 -= x;
        s1 -= y;
        s2 -= z;
    }
    func_80030778((SVECTOR *)(p + 0xD4), &m);
    gte_SetRotMatrix(&m);
    gte_ldv0(&in);
    gte_rtv0();
    gte_stlvnl(out);
    *(int *)(p + 0x38) = out[0] << 9;
    *(int *)(p + 0x3C) = out[1] << 9;
    *(short *)(p + 0x48) = s0;
    *(short *)(p + 0x4A) = s1;
    *(short *)(p + 0x4C) = s2;
    *(int *)(p + 0x40) = out[2] << 9;
}
