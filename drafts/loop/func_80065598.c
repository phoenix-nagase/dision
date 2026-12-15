/* claude-sonnet-5-5, round 7 of 7: 114 word(s) differ (1 of them relocations to the wrong address) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern u16 D_800104AC[];
extern int func_800657B0(Unk80063E4C *a);

typedef struct { char b[4]; } C4_65598;
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; } Cnt65598;
extern Cnt65598 *D_800BD074;
extern u8 *D_800BD078;

void func_80065598(Unk80063E4C *arg0, s32 arg1) {
    MATRIX m;
    long p;
    long flag;
    int s;
    int i;
    int t;
    u16 *tab;
    s16 *v;
    C4_65598 *p18;
    C4_65598 *p24;
    Unk800C6D60 *c;

    p18 = (C4_65598 *)0x1F800018;
    p24 = (C4_65598 *)0x1F800024;
    func_800308F0((SVECTOR *)((char *)D_800BCE54->f28 + 0x14), &m);
    SetRotMatrix(&m);
    m.t[2] = 0;
    m.t[1] = 0;
    m.t[0] = 0;
    SetTransMatrix(&m);
    tab = D_800104AC;
    s = (s16)tab[(-**(s16 **)((char *)arg0 + 8)) & 0x3FFF];
    t = s >> 2;
    t = t * 3;
    v = (s16 *)0x1F800004;
    v[-1] = t / 4;
    v[-2] = 0;
    v[0] = 0x800;
    RotTransPers((SVECTOR *)0x1F800000, (int *)0x1F800024, &p, &flag);
    c = &D_800C6D60;
    for (i = 0x200; i <= 0x4000; i += 0x200) {
        int k = i & 0x3FFF;
        v[-2] = (s16)tab[k] >> 3;
        v[0] = (s16)tab[k + 0x1000] >> 3;
        RotTransPers((SVECTOR *)0x1F800000, (int *)p18, &p, &flag);
        if (*(s32 *)&flag < 0) {
            *p24 = *p18;
        } else {
            u8 *q = D_800BD078 + D_800BD074->f14 * 16 + 0x3D8;
            q[4] = c->f8;
            q[5] = c->f9;
            q[6] = c->fA;
            *(s32 *)(q + 8) = *(s32 *)p24;
            *(s32 *)(q + 0xC) = *(s32 *)p18;
            D_800BD074->f14 = D_800BD074->f14 + 1;
            *p24 = *p18;
            func_800657B0(arg0);
        }
    }
}
