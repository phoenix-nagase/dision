#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

/* Used by this file alone; defined in another (a common in commons.c). */
extern char D_800DDA38[];
extern Unk800DDA48_2FC *D_800DD7F0[];
extern int D_800DD6A4[];
extern char *D_800DD800[];
extern char *strcpy(char *, const char *);

typedef void (*Ovl1Handler)(void);
extern Ovl1Handler *D_800DD598[];

void func_800D181C(void)
{
    int v;
    int k;

    if (func_8002B504() == 0) {
        *(s32 *)((char *)D_800BCE60 + 0x12C) = 0;
        *(s32 *)((char *)D_800BCE60 + 0x128) = 0;
    }
    k = (s16)(D_800DD9D0->f4C - 1);
    switch (k) {
    case 0:
    case 2:
    case 6:
    case 7:
    case 8:
    case 9:
        v = *(s32 *)((char *)D_800BCE60 + 0x20);
        D_800DD9D0->f8 = func_800D9A08(0xF9, 0x169, (v - ((v / 64) * 64)) << 6, D_800DD9D0->f8);
        break;
    case 1:
    case 10:
        v = *(s32 *)((char *)D_800BCE60 + 0x20);
        D_800DD9D0->f8 = func_800D9A08(0x46, 0x19A, (v - ((v / 64) * 64)) << 6, D_800DD9D0->f8);
        break;
    case 3:
        v = *(s32 *)((char *)D_800BCE60 + 0x20);
        D_800DD9D0->f8 = func_800D9A08(0x3A, 0x172, (v - ((v / 64) * 64)) << 6, D_800DD9D0->f8);
        break;
    default:
        break;
    }
    D_800DD598[D_800DD9D0->f4C][D_800DD9D0->f4E]();
    func_800DBFE4();
    func_800DC098(1, *((u8 *)D_800DD9D0 + 0xD2));
    func_800DA9A8(0x11, D_800DD9D0->fD0);
    if (D_800DD9D0->fD1 == 1) {
        func_800DA9A8(0x10, 2);
    } else {
        func_800DA9A8(0x10, D_800DD9D0->f5A);
    }
    func_800DA9A8(3, *(s32 *)((char *)D_800BCE60 + 0x394));
    if (*(s32 *)((char *)D_800BCE60 + 0x124) & 0x10) {
        func_800DA9A8(5, 1);
    } else {
        func_800DA9A8(5, 0);
    }
    if (func_8002C580(1) == 0) {
        func_8002C8D8(&D_800DD9D0->f7C, 1, 0);
    }
}

void func_800D1A5C(void)
{
    unsigned short *p;

    func_800DA838(2, 1, 0, 0x3C);
    func_800DA838(4, 1, 0, 0x3C);
    func_800DA838(9, 1, 0, 0x3C);
    p = (unsigned short *)((char *)D_800DD9D0 + 0x4E);
    *p = *p + 1;
    func_800DA9A8(1, 7);
    func_800DA9A8(4, 5);
}

void func_800D1ADC(void)
{
    int a;
    int b;
    short *p;

    a = func_800D3D90(0);
    b = func_800D3D90(1);
    if (a != 0 && b != 0)
    {
        p = (short *)D_800DD9D0;
        p[0x26] = 1;
        p[0x27] = 0;
    }
}

void func_800D1B2C(void)
{
    s32 a;
    s32 b;

    a = func_800D3D90(0);
    b = func_800D3D90(1);
    if ((a == 2 || a == 6) && (b == 2 || b == 6)) {
        func_800DA77C(8);
        func_800DA828(0x13E);
        func_800DA838(4, 1, 0, 0x3C);
        *(u16 *)&D_800DD9D0->f4E += 1;
        func_800DA9A8(1, 2);
        func_800DA9A8(6, 2);
        func_800DA9A8(7, 2);
        func_800DA49C(3);
        D_800DD9D0->fD0 = 1;
        func_800DA9A8(4, 5);
    } else {
        D_800DD9D0->f4C = 2;
        D_800DD9D0->f4E = 0;
    }
}


void func_800D1C18(void)
{
    s32 a;
    s32 b;

    a = func_800D3D90(0);
    b = func_800D3D90(1);
    if (!((a == 2 || a == 6) && (b == 2 || b == 6))) {
        D_800DD9D0->f4C = 0;
        D_800DD9D0->f4E = 0;
        D_800DD9D0->fD0 = 0;
        func_800DA9A8(1, 7);
        func_800DA9A8(4, 5);
    } else {
        if (*(s32 *)((char *)D_800BCE60 + 0x12C) & 0x20) {
            D_800DD9D0->fC = 2;
            D_800DD9D0->fE = 0;
            func_800DA828(0x9E);
            func_8002DB4C(0x59);
            D_800DD9D0->fD0 = 0;
        }
    }
}


void func_800D1CF0(void)
{
    s32 a;
    s32 b;

    a = func_800D3D90(0);
    b = func_800D3D90(1);
    *(u16 *)&D_800DD9D0->f4E += 1;
    func_800DA77C(8);
    func_800DA828(0x13E);
    func_800DA838(4, 1, 0, 0x3C);
    func_800DA9A8(1, 3);
    func_800DA9A8(4, 2);
    func_800DA49C(4);
    D_800DD9D0->fD1 = 0;
    if (a == 5) {
        if (b != 5) {
            D_800DD9D0->f5A = 0;
        }
    } else if (b == 5) {
        D_800DD9D0->f5A = 1;
    }
}


