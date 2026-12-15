/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 160, built 156 (19 word(s) differ word by word) */
#include "common.h"
#include "ace3/functions.h"

int func_80028A7C(int a0)
{
    int x;
    int r;

    x = a0;
    r = rsin(((short)x / 2) & 0xFFF);
    x = x + r * 7 / 24;
    if ((short)x < -0x1000) {
        x = -0x1000;
    }
    if ((short)x > 0xFFF) {
        x = 0xFFF;
    }
    return (short)x;
}
