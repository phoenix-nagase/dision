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

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padmain", func_8009BABC);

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

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padmain", _padInitSioMode);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padmain", func_8009C0A4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padmain", _padSioRW);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padmain", _padSioRW2);

extern int chkRC2wait(void);
extern volatile unsigned short *D_800B46E8;

int _padClrIntSio0(void)
{
    volatile int *a = D_800B46E4;
    volatile unsigned short *p = D_800B46E8;

    *a = -0x81;

    if (p[2] & 0x80) {
        do {
            if (chkRC2wait())
                return 0;
        } while (D_800B46E8[2] & 0x80);
    }

    D_800B46E8[5] |= 0x10;
    return 1;
}

void _padWaitRXready(void)
{
    volatile unsigned short *port = D_800B46E8;

    while (!(port[2] & 2)) {
    }
}
