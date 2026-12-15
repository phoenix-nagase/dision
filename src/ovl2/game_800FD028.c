#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"

/* Used by this file alone; defined in another. */
extern unsigned char *D_80112E1C;

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800FD028", func_800FD028);

int func_800FD408(void)
{
    int *p;
    int val;

    p = D_80112DC4;
    val = *(int *)((char *)p + 0x114);
    if (val == 0x4000) {
        func_800FCE40();
        return 0;
    }
    if (val == 0x10000) {
        func_800FCF80();
        return 1;
    }
    if (func_800FD028()) {
        p = D_80112DC4;
        *(int *)((char *)p + 0x114) = 0x10000;
    }
    return 0;
}

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800FD028", func_800FD48C);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800FD028", func_800FD634);

int func_800FD698(void)
{
    int ret;

    if (*(short *)((char *)D_80112DC4 + 0x1C6) != 0 &&
        (*(int *)((char *)D_800BCE60 + 0x96C) & 8) == 0) {
        return 0x4000000;
    }

    ret = D_80111710[*(u8 *)((char *)D_80112DC4 + 0x7D)]();

    if (ret == 0) {
        return 0;
    }
    if (ret == 1) {
        *(u8 *)((char *)D_80112DC4 + 0x7D) += 1;
        return 0;
    }
    if (ret == 2) {
        *(short *)((char *)D_80112DC4 + 0x88) = 0;
        *(short *)((char *)D_80112DC4 + 0x8A) = 0;
        *(short *)((char *)D_80112DC4 + 0x1C6) = 1;
        return 0x4000000;
    }
    return 2;
}

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800FD028", func_800FD770);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800FD028", func_800FD7D0);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800FD028", func_800FD8F4);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800FD028", func_800FD958);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800FD028", func_800FD9CC);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800FD028", func_800FDE78);

void func_800FDF38(void)
{
    *D_80112E1C = 4;
    *(unsigned char *)(*(int *)((char *)D_80112DC0 + 0x5C) + 0x2F) = 1;
}

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800FD028", func_800FDF64);

void func_800FE0D4(void)
{
    int p = (int)D_80112E1C;

    switch (*(short *)(p + 2)) {
    case 1:
        *(u8 *)p = *(u8 *)p + 1;
        break;
    case 2:
        func_800FD7D0(*(u8 *)(p + 5));
        func_800FD8F4(*(u8 *)(D_80112E1C + 4));
        func_800DEDF0(0, 0x4000003);
        *(u8 *)D_80112E1C = 0;
        break;
    }

    *(u8 *)(*(int *)((int *)D_80112DC0 + 0x17) + 0x2F) = 0;
}

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800FD028", func_800FE180);
