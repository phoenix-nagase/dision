/* claude-sonnet-5-5, round 3 of 6: 44 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern int func_80083F40(int, int, int);

void func_80074E64(s32 *a0, s32 *a1, short *a2, s32 *a3) {
    VECTOR v;
    SVECTOR sv;
    MATRIX m;
    Unk800BCE4C *p;
    s32 *s0;
    s32 *p2;
    int r;

    a2[0] = 0;
    a2[1] = 0;
    a2[2] = 0;
    a2[3] = 0x800;
    a2[4] = 0;
    a2[5] = 0;
    *(s32 *)(a2 + 6) = 0;
    p = D_800BCE5C[a3[0]];
    s0 = a3 + 1;
    func_80030778(&p->f18, &m);
    sv.vx = a3[1] >> 6;
    sv.vy = s0[1] >> 6;
    sv.vz = (s0[2] - 0x64000) >> 6;
    s0 = (s32 *)&p->f8;
    gte_SetRotMatrix(&m);
    gte_ldv0(&sv);
    gte_rtv0();
    gte_stlvnl(&v);
    a0[2] = p->f8.vx + (v.vx << 6);
    a0[3] = s0[1] + (v.vy << 6);
    a0[4] = s0[2] + (v.vz << 6);
    p2 = (s32 *)D_800BCE5C[a3[0]];
    r = func_80083F40(p2[14] >> 6, p2[15] >> 6, p2[16] >> 6);
    r = r << 6;
    sv.vx = 0;
    sv.vy = 0;
    sv.vz = r >> 5;
    a1[0x12] = r;
    gte_ldv0(&sv);
    gte_rtv0();
    gte_stlvnl(&v);
    a0[0xE] = v.vx << 5;
    a0[0xF] = v.vy << 5;
    a0[0x10] = v.vz << 5;
    ((short *)a0)[0xC] = ((short *)s0)[8];
    ((short *)a0)[0xD] = ((short *)s0)[9];
    ((short *)a0)[0xE] = ((short *)s0)[10];
}