void func_800D1DCC(void) {
    s32 a;
    s32 b;
    s32 old;
    s32 fl;

    a = func_800D3D90(0);
    b = func_800D3D90(1);
    if ((a == 2 || a == 6) && (b == 2 || b == 6)) {
        s32 one = 1;
        D_800DD9D0->f4C = one;
        D_800DD9D0->f4E = 0;
        func_800DA838(2, 1, 0, 0x14);
        func_800DA838(1, 3, -1, -1);
        D_800DD9D0->fD1 = 1;
        return;
    }
    old = D_800DD9D0->f5A;
    if (*(s32 *)((char *)D_800BCE60 + 0x130) & 3) {
        D_800DD9D0->f5A = old ^ 1;
    }
    if (a == 0 || a == 2 || a == 6) {
        D_800DD9D0->f5A = 1;
    }
    if (b == 0 || b == 2 || b == 6) {
        D_800DD9D0->f5A = 0;
    }
    if (D_800DD9D0->f5A != old) {
        func_8002DB4C(0x3D);
    }
    if (D_800DD9D0->f5A == 0) {
        func_800DA9A8(6, 0);
        func_800DA9A8(7, 1);
    }
    if (D_800DD9D0->f5A == 1) {
        func_800DA9A8(6, 1);
        func_800DA9A8(7, 0);
    }
    if (a == 0 || a == 2 || a == 6) {
        func_800DA9A8(6, 2);
    }
    if (b == 0 || b == 2 || b == 6) {
        func_800DA9A8(7, 2);
    }
    fl = *(s32 *)((char *)D_800BCE60 + 0x12C);
    if (fl & 0x10) {
        D_800DD9D0->f4C = 3;
        D_800DD9D0->f4E = 0;
        func_8002DB4C(0x59);
        func_800DA9A8(4, 5);
    } else if (fl & 0x20) {
        D_800DD9D0->fC = 2;
        D_800DD9D0->fE = 0;
        func_800DA828(0xBE);
        func_8002DB4C(0x3B);
    }
}

void func_800D202C(void)
{
    s32 r;
    Unk800DD9D0 *p;

    r = func_800D3D90(D_800DD9D0->f5A);
    func_800DA9A8(1, 7);
    if (r == 1) {
        p = D_800DD9D0;
        p->f4E = p->f4E + 1;
        func_800DA9A8(1, 4);
        func_800DA49C(6);
        D_800DD9D0->fD0 = r;
    } else {
        D_800DD9D0->f4C = 4;
    }
}

void func_800D20BC(void)
{
    int r;

    r = func_800D3D90(D_800DD9D0->f5A);
    if (r == 2 || r == 6) {
        D_800DD9D0->f4C = 0;
        D_800DD9D0->f4E = 0;
        D_800DD9D0->fD0 = 0;
    } else if (*(s32 *)((char *)D_800BCE60 + 0x12C) & 0x20) {
        D_800DD9D0->f4C = 0;
        D_800DD9D0->f4E = 0;
        func_8002DB4C(0x59);
        D_800DD9D0->fD0 = 0;
    }
}

void func_800D2154(void)
{
    if (func_800D3D90(D_800DD9D0->f5A) == 3)
    {
        D_800DD9D0->f4E = D_800DD9D0->f4E + 1;
        func_800DA9A8(1, 5);
        func_800DA49C(7);
        D_800DD9D0->fD0 = 1;
    }
    else
    {
        D_800DD9D0->f4C = 5;
    }
}

void func_800D21D0(void)
{
    s32 r;

    r = func_800D3D90(D_800DD9D0->f5A);
    if (r == 2 || r == 6) {
        D_800DD9D0->f4C = 0;
        D_800DD9D0->f4E = 0;
        D_800DD9D0->fD0 = 0;
    } else if (*(s32 *)((char *)D_800BCE60 + 0x12C) & 0x20) {
        D_800DD9D0->f4C = 0;
        D_800DD9D0->f4E = 0;
        func_8002DB4C(0x59);
        D_800DD9D0->fD0 = 0;
    }
}


void func_800D2268(void)
{
    if (func_800D3D90(D_800DD9D0->f5A) == 4) {
        D_800DD9D0->f4E = D_800DD9D0->f4E + 1;
        func_800DA9A8(1, 6);
        func_800DA49C(8);
        D_800DD9D0->fD0 = 1;
    } else {
        D_800DD9D0->f4C = 6;
    }
}

void func_800D22E4(void)
{
    s32 r;

    r = func_800D3D90(D_800DD9D0->f5A);
    if (r == 2 || r == 6) {
        D_800DD9D0->f4C = 0;
        D_800DD9D0->f4E = 0;
        D_800DD9D0->fD0 = 0;
    } else if (*(s32 *)((char *)D_800BCE60 + 0x12C) & 0x20) {
        D_800DD9D0->f4C = 2;
        D_800DD9D0->f4E = 0;
        func_8002DB4C(0x59);
        D_800DD9D0->fD0 = 0;
    }
}


