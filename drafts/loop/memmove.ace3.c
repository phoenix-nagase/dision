/* deepseek/deepseek-v4.1-flash-1214, round 2 of 5: 1 word(s) differ */
#include "common.h"

unsigned char *memmove(unsigned char *dst, unsigned char *src, int n)
{
    unsigned char *d = dst;

    if (d >= src) {
        while (n-- > 0) {
            d[n] = src[n];
        }
    } else {
        while (n-- > 0) {
            *d++ = *src++;
        }
    }

    return d;
}
