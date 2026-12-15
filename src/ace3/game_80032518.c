#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

/* Used by this file alone; defined in another (a common in commons.c). */
Unk800BCBE0 *D_800BCBE0;
extern Unk800BD080 *D_800BD080;
int D_800BCF5C;
int D_800BCF58;

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", D_800234F8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80032518);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80032754);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80032F18);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80032F3C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_8003307C);

void func_800330CC(void)
{
    func_8007F8E4();
    func_8006CB10();
    func_8007DAC8();
    func_800850D8();
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80033104);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_800331E0);

void func_8003329C(void) {
}

void func_800332A4(void) {
    func_80057BBC();
}

void func_800332C4(void)
{
    func_8005B124();
}

void func_800332E4(SVECTOR *arg0, MATRIX *arg1, MATRIX *arg2) {
    func_80030778((SVECTOR *)((char *)arg0 + 0x14), arg1);
    TransposeMatrix(arg1, arg2);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80033324);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_800333D8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_8003342C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_8003346C);

void func_800337BC(void)
{
    func_8004C998();
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_800337DC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80033814);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_800339E0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80033DC0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80033EF0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80034000);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80034040);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80034160);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_8003423C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80034274);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_800342AC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_800342EC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80034360);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_800343C8);

u32 *func_800346C0(u32 *a0, u32 *a1, int a2)
{
    ((u8 *)a1)[3] = 1;
    a1[1] = (a2 & 0x9FF) | 0xE1000000;
    a1[0] = (a1[0] & 0xFF000000) | (a0[0] & 0xFFFFFF);
    a0[0] = (a0[0] & 0xFF000000) | ((u32)a1 & 0xFFFFFF);
    return a1 + 2;
}

#define P ((PadX *)D_800BCE60)

void func_80034718(void) {
    Unk800BCE54 *a = D_800BCE54;
    PadX *p;
    short *s;
    a->f0 |= 0x40;
    s = (short *)((char *)a + 0x29C);
    if (P->f130 & 1) {
        *(u16 *)((char *)a + 0x29C) -= 1;
    }
    if (P->f130 & 2) {
        *(u16 *)((char *)a + 0x29C) += 1;
    }
    if (*(short *)((char *)a + 0x29C) < 0) {
        *(short *)((char *)a + 0x29C) = 4;
    }
    if (!(*(short *)((char *)a + 0x29C) < 5)) {
        *(short *)((char *)a + 0x29C) = 0;
    }
    if (*(short *)((char *)a + 0x29C) == 1) {
        PadX *q = P;
        if (q->f130 & 0xC) {
            q->f39D = q->f39D == 0;
        }
    }
    if (*s == 2) {
        PadX *r = P;
        if (r->f130 & 0xC) {
            r->f39E = r->f39E == 0;
            if (P->f39E) {
                func_80035740(0);
            } else {
                func_80035740(1);
            }
        }
    }
    if (P->f12C & 0x40) {
        *s = 0;
    }
    p = P;
    if (p->f12C & 0x10) {
        switch (*s) {
        case 0:
            p->f0 |= 0x8000000;
            break;
        case 3:
            p->f0 |= 0x8000000;
            D_800BCE54->f0 |= 0x40000000;
            break;
        case 4:
            p->f0 |= 0x8000000;
            D_800BCE54->f0 |= 0x80000000;
            break;
        }
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80034930);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80035044);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_8003514C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80035184);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_800353E8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_8003545C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80035578);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_8003563C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80035740);

void func_800357B4(void)
{
    D_800BCBE0->f8 = 0;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_800357C0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_800358F8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80035A38);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80035F18);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80035F98);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80036130);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_800361BC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_8003623C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_800362A0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_800363B0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80036440);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_800364C4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_800365FC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80036824);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_800369C8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80036A84);

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", D_800239A0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80036E84);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80037070);

void func_80037108(void)
{
    switch (((unsigned char *)D_800BCBE0)[4]) {
    case 0:
        *(int *)((char *)D_800BCE60 + 0x14) = func_80036A84(*(int *)((char *)D_800BCE60 + 8), *(int *)((char *)D_800BCE60 + 0x14));
        break;
    case 1:
        *(int *)((char *)D_800BCE60 + 0x14) = func_80036E84(*(int *)((char *)D_800BCE60 + 8), *(int *)((char *)D_800BCE60 + 0x14));
        break;
    case 2:
        *(int *)((char *)D_800BCE60 + 0x14) = func_800364C4(*(int *)((char *)D_800BCE60 + 8), *(int *)((char *)D_800BCE60 + 0x14));
        break;
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_800371C4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80037E50);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80038054);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80038078);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_8003809C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80038100);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_800382D4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80038320);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_800383AC);

void func_80038A3C(void)
{
    func_80038100();
    func_8003809C();
    func_800383AC();
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80038A6C);

void func_80038AD4(void)
{
    func_8004E3A8();
}

void func_80038AF4(char *a0)
{
    Unk800BCE4C **p;
    int v;

    p = D_800BCE5C;
    *(int *)a0 |= 0x100;
    v = (int)&(*p)->f8;
    *(int *)(a0 + 0x38) = 0;
    *(int *)(a0 + 0x3C) = 0;
    *(int *)(a0 + 0x40) = 0;
    *(short *)(a0 + 0x48) = 0;
    *(short *)(a0 + 0x4A) = 0;
    *(short *)(a0 + 0x4C) = 0;
    *(int *)(a0 + 0x34) = v;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80038B2C);

void func_80038C28(void)
{
    func_80053DA0();
    func_8004DB40();
    func_8004E620();
    func_80030464();
    *(u32 *)D_800BCE60 |= 0x10000000;
}

void func_80038C78(void) {
    int off;
    int i = 0;
    u_long *p = (u_long *)D_800BCE60;

    off = 0x18C;
    *p = *p | 0x10000000;
    func_8006C530();
    D_800BCF5C = func_80027478(i);
    D_800BCF58 = (int)func_80027410(0x98C);
    func_8002759C((int *)D_800BCF58, (int *)D_800BCE54->f28, 0x63);
    do {
        func_8002759C((int *)(D_800BCF58 + off), (int *)D_800BCE5C[i], 8);
        i++;
        off += 0x20;
    } while (i < 0x40);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80038D1C);

void func_80038E48(void)
{
    D_800BD080->f1548 = 0;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80038E58);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80038E98);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80038F00);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80039028);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_800390E4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_8003916C);
