#include "common.h"

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padportd", PadInitDirect);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padportd", func_8009DF30);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padportd", func_8009DF98);

void func_8009E08C(u8 *p)
{
    u8 v = p[0x37];
    p[0x37] = 0;
    p[0x38] = v;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padportd", func_8009E09C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padportd", func_8009E158);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padportd", func_8009E3D4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padportd", func_8009E40C);
