#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

/* Used by this file alone; defined in another (a common in commons.c). */
Unk800BCFD8 D_800BCFD8;
u8 D_800BCEC8;
u8 D_800BCFD4;
unsigned char D_800BCEC9;
short D_800BCECA;
short D_800BCECC;
short D_800BCECE;
extern char D_800C7170[];
extern char D_800C7180[];
int *D_800BCFE0;
int D_800BCFE4;
extern char D_800C6EA0[];
extern unsigned char D_800C6D70[];
int *D_800BCFB8;
int D_800BCFBC;
extern char D_800C67A0[];
extern char D_800C7173[];

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_800399D4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003A008);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003A07C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003A0B4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003A12C);

void func_8003A23C(int *s1)
{
    int *s0;

    func_8003AA60(s1);
    func_8003ADB4();
    s1[4] = func_8003A444();
    s1[5] = func_8003A598();
    s0 = (int *)D_800C6EA0;
    s0[8] = s1[1];
    if (func_8003A5C0() == 0)
        s0[9] = s1[2];
    else
        s0[9] = s1[3];
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003A2B8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003A444);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003A4E8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003A598);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003A5C0);

s32 func_8003A624(void)
{
    return -1;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003A62C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003A68C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003AA60);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003ABEC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003AC8C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003ADB4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003AFC0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003B2E4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003B34C);

int func_8003B758(int a0)
{
    int t;

    if (a0 >= 0x1001) {
        return 2;
    }
    a0 = 0x1000 - a0;
    a0 = a0 * a0 >> 12;
    t = a0 * 3 >> 9;
    if (t < 2) {
        t = 2;
    }
    if (t >= 0x19) {
        t = 0x18;
    }
    return t;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003B7B0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003B924);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003C250);

void func_8003C5B0(void *arg0)
{
    void *s0;

    s0 = arg0;
    func_8003C650(s0);
    func_8003D08C(s0);
    func_8003D138();
    func_8003D280();
    func_8003D458();
    func_8003D5C0(s0);
    func_8003D9C8();
    func_8003DE5C();
    func_8003C690();

    if (*(unsigned char *)((char *)D_800BCE60 + 0x95A) == 0)
    {
        if (*(int *)((char *)D_800BCE60 + 0x128) & 0x8000)
        {
            func_8003E69C();
            func_8003CB90();
        }
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003C650);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003C690);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003CB90);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003D08C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003D138);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003D280);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003D458);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003D5C0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003D9C8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003DA08);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003DCF0);

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_800399D4", D_80023DEC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003DE5C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003DFF8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003E274);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003E69C);

int func_8003EC0C(void *st, short *out, unsigned short *in)
{
    int r1, r2, s, d;

    r1 = (*(int *)st >> 23) + 0x80;
    r2 = (-((int *)st)[2] >> 23) + 0x80;
    if (r1 >= 0x100) r1 = 0xFF;
    if (r1 < 0) r1 = 0;
    if (r2 >= 0x100) r2 = 0xFF;
    if (r2 < 0) r2 = 0;
    out[0] = r1 - in[0];
    out[1] = r2 - in[1];
    s = out[0];
    if (s < 0) return -1;
    d = out[1];
    if (d < 0) return -1;
    if (s >= 0x80) return -1;
    if (d >= 0x80) return -1;
    return 0;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003ECBC);

void func_8003EF40(void)
{
    int b;

    b = *((unsigned char *)D_800BCE60 + 0x3AA);
    if (b - 5 < 2u)
        goto set1;
    if (b == 9)
        goto set1;
    if (func_8003A5C0() != 1)
        goto set0;
    b = *((unsigned char *)D_800BCE60 + 0x3AB);
    if (b - 5 < 2u)
        goto set1;
    if (b != 9)
        goto set0;
set1:
    D_800C6D70[0] = 1;
    goto done;
set0:
    D_800C6D70[0] = 0;
done:
    func_8003F2CC();
    func_80040A24();
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003EFE0);

