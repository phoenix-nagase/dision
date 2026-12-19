#include "common.h"
#include "psyq/libspu.h"
#include "sdk_internal.h"

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libspu_sr_gaks", SpuRGetAllKeysStatus);

extern volatile unsigned short *D_800B47C4;
extern int D_800B4750;

void SpuGetAllKeysStatus(char *out)
{
    int n = 0x18;
    int i = 0;
    int one = 1;
    int three = 3;
    int two = 2;
    u8 *p = (u8 *)out;
    SpuVoiceRegs *q;
    int test;
    int h;

    for (; i < n; i++, p++) {
        q = (SpuVoiceRegs *)((i << 4) + (u32)D_800B47C4);
        test = D_800B4750 & (one << i);
        /* FAKE(expr): the voice's current envelope volume, through a
           non-volatile copy of D_800B47C4; indexed as halfwords of D_800B47C4
           the registers come out differently */
        h = q->envx;

        if (test) {
            if (h)
                *p = one;
            else
                *p = three;
        } else {
            if (h)
                *p = two;
            else
                *p = 0;
        }
    }
}
