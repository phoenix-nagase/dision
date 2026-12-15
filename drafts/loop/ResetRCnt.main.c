/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 52, built 48 (12 word(s) differ word by word) */
#include "common.h"

extern unsigned char *D_8019471C;

int ResetRCnt(int a0)
{
    unsigned short v1;

    v1 = a0;
    if (v1 < 3) {
        *(short *)(D_8019471C + (v1 << 4)) = 0;
        return 1;
    }
    return 0;
}
