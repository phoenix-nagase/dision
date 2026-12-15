/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: 10 word(s) differ (1 of them relocations to the wrong address) */
#include "common.h"

extern unsigned char *D_801CDB48[];
extern short D_801CEBEC;

int _SsVmGetSeqVol(int a0, short *a1, short *a2)
{
    unsigned char *p;
    int x;

    p = D_801CDB48[a0 & 0xFF];
    D_801CEBEC = a0;
    x = (a0 & 0xFF00) >> 8;
    p += x * 176;
    *a1 = *(unsigned short *)(p + 0x58);
    *a2 = *(unsigned short *)(p + 0x5A);
    return D_801CEBEC;
}
