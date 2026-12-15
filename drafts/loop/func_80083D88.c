/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 116, built 100 (29 word(s) differ word by word) */
#include "common.h"

extern short D_800B6DD4[];

int func_80083D88(int a0)
{
    int a1;

    if (a0 <= 0) return 0;
    a1 = a0;            /* handwritten: mtc2 $a0,$30 / mfc2 $a1,$31 */
    a1 &= 0x1E;
    if (a1 < 0x18) {
        a0 >>= 0x18 - a1;
    } else {
        a0 <<= a1 - 0x18;
    }
    return (D_800B6DD4[a0 - 0x40] << ((0x1F - a1) >> 1)) >> 12;
}
