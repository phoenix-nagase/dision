#include "common.h"
#include "psyq/libapi.h"

void ChangeClearRCnt(int, int);
void SysDeqIntRP(int, void *);
extern volatile int *D_80194F08;
extern void (*D_80194ED0)(void);
extern int D_80194F10;
extern int D_801CEDC8;

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padmain", PadEnableCom);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padmain", _padSetVsyncParam);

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

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padmain", _padStartCom);

void _padStopCom(void)
{
    EnterCriticalSection();
    ChangeClearRCnt(3, 1);
    SysDeqIntRP(2, &D_801CEDC8);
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
