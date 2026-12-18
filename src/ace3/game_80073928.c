#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

s32 D_800BCE14;
Unk800B3B94 *D_800BCE18;
Unk800B3E6C *D_800BCE1C;
Unk800B3EBC *D_800BCE20;
extern Unk800B3B94 D_800B3B94[];
extern Unk800B3E6C D_800B3E6C[];
extern Unk800B3EBC D_800B3EBC[];
extern Unk80024718 D_80024718;
extern Unk800BD094 *D_800BD094;
extern Unk800BD098 *D_800BD098;
extern Unk80024718 D_800246E0;
Unk80071770 *D_800BD0A0;
extern Unk800246F8 D_800246F8;
extern char D_800BCE24[];
extern u16 *D_800BD0C0;
extern s32 D_800BD0C4;
extern s16 *D_800B2334[];
extern S12 D_800B4334[];
Unk800BD0B8 *D_800BD0B8;
Unk800BD0B0 *D_800BD0B0;
extern char D_8002474C[];

struct BF {
    unsigned a : 4;
    unsigned b : 3;
    unsigned c : 2;
    unsigned d : 8;
    unsigned e : 12;
    unsigned f : 3;
};

void func_80073928(s32 arg0)
{
    s32 kind = D_800BCE5C[0]->f48;
    s32 idx = arg0 & 0xFF;

    if (arg0 & 0x100) {
        D_800BCE14 = 0;
        D_800BCE18 = &D_800B3B94[idx];
    } else if (arg0 & 0x200) {
        D_800BCE14 = 1;
        D_800BCE18 = &D_800B3B94[idx];
    } else if (arg0 & 0x400) {
        D_800BCE14 = 2;
        D_800BCE1C = &D_800B3E6C[idx];
        D_800BCE20 = &D_800B3EBC[kind];
    } else if (arg0 & 0x800) {
        D_800BCE14 = 3;
        D_800BCE1C = &D_800B3E6C[idx];
        D_800BCE20 = &D_800B3EBC[kind];
    } else if (arg0 & 0x1000) {
        D_800BCE14 = 4;
    } else if (arg0 & 0x2000) {
        D_800BCE14 = 5;
        D_800BCE18 = &D_800B3B94[idx];
    } else if (arg0 & 0x4000) {
        D_800BCE14 = 6;
        D_800BCE18 = &D_800B3B94[idx];
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_80073A30);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_80073B18);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_8007407C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_80074560);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_80074878);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_80074BA8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_80074E64);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_80075084);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_8007542C);

void func_8007599C(Unk8007599C_A *a0, Unk8007599C_B *a1, s32 *a2)
{
    u16 *t;
    s32 v[3];
    s32 w[3];

    a1->f48 = 0;
    v[0] = a2[0];
    v[1] = a2[1] - 0x64000;
    v[2] = a2[2];
    w[0] = a2[0];
    w[1] = a2[1] + 0x64000;
    w[2] = a2[2];
    if (func_8009A5D0(v, w, &a1->f1C, 0x1F800000) <= 0x7FFFFFFE) {
        t = D_800BD0C0;
        a1->f14 = t[0];
        a1->f16 = t[1];
        a1->f18 = t[2];
        a1->f2C = D_800BD0C4;
    } else {
        a1->f1C = a2[0];
        a1->f20 = a2[1];
        a1->f24 = a2[2];
    }
    a0->fC = a1->f20 - 0x42000;
    a0->f8 = a1->f1C;
    a0->f10 = a1->f24;
    a0->f18 = 0;
    a0->f1A = ((u16 *)a2)[9];
    a0->f1C = 0;
    a1->f40 = a0->f18;
    a1->f42 = a0->f1A;
    a1->f44 = a0->f1C;
    func_8006EE38(a0, a1);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_80075B04);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_80075E08);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_8007601C);

void func_80076274(void)
{
    int *p = (int *)D_800BD094;

    p[0] = 1;
    p[1] = 1;
    p[2] = 0;
}

void func_80076290(void)
{
    D_800BD094->f0 = 1;
    D_800BD094->f4 = 0x1000000;
    D_800BD094->f8 = 0;
}

void func_800762B0(void)
{
    D_800BD094->f0 = 1;
    D_800BD094->f4 = 0x2000000;
    D_800BD094->f8 = 0;
}

void func_800762D0(void)
{
    D_800BD094->f0 = 0x800;
    D_800BD094->f4 = 4;
    D_800BD094->f8 = 0;
}

void func_800762F0(int arg)
{
    if (arg) {
        Unk800BD094 *p = D_800BD094;
        int f0 = p->f0;
        p->f4 = 2;
        p->f8 = 0;
        p->f0 = f0 | 0x40;
    } else {
        Unk800BD094 *p = D_800BD094;
        int f0 = p->f0;
        p->f4 = 0x400000;
        p->f8 = 0;
        p->f0 = f0 | 0x40;
    }
}

void func_80076338(void)
{
    Unk800BD094 *p = D_800BD094;
    p->f4 = 0x200000;
    p->f8 = 0;
    p->f0 |= 0x40;
}

