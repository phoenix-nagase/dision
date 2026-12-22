#include "common.h"
#include "sdk_internal.h"
#include "psyq/libapi.h"

void ChangeClearRCnt(int, int);
void SysDeqIntRP(int, void *);
void SysEnqIntRP(int, void *);
extern volatile int *D_800B46E4;
extern void (*D_800B46AC)(void);
extern int D_800B46EC;
extern int D_800B46BC;
extern void (*D_800B4688)(void *);
extern PadPort *D_800B46B8;
extern int D_800B46D8, D_800B46D4;

int PadEnableCom(int mask)
{
    int mode = mask;
    int old = (D_800B46D8 << 1) | !D_800B46D4;

    if (old == mode)
        return old;
    D_800B46BC = 0;
    if (mode & 1) {
        D_800B46D4 = 0;
        if (padWaitFrames[0] >= 150)
            D_800B4688(D_800B46B8);
        padWaitFrames[0] = 0;
    } else {
        D_800B46D4 = 1;
    }
    if (mode & 2) {
        D_800B46D8 = 1;
        if (padWaitFrames[1] >= 150)
            D_800B4688(D_800B46B8 + 1);
        padWaitFrames[1] = 0;
    } else {
        D_800B46D8 = 0;
    }
    D_800B46BC = 1;
    return old;
}

extern int D_800B46C4, D_800B46C8, D_800B46CC;
extern volatile PadSerial *D_800B46E8;
extern void (*D_800B4684)(int);
int _padInitSioMode(PadPort *);
void func_8009C0A4(PadPort *);
extern int chkRC2wait(void);
extern void setRC2wait(unsigned int);
extern int D_800B46DC[2];
extern void (*D_800B46A4)(PadPort *);
extern void (*D_800B46A8)(PadPort *);
int _padClrIntSio0(void);
void _padWaitRXready(void);

int func_8009BABC(void);
int func_8009BA54(void);

void _padSetVsyncParam(void)
{
    padVsync.handler = func_8009BABC;
    padVsync.poll = func_8009BA54;
    padVsync.link = 0;
    padVsync.reserved = 0;
}

int func_8009BA54(void)
{
    volatile int *irq = D_800B46E4;

    if (!(irq[1] & 1))
        return 0;
    if (!(irq[0] & 1))
        return 0;
    if (D_800B46AC)
        D_800B46AC();
    return 1;
}

int func_8009BABC(void)
{
    if (D_800B46E8->control & 2) {
        D_800B46E8->control = 0;
        return 0;
    }
    D_800B46EC = 1;
    if (D_800B46D4 && padWaitFrames[0] < 150)
        padWaitFrames[0]++;
    if (!D_800B46D8 && padWaitFrames[1] < 150)
        padWaitFrames[1]++;
    if (D_800B46BC && D_800B46D4 <= D_800B46D8) {
        D_800B46C8 = 0;
        D_800B46C4 = D_800B46D4;
        if (!_padInitSioMode(&D_800B46B8[D_800B46C4]))
            D_800B4684(0xFFFF);
        D_800B46CC = 0;
        while (D_800B46C4 <= D_800B46D8)
            func_8009C0A4(&D_800B46B8[D_800B46C4]);
        D_800B46E8->baud = 0x88;
    }
    return 0;
}

int _padChkVsync(void)
{
    int pending = D_800B46EC;
    D_800B46EC = 0;
    return pending;
}

