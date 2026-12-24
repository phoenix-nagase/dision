#include "common.h"
#include "sdk_internal.h"

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padportd", PadInitDirect);

void resetDirectPadPort(void *arg)
{
    PadPort *p = arg;
    int i;
    u8 *q;

    if (p->field49) {
        p->field49 = 0;
        p->phase = 0;
        p->modeId = 0;
        p->send = 0;
        p->receive = 0;
        p->modeCount = 0;
        p->modeOffset = 0;
        p->modeId = 0; /* The SDK clears the mode twice. */
        p->actuatorCount = 0;
        p->combinationCount = 0;
        p->modes = 0;
        p->actuators = 0;
        p->combinations = 0;
        q = p->mapping;
        for (i = 0; i < 6; i++)
            *q++ = 0xFF;
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padportd", func_8009DF98);

void latchDirectPadCommand(PadPort *p)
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