void func_80076360(int arg)
{
    if (arg == 0)
    {
        D_800BD094->f0 = 0x10;
        D_800BD094->f4 = 0x4000000;
        D_800BD094->f8 = 0;
        *(s16 *)((char *)D_800BD094 + 0x4E) = 0;
        *(s16 *)((char *)D_800BD094 + 0x50) = 0;
    }
    else if (arg == 1)
    {
        D_800BD094->f4 = 0x8000000;
        D_800BD094->f0 |= 0x40;
    }
    else
    {
        D_800BD094->f4 = 0x10000000;
    }
}

void func_800763CC(void)
{
    int a0;

    a0 = D_800BD094->f0;
    D_800BD094->f4 = 0x100000;
    D_800BD094->f8 = 0;
    a0 |= 0x1000;
    D_800BD094->f0 = a0;
    ((void (*)(int))func_800301A8)(a0); /* PROTO: the definition takes no argument */
}

void func_80076408(void)
{
    D_800BD094->f0 = 0x20;
    D_800BD094->f4 = 0x20000000;
    D_800BD094->f8 = 0;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_80076428);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_800765B0);

s32 func_80076924(char *arg0, s32 *arg1, s32 arg2, Unk80076924 *arg3)
{
    s32 ret;
    s32 a;
    s32 b;

    func_800765B0(&D_800BCE5C[arg1[0]]->f8, arg1 + 1, arg0 + 8, arg2, arg3);
    a = abs(arg3->f34);
    b = abs(arg3->f36);
    ret = a < 0x16D;
    if (b >= 0x16D) {
        ret = 0;
    }
    if (abs(arg3->f38) >= 0x16D) {
        ret = 0;
    }
    if (abs(arg3->f24) > 0x32000) {
        ret = 0;
    }
    if (abs(arg3->f28) > 0x50000) {
        ret = 0;
    }
    if (abs(arg3->f2C) > 0x96000) {
        ret = 0;
    }
    return ret;
}

int func_80076A38(int *p, int *q) {
    int x = p[0];
    int t = q[6];
    int h = q[8];
    int y = p[2];
    int r = 0;

    if (x < t) r = 1;
    if (t + h < x) r = 1;
    if (y < q[7]) r = 1;
    if (q[7] + q[9] < y) r = 1;
    if (p[1] - q[1] < -0x64000) r = 1;
    return r;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_80076AC0);

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80073928", D_800246E0);

void func_80076B18(s32 arg0, s32 arg1)
{
    /* A local array's initialiser in the original; a struct copy from the
       program's read-only block until the unit owns its read-only data. */
    Unk80024718 tbl = D_800246E0;
    s32 i = arg1 * 2 + arg0;

    if (tbl.v[i] == 8) {
        D_800BD094->f0 = 4;
    }
    if (tbl.v[i] == 0x10) {
        D_800BD094->f0 |= 0x40;
    } else if (tbl.v[i] == 0x20 || tbl.v[i] == 0x40) {
        D_800BD094->f0 |= 0x200;
        D_800BD094->f0 &= ~0x40;
    }
    D_800BD0A0->f0.vx = D_800BCE18->f0.vx;
    D_800BD0A0->f0.vy = D_800BCE18->f0.vy;
    D_800BD0A0->f0.vz = D_800BCE18->f0.vz;
    D_800BD0A0->f10.vx = D_800BCE18->f10.vx;
    D_800BD0A0->f10.vy = D_800BCE18->f10.vy;
    D_800BD0A0->f10.vz = D_800BCE18->f10.vz;
    D_800BD094->f4 = tbl.v[i];
    D_800BD094->f8 = 0;
}

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80073928", D_800246F8);

void func_80076C54(s32 arg0, s32 arg1)
{
    /* A local array's initialiser in the original; a struct copy from the
       program's read-only block until the unit owns its read-only data. */
    Unk800246F8 tbl = D_800246F8;
    s32 i = arg1 * 2 + arg0;

    if (tbl.v[i] == 0x100) {
        D_800BD094->f0 = 8;
    }
    if (tbl.v[i] == 0x200 || tbl.v[i] == 0x400 || tbl.v[i] == 0x1000) {
        D_800BD094->f0 |= 0x40;
    } else if (tbl.v[i] == 0x800) {
        D_800BD094->f0 &= ~0x40;
    }
    if (tbl.v[i] == 0x800 || tbl.v[i] == 0x1000) {
        D_800BD094->f0 |= 0x200;
    }
    D_800BD0A0->f0.vx = 0;
    D_800BD0A0->f0.vy = 0;
    D_800BD0A0->f0.vz = 0;
    D_800BD0A0->f10.vx = 0;
    D_800BD0A0->f10.vy = 0;
    D_800BD0A0->f10.vz = 0;
    D_800BD094->f4 = tbl.v[i];
    D_800BD094->f8 = 0;
}

