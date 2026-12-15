/* deepseek/deepseek-v4.1-flash-1214, round 3 of 6: size differs: retail 68, built 72 (18 word(s) differ word by word) */
#include "common.h"

u8 *strcpy(u8 *dst, u8 *src)
{
    u8 *p;
    int c;

    if (dst == 0)
        return 0;
    if (src == 0)
        return 0;

    p = dst;
    c = *src++;
    *p++ = c;
    while (c != 0) {
        c = *src++;
        *p++ = c;
    }
    return dst;
}
