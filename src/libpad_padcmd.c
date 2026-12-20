#include "common.h"
#include "sdk_internal.h"

extern void (*D_80194EAC)(void *);

void func_80135ED4(PadPort *);
void func_80135EE8(PadPort *, u8);
void func_80135F08(PadPort *, u8);
void func_80135F28(PadPort *, u8);
void func_80135F48(PadPort *);

void _padSetAct(PadPort *p, u8 *data, int length)
{
    p->actData = data;
    p->field34.boot.actLength = length;
}

void _padSetCmd(PadPort *p, int command, u8 *data, int length)
{
    p->field34.boot.command = command;
    p->commandData = data;
    p->field34.boot.length = length;
}

void _padSendAtLoadInfo(PadPort *p)
{
    switch (p->phase) {
    case 2:
        func_80135ED4(p);
        break;
    case 3:
        func_80135EE8(p, p->modeOffset);
        break;
    case 4:
        func_80135F28(p, p->index);
        break;
    }
}

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padcmd", _padRecvAtLoadInfo);

int _padGetActSize(PadPort *p)
{
    int modeBytes = ((p->modeCount + 1) >> 1) << 2;
    u16 actuatorBytes = ((p->actuatorCount * 5 + 3) & 0xFFC) + 4;

    return modeBytes + actuatorBytes + p->combinationBytes.boot;
}

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padcmd", _padLoadActInfo);

void sendPadActInfoQuery(PadPort *p)
{
    switch (p->phase) {
    case 2:
        func_80135EE8(p, p->index);
        break;
    case 3:
        func_80135F08(p, p->index);
        break;
    case 4:
        if (p->subIndex == 0)
            func_80135F28(p, p->index);
        else
            func_80135F48(p);
        break;
    }
}

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padcmd", func_801359A8);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padcmd", _padSetActAlign);

void func_80135C84(PadPort *p)
{
    p->commandData = p->alignment;
    p->field34.boot.command = 0x4D;
    p->field34.boot.length = 6;
}

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padcmd", func_80135CA0);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padcmd", _padSetMainMode);

void sendPadModeCommand(PadPort *p)
{
    switch (p->phase) {
    case 2:
        p->field34.boot.command = 0x44;
        p->commandData = p->mode;
        p->field34.boot.length = 2;
        break;
    case 3:
        p->field34.boot.command = 0x4D;
        p->commandData = p->mapping;
        p->field34.boot.length = 6;
        break;
    }
}

int func_80135E54(PadPort *p)
{
    if (p->sameMode) {
        if (p->phase == 2)
            return 1;
        p->phase = 0xFE;
    } else {
        D_80194EAC(p);
    }
    return 0;
}

void _padCmdParaMode(PadPort *p, u8 value)
{
    p->field34.boot.command = 0x43;
    p->commandData = &p->parameter;
    p->parameter = value;
    p->field34.boot.length = 1;
}

void func_80135ED4(PadPort *p)
{
    p->field34.boot.command = 0x45;
    p->commandData = 0;
    p->field34.boot.length = 0;
}

void func_80135EE8(PadPort *p, u8 value)
{
    p->field34.boot.command = 0x4C;
    p->commandData = &p->parameter;
    p->parameter = value;
    p->field34.boot.length = 1;
}

void func_80135F08(PadPort *p, u8 value)
{
    p->field34.boot.command = 0x46;
    p->commandData = &p->parameter;
    p->parameter = value;
    p->field34.boot.length = 1;
}

void func_80135F28(PadPort *p, u8 value)
{
    p->field34.boot.command = 0x47;
    p->commandData = &p->parameter;
    p->parameter = value;
    p->field34.boot.length = 1;
}

void func_80135F48(PadPort *p)
{
    p->field34.boot.command = 0x4B;
    p->commandData = 0;
    p->field34.boot.length = 0;
}
