/* claude-sonnet-5-5, round 1 of 4: size differs: retail 384, built 380 (85 word(s) differ word by word) (retail has 12 byte(s) of paddi */
#include "common.h"

extern short D_800BB104[];

int ratan2(int y, int x)
{
    int xneg = 0;
    int yneg = 0;
    int t;
    int idx;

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
        t = D_800BB104[idx];
    } else {
        if (x & 0x7FE00000)
            idx = x / (y >> 10);
        else
            idx = (x << 10) / y;
        t = 0x400 - D_800BB104[idx];
    }
    if (xneg)
        t = 0x800 - t;
    if (yneg)
        t = -t;
    return t;
}