void func_80076DBC(void)
{
    Unk800BD094 *a = D_800BD094;
    Unk800BD098 *b = D_800BD098;
    a->f10 = 0;
    b->f24 = 0;
    a->f0 = 0x400;
    a->f4 = 0x2000;
    a->f8 = 0;
}

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80073928", D_80024718);

void func_80076DEC(s32 arg0, s32 arg1)
{
    /* A local array's initialiser in the original; a struct copy from the
       program's read-only block until the unit owns its read-only data. */
    Unk80024718 tbl = D_80024718;
    s32 i = arg1 * 2 + arg0;

    if (tbl.v[i] == 0x4000 || tbl.v[i] == 0x8000) {
        D_800BD094->f52 = -1;
    }
    D_800BD094->f0 = 2;
    if (tbl.v[i] == 0x10000) {
        D_800BD094->f0 |= 0x40;
        if (D_800BD094->f52 >= 0) {
            func_8002DDA8(D_800BD094->f52);
        }
    } else if (tbl.v[i] == 4) {
        func_80076274();
        D_800BD094->f0 |= 0x280;
        if (D_800BD094->f52 >= 0) {
            func_8002DDA8(D_800BD094->f52);
        }
    }
    D_800BD094->f4 = tbl.v[i];
    D_800BD094->f8 = 0;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_80076F04);

void func_80076FA4(void) {
    if ((D_800BD094->f0 & 0x7000) == 0) {
        Unk800BCE4C *q = *D_800BCE5C;
        q->f4E = q->f4E - 1;
        func_80029588();
        func_8006CB44(2);
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_80077004);

void func_80077460(char *arg)
{
    char *p;

    p = func_80027608(0xE6, 0xB4, D_800BCE24) + 0xC;
    func_800277F0(p, 0xB4, *(int *)(arg + 0x00), 8);
    func_800277F0(p, 0xBA, *(int *)(arg + 0x50), 8);
    func_800276C8(p, 0xC0, *(int *)(arg + 0x04) >> 12, 0x207);
    func_800276C8(p, 0xC6, *(int *)(arg + 0x08) >> 12, 0x207);
    func_800276C8(p, 0xCC, *(int *)(arg + 0x0C) >> 12, 0x207);
    func_800276C8(p, 0xD2, *(short *)(arg + 0x14), 0x207);
    func_800276C8(p, 0xD8, *(short *)(arg + 0x16), 0x207);
    func_800276C8(p, 0xDE, *(short *)(arg + 0x18), 0x207);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_8007754C);

void func_80077768(int arg0, int arg1)
{
    int s0 = arg0;
    int s1 = arg1;

    *(short *)(s0 + 0x24) = (short)s1;
    func_800A7138(s1);
    func_8005E7EC(*(short *)(s0 + 0x28), *(short *)(s0 + 0x2A), s1);
}

int func_800777B0(void *arg0, int arg1, int arg2, int arg3, int arg4)
{
    char *p = arg0;
    int a = arg1;
    int b = arg2;
    int c = arg3;

    if (b < a)
        return 0;

    if (a < 1000)
        a = 1000;
    if (a >= 31768)
        a = 31767;

    if (b < 1000)
        b = 1000;
    if (b >= 31768)
        b = 31767;

    func_8005EAB8(a, b, arg4);

    *(short *)(p + 0x28) = a;
    *(short *)(p + 0x2A) = b;

    if (c == 0)
        c = *(short *)(p + 0x24);

    func_80077768((int)p, c);
    return 1;
}

void func_8007786C(Unk800BCE54_28 *arg0)
{
    arg0->f0 |= 0x400;
}

void func_80077880(Unk800BCE54_28 *arg0, s32 arg1, s32 arg2, s32 arg3, SVECTOR *arg4)
{
    arg0->f0 = 0;
    arg0->f24 = arg1;
    arg0->fC4 = 0;
    arg0->fC8 = 0;
    arg0->f1C = -0xA0;
    arg0->f1E = -0x78;
    arg0->f20 = 0x140;
    arg0->f22 = 0xF0;
    arg0->f28 = arg2;
    arg0->f2A = arg3;
    arg0->f2C = arg4->vx << 6;
    arg0->f2E = arg4->vy << 6;
    arg0->f30 = arg4->vz << 6;
    arg0->f4 = 0;
    arg0->f8 = 0xFFB50000;
    arg0->fC = 0;
    arg0->f14 = 0;
    arg0->f16 = 0;
    arg0->f18 = 0;
    arg0->fB4 = 0;
    arg0->fB6 = 0;
    arg0->fB8 = 0;
    arg0->fBC = -1;
    arg0->fC0 = -1;
    arg0->fEC = 0;
    arg0->fF0 = 0;
    arg0->f11C = 0;
    arg0->f11E = 0;
    arg0->f120 = 0;
    arg0->f10C = 0;
    arg0->f110 = 0;
    arg0->f114 = 0;
    arg0->f144 = 0;
    arg0->f146 = 0;
    arg0->f148 = 0;
    arg0->f134 = 0;
    arg0->f138 = 0;
    arg0->f13C = 0;
    arg0->f124 = 0;
    arg0->f128 = 0;
    arg0->f12C = 0;
    arg0->f14C = 0;
    arg0->f150 = 0;
    arg0->f154 = 0;
    arg0->f15C = 0;
    arg0->f15E = 0;
    if (D_800BCE60->f39F != 0) {
        arg0->f50 = 2;
    } else {
        arg0->f50 = 1;
    }
    func_800793C4(arg0, arg0->f50, D_800BCE5C[arg0->fC8]);
}

void func_800779C8(s32 a0, s32 n, short *out)
{
    Unk800BCE4C *p;

    if (n > 0 && ((p = D_800BCE5C[n])->f0 & 0x4000)) {
        func_800317F0(a0, &p->f8, out);
        out[2] = 0;
    } else {
        out[0] = 0;
        out[1] = 0;
        out[2] = 0;
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_80077A30);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_80077DD0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_80078234);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_8007867C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_8007895C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_80078B28);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_80078D70);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_80078FDC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_800791E8);

