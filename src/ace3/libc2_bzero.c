#include "common.h"

char *bzero(char *p, int n)
{
    char *q;

    if (p == 0)
        return 0;
    if (n <= 0)
        return 0;
    q = p;
    for (; n > 0; n--) {
        *p++ = 0;
    }
    return q;
}
