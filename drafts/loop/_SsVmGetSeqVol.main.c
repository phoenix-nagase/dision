/* claude-sonnet-5-5, round 5 of 7: 9 word(s) differ (2 of them relocations to the wrong address) */
#include "common.h"

extern char *D_801CDB48[];
extern short D_801CEBEC[];

int _SsVmGetSeqVol(int a0, short *a1, short *a2)
{
    char *p;
    int x;

    p = D_801CDB48[a0 & 0xFF];
    D_801CEBEC[0] = a0;
    x = (a0 & 0xFF00) >> 8;
    p += x * 176;
    *a1 = *(unsigned short *)(p + 0x58);
    *a2 = *(unsigned short *)(p + 0x5A);
    return D_801CEBEC[0];
}
