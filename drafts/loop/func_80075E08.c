/* claude-sonnet-5-5, round 1 of 4: size differs: retail 532, built 528 (108 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern void func_8007599C(void *a, void *b, int c);

void func_80075E08(char *a0, char *a1, char *a2, char *a3, int a4, int a5)
{
    SVECTOR sv;
    MATRIX m;
    VECTOR v;

    func_8007599C(a0, a1, a4);
    *(s16 *)(a1 + 0x30) = 0;
    *(s16 *)(a1 + 0x32) = 0;
    *(s16 *)(a1 + 0x34) = 0;
    *(s16 *)(a1 + 0x38) = 0;
    *(s16 *)(a1 + 0x3A) = 0;
    *(s16 *)(a1 + 0x3C) = 0;
    *(s16 *)(a1 + 0x4C) = 0x1000;
    *(s16 *)(a2 + 4) = 0;
    *(s16 *)(a2 + 6) = 0;
    *(s16 *)(a2 + 8) = 0;
    *(s16 *)(a2 + 0xA) = 0;
    *(s16 *)(a2 + 0xC) = 0;
    *(s16 *)(a2 + 0xE) = 0x1000;
    *(s16 *)(a3 + 6) = 0x1000;
    *(s16 *)(a3 + 0) = 0;
    *(s16 *)(a3 + 2) = 0;
    *(s16 *)(a3 + 4) = 0;
    *(s16 *)(a3 + 8) = 0;
    *(s32 *)(a1 + 0x48) = 0x20000;
    *(s32 *)(a1 + 0xC) = 0;
    sv.vx = 0;
    sv.vy = 0;
    sv.vz = 0x1000;
    func_80030778((SVECTOR *)(a0 + 0x18), &m);
    gte_SetRotMatrix(&m);
    gte_ldv0(&sv);
    gte_rtv0();
    gte_stlvnl(&v);
    v.vx <<= 5;
    v.vy <<= 5;
    v.vz <<= 5;
    *(s32 *)(a0 + 0x38) = v.vx;
    *(s32 *)(a0 + 0x3C) = v.vy;
    *(s32 *)(a0 + 0x40) = v.vz;
    if (a5) {
        sv.vy = -0x7D0;
        sv.vz = 0x1388;
    } else {
        sv.vy = -0xDAC;
        sv.vz = 0x32C8;
    }
    sv.vx = 0;
    gte_ldv0(&sv);
    gte_rtv0();
    gte_stlvnl(&v);
    v.vx <<= 12;
    v.vy <<= 12;
    v.vz <<= 12;
    *(s32 *)(a0 + 8) += v.vx;
    *(s32 *)(a0 + 0xC) += v.vy;
    *(s32 *)(a0 + 0x10) += v.vz;
    func_8006EE38((Unk8007599C_A *)a0, (Unk8007599C_B *)a1);
}
