/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 232, built 236 (42 word(s) differ word by word) */
#include "common.h"

extern unsigned short D_801946C4[];
extern unsigned short D_801946D4[];
extern int D_801CDBC8[];
extern int D_801CDB44;
extern int D_801CDB40;
extern int D_801CDB3C;
extern void _SsVmInit(int);

void _SsInit(void)
{
    int i;
    int j;
    unsigned short *dst;

    dst = (unsigned short *)0x1F801C00;
    for (i = 0; i < 0x18; i++) {
        for (j = 0; j < 8; j++) {
            *dst++ = D_801946C4[j];
        }
    }

    dst = (unsigned short *)0x1F801D80;
    for (i = 0; i < 0x10; i++) {
        *dst++ = D_801946D4[i];
    }

    _SsVmInit(0x18);

    for (i = 0; i < 0x20; i++) {
        for (j = 0xF; j >= 0; j--) {
            D_801CDBC8[i * 0x10 + j] = 0;
        }
    }

    D_801CDB44 = 0x3C;
    D_801CDB40 = 0;
    D_801CDB3C = 0;
}