void func_8003F018(void)
{
    int *p;

    D_800BCFB8[5] = 0;
    D_800BCFB8[4] = 0;
    D_800BCFB8[3] = 0;
    D_800BCFB8[2] = 0;
    p = &D_800BCFB8[((int *)D_800BCE60)[1]];
    D_800BCFBC = *p;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003F054);

void func_8003F284(void)
{
    int i;

    for (i = 0; i < 0x40; i++) {
        S_8003F284 *e = ((S_8003F284 **)D_800C67A0)[i];
        if (e != 0) {
            e->f0 = 0;
            e->f1 = 0;
            e->f6 = 0;
            e->f8 = 0;
            e->fA = 0;
        }
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003F2CC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003F520);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003FA80);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003FD48);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_800401AC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_80040530);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_80040740);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8004084C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_80040900);

void func_800409AC(void)
{
    D_800BCECC = 0xA0;
    D_800BCECE = 0x78;
    D_800BCEC8 = 0;
    D_800BCEC9 = 0;
    D_800BCECA = 0x40;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_800409D4);

s32 func_80040A18(void)
{
    D_800BCEC8 = 0;
    return 0xFF;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_80040A24);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_80040E70);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_80041120);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_800413FC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_800414A4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_800414D8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_80041640);

void func_80041654(void)
{
    if (D_800BCFD4 != 2)
        D_800BCFD4 = 1;
}

u8 func_80041670(void)
{
    return D_800BCFD4;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8004167C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_80041698);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_80041794);

void func_80041900(void)
{
    D_800C7170[3] = 0xFF;
    D_800C7170[4] = 0xFF;
    D_800C7170[2] = 0;
    *(short *)&D_800C7170[0] = 0;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_80041920);

void func_8004197C(int arg0)
{
    int c = D_800C7170[2];
    *(short *)D_800C7170 = 0;
    if (c != 0)
    {
        if (arg0 == 1)
            D_800C7170[2] = 3;
        else
            D_800C7170[2] = 0;
        D_800C7173[0] = 0xFF;
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_800419C0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_80041ADC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_80041F88);

void func_80042524(void)
{
    *(int *)D_800C7180 = -1;
    *(int *)(D_800C7180 + 4) = 0;
    *(char *)(D_800C7180 + 8) = 0;
    *(char *)(D_800C7180 + 0xC) = 0;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_80042544);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8004287C);

void func_800428EC(void)
{
    D_800BCFD8.f0 = 0;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_800428F8);

void func_8004291C(s32 arg0)
{
    Unk800BCFD8 *p;

    D_800BCFD8.f0 = 1;
    p = &D_800BCFD8;
    p->f1 = arg0 + 12;
    p->f2 = 0;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_80042938);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_80042B20);

void func_80042BF4(void)
{
    int *p = D_800BCFE0;
    Unk800BCE60 *q = D_800BCE60;
    int *r;
    int t;

    p[4] = 0;
    p[3] = 0;
    p[2] = 0;
    t = *(int *)((char *)q + 4);
    r = p + t;
    D_800BCFE4 = *r;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_80042C2C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_80042D98);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8004357C);

void func_80043BF0(void) {
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_80043BF8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_80043E0C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_80043E74);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_80043EFC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_80044034);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8004409C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_80044188);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_80044360);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_80044474);

void func_8004463C(unsigned short *a0)
{
    if ((short)a0[0] >= 0x1001) {
        a0[0] = 0x2000 - (short)a0[0];
        a0[1] = a0[1] + 0x2000;
        a0[2] = a0[2] + 0x2000;
    }
    if ((short)a0[0] < -0x1000) {
        a0[0] = -0x2000 - (short)a0[0];
        a0[1] = a0[1] + 0x2000;
        a0[2] = a0[2] + 0x2000;
    }
    if ((short)a0[1] >= 0x2000) {
        a0[1] = a0[1] - 0x4000;
    }
    if ((short)a0[1] < -0x2000) {
        a0[1] = a0[1] + 0x4000;
    }
    if ((short)a0[2] >= 0x2000) {
        a0[2] = a0[2] - 0x4000;
    }
    if ((short)a0[2] < -0x2000) {
        a0[2] = a0[2] + 0x4000;
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8004470C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_80044884);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_800449DC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_80044A6C);
