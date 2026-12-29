#include "common.h"
#include "sdk_internal.h"

extern u8 *padCombinationCursor;
extern int (*padBusyHook)(PadPort *);
void sendPadActAlignCommand(PadPort *);
int applyPadActAlignment(PadPort *);
void sendPadModeCommand(PadPort *);
int advancePadModeSequence(PadPort *);
extern void (*padPortResetHook)(void *);

void preparePadCapabilityQuery(PadPort *);
void preparePadModeQuery(PadPort *, u8);
void preparePadActuatorQuery(PadPort *, u8);
void preparePadCombinationQuery(PadPort *, u8);
void preparePadCombinationContinuation(PadPort *);

void _padSetAct(PadPort *p, u8 *data, int length)
{
    p->actData = data;
    p->commandState.game.actLength = length;
}

void _padSetCmd(PadPort *p, int command, u8 *data, int length)
{
    p->commandState.game.command = command;
    p->commandData = data;
    p->commandState.game.length = length;
}

void _padSendAtLoadInfo(PadPort *p)
{
    switch (p->phase) {
    case 2:
        preparePadCapabilityQuery(p);
        break;
    case 3:
        preparePadModeQuery(p, p->modeOffset);
        break;
    case 4:
        preparePadCombinationQuery(p, p->index);
        break;
    }
}

int _padGetActSize(PadPort *);
int _padLoadActInfo(PadPort *, u8 *);

int _padRecvAtLoadInfo(PadPort *p)
{
    u8 *buf;
    int mode;
    int bytes;

    switch (p->phase) {
    case 2:
        if (p->status[7])
            return 0;
        if (p->modeCount == p->status[3] && p->modeOffset == p->status[4] &&
            p->actuatorCount == p->status[5] && p->combinationCount == p->status[6])
            p->combinationBytes.game.previous = 0;
        else
            p->combinationBytes.game.previous = 0xFFFF;
        p->modeCount = p->status[3];
        p->modeOffset = p->status[4];
        p->modeId = 0;
        p->actuatorCount = p->status[5];
        p->combinationCount = p->status[6];
        p->combinationBytes.game.bytes = 0;
        if (p->combinationBytes.game.previous)
            return 0;
        p->fieldEB = 0;
        break;
    case 3:
        buf = p->status;
        if (buf[2] || buf[3])
            return 0;
        mode = buf[5] + (buf[4] << 8);
        p->modeId = mode;
        if (p->combinationBytes.game.previous != (u16)mode) {
            p->combinationBytes.game.previous = mode;
            return 0;
        }
        p->combinationBytes.game.previous = 0xFFFF;
        p->fieldEB = 0;
        p->index = 0;
        break;
    case 4:
        buf = p->status;
        if (buf[2] || buf[3])
            return 0;
        bytes = p->combinationBytes.game.bytes;
        bytes += 8;
        bytes += ((buf[4] + 3) & 0x1FC);
        p->combinationBytes.game.bytes = bytes;
        p->index++;
        if (p->index < p->combinationCount)
            return 0;
        if (_padGetActSize(p) > 0x80) {
            padPortResetHook(p);
            p->phase = 0xFE;
            p->state = 2;
        } else if (p->combinationBytes.game.previous != p->combinationBytes.game.bytes) {
            p->combinationBytes.game.previous = p->combinationBytes.game.bytes;
            p->index = 0;
            p->combinationBytes.game.bytes = 0;
            return 0;
        } else {
            p->combinationBytes.game.previous = 0;
            p->fieldEB = 0;
            p->phase = 0xFF;
            _padLoadActInfo(p, p->actInfo);
            p->phase = 2;
        }
        return 0;
    }
    return 1;
}

int _padGetActSize(PadPort *p)
{
    int modeBytes = ((p->modeCount + 1) >> 1) << 2;
    int actuatorBytes = ((p->actuatorCount * 5 + 3) & 0xFFC) + 4;

    return modeBytes + actuatorBytes + p->combinationBytes.game.bytes;
}

void sendPadActInfoQuery(PadPort *);
int receivePadActInfo(PadPort *);

/* Mode halfwords, five-byte actuator records, then combinations.
 * Each region begins on a word boundary. */
int _padLoadActInfo(PadPort *p, u8 *buf)
{
    int ok;
    int command;
    int aligned;
    u8 *actuators;

    if (!buf || p->actuators || padBusyHook(p))
        return 0;
    ok = 1;
    command = 4;
    /* FAKE(asm): put success in the delay slot before aligning the buffer. */
    __asm__ volatile("" : "=r"(ok) : "0"(ok), "r"(command));
    aligned = ((int)buf + 3) >> 2;
    aligned = (unsigned)aligned << 2;
    p->state = command;
    p->phase = 1;
    p->send = sendPadActInfoQuery;
    p->receive = receivePadActInfo;
    p->modes = (u16 *)aligned;
    p->index = 0;
    actuators = (u8 *)aligned + (((p->modeCount + 1) >> 1) << 2);
    p->actuators = actuators;
    actuators += (p->actuatorCount * 5 + 3) & 0xFFC;
    p->combinations = (PadCombination *)actuators;
    return ok;
}

void sendPadActInfoQuery(PadPort *p)
{
    switch (p->phase) {
    case 2:
        preparePadModeQuery(p, p->index);
        break;
    case 3:
        preparePadActuatorQuery(p, p->index);
        break;
    case 4:
        if (p->subIndex == 0)
            preparePadCombinationQuery(p, p->index);
        else
            preparePadCombinationContinuation(p);
        break;
    }
}

