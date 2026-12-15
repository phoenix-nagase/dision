/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 52, built 56 (14 word(s) differ word by word) */
#include "common.h"

extern int *D_80194718;
extern int D_80194720[];

int StopRCnt(int cnt)
{
    int *p = D_80194718;

    p[1] &= ~D_80194720[cnt & 0xFFFF];
    return 1;
}
