#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_800257E8", D_80010000);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800257E8", func_800257E8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800257E8", func_80025B00);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800257E8", func_80025BC8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800257E8", func_80025DDC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800257E8", func_80025E38);

void func_80025EA0(void)
{
    int a;
    int b;

    b = func_80027478(func_8002C5E0(0));
    func_8002C7AC(0, b, 0);
    func_8002C580(0);
    a = func_80027338(b);
    func_8002D96C(*(int *)(a + 0x10));
    func_8002722C(func_80027338(*(int *)a), **(int **)a);
    func_800271A0(*(int *)(a + 0x4));
    func_800271A0(*(int *)(a + 0x8));
    func_8002722C(func_80027338(*(int *)(a + 0xC)), **(int **)(a + 0xC));
    DrawSync(0);
    func_800275C8();
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800257E8", func_80025F68);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800257E8", func_80025FE8);

s32 func_80026044(void)
{
    return 0x60000004;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800257E8", func_80026050);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800257E8", func_800260C0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800257E8", main);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800257E8", func_80026350);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800257E8", func_8002654C);

int func_800265F0(short *a0, short *a1)
{
    while (*a0 == *a1)
    {
        if (*(unsigned short *)a0 == 0)
            return 0;
        a0++;
        a1++;
    }
    return *a0 - *a1;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800257E8", func_80026628);
