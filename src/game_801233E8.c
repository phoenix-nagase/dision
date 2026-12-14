#include "common.h"

u16 D_80194F48;

INCLUDE_RODATA("asm/jpn1/main/nonmatchings/game_801233E8", D_80120000);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/game_801233E8", main);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/game_801233E8", func_80123BEC);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/game_801233E8", func_80123E14);

u16 func_80124030(void)
{
    u16 v = D_80194F48;
    u16 bit = v & 1;

    D_80194F48 = ((s16)v >> 1) | (bit << 14);
    D_80194F48 ^= bit << 3;
    return D_80194F48;
}

INCLUDE_ASM("asm/jpn1/main/nonmatchings/game_801233E8", func_80124060);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/game_801233E8", func_801240E8);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/game_801233E8", func_80124120);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/game_801233E8", func_80124188);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/game_801233E8", func_80124220);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/game_801233E8", func_80124348);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/game_801233E8", func_80124464);

INCLUDE_RODATA("asm/jpn1/main/nonmatchings/game_801233E8", D_80120018);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/game_801233E8", func_801249A4);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/game_801233E8", func_80124CEC);

INCLUDE_RODATA("asm/jpn1/main/nonmatchings/game_801233E8", D_80122258);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/game_801233E8", func_80124E98);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/game_801233E8", func_80124F40);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/game_801233E8", func_80124F74);

INCLUDE_RODATA("asm/jpn1/main/nonmatchings/game_801233E8", D_80122468);

INCLUDE_RODATA("asm/jpn1/main/nonmatchings/game_801233E8", D_80122488);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/game_801233E8", func_801250EC);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/game_801233E8", func_80125258);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/game_801233E8", func_801252B4);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/game_801233E8", func_8012539C);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/game_801233E8", func_801253D8);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/game_801233E8", func_80125478);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/game_801233E8", func_80125578);
