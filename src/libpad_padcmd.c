#include "common.h"

typedef struct {
    char pad0[0x24];
    unsigned char b24;
    char pad1[7];
    void *p2C;
    char pad2[5];
    unsigned char b35;
    unsigned char b36;
} PadCmdParaMode;

void _padSetAct(char *p, int a1, char a2)
{
    *(int *)(p + 0x28) = a1;
    *(char *)(p + 0x34) = a2;
}

void _padSetCmd(char *p, int a, int b, int c)
{
    p[0x36] = a;
    *(int *)(p + 0x2C) = b;
    p[0x35] = c;
}

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padcmd", _padSendAtLoadInfo);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padcmd", _padRecvAtLoadInfo);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padcmd", _padGetActSize);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padcmd", _padLoadActInfo);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padcmd", func_80135900);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padcmd", func_801359A8);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padcmd", _padSetActAlign);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padcmd", func_80135C84);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padcmd", func_80135CA0);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padcmd", _padSetMainMode);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padcmd", func_80135E00);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padcmd", func_80135E54);

void _padCmdParaMode(PadCmdParaMode *p, unsigned char c) {
    p->b36 = 0x43;
    p->p2C = &p->b24;
    p->b24 = c;
    p->b35 = 1;
}

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padcmd", func_80135ED4);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padcmd", func_80135EE8);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padcmd", func_80135F08);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padcmd", func_80135F28);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padcmd", func_80135F48);
