/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 48, built 52 (12 word(s) differ word by word) */
#include "common.h"

extern int *D_80194718;
extern int D_80194720[];

int StartRCnt(int n)
{
    int idx;
    int *p;
    int mask;

    idx = n & 0xFFFF;
    p = D_80194718;
    mask = D_80194720[idx];
    p[1] |= mask;
    return idx < 3;
}
