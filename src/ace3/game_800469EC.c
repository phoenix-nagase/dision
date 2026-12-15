#include "common.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

typedef struct {
    s32 f0[0x42];
    s32 f108;
    s32 f10C;
    s32 f110;
    char pad114[8];
    s32 f11C;
} Unk800BCFEC;

typedef struct {
    char pad0[0x63];
    u8 f63;
    u8 f64;
    char pad65[0x27];
    char f8C[0x10];
    s16 f9C;
    char pad9E[0x1A];
} Unk800BCEC0;

typedef struct { s32 f0; char pad4[8]; } Unk800BCEF4;
typedef struct { char pad0[2]; u8 f2; u8 f3; char pad4[0x10]; } Unk800BCF0C;
typedef struct { s16 f0; u8 f2; u8 f3; char pad4[2]; s16 f6; } Unk800BCEE0;
typedef struct { char pad0[4]; VECTOR f4; SVECTOR f14; } Unk800BCEF8_C;
typedef struct { char pad0[0xC]; Unk800BCEF8_C *fC; } Unk800BCEF8;

Unk800BCFEC *D_800BCFEC;
s32 D_800BCFE8;
Unk800BCEC0 *D_800BCEC0;
u8 D_800BCEDE;
Unk800BCEF4 *D_800BCEF4;
s32 *D_800BCF18;
Unk800BCF0C *D_800BCF0C;
u8 *D_800BCF1C;
Unk800BCEE0 *D_800BCEE0;
Unk800BCEF8 *D_800BCEF8;
extern s32 D_800C6FD0[];

void func_8004BA7C(s32 arg0);
void func_80072780(Unk80071770 *arg0);
void func_80044188(s32 arg0, void *arg1, s32 arg2, void *arg3);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_800469EC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_80046DFC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004701C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_80047470);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_800475B0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_800476F0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004781C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_80047A54);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_80047B00);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_80047D68);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004833C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004856C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_80048658);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_80048758);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_80048A40);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_80048A80);

s32 func_80048AD4(s32 arg0)
{
    Unk800BCEE0 *p = &D_800BCEE0[D_800BCF1C[arg0]];

    while (p->f0 != 0) {
        func_8005E460(p->f2, p->f3, p->f6);
        p++;
    }
    return 0;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_80048B48);

void func_80048BDC(void)
{
    D_800C7190.f4 = 1;
    D_800C7190.pad0 = 0;
    D_800C7190.f9 = 0xFF;
    D_800C7190.f6 = -1;
    D_800C7190.f8 = 0xFF;
    D_800C7190.fA = 0;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_80048C0C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004925C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_80049438);

void func_8004960C(s32 arg0)
{
    s32 sp10[2];

    D_800C6FD0[arg0] |= 0x20;
    func_80044188(arg0, D_800BCEC0[arg0].f8C, D_800BCEC0[arg0].f9C, sp10);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004966C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004986C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_80049A1C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_80049AF8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_80049C4C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_80049E28);

s32 func_80049EC4(s32 arg0)
{
    Unk800BCEC0 *p = &D_800BCEC0[arg0];

    switch (p->f64) {
    case 0:
        p->f64 = 1;
        break;
    case 1:
        return;
    case 2:
        p->f63 = 0xFF;
        break;
    default:
        p->f64 = 0;
        break;
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_80049F38);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004A018);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004A0C0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004A2D8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004A394);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004A474);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004A56C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004A678);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004A7E8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004AA3C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004AC90);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004AD98);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004AFAC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004B108);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004B308);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004B3C8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004B4D8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004B6E4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004B88C);

void func_8004BA0C(void)
{
    s32 i;

    for (i = 0; i < D_800BCEDE; i++) {
        if (D_800BCEF4[i].f0 & 1) {
            func_8004BA7C(i);
        }
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004BA7C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004BD18);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004BD68);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004BDA8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004BE34);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004BED4);

void func_8004C2C8(s32 arg0)
{
    Unk800BCF0C *p;
    s32 *t = D_800C6FD0;
    /* FAKE(expr): both addresses are summed as integers, index first; as
       pointer arithmetic the sums come out base first. */
    s32 *q = (s32 *)(arg0 * 4 + (s32)D_800BCF18);

    *q |= 1;
    p = (Unk800BCF0C *)(arg0 * 0x14 + (s32)D_800BCF0C);
    t[p->f2] |= 0x200000;
    t[p->f3] |= 0x400000;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004C338);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004C3C4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004C5B8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004C6EC);

void func_8004C824(void)
{
    D_800BCFEC->f10C = 0;
    D_800BCFEC->f108 = 0;
    D_800BCFE8 = D_800BCFEC->f0[D_800BCE60->f4];
}

s32 func_8004C858(void)
{
    return D_800BCFEC->f11C;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004C86C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004C998);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004CA28);

void func_8004CE9C(void)
{
    D_800BCFEC->f110 = 0;
    D_800BCFEC->f11C = 0xFF;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004CEB0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004D038);

s32 func_8004D124(u8 c)
{
    if ((u8)(c - 'A') < 26) {
        return c - 'A';
    }
    if ((u8)(c - '0') < 10) {
        return c - 0x13;
    }
    if (c == '.') {
        return 0x1A;
    }
    if (c == '!') {
        return 0x1B;
    }
    if (c == '?') {
        return 0x1C;
    }
    if (c == ' ') {
        return 0x50;
    }
    return -1;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004D1AC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004D4D0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004D680);

void func_8004D794(void)
{
    Unk800BCEF8_C *p = D_800BCEF8->fC;
    Unk80071770 v;

    v.f0 = p->f4;
    v.f10 = p->f14;
    func_80072780(&v);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004D800);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004D84C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004DB40);
