/* claude-sonnet-5-5, round 1 of 4: size differs: retail 328, built 336 (70 word(s) differ word by word) */
#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

extern volatile unsigned short *D_800B613C;
extern int D_800B50B0[];
extern void ChangeClearRCnt(int, int);

int func_800A26E4(int n, int cb)
{
    int old;
    unsigned int mask;
    int c;
    unsigned short *base;

    old = D_800B50B0[n];
    if (cb == old)
        return old;
    base = (unsigned short *)((char *)D_800B50B0 - 4);
    if (*base == 0)
        return old;
    mask = *D_800B613C;
    *D_800B613C = 0;
    if (cb != 0) {
        D_800B50B0[n] = cb;
        mask |= 1 << n;
        base[24] |= 1 << n;
    } else {
        D_800B50B0[n] = 0;
        mask &= ~(1 << n);
        *(unsigned short *)((char *)D_800B50B0 + 0x2C) &= ~(1 << n);
    }
    if (n == 0) {
        c = (cb == 0);
        ChangeClearPAD(c);
        ChangeClearRCnt(3, c);
    }
    if (n == 4)
        ChangeClearRCnt(0, cb == 0);
    if (n == 5)
        ChangeClearRCnt(1, cb == 0);
    if (n == 6)
        ChangeClearRCnt(2, cb == 0);
    *D_800B613C = mask;
    return old;
}
