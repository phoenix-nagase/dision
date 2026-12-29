#include "common.h"
#include "sdk_internal.h"

extern int padPrepareResult;
extern int (*padPrepareCommandHook)(struct PadStateInternal *);
extern int padCurrentPort, padFirstPort, padFirstPortHooksEnabled;
extern void (*padFirstPortHook1)(void);
extern void (*padFirstPortHook2)(void);
extern int (*padTransmitByteHook)(PadPort *, int);
extern int padPendingSlots[2];
extern PadPort *padPorts;
extern void (*padProcessReplyHook)(PadPort *);
extern void (*padFinishReplyHook)(PadPort *);
extern void (*padPrepareDataHook)(PadPort *);
extern void (*padSerialResultHook)(int);
extern volatile PadSerial *padReplySerialRegs;

int beginPadTransfer(struct PadStateInternal *p)
{
    int result = padPrepareCommandHook(p);
    u8 *status = p->status;

    padPrepareResult = result;
    *status = 0;
    return _padSioRW(p, -2);
}

int sendPadSerialCommand(struct PadStateInternal *p)
{
    int result;

    if (padCurrentPort == padFirstPort && padFirstPortHooksEnabled != 0) {
        padFirstPortHook1();
        padFirstPortHook2();
    }
    if (padPrepareResult != 0) {
        padPrepareCommandHook(&p->slots[0]);
        padPrepareCommandHook(&p->slots[1]);
    }
    if (p->commandState.boot.command == 0)
        result = _padSioRW2(p, 0x42);
    else
        result = _padSioRW2(p, p->commandState.boot.command);
    return result;
}

extern int padMultitapEnabled;
extern int padReplyBytesLeft;

int readPadReplyId(struct PadStateInternal *p)
{
    int r;
    int t;
    int a1;

    if (padPrepareResult != 0) {
        padPrepareCommandHook(&p->slots[2]);
        padPrepareCommandHook(&p->slots[3]);
    }

    a1 = 0;
    if (p->commandState.boot.command == 0)
        a1 = padMultitapEnabled;

    r = _padSioRW2(p, a1);
    if (r < 0)
        return r;

    if ((r & 0xF0) == 0)
        return -9;

    t = (r & 0xF) << 1;
    padReplyBytesLeft = t;
    if (t == 0)
        padReplyBytesLeft = 0x20;

    return 0;
}

int checkPadReplyAck(PadPort *p)
{
    int multi;
    int r;

    multi = 0;
    if ((p->status[0] >> 4) == 8)
        multi = p->commandState.boot.command == 0;

    r = padTransmitByteHook(p, multi);
    r = _padSioRW2(p, r & 0xFF);

    if (r == 0x5A || r == 0 || r < 0)
        return r;
    return -9;
}

int finishPadTransfer(PadPort *arg)
{
    PadPort *p = arg;
    int i, other, r;
    int multi;
    PadPort *slot;
    int first;

    padPrepareDataHook(p);
    multi = 0;
    if (padMultitapEnabled) {
        first = p->status[0];
        if ((first >> 4) == 8)
            multi = p->commandState.boot.command == 0;
    }
    if (multi) {
        for (i = -1; i < 4; i++) {
            if (--padReplyBytesLeft <= 0)
                break;
            if (i >= 0)
                padPrepareDataHook(&p->slots[i]);
            r = _padSioRW2(p, padTransmitByteHook(p, 1) & 0xFF);
            if (r < 0)
                return r;
            setRC2wait(60);
            if (!_padClrIntSio0())
                return -3;
        }
    }
    other = !padCurrentPort;
    while (padReplyBytesLeft > 1 && padPendingSlots[other] >= 0) {
        if (padPendingSlots[other] > 0) {
            slot = padPorts[other].slots + padPendingSlots[other] - 1;
            padProcessReplyHook(slot);
        }
        switch (padPendingSlots[other]) {
        case 4:
            padPendingSlots[other] = 3;
            break;
        case 3:
            /* Process the adjacent slot in the same transfer interval. */
            padProcessReplyHook(slot - 1);
            padPendingSlots[other] = 1;
            break;
        case 1:
        case 0:
            slot = &padPorts[other];
            padProcessReplyHook(slot);
            padFinishReplyHook(slot);
            padPendingSlots[other] = -1;
            break;
        }
        r = _padSioRW(p, padTransmitByteHook(p, multi) & 0xFF);
        if (r < 0)
            return r;
        setRC2wait(60);
        if (!_padClrIntSio0())
            return -3;
        padReplyBytesLeft--;
    }
    while (--padReplyBytesLeft > 0) {
        r = _padSioRW(p, padTransmitByteHook(p, multi) & 0xFF);
        if (r < 0)
            return r;
        setRC2wait(60);
        if (!_padClrIntSio0())
            return -3;
    }
    _padWaitRXready();
    p->status[p->rxIndex++] = padReplySerialRegs->data;
    padSerialResultHook(0);
    return 0;
}