int receivePadActInfo(PadPort *arg)
{
    PadPort *p = arg;
    u8 *data, *dataOut;
    PadCombination *c;
    int n;
    u8 *reply;
    u8 value, *out;
    int flags;
    u8 *act;

    switch (p->phase) {
    case 2:
        if (p->status[2] || p->status[3])
            return 0;
        p->modes[p->index] = (p->status[4] << 8) + p->status[5];
        if (p->combinationBytes.game.previous != p->modes[p->index]) {
            p->combinationBytes.game.previous = p->modes[p->index];
            return 0;
        }
        p->combinationBytes.game.previous = 0;
        p->fieldEB = 0;
        if (++p->index < p->modeCount)
            return 0;
        p->index = 0;
        break;
    case 3:
        reply = p->status;
        if (reply[2] || reply[3])
            return 0;
        act = p->actuators + p->index * 5;
        /* FAKE(expr): read byte five twice and shift the second value as an int. */
        if (act[0] == reply[4] && act[1] == (((volatile u8 *)reply)[5] & 0x7F) &&
            act[2] == reply[6] && act[3] == reply[7] &&
            act[4] == ((flags = reply[5]) >> 7))
            p->combinationBytes.game.previous = 0;
        else
            p->combinationBytes.game.previous = 0xFFFF;
        act[0] = p->status[4];
        act[1] = p->status[5] & 0x7F;
        act[2] = p->status[6];
        act[3] = p->status[7];
        flags = p->status[5];
        act[4] = flags >> 7;
        if (p->combinationBytes.game.previous)
            return 0;
        p->fieldEB = 0;
        if (++p->index < p->actuatorCount)
            return 0;
        p->index = 0;
        p->subIndex = 0;
        break;
    case 4:
        reply = p->status;
        if (reply[2]) {
            p->subIndex = 0;
            return 0;
        }
        c = &p->combinations[p->index];
        if (!p->subIndex) {
            c->count = p->subIndex = reply[4];
            data = p->status + 5;
            n = 3;
            if (p->index == 0)
                dataOut = (u8 *)(p->combinations + p->combinationCount);
            else
                dataOut = c[-1].indices + ((c[-1].count + 3) & 0x1FC);
            c->indices = dataOut;
            padCombinationCursor = dataOut;
        } else {
            n = 5;
            data = reply + 3;
        }

        /* Compare each combination with the last reply before replacing it. */
        while (n-- && p->subIndex) {
            u8 **cursor;
            if (padCombinationCursor >= p->actInfo + sizeof(p->actInfo)) {
                p->index = 0;
                p->subIndex = 0;
                return 0;
            }
            if (*padCombinationCursor != *data)
                p->combinationBytes.game.previous = 0xFFFF;
            cursor = &padCombinationCursor;
            value = *data++;
            out = *cursor;
            *out++ = value;
            *cursor = out;
            p->subIndex--;
        }
        if (p->subIndex)
            return 0;
        if (p->combinationBytes.game.previous) {
            p->combinationBytes.game.previous = 0;
            p->subIndex = 0;
            return 0;
        }
        if (++p->index >= p->combinationCount) {
            p->state = 6;
            p->phase = 0xFE;
            p->fieldEB = 0;
            return 0;
        }
        p->subIndex = 0;
        p->fieldEB = 0;
        return 0;
    }
    return 1;
}

int _padSetActAlign(PadPort *p, u8 *align)
{
    if (padBusyHook(p))
        return 0;
    p->phase = 1;
    p->send = sendPadActAlignCommand;
    p->alignment = align;
    p->receive = applyPadActAlignment;
    return 1;
}

void sendPadActAlignCommand(PadPort *p)
{
    p->commandData = p->alignment;
    p->commandState.game.command = 0x4D;
    p->commandState.game.length = 6;
}

int applyPadActAlignment(PadPort *p)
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

    if (padBusyHook(p))
        return 0;
    p->phase = 1;
    p->send = sendPadModeCommand;
    p->receive = advancePadModeSequence;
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
        p->commandState.game.command = 0x44;
        p->commandData = p->mode;
        p->commandState.game.length = phase;
        break;
    case 3:
        p->commandState.game.command = 0x4D;
        p->commandData = p->mapping;
        p->commandState.game.length = 6;
        break;
    }
}

int advancePadModeSequence(PadPort *p)
{
    if (p->sameMode) {
        if (p->phase == 2)
            return 1;
        p->phase = 0xFE;
    } else {
        padPortResetHook(p);
    }
    return 0;
}

void _padCmdParaMode(PadPort *p, u8 value)
{
    p->commandState.game.command = 0x43;
    p->commandData = &p->parameter;
    p->parameter = value;
    p->commandState.game.length = 1;
}

void preparePadCapabilityQuery(PadPort *p)
{
    p->commandState.game.command = 0x45;
    p->commandData = 0;
    p->commandState.game.length = 0;
}

void preparePadModeQuery(PadPort *p, u8 value)
{
    p->commandState.game.command = 0x4C;
    p->commandData = &p->parameter;
    p->parameter = value;
    p->commandState.game.length = 1;
}

void preparePadActuatorQuery(PadPort *p, u8 value)
{
    p->commandState.game.command = 0x46;
    p->commandData = &p->parameter;
    p->parameter = value;
    p->commandState.game.length = 1;
}

void preparePadCombinationQuery(PadPort *p, u8 value)
{
    p->commandState.game.command = 0x47;
    p->commandData = &p->parameter;
    p->parameter = value;
    p->commandState.game.length = 1;
}

void preparePadCombinationContinuation(PadPort *p)
{
    p->commandState.game.command = 0x4B;
    p->commandData = 0;
    p->commandState.game.length = 0;
}