void func_800D237C(void)
{
    D_800DD9D0->f4E = D_800DD9D0->f4E + 1;
    func_800DA9A8(1, 7);
    func_800D51FC();
    func_800D5290();
    func_800D5548();
}

void func_800D23CC(void)
{
    s32 r;

    r = func_800D6604(D_800DD9D0->f5A, 1);
    if (r == -1) {
        *(u16 *)&D_800DD9D0->f4E += 2;
        func_800DA9A8(1, 14);
        func_800DA49C(6);
    }
    if (r == 2) {
        *(u16 *)&D_800DD9D0->f4E += 2;
        func_800DA9A8(1, 8);
        func_800DA49C(6);
    }
    if (r == 1) {
        *(u16 *)&D_800DD9D0->f4E += 1;
    }
}


void func_800D248C(void)
{
    s32 r;

    r = func_800D6814(D_800DD9D0->f5A, 1);
    if (r == -1) {
        *(u16 *)&D_800DD9D0->f4E += 1;
        func_800DA9A8(1, 14);
        func_800DA49C(6);
        D_800DD9D0->fD0 = 1;
    }
    if (r == 2) {
        *(u16 *)&D_800DD9D0->f4E += 1;
        func_800DA9A8(1, 8);
        func_800DA49C(6);
        D_800DD9D0->fD0 = 1;
    }
    if (r == 1) {
        D_800DD9D0->f4C = 7;
        D_800DD9D0->f4E = 0;
    }
}


void func_800D255C(void) {
    int ret;

    ret = func_800D3D90(*(unsigned char *)((char *)D_800DD9D0 + 0x5A));
    *(unsigned char *)((char *)D_800DD9D0 + 0xD0) = 1;
    if (ret == 2 || ret == 6) {
        *(short *)((char *)D_800DD9D0 + 0x4C) = 0;
        *(short *)((char *)D_800DD9D0 + 0x4E) = 0;
        *(unsigned char *)((char *)D_800DD9D0 + 0xD0) = 0;
    } else {
        if (*(int *)((char *)D_800BCE60 + 0x12C) & 0x20) {
            *(short *)((char *)D_800DD9D0 + 0x4C) = 2;
            *(short *)((char *)D_800DD9D0 + 0x4E) = 0;
            func_8002DB4C(0x59);
            *(unsigned char *)((char *)D_800DD9D0 + 0xD0) = 0;
        }
    }
}

void func_800D2600(void)
{
    Unk800DD9D0 *p = D_800DD9D0;

    p->f48 = 0;
    p->fD3 = 0;
    p->f4E = p->f4E + 1;
    func_800DA828(0xBE);
    func_800DA838(1, 1, 0, 0x14);
    func_800DA838(2, 3, -1, -1);
    func_800DA838(4, 3, -1, -1);
    func_800DA838(9, 3, -1, -1);
    func_800DA838(1, 1, 0, 0x3C);
    func_800DA838(5, 1, 0, 0x3C);
    func_800DA838(0xA, 1, 0, 0x3C);
    func_800DC028(1);
    func_800DA9A8(1, 9);
    func_800DA9A8(4, 3);
    func_800DA49C(9);
}

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D26F0);

void func_800D2954(void)
{
    u16 *p = (u16 *)((char *)D_800DD9D0 + 0x4E);

    *p = *p + 1;
    func_800DA9A8(1, 12);
    func_800DA49C(12);
}

void func_800D2994(void)
{
    func_800D47B8(D_800DD9D0->f5D);
    func_800D4808(&D_800DD9D0->f5F);
    D_800BCE60->f95C.f8 &= ~1;
    *(u16 *)&D_800DD9D0->f4E += 1;
}


void func_800D29FC(void)
{
    s32 r;

    r = func_800D6AB4(D_800DD9D0->f5A, D_800DD9D0->f5D, 1);
    if (r == -1) {
        *(u16 *)&D_800DD9D0->f4E += 1;
        func_800DA9A8(1, 14);
        func_800DA49C(13);
        D_800DD9D0->fD0 = 1;
        func_800DC028(0);
    }
    if (r == 2) {
        *(u16 *)&D_800DD9D0->f4E += 1;
        func_800DA9A8(1, 8);
        func_800DA49C(6);
        D_800DD9D0->fD0 = 1;
    }
    if (r == 1) {
        D_800DD9D0->f4C = 9;
        D_800DD9D0->f4E = 0;
        func_800DA49C(10);
        func_800DC028(0);
    }
}


void func_800D2AE8(void) {
    int r;

    r = func_800D3D90(*(u8 *)((char *)D_800DD9D0 + 0x5A));
    *(u8 *)((char *)D_800DD9D0 + 0xD0) = 1;
    if (*(int *)((char *)D_800BCE60 + 0x12C) & 0x20) {
        *(short *)((char *)D_800DD9D0 + 0x4C) = 2;
        *(short *)((char *)D_800DD9D0 + 0x4E) = 0;
        func_8002DB4C(0x59);
        *(u8 *)((char *)D_800DD9D0 + 0xD0) = 0;
        func_800DC028(0);
    }
    if (r == 2 || r == 6) {
        *(short *)((char *)D_800DD9D0 + 0xC) = 2;
        *(short *)((char *)D_800DD9D0 + 0xE) = 0;
        *(u8 *)((char *)D_800DD9D0 + 0xD0) = 0;
        func_800DC028(0);
    }
}

