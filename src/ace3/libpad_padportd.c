#include "common.h"
#include "sdk_internal.h"

extern int padCommunicationActive, padMultitapEnabled;
extern void (*padSerialResultHook)(int);
extern void (*padPortResetHook)(void *);
extern int (*padTransmitByteHook)(PadPort *, int);
extern void (*padPrepareDataHook)(PadPort *);
extern int (*padPortCodeHook)(PadPort *);
extern PadPort *(*padPortLookupHook)(int);
extern void (*padFinishReplyHook)(PadPort *);
extern PadPort *padPorts;
extern PadPort directPadPorts[2];
extern u8 padAuxBuffers[2][35], padStatusBuffers[2][35];

void func_8009DF98(int);
void resetDirectPadPort(void *);
int func_8009E09C(PadPort *, int);
void buildDirectPadActuatorMask(PadPort *);
int directPadPortCode(PadPort *);
PadPort *lookupDirectPadPort(int);
void latchDirectPadCommand(PadPort *);
void _padInitDirSeq(void);
char *bzero(char *, int);
void _padSetVsyncParam(void);

int PadInitDirect(u8 *firstBuffer, u8 *secondBuffer)
{
    PadPort *p;
    /* FAKE(asm): retain both caller buffers in s1 and s2 across setup. */
    register u8 *first __asm__("$17") = firstBuffer;
    register u8 *second __asm__("$18") = secondBuffer;
    u8 *q;
    int i, j;

    padCommunicationActive = 0;
    padMultitapEnabled = 0;
    _padInitDirSeq();
    p = directPadPorts;
    padSerialResultHook = func_8009DF98;
    padPortResetHook = resetDirectPadPort;
    padTransmitByteHook = func_8009E09C;
    padPrepareDataHook = buildDirectPadActuatorMask;
    padPortCodeHook = directPadPortCode;
    padPortLookupHook = lookupDirectPadPort;
    padPorts = p;
    padFinishReplyHook = latchDirectPadCommand;
    bzero((char *)p, sizeof(directPadPorts));
    p[0].directBuffer = first;
    p[1].directBuffer = second;
    for (i = 0; i < 2; i++, p++) {
        p->slots = 0;
        p->field10 = p;
        p->directBuffer[0] = 0xFF;
        p->directBuffer[1] = 0;
        p->status = padStatusBuffers[i];
        p->txBuffer = padAuxBuffers[i];
        q = p->mapping;
        for (j = 0; j < 6; j++)
            *q++ = 0xFF;
    }
    _padSetVsyncParam();
    padCommunicationActive = 1;
    return 1;
}

