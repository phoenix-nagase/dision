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

void _padSetAct(char *p, int a1, int a2)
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

void func_80135C84(unsigned char *p)
{
    *(unsigned int *)(p + 0x2C) = *(unsigned int *)(p + 0x20);
    p[0x36] = 0x4D;
    p[0x35] = 6;
}

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padcmd", func_80135CA0);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padcmd", _padSetMainMode);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padcmd", func_80135E00);

extern void (*D_80194EAC)(void *);

int func_80135E54(u8 *p)
{
    if (p[0x53] != 0) {
        if (p[0x46] == 2)
            return 1;
        p[0x46] = 0xFE;
        return 0;
    }
    D_80194EAC(p);
    return 0;
}

void _padCmdParaMode(PadCmdParaMode *p, unsigned char c) {
    p->b36 = 0x43;
    p->p2C = &p->b24;
    p->b24 = c;
    p->b35 = 1;
}

void func_80135ED4(u8 *p)
{
    p[0x36] = 0x45;
    *(int *)(p + 0x2C) = 0;
    p[0x35] = 0;
}

void func_80135EE8(char *p, char v)
{
    *(unsigned char *)(p + 0x36) = 0x4C;
    *(char **)(p + 0x2C) = p + 0x24;
    *(unsigned char *)(p + 0x24) = v;
    *(unsigned char *)(p + 0x35) = 1;
}

void func_80135F08(u8 *p, u8 a1)
{
    p[0x36] = 0x46;
    *(u32 *)(p + 0x2C) = (u32)(p + 0x24);
    p[0x24] = a1;
    p[0x35] = 1;
}

void func_80135F28(char *p, char c)
{
    p[0x36] = 0x47;
    *(char **)(p + 0x2C) = p + 0x24;
    p[0x24] = c;
    p[0x35] = 1;
}

void func_80135F48(u8 *p)
{
    p[0x36] = 0x4B;
    *(u32 *)(p + 0x2C) = 0;
    p[0x35] = 0;
}
