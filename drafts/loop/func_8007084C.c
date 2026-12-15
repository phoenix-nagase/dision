/* claude-sonnet-5-5, round 1 of 4: 10 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern char D_800BCE0C[];
extern void func_80030F64(void *a, void *b);
extern void func_800313A8(void *a, void *b, void *c);
extern void func_80030EF8(void *a, void *b, void *c);

void func_8007084C(int *arg0, int *arg1) {
    MATRIX m1;
    MATRIX m2;
    SVECTOR v;
    int out[3];
    int *p;
    char *s;

    if (((~arg0[0]) & 0xC000) != 0) return;
    if (arg0[0x54 / 4] & 0x400000) {
        func_80030F64(arg0 + 0x18 / 4, arg0 + 0x30 / 4);
    }
    if (arg0[0x54 / 4] & 0x100000) {
        func_80030F64(arg1 + 0x40 / 4, arg0 + 0x30 / 4);
        if (arg0[0x54 / 4] & 0x100000) {
            func_800313A8(arg0 + 0x18 / 4, arg0 + 0x30 / 4, arg1 + 0x40 / 4);
        }
    }
    if (arg0[0x54 / 4] & 0x20000) {
        func_80030EF8(arg0 + 0x20 / 4, arg0 + 0x18 / 4, arg0 + 0x38 / 4);
    }
    if (arg0[0x54 / 4] & 0x10000) {
        func_80030EF8(arg0 + 0x20 / 4, arg1 + 0x40 / 4, arg0 + 0x38 / 4);
    }
    if (arg0[0x54 / 4] & 0xF80000) {
        *(SVECTOR *)&v = *(SVECTOR *)D_800BCE0C;
        func_800308F0((SVECTOR *)(arg0 + 0x18 / 4), &m1);
        func_80030778((SVECTOR *)(arg1 + 0x40 / 4), &m2);
        MulMatrix(&m1, &m2);
        gte_SetRotMatrix(&m1);
        gte_ldv0(&v);
        gte_rtv0();
        gte_stlvnl(out);
        *(short *)((char *)arg1 + 0x38) = func_80030D54(-out[1], out[2]);
        *(short *)((char *)arg1 + 0x3A) = func_80030D54(out[0], out[2]);
        *(short *)((char *)arg1 + 0x3C) = 0;
    }
    arg0[0x54 / 4] &= 0xFF000000;
}
