/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 180, built 196 (43 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern int *volatile D_800BCEB0;

void func_800505DC(int a0, int *p)
{
    int lo, hi;

    func_80050690(a0);
    lo = D_800BCEB0[4] + 0x4000000;
    if (p[0] < lo)
        p[0] = lo;
    hi = D_800BCEB0[5] - 0x4000000;
    if (hi < p[0])
        p[0] = hi;
    lo = D_800BCEB0[6] + 0x4000000;
    if (p[2] < lo)
        p[2] = lo;
    hi = D_800BCEB0[7] - 0x4000000;
    if (hi < p[2])
        p[2] = hi;
}
