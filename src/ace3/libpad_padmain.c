#include "common.h"

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padmain", PadEnableCom);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padmain", _padSetVsyncParam);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padmain", func_8009BA54);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padmain", func_8009BABC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padmain", _padChkVsync);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padmain", _padStartCom);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padmain", _padStopCom);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padmain", _padInitSioMode);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padmain", func_8009C0A4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padmain", _padSioRW);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padmain", _padSioRW2);

extern int chkRC2wait(void);
extern volatile int *D_800B46E4;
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

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padmain", _padWaitRXready);
