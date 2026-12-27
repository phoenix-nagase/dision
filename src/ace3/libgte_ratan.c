#include "common.h"
#include "sdk_atan.inc"

int ratan2(int y, int x)
{
    int xneg;
    int yneg;
    int t;
    int idx;

    xneg = 0;
    /* FAKE(asm): keep the two sign clears independent in the first delay slot. */
    __asm__ volatile("" : "=r"(xneg) : "0"(xneg));
    yneg = 0;
    if (x < 0) {
        xneg = 1;
        x = -x;
    }
    if (y < 0) {
        yneg = 1;
        y = -y;
    }
    if (x == 0 && y == 0)
        return 0;
    if (y < x) {
        if (y & 0x7FE00000)
            idx = y / (x >> 10);
        else
            idx = (y << 10) / x;
        t = sdkAtanTable[idx];
    } else {
        if (x & 0x7FE00000)
            idx = x / (y >> 10);
        else
            idx = (x << 10) / y;
        t = 0x400 - sdkAtanTable[idx];
    }
    if (xneg)
        t = 0x800 - t;
    if (yneg)
        t = -t;
    return t;
}