int func_800D2BA0(void) {
    unsigned char *p = (unsigned char *)D_800BCE60 + 0x95C;

    if (!(p[0x2E2] | p[0x31E] | p[0x35A] | p[0x396])) return 0;
    if (!(p[0x2E7] | p[0x323] | p[0x35F] | p[0x39B])) return 0;
    if (!(p[0x2D2] | p[0x30E] | p[0x34A] | p[0x386])) return 0;
    if (!(p[0x2F5] | p[0x331] | p[0x36D] | p[0x3A9])) return 0;
    return (p[0x2F0] | p[0x32C] | p[0x368] | p[0x3A4]) != 0;
}

void func_800D2C84(u8 a0, u8 a1)
{
    func_800D7D08(4);
    func_800D7C88(2);
    func_800D7CE4(1, 10, 20);
    func_800D7CD4(func_800DA8BC(15));
    func_800D7C60(0x80, 0x80, 0x80);
    func_800D7C40(0x40, 0x32);
    func_800D8AA0(func_800D5970(0));
    func_800D7D08(3);
    if (a1 == 6) {
        func_800D7C40(0x8C, 0x147);
        func_800D8AA0("new file");
    } else if (a1 == 7) {
        func_800D7C40(0x8C, 0x147);
        func_800D8AA0("simulation");
    } else if (func_800D59C0(a0, a1)) {
        func_800D7C40(0x6A, 0x118);
        func_800D8AA0((char *)func_800D5BF4(a1));
        func_800D7C40(0x6A, 0x140);
        func_800D8AA0("level");
        func_800D7C40(0x96, 0x140);
        func_800D8AA0((char *)func_800D5A70(a1));
        func_800D7C40(0x6A, 0x154);
        func_800D8AA0("time");
        func_800D7C40(0x96, 0x154);
        func_800D8AA0(func_800D5AC8(a1));
        func_800D7C40(0x6A, 0x168);
        func_800D8AA0("unit");
        func_800D7C40(0x96, 0x168);
        func_800D8AA0(func_800D5C2C(a1));
        func_800D7C40(0x6A, 0x17C);
        func_800D8AA0("control");
        func_800D7C40(0x96, 0x17C);
        func_800D8AA0(func_800D5CC0(a0));
    } else {
        func_800D7C40(0x8C, 0x147);
        func_800D8AA0("no data");
    }
}


void func_800D2E74(void)
{
    s32 i;

    func_800DA828(0x21E);
    func_800DA77C(9);
    func_800DA838(1, 1, 0, 0x14);
    func_800DA838(0xF, 1, 0, 0x14);
    func_800DA9A8(1, 0xA);
    D_800DD9D0->f4E++;
    D_800DD9D0->fD3 = 1;
    for (i = 0; i < 8; i++) {
        if (D_800DD9D0->f5F == i) {
            func_800DA9A8(i + 6, 1);
        } else {
            func_800DA9A8(i + 6, 0);
        }
    }
    /* FAKE(var): the loop counter takes the call's result; with a variable of
       its own the counter and the stepped i + 6 swap registers. */
    i = func_800D2BA0();
    if (i) {
        D_800BCE60->f95C.f10 |= 0x10;
        if (D_800DD9D0->f5F != 6) {
            func_800DA9A8(0xC, 2);
        } else {
            func_800DA9A8(0xD, 2);
        }
    } else {
        D_800BCE60->f95C.f10 &= ~0x10;
        func_800DA9A8(0xD, 2);
    }
}

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D2FB8);

void func_800D34FC(void)
{
    unsigned short v;

    v = *(unsigned short *)((char *)D_800DD9D0 + 0x4E);
    v = v + 1;
    *(unsigned short *)((char *)D_800DD9D0 + 0x4E) = v;

    func_800DA828(0x43E);
    func_800DA838(0xF, 1, 0, 0x3C);
    func_800DA9A8(1, 0xB);
    func_800DA9A8(4, 6);
    func_800DBF6C(0x40, 0x32, 1, 0);
    func_800DA49C(0xB);
    func_800DA9A8(4, 6);
}

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D3584);

INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", D_800CC088);

void func_800D37FC(void)
{
    s16 t;

    t = D_800DD9D0->f4E;
    D_800DD9D0->fD4 = 0;
    D_800DD9D0->f4E = t + 1;
    func_800DBF6C(0x6F, 0x96, 0, 0);
}

