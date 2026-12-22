#include "common.h"
#include "psyq/string.h"

char *strcat(char *dst, const char *src)
{
    char *r;

    if (dst == 0 || src == 0)
        return 0;
    if (dst + strlen(dst) != src + strlen(src)) {
        r = dst;
        while (*(signed char *)dst++)
            ;
        dst--;
        while ((*dst++ = *src++) != 0)
            ;
        return r;
    }
    return 0;
}
