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

void func_8009DAF4(char *p)
{
    p[0x37] = 0x4D;
    p[0x36] = 6;
    *(int *)(p + 0x2C) = *(int *)(p + 0x20);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padcmd", func_8009DB10);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padcmd", _padSetMainMode);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padcmd", func_8009DC70);

extern void (*D_800B4688)(void *);

int func_8009DCC4(unsigned char *p)
{
    if (p[0x53]) {
        if (p[0x46] == 2) return 1;
        p[0x46] = 0xFE;
    } else {
        D_800B4688(p);
    }
    return 0;
}

void _padCmdParaMode(unsigned char *p, int mode)
{
    p[0x37] = 0x43;
    *(unsigned char **)(p + 0x2C) = p + 0x24;
    p[0x24] = mode;
    p[0x36] = 1;
}

void func_8009DD44(char *p)
{
    p[0x37] = 0x45;
    *(int *)(p + 0x2C) = 0;
    p[0x36] = 0;
}

void func_8009DD58(unsigned char *p, unsigned char v)
{
    p[0x37] = 0x4C;
    *(unsigned char **)(p + 0x2C) = p + 0x24;
    p[0x24] = v;
    p[0x36] = 1;
}

void func_8009DD78(u8 *p, u8 c)
{
    p[0x37] = 0x46;
    *(u32 *)(p + 0x2C) = (u32)(p + 0x24);
    p[0x24] = c;
    p[0x36] = 1;
}

void func_8009DD98(char *p, char v)
{
    p[0x37] = 0x47;
    *(char **)(p + 0x2C) = p + 0x24;
    p[0x24] = v;
    p[0x36] = 1;
}

void func_8009DDB8(char *p)
{
    p[0x37] = 0x4B;
    *(int *)(p + 0x2C) = 0;
    p[0x36] = 0;
}
