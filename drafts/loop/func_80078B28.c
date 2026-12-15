/* claude-sonnet-5-5, round 1 of 4: size differs: retail 584, built 596 (144 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

void func_80078B28(char *p) {
    int t;
    int a;
    SVECTOR v;
    SVECTOR in;
    MATRIX m;
    int o[3];
    short *q;
    int s0, s1, s2;

    if (*(int *)D_800BCE60 & 0x20000000) return;
    a = *(int *)(p + 0xD0) << 7;
    if (a > 0x1000) a = 0x1000;
    if (*(int *)(p + 0xD0) == 0) {
        *(int *)(p + 0xE4) = -*(short *)(p + 0x30) << 6;
        *(short *)(p + 0xD6) = *(short *)(p + 0x16) + 0x2000;
        if (*(short *)(p + 0xD6) < -0x2000)
            *(short *)(p + 0xD6) = *(short *)(p + 0x16) + 0x6000;
        if (*(short *)(p + 0xD6) > 0x2000)
            *(short *)(p + 0xD6) = *(short *)(p + 0xD6) - 0x4000;
    }
    if (*(int *)(p + 0xE4) <= 0xAEFFFF)
        *(int *)(p + 0xE4) = *(int *)(p + 0xE4) + a * 10 / 4096 * 4096;
    if (*(short *)(p + 0xD4) >= -0x7FF)
        *(short *)(p + 0xD4) = *(short *)(p + 0xD4) - a / 128;
    *(short *)(p + 0xD6) = *(short *)(p + 0xD6) + a / 128;
    if (*(short *)(p + 0xD6) > 0x2000)
        *(short *)(p + 0xD6) = *(short *)(p + 0xD6) - 0x4000;
    q = *(short **)(p + 0x34);
    s0 = *(short *)(p + 0xD4);
    s1 = *(short *)(p + 0xD6);
    s2 = *(short *)(p + 0xD8);
    *(int *)(p + 0xD0) += 1;
    s0 -= q[8];
    s1 -= q[9];
    s2 -= q[10];
    in.vx = 0;
    in.vy = 0;
    in.vz = -*(int *)(p + 0xE4) >> 9;
    func_80030778((SVECTOR *)(p + 0xD4), &m);
    gte_SetRotMatrix(&m);
    gte_ldv0(&in);
    gte_rtv0();
    gte_stlvnl(o);
    *(int *)(p + 0x38) = o[0] << 9;
    *(int *)(p + 0x3C) = o[1] << 9;
    *(short *)(p + 0x48) = s0;
    *(short *)(p + 0x4A) = s1;
    *(short *)(p + 0x4C) = s2;
    *(int *)(p + 0x40) = o[2] << 9;
}
