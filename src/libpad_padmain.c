#include "common.h"
#include "sdk_internal.h"
#include "psyq/libapi.h"

void ChangeClearRCnt(int, int);
void SysDeqIntRP(int, void *);
void SysEnqIntRP(int, void *);
extern volatile int *D_80194F08;
extern void (*D_80194ED0)(void);
extern int D_80194F10;
extern int D_80194EE0;
extern void (*D_80194EAC)(void *);
extern PadPort *D_80194EDC;
extern int D_80194EFC, D_80194EF8;

int PadEnableCom(int mask)
{
    int mode = mask;
    int old = (D_80194EFC << 1) | !D_80194EF8;

    if (old == mode)
        return old;
    D_80194EE0 = 0;
    if (mode & 1) {
        D_80194EF8 = 0;
        if (padWaitFrames[0] >= 150)
            D_80194EAC(D_80194EDC);
        padWaitFrames[0] = 0;
    } else {
        D_80194EF8 = 1;
    }
    if (mode & 2) {
        D_80194EFC = 1;
        if (padWaitFrames[1] >= 150)
            D_80194EAC(D_80194EDC + 1);
        padWaitFrames[1] = 0;
    } else {
        D_80194EFC = 0;
    }
    D_80194EE0 = 1;
    return old;
}

extern int D_80194EE8, D_80194EEC, D_80194EF0;
extern volatile PadSerial *D_80194F0C;
extern void (*D_80194EA8)(int);
int _padInitSioMode(PadPort *);
void func_80135058(PadPort *);
extern int chkRC2wait(void);
extern void setRC2wait(unsigned int);
extern int D_80194F00[2];
extern void (*D_80194EC8)(PadPort *);
extern void (*D_80194ECC)(PadPort *);
int _padClrIntSio0(void);
void _padWaitRXready(void);

int func_80134A94(void);
int func_80134A2C(void);

void _padSetVsyncParam(void)
{
    padVsync.handler = func_80134A94;
    padVsync.poll = func_80134A2C;
    padVsync.link = 0;
    padVsync.reserved = 0;
}

int func_80134A2C(void)
{
    volatile int *irq = D_80194F08;

    if (!(irq[1] & 1))
        return 0;
    if (!(irq[0] & 1))
        return 0;
    if (D_80194ED0)
        D_80194ED0();
    return 1;
}

int func_80134A94(void)
{
    D_80194F10 = 1;
    if (D_80194EF8 && padWaitFrames[0] < 150)
        padWaitFrames[0]++;
    if (!D_80194EFC && padWaitFrames[1] < 150)
        padWaitFrames[1]++;
    if (D_80194EE0 && D_80194EF8 <= D_80194EFC) {
        D_80194EEC = 0;
        D_80194EE8 = D_80194EF8;
        if (!_padInitSioMode(&D_80194EDC[D_80194EE8]))
            D_80194EA8(0xFFFF);
        D_80194EF0 = 0;
        while (D_80194EE8 <= D_80194EFC)
            func_80135058(&D_80194EDC[D_80194EE8]);
        D_80194F0C->baud = 0x88;
    }
    return 0;
}

int _padChkVsync(void)
{
    int pending = D_80194F10;
    D_80194F10 = 0;
    return pending;
}