void _padStartCom(void)
{
    volatile int *irq;

    D_800B46BC = 0;
    EnterCriticalSection();
    SysDeqIntRP(2, &padVsync);
    SysEnqIntRP(2, &padVsync);
    irq = D_800B46E4;
    irq[0] = -2;
    irq[1] |= 1;
    ChangeClearRCnt(3, 0);
    ExitCriticalSection();
    D_800B4688(D_800B46B8);
    D_800B4688(D_800B46B8 + 1);
    padWaitFrames[0] = padWaitFrames[1] = 0;
    D_800B46BC = 1;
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
    D_800B46E8->control = 0x40;
    D_800B46E8->control = 0;
    D_800B46E8->mode = 13;
    D_800B46E8->baud = 0x88;
    setRC2wait(p->id == 8 ? 80 : 145);
    D_800B46E8->control = D_800B46C4 ? 0x3003 : 0x1003;
    if (D_800B46DC[D_800B46C4] >= 0) {
        while (D_800B46DC[D_800B46C4] > 0)
            D_800B46A4(p->slots + --D_800B46DC[D_800B46C4]);
        if (D_800B46DC[D_800B46C4] == 0) {
            D_800B46DC[D_800B46C4] = -1;
            D_800B46A4(p);
            D_800B46A8(p);
        }
    }
    if (D_800B46E8->status & 0x200) {
        D_800B46E8->control |= 0x10;
        if (D_800B46E8->status & 0x200) {
            while (!chkRC2wait()) {
            }
            D_800B46E8->data = 1;
            setRC2wait(2000);
            if (!_padClrIntSio0())
                return 0;
            _padWaitRXready();
            (void)D_800B46E8->data;

            setRC2wait(430);
            while (!(*D_800B46E4 & 0x80)) {
                if (chkRC2wait())
                    return 0;
            }
            D_800B46E8->data = 0x42;
            setRC2wait(60);
            if (!_padClrIntSio0())
                return 0;
            _padWaitRXready();
            (void)D_800B46E8->data;

            setRC2wait(430);
            while (!(*D_800B46E4 & 0x80)) {
                if (chkRC2wait())
                    return 0;
            }
            D_800B46E8->data = 1;
            setRC2wait(60);
            if (!_padClrIntSio0())
                return 0;
            _padWaitRXready();
            (void)D_800B46E8->data;
            return 0;
        }
        *D_800B46E4 = -0x81;
    }
    if (p->field50 && p->field34.game.command)
        return 0;
    return 1;
}

void func_8009C0A4(PadPort *p)
{
    int r;

    r = padSerialSteps[D_800B46C8++](p);
    if (r >= 0) {
        if (D_800B46C8 && (D_800B46C8 != 3 || *p->status != 0x80)) {
            setRC2wait(60);
            if (!_padClrIntSio0())
                D_800B4684(-3);
        }
        if (D_800B46C8 >= 5)
            D_800B46C8--;
    } else {
        D_800B4684(r);
    }
}

int _padSioRW(PadPort *p, int out)
{
    int first;
    int baud;
    int received;

    if (out < 0) {
        received = D_800B46E8->data;
        p->rxIndex = 0xFF;
        p->txCount = 1;
        *p->txBuffer = ~out;
        while (!(D_800B46E8->status & 1)) {
        }
        while (chkRC2wait() == 0) {
        }
        D_800B46E8->data = ~out;
    } else {
        baud = 0x88;
        first = p->status[0];
        if ((first >> 4) == 8 && p->rxIndex >= 9)
            baud = 0x22;
        padRC2Start = *(volatile unsigned short *)0x1F801120;
        padRC2Timeout = 0x1AE;
        while (!(D_800B46E8->status & 2)) {
        }
        received = D_800B46E8->data;
        D_800B46E8->baud = baud;
        while (!(*D_800B46E4 & 0x80)) {
            if (chkRC2wait())
                return -20;
        }
        D_800B46E8->data = out;
        if (baud == 0x22) {
            volatile int *irq = D_800B46E4;
            volatile PadSerial *serial = D_800B46E8;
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
    while (!(D_800B46E8->status & 2)) {
    }
    setRC2wait(0x190);
    received = D_800B46E8->data;
    if (p->rxIndex != 0 || (received >> 4) != 8)
        D_800B46E8->baud = baud;
    else
        D_800B46E8->baud = 0x22;

    while (!(*D_800B46E4 & 0x80)) {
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
    if (p->id != 8 && D_800B46C8 == 2) {
        setRC2wait(0x3C);
        while (!chkRC2wait()) {
        }
    }
    D_800B46E8->data = out;
    if (D_800B46C8 == 3 && received == 0x80) {
        volatile int *irq = D_800B46E4;
        volatile PadSerial *serial = D_800B46E8;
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
    volatile int *a = D_800B46E4;
    volatile PadSerial *p = D_800B46E8;

    *a = -0x81;

    if (p->status & 0x80) {
        do {
            if (chkRC2wait())
                return 0;
        } while (D_800B46E8->status & 0x80);
    }

    D_800B46E8->control |= 0x10;
    return 1;
}

void _padWaitRXready(void)
{
    volatile PadSerial *port = D_800B46E8;

    while (!(port->status & 2)) {
    }
}
