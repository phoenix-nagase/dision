/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 72, built 76 (13 word(s) differ word by word) */
#include "common.h"

extern u8 *D_801CDB48[];
extern short D_801CEBEC;

int _SsVmGetSeqRVol(int arg)
{
    u8 *p;
    int idx;

    p = D_801CDB48[arg & 0xFF];
    D_801CEBEC = arg;
    idx = (arg & 0xFF00) >> 8;
    return *(short *)(p + idx * 176 + 0x5A);
}