void func_800D3840(void)
{
    s32 r = func_8002B504();
    s32 c;

    if (r == 0) {
        func_800DA9A8(1, 0x49);
        return;
    }
    c = D_800DD8D4[D_800BCE60->f38C];
    if (c == 3 || r == 3) {
        D_800DD9D0->fC = 6;
        D_800DD9D0->fE = 0;
        return;
    }
    if (r == 4 || r == -1) {
        if (c == 1) {
            func_800DA9A8(1, D_800DD9D0->fD4 + 0x46);
        }
        if (D_800DD8D4[D_800BCE60->f38C] == 2) {
            func_800DA9A8(1, D_800DD9D0->fD4 + 0x47);
        }
        func_8002B428();
        func_800DA49C(0x25);
        D_800DD9D0->f4E++;
        return;
    }
    if (r == 1) {
        if (c == 1) {
            D_800DD9D0->fC = 6;
            D_800DD9D0->fE = 0;
            return;
        }
        func_800DA9A8(1, D_800DD9D0->fD4 + 0x47);
        func_8002B428();
        func_800DA49C(0x25);
        D_800DD9D0->f4E++;
    }
    if (r == 2) {
        if (D_800DD8D4[D_800BCE60->f38C] == 2) {
            D_800DD9D0->fC = 6;
            D_800DD9D0->fE = 0;
            return;
        }
        func_800DA9A8(1, D_800DD9D0->fD4 + 0x46);
        func_8002B428();
        func_800DA49C(0x25);
        D_800DD9D0->f4E++;
    }
}

void func_800D3A24(void)
{
    func_800DA828(0x400036);
    func_800DA9A8(4, 4);
    D_800DD9D0->fD3 = 0;
    if (func_8002B528() == 3) {
        *(u16 *)&D_800DD9D0->f4E += 1;
    }
}


void func_800D3A8C(void) {
    if (func_8002B528() == 1) {
        func_800DA9A8(1, 0x49);
        func_800DA49C(0x26);
        {
            Unk800DD9D0 *a = D_800DD9D0;
            unsigned short t = a->f4E;
            a->fD4 = 0x1F;
            a->f4E = t - 2;
        }
    }
}

void func_800D3AE8(void) {
    char *p = (char *)D_800DD9D0;

    *(int *)(p + 0x48) = 0;
    *(short *)(p + 0xE) = 1;
    *(short *)(p + 0x4C) = 0;
    *(short *)(p + 0x4E) = 0;
    *(char *)(p + 0xD3) = 0;
    func_800DBF6C(0x6F, 0x94, 0, 0);
    func_800DA49C(3);
}

void func_800D3B3C(void)
{
    if (D_800DD9D0->fD3 == 1) {
        D_800DD9D0->f8 = func_800D9A08(0x33, 0x18D, (D_800BCE60->f20 % 64) << 6, D_800DD9D0->f8);
    } else if (D_800DD9D0->fD3 == 0) {
        D_800DD9D0->f8 = func_800D9A08(0x46, 0x19A, (D_800BCE60->f20 % 64) << 6, D_800DD9D0->f8);
    }
    D_800DD66C[D_800DD9D0->f4C][D_800DD9D0->f4E]();
    func_800DBFE4();
    func_800DC098(0, 0);
    func_800DA9A8(0x11, D_800DD9D0->fD0);
    if (D_800DD9D0->fD1 == 1) {
        func_800DA9A8(0x10, 2);
    } else {
        func_800DA9A8(0x10, D_800DD9D0->f5A);
    }
    func_800DA9A8(3, D_800BCE60->f394);
    if (D_800BCE60->f124 & 0x10) {
        func_800DA9A8(5, 1);
    } else {
        func_800DA9A8(5, 0);
    }
    if (func_8002C580(1) == 0) {
        func_8002C8D8(&D_800DD9D0->f7C, 1, 0);
    }
}

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D3CE8);

s32 func_800D3D60(void)
{
    Unk800DDA48 *p = D_800DDA48;

    *(s32 *)((char *)p + 0x28) = 0;
    if (*(u8 *)((char *)p + 0x34C) != 0) {
        return 0;
    }
    return *(u8 *)((char *)p + 0x34D) == 0;
}

s32 func_800D3D90(s32 i)
{
    if (D_800DDA48->f348[i] == 0) {
        if (D_800DDA48->f2C[i] != 2) {
            return 0;
        }
        return 6;
    }
    switch (D_800DDA48->f2C[i]) {
    case 1:
        return 1;
    case 2:
        return 2;
    case 0:
    case 3:
        switch (D_800DDA48->f30[i]) {
        case 0:
            if (D_800DDA48->f34A[i] == 1) {
                return 5;
            }
            if (D_800DDA48->f34A[i] == 0) {
                return 4;
            }
            /* fallthrough */
        case 1:
            return 1;
        case 2:
            return 2;
        case 3:
            return 3;
        }
        break;
    }
    return -1;
}

s32 func_800D3EA8(s32 arg0, s32 arg1)
{
    if (func_800AF358((void *)D_800DDA48->f4[0]) == 1) {
        ((u8 *)D_800DDA48 + arg0)[0x34C] = arg1;
        return 0;
    }
    if (func_800AF358((void *)D_800DDA48->f4[1]) == 1) {
        ((u8 *)D_800DDA48 + arg0)[0x34C] = arg1;
        return 1;
    }
    if (func_800AF358((void *)D_800DDA48->f4[2]) == 1) {
        ((u8 *)D_800DDA48 + arg0)[0x34C] = arg1;
        return 2;
    }
    if (func_800AF358((void *)D_800DDA48->f4[3]) == 1) {
        ((u8 *)D_800DDA48 + arg0)[0x34C] = arg1;
        return 3;
    }
    return -1;
}


