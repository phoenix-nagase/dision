#include "common.h"
#include "sdk_internal.h"

extern int (*D_800B46A0)(PadPort *);
void func_8009DAF4(PadPort *);
int func_8009DB10(PadPort *);
void sendPadModeCommand(PadPort *);
int func_8009DCC4(PadPort *);
extern void (*D_800B4688)(void *);

void func_8009DD44(PadPort *);
void func_8009DD58(PadPort *, u8);
void func_8009DD78(PadPort *, u8);
void func_8009DD98(PadPort *, u8);
void func_8009DDB8(PadPort *);

void _padSetAct(PadPort *p, u8 *data, int length)
{
    p->actData = data;
    p->field34.game.actLength = length;
}

void _padSetCmd(PadPort *p, int command, u8 *data, int length)
{
    p->field34.game.command = command;
    p->commandData = data;
    p->field34.game.length = length;
}

void _padSendAtLoadInfo(PadPort *p)
{
    switch (p->phase) {
    case 2:
        func_8009DD44(p);
        break;
    case 3:
        func_8009DD58(p, p->modeOffset);
        break;
    case 4:
        func_8009DD98(p, p->index);
        break;
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padcmd", _padRecvAtLoadInfo);

int _padGetActSize(PadPort *p)
{
    int modeBytes = ((p->modeCount + 1) >> 1) << 2;
    int actuatorBytes = ((p->actuatorCount * 5 + 3) & 0xFFC) + 4;

    return modeBytes + actuatorBytes + p->combinationBytes.game;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padcmd", _padLoadActInfo);

void sendPadActInfoQuery(PadPort *p)
{
    switch (p->phase) {
    case 2:
        func_8009DD58(p, p->index);
        break;
    case 3:
        func_8009DD78(p, p->index);
        break;
    case 4:
        if (p->subIndex == 0)
            func_8009DD98(p, p->index);
        else
            func_8009DDB8(p);
        break;
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padcmd", func_8009D694);

int _padSetActAlign(PadPort *p, u8 *align)
{
    if (D_800B46A0(p))
        return 0;
    p->phase = 1;
    p->send = func_8009DAF4;
    p->alignment = align;
    p->receive = func_8009DB10;
    return 1;
}

void func_8009DAF4(PadPort *p)
{
    p->commandData = p->alignment;
    p->field34.game.command = 0x4D;
    p->field34.game.length = 6;
}

int func_8009DB10(PadPort *p)
{
    int i, j, count, required;
    u8 *entry;

    i = 0;
    if (p->actuatorCount) {
        do {
            entry = p->alignment;
            count = 0;
            for (j = 5; j >= 0; j--) {
                if (*entry++ == i)
                    count++;
            }
            required = p->actuators[5 * i + 2];
            entry = p->alignment;
            if (required == 0)
                required = 1;
            for (j = 0; j < 6; j++) {
                if (*entry++ == i) {
                    if (count < required) {
                        p->mapping[j] = 0xFF;
                        count--;
                    } else {
                        p->mapping[j] = i;
                    }
                }
            }
        } while (++i < p->actuatorCount);
    }
    p->phase = 0xFE;
    return 0;
}

int _padSetMainMode(PadPort *p, int mode, int lock)
{
    u16 saved = mode; /* FAKE(var): retain the comparison copy across the busy check */

    if (D_800B46A0(p))
        return 0;
    p->phase = 1;
    p->send = sendPadModeCommand;
    p->receive = func_8009DCC4;
    p->mode[0] = mode;
    p->mode[1] = lock;
    p->sameMode = (u8)saved == p->modeOffset;
    return 1;
}

void sendPadModeCommand(PadPort *p)
{
    int phase = p->phase;
    switch (phase) {
    case 2:
        p->field34.game.command = 0x44;
        p->commandData = p->mode;
        p->field34.game.length = phase;
        break;
    case 3:
        p->field34.game.command = 0x4D;
        p->commandData = p->mapping;
        p->field34.game.length = 6;
        break;
    }
}

int func_8009DCC4(PadPort *p)
{
    if (p->sameMode) {
        if (p->phase == 2)
            return 1;
        p->phase = 0xFE;
    } else {
        D_800B4688(p);
    }
    return 0;
}

void _padCmdParaMode(PadPort *p, u8 value)
{
    p->field34.game.command = 0x43;
    p->commandData = &p->parameter;
    p->parameter = value;
    p->field34.game.length = 1;
}

void func_8009DD44(PadPort *p)
{
    p->field34.game.command = 0x45;
    p->commandData = 0;
    p->field34.game.length = 0;
}

void func_8009DD58(PadPort *p, u8 value)
{
    p->field34.game.command = 0x4C;
    p->commandData = &p->parameter;
    p->parameter = value;
    p->field34.game.length = 1;
}

void func_8009DD78(PadPort *p, u8 value)
{
    p->field34.game.command = 0x46;
    p->commandData = &p->parameter;
    p->parameter = value;
    p->field34.game.length = 1;
}

void func_8009DD98(PadPort *p, u8 value)
{
    p->field34.game.command = 0x47;
    p->commandData = &p->parameter;
    p->parameter = value;
    p->field34.game.length = 1;
}

void func_8009DDB8(PadPort *p)
{
    p->field34.game.command = 0x4B;
    p->commandData = 0;
    p->field34.game.length = 0;
}