void func_800793C4(Unk800BCE54_28 *arg0, s32 arg1, Unk800BCE4C *arg2)
{
    s32 sel = -1;
    s32 idx = -1;

    func_8007786C(arg0);
    if (arg1 & 0x401) {
        sel = arg2->f0 & 0x3F;
    }
    if (arg1 & 0xDFF) {
        arg0->f0 &= ~0x3F;
        arg0->f0 |= (arg2->f0 & 0x3F) | 0x100;
        arg0->fC8 = arg2->f0 & 0x3F;
        arg0->f34 = &arg2->f8;
        arg0->f38 = 0;
        arg0->f3C = 0;
        arg0->f40 = 0;
        arg0->f48 = 0;
        arg0->f4A = 0;
        arg0->f4C = 0;
        idx = arg2->f0 & 0x3F;
        arg0->fC8 = idx;
        arg0->fC4 = sel;
    } else {
        arg0->fC4 = idx;
        arg0->f0 &= ~0x100;
    }
    arg0->f50 = arg1;
    arg0->fD0 = 0;
    arg0->fCC = 0;
    arg0->fD4 = 0;
    arg0->fD6 = 0;
    arg0->fD8 = 0;
    arg0->fDC = 0;
    arg0->fE0 = 0;
    arg0->fE4 = 0;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_800794D8);

int func_8007953C(void) {
    return func_800794D8(*(unsigned char *)((char *)D_800BCE60 + 0x39F));
}

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80073928", D_8002474C);

void func_80079564(s32 arg0)
{
    Tbl80079564 local;

    local = *(Tbl80079564 *)D_8002474C;
    func_800793C4(D_800BCE54->f28, local.a[arg0], *D_800BCE5C);
    func_80035740(0);
}

void func_800795C8(s32 arg0)
{
    s32 n;
    s32 a;

    if (arg0 != 0) {
        n = 0x100;
        a = 0;
    } else {
        n = 0x80;
        a = 1;
    }
    func_80035740(a);
    func_800793C4(D_800BCE54->f28, n, *D_800BCE5C);
}

void func_8007961C(s32 arg0)
{
    s32 arg1;

    arg0 &= 0x6300;
    if (arg0 != 0) {
        arg1 = 0x400;
    } else {
        if (D_800BCE60->f39F != 0) {
            arg1 = 2;
        } else {
            arg1 = 1;
        }
    }

    func_800793C4(D_800BCE54->f28, arg1, D_800BCE5C[0]);
    func_80035740(1);
}

void func_80079680(void) {
    func_800793C4(D_800BCE54->f28, 0x200, *D_800BCE5C);
    func_80035740(0);
}

void func_800796B8(T_796B8 *p, T2_796B8 *q)
{
    Unk800BCE54_28 *d = D_800BCE54->f28;
    D_796B8 *v;
    T2_796B8 *r;

    d->f10C = p->w0;
    v = (D_796B8 *)&d->f10C;
    v->w4 = p->w4;
    v->w8 = p->w8;
    v->h10 = p->h10;
    v->h12 = p->h12;
    v->h14 = p->h14;

    d->f124 = q->w0;
    r = (T2_796B8 *)&d->f124;
    r->w4 = q->w4;
    r->w8 = q->w8;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_80079730);

void func_800797FC(s32 arg0)
{
    Unk800BCE4C **tbl;
    Unk800BCE54_28 *p;
    s32 idx;

    if (~D_800BD094->f0 & 1)
        return;
    if (arg0 < 0)
        return;
    idx = arg0 & 0x3F;
    if (((u8 *)D_800BCE60)[0x39D] == 0)
        return;
    tbl = D_800BCE5C;
    if (~tbl[idx]->f0 & 0x4000)
        return;
    p = D_800BCE54->f28;
    p->fC0 = idx;
    func_800793C4(p, 0x800, tbl[0]);
    func_80035740(0);
}

Unk800BCE50 *D_800BCE50;