void func_800D3F88(void) {
    void *p;

    p = D_800DDA48;
    func_800AF358(*(void **)((char *)p + 4));
    p = D_800DDA48;
    func_800AF358(*(void **)((char *)p + 8));
    p = D_800DDA48;
    func_800AF358(*(void **)((char *)p + 0xC));
    p = D_800DDA48;
    func_800AF358(*(void **)((char *)p + 0x10));
}

void func_800D3FF4(void)
{
    Unk800DDA48 *p = D_800DDA48;

    func_800AF358((void *)p->f4[4]);
    p = D_800DDA48;
    func_800AF358((void *)p->f4[5]);
    p = D_800DDA48;
    func_800AF358((void *)p->f4[6]);
    p = D_800DDA48;
    func_800AF358((void *)p->f4[7]);
}

s32 func_800D4060(s32 arg0, s32 arg1)
{
    if (func_800AF358((void *)D_800DDA48->f4[4]) == 1) {
        ((u8 *)D_800DDA48 + arg0)[0x34C] = arg1;
        return 0;
    }
    if (func_800AF358((void *)D_800DDA48->f4[5]) == 1) {
        ((u8 *)D_800DDA48 + arg0)[0x34C] = arg1;
        return 1;
    }
    if (func_800AF358((void *)D_800DDA48->f4[6]) == 1) {
        ((u8 *)D_800DDA48 + arg0)[0x34C] = arg1;
        return 2;
    }
    if (func_800AF358((void *)D_800DDA48->f4[7]) == 1) {
        ((u8 *)D_800DDA48 + arg0)[0x34C] = arg1;
        return 3;
    }
    return -1;
}


s32 func_800D4140(void)
{
    return D_800BCE60->f20;
}

void func_800D4158(void)
{
    func_800ADEA8((char *)D_800BCE60 + 0x948, D_800DDA48->f2F8 + 8);
}

void func_800D4190(void)
{
    func_800ADEA8(D_800DDA48->f2F8 + 8, (char *)D_800BCE60 + 0x948);
}

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D41C8);

void func_800D4658(void)
{
    s32 i;
    Unk800DDA48_2FC *dst = D_800DDA48->f314;
    Unk800BCE60_95C *q = &D_800BCE60->f95C;

    func_800ADFB8("pMcrd->my_data : %8x\n", dst);
    dst->f114 = q->f6D0;
    dst->f113 = D_800BCE60->f38C;
    dst->f112 = D_800BCE60->f394;
    for (i = 0; i < 0x3C; i++) {
        dst->f4[i] = q->f248[i];
        dst->f9A[i] = q->f4F0[i];
        dst->fD6[i] = q->f5E0[i];
        dst->f118 = D_800BCE60->f38E;
        dst->f119 = D_800BCE60->f3A9;
        dst->f11A = D_800BCE60->f3AA;
        dst->f11B = D_800BCE60->f3AB;
    }
    for (i = 0; i < 0x1E; i++) {
        dst->f7C[i] = (q->f3B0[i * 2] & 0xF) | ((q->f3B0[i * 2 + 1] & 0xF) << 4);
    }
    for (i = 0; i < 100; i++) {
        dst->f11C[i] = 0;
    }
}

void func_800D47B8(int arg0)
{
    *(Unk800DDA48_Slot *)D_800DDA48->f2F8 = *(Unk800DDA48_Slot *)D_800DDA48->f2EC[arg0];
}


INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D4808);

char *func_800D4D54(void)
{
    char *p;

    p = *(char **)((char *)D_800DDA48 + 0x2E8);
    p[8] = 0;
    return p;
}

void func_800D4D6C(int idx)
{
    if (idx == -1)
    {
        ((Unk800DDA48_2FC *)D_800DDA48->f2F8)->f4[9] = 0;
        func_800ADEA8(D_800DDA48->f2F8 + 8, (char *)D_800BCE60 + 0x948);
    }
    else if (idx < 3)
    {
        ((Unk800DDA48_2FC *)D_800DDA48->f2EC[idx])->f4[9] = 0;
        func_800ADEA8((char *)D_800DDA48->f2EC[idx] + 8, (char *)D_800BCE60 + 0x948);
    }
}

void func_800D4DF4(u8 arg0)
{
    s32 i;
    Unk800DDA48_2FC *src = D_800DDA48->f2FC[arg0];
    Unk800BCE60_95C *q = &D_800BCE60->f95C;

    q->f1 = arg0;
    q->f6D0 = src->f114;
    D_800BCE60->f38C = src->f113;
    D_800BCE60->f394 = src->f112;
    for (i = 0; i < 0x3C; i++) {
        q->f248[i] = src->f4[i];
        q->f3B0[i] = src->f7C[i];
        q->f4F0[i] = src->f9A[i];
        q->f5E0[i] = src->fD6[i];
        D_800BCE60->f38E = src->f118;
        D_800BCE60->f3A9 = src->f119;
        D_800BCE60->f3AA = src->f11A;
        D_800BCE60->f3AB = src->f11B;
    }
    for (i = 0; i < 0x1E; i++) {
        q->f3B0[i * 2] = src->f7C[i] & 0xF;
        q->f3B0[i * 2 + 1] = src->f7C[i] >> 4;
    }
}

