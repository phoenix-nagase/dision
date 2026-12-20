#include "common.h"

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padmain", PadEnableCom);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padmain", _padSetVsyncParam);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padmain", func_80134A2C);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padmain", func_80134A94);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padmain", _padChkVsync);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padmain", _padStartCom);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padmain", _padStopCom);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padmain", _padInitSioMode);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padmain", func_80135058);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padmain", _padSioRW);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padmain", _padSioRW2);

extern int chkRC2wait(void);
extern volatile int *D_80194F08;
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

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padmain", _padWaitRXready);
