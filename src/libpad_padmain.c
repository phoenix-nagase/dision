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

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padmain", func_80134A94);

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

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padmain", _padInitSioMode);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padmain", func_80135058);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padmain", _padSioRW);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padmain", _padSioRW2);

extern int chkRC2wait(void);
extern volatile unsigned short *D_80194F0C;

int _padClrIntSio0(void)
{
    volatile int *a = D_80194F08;
    volatile unsigned short *p = D_80194F0C;

    *a = -0x81;

    if (p[2] & 0x80) {
        do {
            if (chkRC2wait())
                return 0;
        } while (D_80194F0C[2] & 0x80);
    }

    D_80194F0C[5] |= 0x10;
    return 1;
}

void _padWaitRXready(void)
{
    volatile unsigned short *port = D_80194F0C;

    while (!(port[2] & 2)) {
    }
}
