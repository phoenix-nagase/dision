#include "common.h"
#include "sdk_internal.h"

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padportd", PadInitDirect);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padportd", func_8009DF30);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padportd", func_8009DF98);

void func_8009E08C(PadPort *p)
{
    u8 v = p->field34.game.command;
    p->field34.game.command = 0;
    p->field38 = v;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padportd", func_8009E09C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padportd", func_8009E158);

extern PadPort directPadPorts[2];

int directPadPortCode(PadPort *p)
{
    int i;

    for (i = 0; i < 2; i++) {
        if (p == &directPadPorts[i])
            return (i + 1) * 16;
    }
    return 0xFF;
}

PadPort *lookupDirectPadPort(int port)
{
    PadPort *p = directPadPorts;

    if (port & 0xF0)
        p++;
    return p;
}
