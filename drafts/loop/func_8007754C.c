/* claude-sonnet-5-5, round 1 of 4: size differs: retail 540, built 544 (115 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

void func_8007754C(u8 *obj, int flags)
{
    SVECTOR vec;
    MATRIX m;
    VECTOR out;
    short *p;
    int a, b, c;
    short old;

    if (flags & 0x40) {
        if (*(short *)(obj + 0xD4) < 0x1000) {
            *(short *)(obj + 0xD4) += 0x80;
        }
    }
    if (flags & 0x10) {
        if (!(*(short *)(obj + 0xD4) < -0xFFF)) {
            *(short *)(obj + 0xD4) -= 0x80;
        }
    }
    if (flags & 0x80) {
        old = *(short *)(obj + 0xD6);
        *(short *)(obj + 0xD6) = old - 0x80;
        if (*(short *)(obj + 0xD6) < -0x2000) {
            *(short *)(obj + 0xD6) = old + 0x3F80;
        }
    }
    if (flags & 0x20) {
        old = *(short *)(obj + 0xD6);
        *(short *)(obj + 0xD6) = old + 0x80;
        if (*(short *)(obj + 0xD6) > 0x2000) {
            *(short *)(obj + 0xD6) = old - 0x3F80;
        }
    }
    if (flags & 0x400) {
        if (!(*(int *)(obj + 0xE4) > 0x31FFFF)) {
            *(int *)(obj + 0xE4) += 0xA000;
        }
    }
    if (flags & 0x800) {
        if (*(int *)(obj + 0xE4) > 0) {
            *(int *)(obj + 0xE4) += -0xA000;
        }
    }
    p = *(short **)(obj + 0x34);
    a = *(short *)(obj + 0xD4);
    b = *(short *)(obj + 0xD6);
    c = *(short *)(obj + 0xD8);
    a -= p[8];
    vec.vx = 0;
    vec.vy = 0;
    b -= p[9];
    c -= p[10];
    vec.vz = -*(int *)(obj + 0xE4) >> 7;
    func_80030778((SVECTOR *)(obj + 0xD4), &m);
    gte_SetRotMatrix(&m);
    gte_ldv0(&vec);
    gte_rtv0();
    gte_stlvnl(&out);
    *(int *)(obj + 0x38) = out.vx << 7;
    *(int *)(obj + 0x3C) = out.vy << 7;
    *(short *)(obj + 0x48) = a;
    *(short *)(obj + 0x4A) = b;
    *(short *)(obj + 0x4C) = c;
    *(int *)(obj + 0x40) = out.vz << 7;
}