void resetDirectPadPort(void *arg)
{
    PadPort *p = arg;
    int i;
    u8 *q;

    if (p->state) {
        p->state = 0;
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

extern int padCurrentPort, padSerialStep, padLastPort, padPendingSlots[2];
extern volatile PadSerial *padDirectSerialRegs;
void _dirFailAuto(PadPort *);
int _padInitSioMode(PadPort *);

void func_8009DF98(int arg)
{
    /* FAKE(asm): carry the serial result around the loop in a1. */
    register int mode __asm__("$5") = arg;
    PadPort *ports = directPadPorts;
    /* FAKE(asm): keep the skip code live across the port callbacks. */
    register int skip __asm__("$19") = -9;
    int i, result;
    /* FAKE(asm): clear the pending count from the hardware zero. */
    register int zero __asm__("$0");
    PadPort *p;

    /* FAKE(asm): read the architectural constant. */
    __asm__ ("" : "=r"(zero));
    do {
        i = padCurrentPort;
        p = (PadPort *)(i * sizeof(PadPort) + (unsigned long)ports);
        if (mode != skip) {
            if (mode == 0)
                padPendingSlots[i] = zero;
            else {
                _dirFailAuto(p);
                latchDirectPadCommand(p);
            }
        }
        padSerialStep = 0;
        padDirectSerialRegs->control = 0;
        /* FAKE(asm): complete the serial reset before advancing. */
        __asm__ ("" : : "m"(padDirectSerialRegs->control));
        i = padCurrentPort + 1;
        padCurrentPort = i;
        /* A failed initialization processes the next port as a failure. */
        if (i <= padLastPort) {
            result = _padInitSioMode((PadPort *)(i * sizeof(PadPort) + (unsigned long)ports));
            mode = 0xFFFF;
        } else {
            result = 1;
            mode = 0xFFFF;
        }
    } while (!result);
}

void latchDirectPadCommand(PadPort *p)
{
    u8 v = p->commandState.game.command;
    p->commandState.game.command = 0;
    p->latchedCommand = v;
}

int func_8009E09C(PadPort *p, int multi)
{
    int i = p->txCount - 3;

    u8 *ptr;

    /* FAKE(goto): ordinary actuator bytes and 0x4D share one final load. */
    switch (p->commandState.game.command) {
    case 0:
        if (i < 6 && !p->actMask[i])
            return 0;
        if (i < p->commandState.game.actLength) {
            ptr = p->actData + i;
readByte:
            return *ptr;
        }
        return 0;
    case 0x4D:
        if (i < p->commandState.game.length) {
            ptr = p->commandData + i;
            goto readByte;
        }
        return 0xFF;
    default:
        if (i < p->commandState.game.length)
            /* FAKE(expr): keep the default load separate in CDK. */
            return ((volatile u8 *)p->commandData)[i];
        return 0;
    }
}

extern int padPortBudgetUsed;

/* Each five-byte actuator record contributes at most once, regardless of
 * how many output bytes map to it. The budget is shared between ports. */
void buildDirectPadActuatorMask(PadPort *p)
{
    int n, i, j, found, mask, v;
    /* FAKE(asm): the byte offset starts from the MIPS zero register. */
    register int zero __asm__("$0");
    int offset;
    int enabled;
    u8 *data, *a, *b;

    bzero((char *)p->actMask, 6);
    if (p->modeId != 0 && p->actData != 0) {
        n = 6;
        if (p->commandState.game.actLength < 7)
            n = p->commandState.game.actLength;
        i = 0;
        if (i < p->actuatorCount) {
            enabled = 1;
            /* FAKE(asm): keep the enable constant ahead of the independent zero. */
            __asm__ ("" : "=r"(zero) : "r"(enabled));
            offset = zero;
            do {
                found = 0;
                mask = 1;
                if (p->actuators[offset + 2])
                    mask = 0xFF;
                a = p->mapping;
                data = p->actData;
                for (j = 0; j < n; a++, j++, data++) {
                    if (*a == i && (*data & mask)) {
                        found = 1;
                        break;
                    }
                }
                if (found) {
                    v = padPortBudgetUsed + p->actuators[offset + 3];
                    if (v < 0x3D)
                        padPortBudgetUsed = v;
                    else
                        found = 0;
                    if (found) {
                        a = p->mapping;
                        data = p->actMask;
                        for (j = 0; j < n; j++, data++) {
                            if (*a++ == i)
                                *data = enabled;
                        }
                    }
                }
                offset += 5;
                i++;
            } while (i < p->actuatorCount);
        }
    } else {
        if ((p->id == 4 || p->id == 5 || p->id == 7)
            && p->modeId == 0 && p->commandState.game.actLength >= 2) {
            b = p->actData;
            if ((b[0] & 0xC0) == 0x40 && (b[1] & 1)) {
                if (padPortBudgetUsed + 10 < 0x3D) {
                    p->actMask[1] = 1;
                    p->actMask[0] = 1;
                    padPortBudgetUsed = padPortBudgetUsed + 10;
                }
            }
        } else if (p->id == 3) {
            p->actMask[0] = 1;
        } else if (p->modeId == 0) {
            for (j = 0; j < 6; j++)
                p->actMask[j] = 1;
        }
    }
}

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
