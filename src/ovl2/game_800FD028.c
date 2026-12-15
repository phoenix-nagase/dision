#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"

/* Used by this file alone; defined in another. */
extern unsigned char *D_80112E1C;

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800FD028", func_800FD028);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800FD028", func_800FD408);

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
    *(unsigned char *)(*(volatile int *)((char *)D_80112DC0 + 0x5C) + 0x2F) = 1;
}

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800FD028", func_800FDF64);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800FD028", func_800FE0D4);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800FD028", func_800FE180);
