/* z-ai/glm-5.3-flash, round 5 of 7: size differs: retail 144, built 156 (37 word(s) differ word by word) */
#include "common.h"

extern int ratan2(int x, int y);
extern int func_80083D88(int);

int func_80089E48(short *a)
{
    int x, y, r, z, n;

    x = a[0];
    y = a[2];
    z = a[1];
    if (x == 0 && y == 0) {
        r = 0;
        if (z <= 0)
            n = 0x400;
        else
            n = -0x400;
    } else {
        r = ratan2(x, y);
        sqr(0);
        n = ratan2(-z, func_80083D88(MAC0() + MAC1()));
    }
    return (r << 16) | (n & 0xFFFF);
}
