/* deepseek/deepseek-v4.1-flash-1214, round 2 of 5: size differs: retail 164, built 168 (36 word(s) differ word by word) */
#include "common.h"

char *strcat(char *dst, char *src)
{
    signed char *p;

    if (dst == 0)
        return 0;
    if (src == 0)
        return 0;
    if (dst + strlen(dst) == src + strlen(src))
        return 0;
    p = (signed char *)dst;
    while (*p++)
        ;
    p--;
    while ((*p++ = *(unsigned char *)src++) != 0)
        ;
    return dst;
}