void func_800798A8(void)
{
    Unk800BCE54 *p = D_800BCE54;
    char *s = (char *)p->f244.f0;
    SVECTOR *arg = (SVECTOR *)((char *)D_800BCE50->fC + 4);

    func_80077880(p->f28, 0x128, *(s16 *)(s + 0xC), *(s16 *)(s + 0xE), arg);
}

void func_800798EC(void) {
    func_800793C4(D_800BCE54->f28, 0x1000, *D_800BCE5C);
    func_80035740(0);
}

void func_80079924(void) {
    func_800793C4(D_800BCE54->f28, 0x2000, *D_800BCE5C);
    func_80035740(0);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_8007995C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_800799D4);

int func_80079AE8(void *arg)
{
    int *p = *(int **)((char *)arg + 8);
    return func_80083F40(p[0], p[1], p[2]) * 8;
}

s32 func_80079B1C(s32 *a0, s16 *a1, s32 *a2) {
    s32 x;
    s32 a;
    s32 b;
    s32 r;
    s32 v0[4];
    s32 v1[4];
    s32 out[4];
    u16 *p;
    u16 *t;

    x = a0[0];
    a = (x >> 23) + 0x80;
    b = a0[2] >> 23;
    t = (u16 *)D_800BCE54->f244.f4;
    b = b + 0x80;
    if (a < 0) {
        a &= 7;
    }
    if (b < 0) {
        b &= 7;
    }
    if (a >= 256) {
        a = (a & 7) + 0xF8;
    }
    if (b >= 256) {
        b = (b & 7) + 0xF8;
    }
    if ((t[a + (b << 8)] & 0x1FF) == 0) {
        if (a1 != 0) {
            a1[0] = 0;
            a1[1] = -0x1000;
            a1[2] = 0;
        }
        return 0;
    }
    v0[0] = x;
    v0[1] = 0xFF448000;
    v0[2] = a0[2];
    v1[0] = a0[0];
    v1[1] = 0;
    v1[2] = a0[2];
    r = func_8009A5D0(v0, v1, out, 0x1F800000);
    if (r <= 0x7FFFFFFE) {
        if (a1 != 0) {
            p = D_800BD0C0;
            a1[0] = p[0];
            a1[1] = p[1];
            a1[2] = p[2];
        }
        if (a2 != 0) {
            *a2 = D_800BD0C4;
        }
        return out[1];
    }
    if (a1 != 0) {
        a1[0] = 0;
        a1[1] = -0x1000;
        a1[2] = 0;
    }
    if (a2 != 0) {
        *a2 = 0;
    }
    return 0;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_80079CB0);

void func_80079CFC(int *min, int *max, int *v)
{
    if (v[0] < min[0]) {
        v[0] = min[0];
    }
    if (v[1] < min[1]) {
        v[1] = min[1];
    }
    if (v[2] < min[2]) {
        v[2] = min[2];
    }
    if (v[0] > max[0]) {
        v[0] = max[0];
    }
    if (v[1] > max[1]) {
        v[1] = max[1];
    }
    if (v[2] > max[2]) {
        v[2] = max[2];
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_80079DAC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_80079F2C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_8007A060);

s32 func_8007A0F0(Unk8007A260_A *a0, Unk8007A260 *p, s32 n)
{
    s32 ret = 0;
    s32 a;

    switch (p->f0) {
    case 0:
        p->f1C = 0;
        p->f14 = a0->f0->f10;
        p->f16 = a0->f0->f12;
        p->f18 = a0->f0->f14;
        if (n > 0) {
            a = 0xC;
            if (n < 0xD) {
                a = n >> 1;
            }
            p->f20 = n - a;
        } else {
            a = D_800BCE60->f24 & 0xF;
            p->f20 = a + 0x32;
        }
        func_8007995C(a0, a << 5, &p->f4);
        p->f4 += a0->fC[0] << 6;
        p->f8 += a0->fC[1] << 6;
        p->fC += a0->fC[2] << 6;
        p->f0 = 1;
        break;
    case 1:
        p->f1C++;
        if (p->f1C >= p->f20) {
            if (n > 0) {
                ret = 1;
            } else {
                p->f0 = 0;
            }
        }
    }
    return ret;
}

s32 func_8007A260(Unk8007A260_A *a0, Unk8007A260 *p, s32 n)
{
    s32 ret = 0;
    s32 a;

    switch (p->f0) {
    case 0:
        p->f1C = 0;
        if (n > 0) {
            a = 0x1E;
            if (n < 0x1F) {
                a = n >> 1;
            }
            p->f20 = n - a;
        } else {
            a = D_800BCE60->f24 & 0x1F;
            a += 0x1E;
            p->f20 = a + 0x5A;
        }
        func_8007995C(a0, a << 5, &p->f4);
        p->f4 += a0->fC[0] << 5;
        p->f8 += a0->fC[1] << 5;
        p->fC += a0->fC[2] << 5;
        p->f0 = 1;
    case 1:
        func_8007A060(a0, &p->f4, &p->f4);
        p->f1C++;
        if (p->f1C >= p->f20) {
            if (n > 0) {
                ret = 1;
            } else {
                p->f0 = 0;
            }
        }
    }
    return ret;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_8007A3B4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_8007A52C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_8007A6CC);

int func_8007A8C4(Unk8007A260_A *a0, s32 *a1, s32 a2)
{
    s32 *p;
    s32 t;
    s32 x;
    s32 v;
    int ret;

    v = a1[0];
    ret = 0;
    if (v != 0) {
        if (v != 1)
            return ret;
    } else {
        a1[7] = 0;
        a1[0] = 1;
        if (a2 > 0) {
            a1[8] = a2;
        } else {
            a1[8] = 0xF0;
        }
        a1[10] = func_80079AE8(a0);
        t = *(s32 *)((char *)D_800BCE60 + 0x24);
        a1[9] = t & 0xF;
        if (t & 1) {
            if (a1[10] < 0x4000)
                a1[10] = 0x4000;
        } else {
            if (!(a1[10] > 0x30FFF))
                a1[10] = 0x31000;
        }
    }

    if (a1[9] & 1)
        x = -0x80;
    else
        x = 0x80;
    p = a1 + 1;
    func_800799D4(a0, a1[10], -x, p);
    a1[1] = a1[1] - (a0->fC[0] << 6);
    a1[2] = a1[2] - (a0->fC[1] << 6);
    a1[3] = a1[3] - (a0->fC[2] << 6);
    func_8007A060(a0, p, p);
    if (a1[9] & 8) {
        if (a1[9] & 4)
            *(s16 *)(a1 + 6) = a0->f0->f14;
        else
            *(s16 *)(a1 + 6) = -a0->f0->f14;
    }
    a1[7] = a1[7] + 1;
    if (a2 > 0) {
        if (!(a1[7] < a1[8]))
            ret = 1;
    }
    return ret;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_8007AAB4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_8007AC50);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_8007AE40);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_8007AFFC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_8007B438);

