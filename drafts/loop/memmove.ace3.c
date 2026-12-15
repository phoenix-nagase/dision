/* claude-opus-5-5, round 1 of 2: size differs: retail 112, built 108 (2 word(s) differ word by word) (retail has 4 byte(s) of padding */
#include "common.h"

char *memmove(char *dst, char *src, int n)
{
    if (dst >= src) {
        while (n-- > 0)
            dst[n] = src[n];
    } else {
        while (n-- > 0)
            *dst++ = *src++;
    }
    return dst;
}