void func_800D4F0C(void)
{
    s32 i;
    Unk800DDA48_2FC *p;

    D_800DDA48 = (Unk800DDA48 *)func_80027410(0x360);
    D_800DDA48->f2E8 = (s32 *)func_80027410(0x80);
    for (i = 0; i < 4; i++) {
        if (i < 3) {
            D_800DDA48->f2EC[i] = (char *)func_80027410(0x480);
        } else {
            D_800DDA48->f2F8 = (char *)func_80027410(0x480);
        }
    }
    for (i = 0; i < 7; i++) {
        p = (Unk800DDA48_2FC *)func_80027410(0x180);
        if (i < 6) {
            D_800DDA48->f2FC[i] = p;
        } else {
            D_800DDA48->f314 = p;
        }
    }
}


INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D4FF0);

INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", D_800CC48C);

INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", D_800CC4B4);

int func_800D51FC(void)
{
    s32 i;

    D_800DDA48->f2E8[1] = 0x990426;
    ((u8 *)D_800DDA48->f2E8)[8] = 0;
    ((u8 *)D_800DDA48->f2E8)[9] = 0;
    for (i = 0; i < 0x70; i++) {
        ((u8 *)D_800DDA48->f2E8 + i)[0x10] = 0;
    }
    D_800DDA48->f2E8[3] = 0;
}


int func_800D5270(void)
{
    func_800D51FC();
}

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D5290);

void func_800D5528(void)
{
    func_800D5290();
}

void func_800D5548(void) {
}

void func_800D5550(void)
{
    Unk800DDA48 *p;
    s16 i;

    D_800DDA48->f358 = 0;
    D_800DDA48->f35A = 0;
    D_800DDA48->f35C = 0;
    func_800D51FC();
    func_800D5290();
    func_800D5548();
    func_800D3CE8();
    D_800DDA48->f320 = 0;
    D_800DDA48->f4C = 0;
    D_800DDA48->f4E = 0;
    D_800DDA48->f50 = 0;
    D_800DDA48->f52 = 0;
    D_800DDA48->f336 = 0;
    D_800DDA48->f334 = 0;
    strcpy(D_800DDA48->f338, "empty account");
    strcpy(D_800DDA48->f2B4[0], "bu00:BISLPSP02020AC3ES");
    strcpy(D_800DDA48->f2B4[1], "bu10:BISLPSP02020AC3ES");
    p = D_800DDA48;
    for (i = 0; i < 2; i++) {
        p->f2C[i] = 2;
        p->f30[i] = 2;
    }
}


void func_800D56E0(void)
{
    func_800AF3B8();
    D_800DDA48->f4[0] = func_800AF328(0xF4000001, 4, 0x2000, 0);
    D_800DDA48->f4[1] = func_800AF328(0xF4000001, 0x8000, 0x2000, 0);
    D_800DDA48->f4[2] = func_800AF328(0xF4000001, 0x100, 0x2000, 0);
    D_800DDA48->f4[3] = func_800AF328(0xF4000001, 0x2000, 0x2000, 0);
    D_800DDA48->f4[4] = func_800AF328(0xF0000011, 4, 0x2000, 0);
    D_800DDA48->f4[5] = func_800AF328(0xF0000011, 0x8000, 0x2000, 0);
    D_800DDA48->f4[6] = func_800AF328(0xF0000011, 0x100, 0x2000, 0);
    func_800AF368(D_800DDA48->f4[0]);
    func_800AF368(D_800DDA48->f4[1]);
    func_800AF368(D_800DDA48->f4[2]);
    func_800AF368(D_800DDA48->f4[3]);
    func_800AF368(D_800DDA48->f4[4]);
    func_800AF368(D_800DDA48->f4[5]);
    func_800AF368(D_800DDA48->f4[6]);
    func_800AF3C8();
}

void func_800D5870(void)
{
    *(int *)((char *)D_800DDA48 + 0x28) = 0;
}

void func_800D5880(void)
{
    func_800D4F0C();
    func_800D56E0();
    func_800D5550();
}

void func_800D58B0(void) {
    Unk800DDA48 *v;

    func_800AF3B8();
    v = D_800DDA48;
    func_800AF338(*(int *)((char *)v + 0x04));
    v = D_800DDA48;
    func_800AF338(*(int *)((char *)v + 0x08));
    v = D_800DDA48;
    func_800AF338(*(int *)((char *)v + 0x0C));
    v = D_800DDA48;
    func_800AF338(*(int *)((char *)v + 0x10));
    v = D_800DDA48;
    func_800AF338(*(int *)((char *)v + 0x14));
    v = D_800DDA48;
    func_800AF338(*(int *)((char *)v + 0x18));
    v = D_800DDA48;
    func_800AF338(*(int *)((char *)v + 0x1C));
    func_800AF3C8();
}

void func_800D5968(void) {
}

