/* claude-opus-5-5, round 1 of 2: size differs: retail 176, built 168 (29 word(s) differ word by word) (retail has 12 byte(s) of paddi */
#include "common.h"
#include "psyq/string.h"

char *strcat(char *dst, char *src)
{
    char *r;

    if (dst == 0 || src == 0)
        return 0;
    if (dst + strlen(dst) == src + strlen(src))
        return 0;
    r = dst;
    while (*dst++ != 0)
        ;
    dst--;
    while ((*dst++ = *src++) != 0)
        ;
    return r;
}
