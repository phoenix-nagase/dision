/* claude-sonnet-5-5, round 1 of 2: size differs: retail 116, built 120 (30 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern short D_800B6DD4[];

int func_80083D88(int a0)
{
    int a1;
    int t;

    if (a0 <= 0) return 0;
    a1 = 0;
    t = a0;
    while (t > 0) {
        t <<= 1;
        a1++;
    }
    a1 &= 0x1E;
    if (a1 < 0x18) {
        a0 >>= 0x18 - a1;
    } else {
        a0 <<= a1 - 0x18;
    }
    return (D_800B6DD4[a0 - 0x40] << ((0x1F - a1) >> 1)) >> 12;
}
