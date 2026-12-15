/* z-ai/glm-5.3-flash, round 4 of 7: size differs: retail 164, built 160 (19 word(s) differ word by word) */
#include "common.h"
#include "ace3/functions.h"

int func_80028B1C(int x)
{
    int t;
    int r;

    t = x + rsin(-((short)x / 2) & 0xFFF) * 7 / 24;
    r = t;
    if ((short)t < -0x1000) {
        r = -0x1000;
    }
    if ((short)r >= 0x1000) {
        r = 0xFFF;
    }
    return (short)r;
}