int func_8007BC88(int ch, Unk800BD0B0_Msg2 *m)
{
    u32 mask = D_800BD0B0->f0;
    Unk800BD0B0_Chan2 *c;
    Unk800BD0B0_Msg2 *e;
    s32 h;
    if (ch == -1) {
        if (mask == -1) return -1;
        ch = 0;
        while (mask & (1 << ch)) ch++;
        mask |= 1 << ch;
        c = &D_800BD0B0->f4[ch];
        c->f4 = 0;
        c->f0 = 0;
        D_800BD0B0->f0 = mask;
    } else {
        if (~mask & (1 << ch)) return -1;
        c = &D_800BD0B0->f4[ch];
    }
    if (c->f0 - c->f4 >= 0x20) return ch;
    c->f8[c->f0 & 0x1F] = 0;
    c->f88[c->f0 & 0x1F] = 0x5A;
    h = c->f0;
    c->f0 = h + 1;
    e = &c->f108[h & 0x1F];
    e->f0 = m->f0;
    e->f4 = m->f4;
    e->f8 = m->f8;
    e->f10 = m->f10;
    e->f14 = m->f14;
    e->f18 = m->f18;
    e->f20 = m->f20;
    e->f24 = m->f24;
    e->f28 = m->f28;
    e->f30 = m->f30;
    e->f34 = m->f34;
    e->f38 = m->f38;
    return ch;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_8007BE3C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_8007BF30);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_8007C00C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_8007C9E8);

int func_8007CC6C(int ch, Unk800BD0B0_Msg *m)
{
    u32 mask = D_800BD0B0->f12124;
    Unk800BD0B0_Chan *c;
    Unk800BD0B0_Msg *e;
    s32 h;
    if (ch == -1) {
        if (mask == -1) return -1;
        ch = 0;
        while (mask & (1 << ch)) ch++;
        mask |= 1 << ch;
        c = &D_800BD0B0->f12128[ch];
        c->f4 = 0;
        c->f0 = 0;
        D_800BD0B0->f12124 = mask;
    } else {
        if (~mask & (1 << ch)) return -1;
        c = &D_800BD0B0->f12128[ch];
    }
    if (c->f0 - c->f4 >= 0x20) return ch;
    {
        c->f8[c->f0 & 0x1F] = 0;
        c->f88[c->f0 & 0x1F] = 0x3F;
        h = c->f0;
        c->f0 = h + 1;
        e = &c->f108[h & 0x1F];
        e->f0 = m->f0;
        e->f4 = m->f4;
        e->f8 = m->f8;
        e->f10 = m->f10;
        e->f14 = m->f14;
        e->f18 = m->f18;
    }
    return ch;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_8007CDF8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_8007CEB0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_8007CFA4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_8007D7E0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_8007DA1C);

void func_8007DA98(void)
{
    D_800BD0B0 = func_80027410(0x1C248);
    func_8007DA1C();
}

void func_8007DAC8(void) {
    func_8007C9E8();
    func_8007BF30();
    func_8007D7E0();
    func_8007CEB0();
}

u_long *func_8007DB00(u_long *ot, u_long *prim)
{
    return func_8007CFA4(ot, func_8007C00C(ot, prim));
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_8007DB30);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_8007DBC4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_8007DC3C);

