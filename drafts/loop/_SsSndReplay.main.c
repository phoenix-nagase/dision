/* deepseek/deepseek-v4.1-flash-1214, round 2 of 5: 7 word(s) differ */
#include "common.h"

extern u8 *D_801CDB48[];

void _SsSndReplay(int a0, short a1)
{
    u8 *p;
    int off;

    p = D_801CDB48[(short)a0];
    off = a1 * 0xB0;
    *(p + off + 0x14) = 1;
    *(int *)(off + D_801CDB48[(short)a0] + 0x98) &= ~8;
}
