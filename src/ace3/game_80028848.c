#include "common.h"
#include "ace3/functions.h"

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80028848", func_80028848);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80028848", func_8002895C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80028848", func_80028A7C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80028848", func_80028B1C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80028848", func_80028BC0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80028848", func_80028C24);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80028848", func_8002937C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80028848", func_8002939C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80028848", func_800293F0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80028848", func_80029448);

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80028848", D_80010380);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80028848", func_800294C4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80028848", func_80029588);

void func_800295CC(void)
{
    char *p;

    p = func_8002939C(0x14);
    if (p != 0) {
        p[0] = 3;
        p[2] = 0xE6;
    }
}

void func_80029604(void)
{
    char *p = (char *)func_8002939C(30);

    if (p != 0) {
        p[0] = 15;
        p[2] = 0xFA;
    }
}

void func_8002963C(void)
{
    char *p = func_8002939C(0xFA);

    if (p != 0)
    {
        p[0] = 0x3C;
        p[2] = 0xFF;
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80028848", func_80029674);

void func_800296B8(void)
{
    unsigned char *p = func_8002939C(0xB4);
    if (p) {
        p[0] = 9;
        p[2] = 0xFF;
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80028848", func_800296F0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80028848", func_80029734);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80028848", func_8002995C);

void func_8002999C(int a0)
{
    int s[8];
    int pad[2]; /* FAKE(pad): frame size, 8 bytes no code touches */

    s[0] = 0x200;
    if (a0)
        s[6] = 0;
    else
        s[6] = 1;
    SpuSetCommonAttr(s);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80028848", func_800299D8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80028848", func_80029A44);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80028848", func_80029BD8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80028848", func_80029D70);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80028848", func_80029DFC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80028848", func_80029E74);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80028848", func_80029FE4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80028848", func_8002A200);
