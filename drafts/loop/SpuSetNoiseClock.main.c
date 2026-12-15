/* deepseek/deepseek-v4.1-flash-1214, round 2 of 5: 9 word(s) differ */
#include "common.h"

extern unsigned short *D_801948D8;

int SpuSetNoiseClock(int clock)
{
    int n;

    n = clock;
    if (n < 0) {
        n = 0;
    } else if (n >= 0x40) {
        n = 0x3F;
    }

    D_801948D8[0xD5] = (D_801948D8[0xD5] & 0xC0FF) | ((n & 0x3F) << 8);
    return n;
}
