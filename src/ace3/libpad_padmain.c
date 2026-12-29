#include "common.h"
#include "sdk_internal.h"
#include "psyq/libapi.h"

void ChangeClearRCnt(int, int);
void SysDeqIntRP(int, void *);
void SysEnqIntRP(int, void *);
extern volatile int *padInterruptRegs;
extern void (*padVsyncPollHook)(void);
extern int padVsyncPending;
extern int padCommunicationActive;
extern void (*padPortResetHook)(void *);
extern PadPort *padPorts;
extern int padLastPort, padFirstPort;

int PadEnableCom(int mask)
{
    int mode = mask;
    int old = (padLastPort << 1) | !padFirstPort;

    if (old == mode)
        return old;
    padCommunicationActive = 0;
    if (mode & 1) {
        padFirstPort = 0;
        if (padWaitFrames[0] >= 150)
            padPortResetHook(padPorts);
        padWaitFrames[0] = 0;
    } else {
        padFirstPort = 1;
    }
    if (mode & 2) {
        padLastPort = 1;
        if (padWaitFrames[1] >= 150)
            padPortResetHook(padPorts + 1);
        padWaitFrames[1] = 0;
    } else {
        padLastPort = 0;
    }
    padCommunicationActive = 1;
    return old;
}

extern int padCurrentPort, padSerialStep, padPortBudgetUsed;
extern volatile PadSerial *padSerialRegs;
extern void (*padSerialResultHook)(int);
int _padInitSioMode(PadPort *);
void dispatchPadSerialStep(PadPort *);
extern int chkRC2wait(void);
extern int padPendingSlots[2];
extern void (*padProcessReplyHook)(PadPort *);
extern void (*padFinishReplyHook)(PadPort *);

int handlePadVsync(void);
int pollPadVsync(void);

void _padSetVsyncParam(void)
{
    padVsync.handler = handlePadVsync;
    padVsync.poll = pollPadVsync;
    padVsync.link = 0;
    padVsync.reserved = 0;
}

int pollPadVsync(void)
{
    volatile int *irq = padInterruptRegs;

    if (!(irq[1] & 1))
        return 0;
    if (!(irq[0] & 1))
        return 0;
    if (padVsyncPollHook)
        padVsyncPollHook();
    return 1;
}

int handlePadVsync(void)
{
    if (padSerialRegs->control & 2) {
        padSerialRegs->control = 0;
        return 0;
    }
    padVsyncPending = 1;
    if (padFirstPort && padWaitFrames[0] < 150)
        padWaitFrames[0]++;
    if (!padLastPort && padWaitFrames[1] < 150)
        padWaitFrames[1]++;
    if (padCommunicationActive && padFirstPort <= padLastPort) {
        padSerialStep = 0;
        padCurrentPort = padFirstPort;
        if (!_padInitSioMode(&padPorts[padCurrentPort]))
            padSerialResultHook(0xFFFF);
        padPortBudgetUsed = 0;
        while (padCurrentPort <= padLastPort)
            dispatchPadSerialStep(&padPorts[padCurrentPort]);
        padSerialRegs->baud = 0x88;
    }
    return 0;
}

int _padChkVsync(void)
{
    int pending = padVsyncPending;
    padVsyncPending = 0;
    return pending;
}

void _padStartCom(void)
{
    volatile int *irq;

    padCommunicationActive = 0;
    EnterCriticalSection();
    SysDeqIntRP(2, &padVsync);
    SysEnqIntRP(2, &padVsync);
    irq = padInterruptRegs;
    irq[0] = -2;
    irq[1] |= 1;
    ChangeClearRCnt(3, 0);
    ExitCriticalSection();
    padPortResetHook(padPorts);
    padPortResetHook(padPorts + 1);
    padWaitFrames[0] = padWaitFrames[1] = 0;
    padCommunicationActive = 1;
}

void _padStopCom(void)
{
    EnterCriticalSection();
    ChangeClearRCnt(3, 1);
    SysDeqIntRP(2, &padVsync);
    ExitCriticalSection();
}

int _padInitSioMode(PadPort *port)
{
    PadPort *p = port;
    padSerialRegs->control = 0x40;
    padSerialRegs->control = 0;
    padSerialRegs->mode = 13;
    padSerialRegs->baud = 0x88;
    setRC2wait(p->id == 8 ? 80 : 145);
    padSerialRegs->control = padCurrentPort ? 0x3003 : 0x1003;
    if (padPendingSlots[padCurrentPort] >= 0) {
        while (padPendingSlots[padCurrentPort] > 0)
            padProcessReplyHook(p->slots + --padPendingSlots[padCurrentPort]);
        if (padPendingSlots[padCurrentPort] == 0) {
            padPendingSlots[padCurrentPort] = -1;
            padProcessReplyHook(p);
            padFinishReplyHook(p);
        }
    }
    if (padSerialRegs->status & 0x200) {
        padSerialRegs->control |= 0x10;
        if (padSerialRegs->status & 0x200) {
            while (!chkRC2wait()) {
            }
            padSerialRegs->data = 1;
            setRC2wait(2000);
            if (!_padClrIntSio0())
                return 0;
            _padWaitRXready();
            (void)padSerialRegs->data;

            setRC2wait(430);
            while (!(*padInterruptRegs & 0x80)) {
                if (chkRC2wait())
                    return 0;
            }
            padSerialRegs->data = 0x42;
            setRC2wait(60);
            if (!_padClrIntSio0())
                return 0;
            _padWaitRXready();
            (void)padSerialRegs->data;

            setRC2wait(430);
            while (!(*padInterruptRegs & 0x80)) {
                if (chkRC2wait())
                    return 0;
            }
            padSerialRegs->data = 1;
            setRC2wait(60);
            if (!_padClrIntSio0())
                return 0;
            _padWaitRXready();
            (void)padSerialRegs->data;
            return 0;
        }
        *padInterruptRegs = -0x81;
    }
    if (p->field50 && p->commandState.game.command)
        return 0;
    return 1;
}