void func_8007DD58(int *a0, char *a1)
{
    unsigned int v = *a0;

    if ((v >> 7) & 3)
        return;

    a1 += (v >> 4) & 0x7E0;

    *(int *)(a1 + 0x8) = (a0[1] >> 12) << 12;
    *(int *)(a1 + 0xC) = (a0[2] >> 12) << 12;
    *(int *)(a1 + 0x10) = (a0[3] >> 12) << 12;

    *(short *)(a1 + 0x18) = (a0[1] << 20) >> 18;
    *(short *)(a1 + 0x1A) = (a0[2] << 20) >> 18;
    *(short *)(a1 + 0x1C) = (a0[3] << 20) >> 18;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_8007DDF4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_8007DE64);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_8007DF28);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_8007DFC4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_8007E1CC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_8007E2B0);

struct BF_8007E530 {
    unsigned int f0 : 4;
    unsigned int f4 : 3;
    unsigned int f7 : 7;
    unsigned int f14 : 9;
    unsigned int f23 : 9;
    unsigned char b4;
    unsigned char b5;
};

void func_8007E530(int a0, int a1, int a2, int a3)
{
    struct BF_8007E530 *p;

    p = (struct BF_8007E530 *)func_8007DF28(2);
    p->b4 = a0;
    p->b5 = a1;
    p->f0 = 2;
    p->f4 = 4;
    p->f14 = a3;
    p->f23 = a2;
}

s32 func_8007E5BC(Unk800BCE4C *arg0, Unk800BCE4C *arg1)
{
    s32 ret;
    s32 x0, y0, z0;
    s32 x1, y1, z1;

    x0 = *(s16 *)&arg0->f4;
    x1 = *(s16 *)&arg1->f4;
    ret = (arg0->f0 & 0x14000) != (arg1->f0 & 0x14000);
    if (x0 != x1) {
        ret |= 4;
    }
    if (arg1->f5 & 4) {
        x0 = (s16)arg0->f6;
        x1 = (s16)arg1->f6;
        if (x0 != x1) {
            ret |= 8;
        }
    }
    x0 = arg0->f8.vx;
    y0 = arg0->f8.vy;
    z0 = arg0->f8.vz;
    x1 = arg1->f8.vx;
    y1 = arg1->f8.vy;
    z1 = arg1->f8.vz;
    x0 >>= 12;
    y0 >>= 12;
    z0 >>= 12;
    x1 >>= 12;
    y1 >>= 12;
    z1 >>= 12;
    if (x0 != x1) {
        ret |= 0x10;
    }
    if (y0 != y1) {
        ret |= 0x10;
    }
    if (z0 != z1) {
        ret |= 0x10;
    }
    x0 = arg0->f18.vx >> 2;
    y0 = arg0->f18.vy >> 2;
    z0 = arg0->f18.vz >> 2;
    x1 = arg1->f18.vx >> 2;
    y1 = arg1->f18.vy >> 2;
    z1 = arg1->f18.vz >> 2;
    if (x0 != x1) {
        ret |= 0x10;
    }
    if (y0 != y1) {
        ret |= 0x10;
    }
    if (z0 != z1) {
        ret |= 0x10;
    }
    return ret;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_8007E6D8);

void func_8007E720(void)
{
    Unk800BD0B8_818 *s4;
    Unk800BD0B8_818 *s1;
    u32 fl;
    s32 r;
    s32 i;

    for (i = 0; i < 0x40; i++) {
        r = 0;
        s1 = (Unk800BD0B8_818 *)D_800BCE5C[i];
        s4 = (Unk800BD0B8_818 *)((char *)D_800BD0B8 + 0x818 + i * 0x20);
        if (i == (D_800BD0B8->f184C & 0x3F)) {
            r = (u32)~D_800BD0B8->f184C >> 31;
        }
        if ((s4->f0 & 0x14000) == 0x14000 || (s1->f0 & 0x14000) == 0x14000 || r) {
            r = func_8007E5BC((Unk800BCE4C *)s4, (Unk800BCE4C *)s1);
            fl = s1->f0;
            if ((~fl & 0x2000) && (~r & 1)) {
                continue;
            }
            if (r & 1) {
                func_8007DFC4(1, i, (fl & 0x14000) == 0x14000, 0);
            }
            if (r & 4) {
                func_8007DFC4(2, i, s1->f4, s1->f5);
            }
            if (r & 8) {
                func_8007DFC4(3, i, s1->f6, 0);
            }
            if (r & 0x10) {
                func_8007E1CC(0, i, s1->f8);
            }
        }
        func_8007E6D8(s1, s4);
    }
}

void func_8007E890(int arg)
{
    D_800BD0B8->f184C = arg;
    func_8007DFC4(4, arg, 0, 0);
}

void func_8007E8C4(void *a, int b, int c, int d)
{
    func_8007E2B0(0, a, b, c, d);
}

void func_8007E900(void *a0)
{
    func_8007E2B0(1, a0, 0, 0, 0);
}