void _padStartCom(void)
{
    volatile int *irq;

    D_80194EE0 = 0;
    EnterCriticalSection();
    SysDeqIntRP(2, &padVsync);
    SysEnqIntRP(2, &padVsync);
    irq = D_80194F08;
    irq[0] = -2;
    irq[1] |= 1;
    ChangeClearRCnt(3, 0);
    ExitCriticalSection();
    D_80194EAC(D_80194EDC);
    D_80194EAC(D_80194EDC + 1);
    padWaitFrames[0] = padWaitFrames[1] = 0;
    D_80194EE0 = 1;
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
    D_80194F0C->control = 0x40;
    D_80194F0C->control = 0;
    D_80194F0C->mode = 13;
    D_80194F0C->baud = 0x88;
    setRC2wait(p->id == 8 ? 80 : 145);
    D_80194F0C->control = D_80194EE8 ? 0x3003 : 0x1003;
    if (D_80194F00[D_80194EE8] >= 0) {
        while (D_80194F00[D_80194EE8] > 0)
            D_80194EC8(p->slots + --D_80194F00[D_80194EE8]);
        if (D_80194F00[D_80194EE8] == 0) {
            D_80194F00[D_80194EE8] = -1;
            D_80194EC8(p);
            D_80194ECC(p);
        }
    }
    if (D_80194F0C->status & 0x200) {
        D_80194F0C->control |= 0x10;
        if (D_80194F0C->status & 0x200) {
            while (!chkRC2wait()) {
            }
            D_80194F0C->data = 1;
            setRC2wait(100);
            if (!_padClrIntSio0())
                return 0;
            _padWaitRXready();
            (void)D_80194F0C->data;

            setRC2wait(430);
            while (!(*D_80194F08 & 0x80)) {
                if (chkRC2wait())
                    return 0;
            }
            D_80194F0C->data = 0x42;
            setRC2wait(60);
            if (!_padClrIntSio0())
                return 0;
            _padWaitRXready();
            (void)D_80194F0C->data;

            setRC2wait(430);
            while (!(*D_80194F08 & 0x80)) {
                if (chkRC2wait())
                    return 0;
            }
            D_80194F0C->data = 1;
            setRC2wait(60);
            if (!_padClrIntSio0())
                return 0;
            _padWaitRXready();
            (void)D_80194F0C->data;
            return 0;
        }
        *D_80194F08 = -0x81;
    }
    if (p->field50 && p->field34.boot.command)
        return 0;
    return 1;
}

void func_80135058(PadPort *p)
{
    int r;

    r = padSerialSteps[D_80194EEC++](p);
    if (r >= 0) {
        if (D_80194EEC) {
            setRC2wait(60);
            if (!_padClrIntSio0())
                D_80194EA8(-3);
        }
        if (D_80194EEC >= 5)
            D_80194EEC--;
    } else {
        D_80194EA8(r);
    }
}

int _padSioRW(PadPort *p, int out)
{
    int first;
    int baud;
    int received;

    if (out < 0) {
        received = D_80194F0C->data;
        p->rxIndex = 0xFF;
        p->txCount = 1;
        *p->txBuffer = ~out;
        while (!(D_80194F0C->status & 1)) {
        }
        while (chkRC2wait() == 0) {
        }
        D_80194F0C->data = ~out;
    } else {
        baud = 0x88;
        first = p->status[0];
        if ((first >> 4) == 8 && p->rxIndex >= 9)
            baud = 0x22;
        padRC2Start = *(volatile unsigned short *)0x1F801120;
        padRC2Timeout = 0x1AE;
        while (!(D_80194F0C->status & 2)) {
        }
        received = D_80194F0C->data;
        D_80194F0C->baud = baud;
        while (!(*D_80194F08 & 0x80)) {
            if (chkRC2wait())
                return -20;
        }
        D_80194F0C->data = out;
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
    while (!(D_80194F0C->status & 2)) {
    }
    setRC2wait(0x190);
    received = D_80194F0C->data;
    if (p->rxIndex != 0 || (received >> 4) != 8)
        D_80194F0C->baud = baud;
    else
        D_80194F0C->baud = 0x22;

    while (!(*D_80194F08 & 0x80)) {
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
    if (p->id != 8 && D_80194EEC == 2) {
        setRC2wait(0x3C);
        while (!chkRC2wait()) {
        }
    }
    D_80194F0C->data = out;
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
    volatile int *a = D_80194F08;
    volatile PadSerial *p = D_80194F0C;

    *a = -0x81;

    if (p->status & 0x80) {
        do {
            if (chkRC2wait())
                return 0;
        } while (D_80194F0C->status & 0x80);
    }

    D_80194F0C->control |= 0x10;
    return 1;
}

void _padWaitRXready(void)
{
    volatile PadSerial *port = D_80194F0C;

    while (!(port->status & 2)) {
    }
}
