#include "common.h"
#include "psyq/libapi.h"

void ChangeClearRCnt(int, int);
void SysDeqIntRP(int, void *);
extern volatile int *D_800B46E4;
extern void (*D_800B46AC)(void);
extern int D_800B46EC;
extern int D_800C7BF8;

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padmain", PadEnableCom);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padmain", _padSetVsyncParam);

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

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padmain", _padStartCom);

void _padStopCom(void)
{
    EnterCriticalSection();
    ChangeClearRCnt(3, 1);
    SysDeqIntRP(2, &D_800C7BF8);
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