void func_8007E930(int a0, void *a1, int a2)
{
    func_8007E2B0(2, (void *)a0, (int)a1, a2, 0);
}

void func_8007E968(void *a0)
{
    func_8007E2B0(3, a0, 0, 0, 0);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_8007E998);

void func_8007EB30(int x, int y, int value, int previous)
{
    func_8007E530(x, y, value, previous);
}

void func_8007EB50(int *arg) {
    int a2 = arg[0];
    unsigned char a0 = *(unsigned char *)((char *)arg + 4);
    unsigned char a1 = *(unsigned char *)((char *)arg + 5);
    func_8005E460(a0, a1, ((unsigned)a2) >> 23);
}

int func_8007EB80(void *arg) {
    unsigned int a2 = *(unsigned int *)arg;
    unsigned char a0 = ((unsigned char *)arg)[4];
    unsigned char a1 = ((unsigned char *)arg)[5];
    return func_8005E460(a0, a1, (a2 >> 14) & 0x1FF);
}

int *func_8007EBB4(int *p, int *out, int flag)
{
    unsigned w;
    int *s1;

    *out = 0;
    w = *p;
    s1 = p;

    switch ((w >> 4) & 7) {
    case 0:
        if (((w >> 7) & 7) == 0) {
            *out = 1;
        }
        break;
    case 4:
        if (flag) {
            func_8007EB50(p);
        } else {
            func_8007EB80(p);
        }
        break;
    default:
        break;
    }

    return p + (*s1 & 0xF);
}

void func_8007EC54(s32 arg)
{
    int *x;
    int i;
    int local;

    x = D_800BD0B8->f10;
    for (i = 0; i < D_800BD0B8->f0; i++) {
        local = 0;
        do {
            if ((s32)x >= (s32)D_800BD0B8->f8) {
                x = D_800BD0B8->f4;
            }
            x = func_8007EBB4(x, &local, arg);
        } while (local == 0);
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_8007ECE8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_8007ED9C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_8007EEAC);

void func_8007EFBC(int a0, int a1)
{
    struct BF *p;

    p = func_8007DF28(1);
    p->a = 1;
    p->b = 3;
    p->c = 0;
    p->d = a0;
    p->e = a1;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_8007F048);

void func_8007F0F8(void)
{
    int i;
    int s2;
    int s3;
    int *p;
    int *b;

    b = (int *)D_800BD0B8;
    i = 0;
    if (b[0] == 0) {
        s3 = 0x818;
        s2 = 0x18;
        b[3] = b[4] = b[1];
        for (; i < 0x40; i++) {
            p = (int *)D_800BCE5C[i];
            func_8002759C((int *)((char *)D_800BD0B8 + s2), p, 8);
            s2 += 0x20;
            func_8002759C((int *)((char *)D_800BD0B8 + s3), p, 8);
            s3 += 0x20;
        }
    }
    func_8007E720();
    func_8007DFC4(0, 0, 0, 0);
    b = (int *)D_800BD0B8;
    b[0] = b[0] + 1;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_8007F1D4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_8007F298);

void func_8007F448(void)
{
    s16 *p;
    s32 i;
    s32 off;
    s32 k;

    func_8002937C();
    D_800BCE60->f0 |= 0x10000000;
    if (D_800BCE60->f3A5 != 0) {
        i = func_80056964((char *)(s32)D_800BCE60->f38C);
        p = D_800B2334[i];
        if (func_8002CB58(*p) == 0) {
            k = (s16)D_800BCE60->f38C % 6;
            k += 1;
            p = (s16 *)&D_800B4334[k];
        }
        func_8002C8D8(p, 0, 0);
    } else {
        func_8002C8D8(D_800B4334, 0, 0);
    }
    func_8006C530();
    func_80079680();
    i = 0;
    off = 0x1850;
    for (; i < 0x40; i++) {
        func_8002759C((int *)((char *)D_800BD0B8 + off), (int *)D_800BCE5C[i], 8);
        off += 0x20;
    }
    func_8007F298();
    func_8007EC54(0);
    D_800BCE54->f0 &= ~0x10000000;
    func_80032F18(0x100, D_800BCE54->f8);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_8007F5B4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_8007F808);

void func_8007F8E4(void)
{
    s32 r;
    s32 t;
    char *p;

    t = D_800BCE54->f4;
    if (t == 0x80) {
        func_8007F448();
    } else if (t == 0x200) {
        func_8007F808();
    } else {
        r = func_8007F5B4();
        p = (char *)D_800BCE60;
        if (*(u8 *)(p + 0x3A5) != 0) {
            if ((*(s32 *)(p + 0x12C) & 0x10) || r == 1) {
                goto call; /* FAKE(goto): shares the 0x40 branch's call */
            }
        } else if (*(s32 *)(p + 0x12C) & 0x40) {
        call:
            func_80032F18(0x200, D_800BCE54->f8);
        } else if (r == 1) {
            func_80079680();
            func_8007F298();
            func_8007EC54(0);
        }
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80073928", func_8007F9CC);