char *func_800D5970(s32 arg0)
{
    if (arg0 == 0) {
        return D_800DDA48->f2F8 + 8;
    }
    if (arg0 >= 4) {
        return "";
    }
    return D_800DDA48->f2EC[arg0 - 1] + 8;
}

/* The strings of a table in the data (0x800DD7F0: easy, normal, hard, very
   hard), last first: the table is defined here. */
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", D_800CC508);

INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", D_800CC514);

INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", D_800CC51C);

INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", D_800CC524);

int func_800D59C0(int idx, int shift)
{
    int off;
    off = idx * 4;
    if (idx == -1)
    {
        return ((*(short *)(*(int *)((char *)D_800DDA48 + 0x2F8) + 0x16) >> shift) & 1);
    }
    return ((*(short *)(*(int *)((char *)D_800DDA48 + off + 0x2EC) + 0x16) >> shift) & 1);
}

int func_800D5A20(void)
{
    return D_800DDA48->f4E;
}


int func_800D5A38(int a0)
{
    Unk800DDA48_2FC *p;

    if ((unsigned)a0 >= 3)
        return -1;
    p = *(Unk800DDA48_2FC **)((char *)D_800DDA48 + 0x2E8);
    return (((u8 *)p)[8] >> a0) & 1;
}

Unk800DDA48_2FC *func_800D5A70(unsigned char idx)
{
    return D_800DD7F0[D_800DDA48->f2FC[idx]->f112];
}

int func_800D5AA8(void)
{
    return D_800DDA48->f314->f112;
}

/* PERFRAME(timer): f114 is a count of steps, 30 to the second, written as
   hours, minutes and seconds and held below 1000 hours. */
char *func_800D5AC8(u8 arg0)
{
    s32 t = D_800DDA48->f2FC[arg0]->f114;
    s32 i;

    if (t > 30 * 60 * 60 * 1000 - 1) {
        t = 30 * 60 * 60 * 1000 - 1;
    }
    if (t < 0) {
        t = 0;
    }
    func_800AE8F8(D_800DDA38, "%3d:%2d:%2d", t / (30 * 60 * 60), t / (30 * 60) % 60, t / 30 % 60);
    for (i = 0; i < 12; i++) {
        if (D_800DDA38[i] == ' ') {
            D_800DDA38[i] = '0';
        }
    }
    return D_800DDA38;
}

int func_800D5BF4(unsigned char arg)
{
    return D_800DD6A4[D_800DDA48->f2FC[arg]->f113];
}

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D5C2C);

char *func_800D5C74(void)
{
    return "";
}

int func_800D5C80(void)
{
    return *(unsigned char *)(*(int *)((char *)D_800DDA48 + 0x2E8) + 8);
}

int func_800D5CA0(void) {
    int p;
    p = *(int *)&D_800DDA48;
    p = *(int *)((char *)p + 0x2F8);
    return *(short *)((char *)p + 0x16);
}

char *func_800D5CC0(int arg0)
{
    return D_800DD800[(u8)D_800DDA48->f2EC[arg0][0x464]];
}


int func_800D5CF4(void)
{
    return (int)D_800DDA48->f2F8 + 0x45C;
}

int func_800D5D0C(void)
{
    return ((int *)D_800DDA48)[0x2F8 / 4] + 0x45D;
}

int func_800D5D24(void)
{
    return (int)D_800DDA48->f2F8 + 0x45E;
}


char *func_800D5D3C(void)
{
    return D_800DDA48->f2F8 + 0x460;
}

void func_800D5D54(char arg0)
{
    int p = *(int *)&D_800DDA48;
    *(char *)(*(int *)(p + 0x314) + 0x112) = arg0;
}

void func_800D5D6C(char arg0)
{
    D_800DDA48->f2F8[0x45C] = arg0;
}


void func_800D5D84(char value)
{
    D_800DDA48->f2F8[0x45D] = value;
}

void func_800D5D9C(int arg)
{
    *(char *)((*(int *)((char *)D_800DDA48 + 0x2F8)) + 0x45E) = (char)arg;
}

s32 func_800D5DB4(void)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        if (((((u8 *)D_800DDA48->f2E8)[8] >> i) & 1) != 0
            && func_800ADE38(D_800DDA48->f2EC[i] + 8, (char *)D_800BCE60 + 0x948) == 0
            && *(s32 *)(D_800DDA48->f2EC[i] + 4) == *(s32 *)((char *)D_800BCE60 + 0x968)) {
            return i;
        }
    }
    return -1;
}


int func_800D5E74(int a0) {
    int s;
    if (func_800D3D60() == 0) return 0;
    s = func_800AD808(a0 << 4);
    func_800D3CE8();
    if (s == 1) return 1;
    return -1;
}

s32 func_800D5EC4(s32 arg0)
{
    s32 fd;

    if (func_800D3D60() == 0) {
        return 0;
    }
    fd = func_800AF3D8(D_800DDA48->f2B4[arg0], 0x20200);
    D_800DDA48->f3C = fd;
    if (fd == -1) {
        func_800AF418(-1);
        func_800D3CE8();
        return -1;
    }
    func_800AF418(fd);
    func_800D3CE8();
    return 1;
}

