/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 72, built 76 (13 word(s) differ word by word) */
#include "common.h"

extern char *D_801CDB48[];
extern short D_801CEBEC;

int _SsVmGetSeqLVol(int x)
{
    char *p;
    int hi;

    p = D_801CDB48[x & 0xFF];
    D_801CEBEC = x;
    hi = (x & 0xFF00) >> 8;
    return *(short *)(p + hi * 176 + 0x58);
}
