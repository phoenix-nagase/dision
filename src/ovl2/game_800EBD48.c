#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"

/* Used by this file alone; defined in another. */
extern char *D_80112DFC;
extern int D_800BCE50;
extern short *D_80112DB0;
struct S_8010B400 { short pad0; short f; short pad1[2]; };
extern struct S_8010B400 D_8010B400[];
extern char *D_80112E00;

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800EBD48);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800EC11C);

INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800EBD48", D_800CCEB8);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800EC340);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800EC4EC);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800EC6B4);

void func_800EC824(void)
{
    char *base;
    char *a1;

    base = D_80112DFC;
    *(char **)(base + 0x14C) = base + (*(volatile int *)((char *)D_800BCE60 + 4) * 160 + 0xC);
    a1 = base + 0x8000;
    *(char **)(a1 + 0x4DC0) = base + (*(volatile int *)((char *)D_800BCE60 + 4) * 26112 + 0x1C0);
}

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800EC880);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800ECBEC);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800ECC70);

void func_800ECD20(void) {
    int pad;
    func_80027538(*(int *)((char *)*(int *)((char *)&D_800BCE50) + 0x60));
}

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800ECD4C);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800ECDA8);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800ECE38);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800ECEC8);

void func_800ECF88(int arg)
{
    int s0;

    s0 = func_80027410(0x9000);
    if (*(int *)arg == 0x1A7A6C55)
    {
        func_800AFD08(arg, s0);
        func_800271A0(s0);
    }
    else
    {
        func_800271A0(arg);
    }
    func_800A8194(0);
    func_80027538(s0);
}

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800ED000);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800ED0D4);

void func_800ED15C(void)
{
    D_80112DB0[1] = 0;
}

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800ED16C);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800ED190);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800ED2B4);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800ED398);

void func_800ED468(void) {
    int pad;

    func_800ECD20();
    *(int *)((char *)D_80112DB0 + 0xF38) = 0;
}

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800ED498);

void func_800ED6E8(void)
{
    St_800ED6E8 *p = (St_800ED6E8 *)D_80112DB0;
    Ent_800ED6E8 *e = p->f14;
    char *q;
    short *d;
    int off;

    p->f14 = e + 1;
    off = e->unk0 * 0xA0 + 0x52C;
    q = (char *)p + off;
    d = (short *)q;
    d[0] = 1;
    d[1] = e->unk2;
    d[2] = e->unk4;
    d[3] = e->unk6;
    d[4] = e->unk8 + (short)e->unkC / 2;
    d[5] = e->unkA + (short)e->unkE / 2 - 1;
    d[6] = 1;
    d[7] = 2;
    d[8] = e->unk8;
    d[9] = e->unkA;
    d[10] = e->unkC;
    d[11] = e->unkE;
}

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800ED7D4);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800ED880);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800ED958);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800EDA60);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800EDAD4);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800EDBCC);

int func_800EDC80(short *arr, short val, int n)
{
    int i;
    for (i = 0; i < n; i++) {
        if (arr[i] == val)
            return i;
    }
    return 0;
}

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800EDCC0);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800EDDF4);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800EDF84);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800EE0D8);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800EE570);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800EE9E4);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800EF4F4);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F00A8);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F0144);

int func_800F0174(int arg0) {
    func_800DEE08(1, 0, 0, 0);
    func_800DEE08(2, 0, 0, 0);
    func_800DEE08(3, 0, 0, 0);
    func_800DEE08(4, 0, 0, 0);
    func_800DEE08(5, 0, 0, 0);

    switch (arg0) {
    case 0:
    case 1:
    case 2:
    case 7:
    case 8:
    case 9:
    case 10:
        return 0;
    case 3:
        return 2;
    case 4:
        return 3;
    case 5:
        return 4;
    case 6:
        return 5;
    }
}

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F0244);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F072C);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F07B0);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F07F4);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F0898);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F0A7C);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F0DC4);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F0F5C);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F108C);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F11BC);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F132C);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F1384);

void func_800F13DC(void)
{
    int *p = (int *)D_80112DB0;

    if (p[4] < 0x3C) {
        p[4] = p[4] + 1;
    } else {
        *(short *)((char *)D_80112DC4 + 0x86) = 5;
    }

    func_800EE9E4(p);
}

INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800EBD48", D_800CCF60);

INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800EBD48", D_800CCF68);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F1430);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F16C4);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F1848);

INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800EBD48", D_800CCF70);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F1A7C);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F1B8C);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F1C8C);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F1D04);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F2240);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F23CC);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F2618);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F26EC);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F2820);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F2990);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F29E8);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F2A8C);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F2B6C);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F2C34);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F2D1C);

void func_800F2DC0(void) {
    int idx;
    int r;
    idx = *(short *)((char *)D_80112DC4 + 0x124);
    r = func_8002CBA4(D_8010B400[idx].f);
    if (r == 1 || r == 3) {
        func_8002B428();
        func_800DEDF0(0, 0x200000B);
        *(char *)(*(int *)((char *)D_80112DC0 + 0x5C) + 0x3D) = 2;
        *(short *)((char *)D_80112DC4 + 0x86) = 2;
    } else if (r == 2) {
        func_8002B428();
        func_800DEDF0(0, 0x200000B);
        *(char *)(*(int *)((char *)D_80112DC0 + 0x5C) + 0x3D) = 3;
        *(short *)((char *)D_80112DC4 + 0x86) = r;
    }
}

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F2EB0);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F3020);

void func_800F3064(void)
{
    int r;

    r = func_8002B528();
    if (r == 0 || r == 2) {
        (*(unsigned short *)((char *)D_80112DC4 + 0x86))++;
    } else if (r == 1) {
        *(unsigned char *)(*(int *)((char *)D_80112DC0 + 0x5C) + 0x3D) = 4;
    }
}

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F30D4);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F3218);

void func_800F33A8(int a0, int a1)
{
    char *p = D_80112E00 + 0x8000;
    *(int *)(p + 0x28E4) = (a0 & 0xFFFF) | (a1 << 16);
    *(int *)(p + 0x28E8) = (a0 & 0xFFFF) | (a1 << 16);
}

void func_800F33D0(int a0, int a1, int a2)
{
    *(int *)(*(int *)&D_80112E00 + 0x8000 + 0x28CC) = a0 | (a1 << 8) | (a2 << 16);
}

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F33F8);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F34B0);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F34C8);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F34F4);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F35B8);

INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800EBD48", D_800CCFCC);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F3C14);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F3DB4);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F3EF4);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F3F2C);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F4124);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F46E4);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F4928);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F4A78);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F4AE0);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F4B40);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F4C04);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F4DF0);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F5018);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F5388);

INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800EBD48", D_800CD14C);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F56D8);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F5834);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F59B4);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F5A24);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F5A88);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F5AC4);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800EBD48", func_800F5B04);
