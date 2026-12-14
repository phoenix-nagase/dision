#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

/* Used by this file alone; defined in another (a common in commons.c). */
extern char D_800DDA38[];

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D181C);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D1A5C);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D1ADC);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D1B2C);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D1C18);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D1CF0);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D1DCC);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D202C);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D20BC);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D2154);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D21D0);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D2268);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D22E4);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D237C);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D23CC);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D248C);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D255C);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D2600);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D26F0);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D2954);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D2994);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D29FC);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D2AE8);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D2BA0);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D2C84);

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

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D34FC);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D3584);

INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", D_800CC088);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D37FC);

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

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D3A24);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D3A8C);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D3AE8);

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

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D3D60);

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

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D3EA8);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D3F88);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D3FF4);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D4060);

s32 func_800D4140(void)
{
    return D_800BCE60->f20;
}

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D4158);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D4190);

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

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D47B8);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D4808);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D4D54);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D4D6C);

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

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D4F0C);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D4FF0);

INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", D_800CC48C);

INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D181C", D_800CC4B4);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D51FC);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D5270);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D5290);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D5528);

void func_800D5548(void) {
}

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D5550);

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

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D5870);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D5880);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D58B0);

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

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D59C0);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D5A20);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D5A38);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D5A70);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D5AA8);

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

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D5BF4);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D5C2C);

char *func_800D5C74(void)
{
    return "";
}

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D5C80);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D5CA0);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D5CC0);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D5CF4);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D5D0C);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D5D24);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D5D3C);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D5D54);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D5D6C);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D5D84);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D5D9C);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D5DB4);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D5E74);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800D181C", func_800D5EC4);
