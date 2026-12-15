/* claude-sonnet-5-5, round 2 of 5: size differs: retail 460, built 464 (110 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern char D_800104AC[];
void func_800313A8(void *a, void *b, SVECTOR *c);
extern MATRIX *MulMatrix(MATRIX *m0, MATRIX *m1);

void func_8007895C(Unk800BCE54_28 *arg0) {
    SVECTOR v;
    MATRIX m2;
    MATRIX m1;
    s32 out[3];
    SVECTOR r;
    int x;
    short *base;

    x = *(int *)((char *)D_800BCE54 + 0xC);
    x = *(u16 *)(D_800104AC + ((x << 7) & 0x1F80));
    x = 0x1000 - (((short)x) >> 2);
    func_80030778((SVECTOR *)((char *)arg0->f34 + 0x10), &m1);
    arg0->fB8 = 0;
    arg0->fB4 = -x;
    arg0->fB6 = x * 2;
    func_80030778((SVECTOR *)&arg0->fB4, &m2);
    MulMatrix(&m1, &m2);
    v.vx = arg0->f2C;
    v.vy = arg0->f2E;
    v.vz = arg0->f30;
    gte_SetRotMatrix(&m1);
    gte_ldv0(&v);
    gte_rtv0();
    gte_stlvnl(out);
    arg0->f38 = out[0] << 6;
    arg0->f3C = out[1] << 6;
    arg0->f40 = out[2] << 6;
    if (arg0->f0 & 0x100) {
        func_800313A8((char *)arg0->f34 + 0x10, &arg0->fB4, &r);
        base = (short *)((char *)arg0->f34 + 0x10);
    } else {
        func_800313A8(&arg0->f14, &arg0->fB4, &r);
        base = &arg0->f14;
    }
    arg0->f48 = r.vx - base[0];
    arg0->f4A = r.vy - base[1];
    arg0->f4C = r.vz - base[2];
}
