#include "common.h"

void _padSetAct(int *p, int a, int b) {
    *(int *)((char *)p + 0x28) = a;
    *((char *)p + 0x34) = b;
}

void _padSetCmd(char *p, char a, int b, char c)
{
    p[0x37] = a;
    *(int *)(p + 0x2C) = b;
    p[0x36] = c;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padcmd", _padSendAtLoadInfo);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padcmd", _padRecvAtLoadInfo);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padcmd", _padGetActSize);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padcmd", _padLoadActInfo);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padcmd", func_8009D5EC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padcmd", func_8009D694);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padcmd", _padSetActAlign);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padcmd", func_8009DAF4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padcmd", func_8009DB10);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padcmd", _padSetMainMode);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padcmd", func_8009DC70);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padcmd", func_8009DCC4);

void _padCmdParaMode(unsigned char *p, int mode)
{
    p[0x37] = 0x43;
    *(unsigned char **)(p + 0x2C) = p + 0x24;
    p[0x24] = mode;
    p[0x36] = 1;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padcmd", func_8009DD44);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padcmd", func_8009DD58);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padcmd", func_8009DD78);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padcmd", func_8009DD98);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padcmd", func_8009DDB8);
