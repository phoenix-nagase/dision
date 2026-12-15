/* deepseek/deepseek-v4.1-flash-1214, round 4 of 7: size differs: retail 56, built 52 (10 word(s) differ word by word) */
#include "common.h"

extern u32 D_8019471C;

int GetRCnt(u16 idx)
{
    int i = idx;

    i *= 16;
    if (idx >= 3)
        return 0;
    return *(u16 *)(i + D_8019471C);
}