void dispatchPadSerialStep(PadPort *p)
{
    int r;

    r = padSerialSteps[padSerialStep++](p);
    if (r >= 0) {
        if (padSerialStep && (padSerialStep != 3 || *p->status != 0x80)) {
            setRC2wait(60);
            if (!_padClrIntSio0())
                padSerialResultHook(-3);
        }
        if (padSerialStep >= 5)
            padSerialStep--;
    } else {
        padSerialResultHook(r);
    }
}

int _padSioRW(PadPort *p, int out)
{
    int first;
    int baud;
    int received;

    if (out < 0) {
        received = padSerialRegs->data;
        p->rxIndex = 0xFF;
        p->txCount = 1;
        *p->txBuffer = ~out;
        while (!(padSerialRegs->status & 1)) {
        }
        while (chkRC2wait() == 0) {
        }
        padSerialRegs->data = ~out;
    } else {
        baud = 0x88;
        first = p->status[0];
        if ((first >> 4) == 8 && p->rxIndex >= 9)
            baud = 0x22;
        padRC2Start = *(volatile unsigned short *)0x1F801120;
        padRC2Timeout = 0x1AE;
        while (!(padSerialRegs->status & 2)) {
        }
        received = padSerialRegs->data;
        padSerialRegs->baud = baud;
        while (!(*padInterruptRegs & 0x80)) {
            if (chkRC2wait())
                return -20;
        }
        padSerialRegs->data = out;
        if (baud == 0x22) {
            volatile int *irq = padInterruptRegs;
            volatile PadSerial *serial = padSerialRegs;
            *irq = -0x81;
            serial->control |= 0x10;
        }
        p->txCount++;
        p->status[p->rxIndex] = received;
        p->rxIndex++;
    }
    return received;
}

int _padSioRW2(PadPort *p, int out)
{
    int baud;
    int received;
    int first;
    u8 pos;
    unsigned int count;

    first = p->status[0];
    if ((first >> 4) == 8 && p->rxIndex >= 9)
        baud = 0x22;
    else
        baud = 0x88;
    while (!(padSerialRegs->status & 2)) {
    }
    setRC2wait(0x190);
    received = padSerialRegs->data;
    if (p->rxIndex != 0 || (received >> 4) != 8)
        padSerialRegs->baud = baud;
    else
        padSerialRegs->baud = 0x22;

    while (!(*padInterruptRegs & 0x80)) {
        count = *(volatile unsigned short *)0x1F801120;
        if (count < padRC2Start) {
            if (*(volatile unsigned short *)0x1F801128)
                count = *(volatile unsigned short *)0x1F801128 + count;
            else
                count += 0x10000;
        }
        if (*(volatile unsigned short *)0x1F801124 & 0x200) {
            if (count - padRC2Start >= padRC2Timeout)
                return -2;
        } else {
            if (((count - padRC2Start) >> 3) >= padRC2Timeout)
                return -2;
        }
    }
    if (p->id != 8 && padSerialStep == 2) {
        setRC2wait(0x3C);
        while (!chkRC2wait()) {
        }
    }
    padSerialRegs->data = out;
    if (padSerialStep == 3 && received == 0x80) {
        volatile int *irq = padInterruptRegs;
        volatile PadSerial *serial = padSerialRegs;
        *irq = -0x81;
        serial->control |= 0x10;
    }
    /* Skip the first reply and let the byte index wrap to zero. */
    pos = p->rxIndex;
    p->txCount++;
    if (pos != 0xFF)
        p->status[p->rxIndex] = received;
    p->rxIndex++;
    return received;
}

int _padClrIntSio0(void)
{
    volatile int *a = padInterruptRegs;
    volatile PadSerial *p = padSerialRegs;

    *a = -0x81;

    if (p->status & 0x80) {
        do {
            if (chkRC2wait())
                return 0;
        } while (padSerialRegs->status & 0x80);
    }

    padSerialRegs->control |= 0x10;
    return 1;
}

void _padWaitRXready(void)
{
    volatile PadSerial *port = padSerialRegs;

    while (!(port->status & 2)) {
    }
}
