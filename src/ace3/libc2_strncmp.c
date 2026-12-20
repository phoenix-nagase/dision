#include "common.h"

int strncmp(signed char *s1, signed char *s2, int n)
{
    if (s1 == 0 || s2 == 0) {
        if (s1 == s2)
            return 0;
        if (s1 == 0)
            return -1;
        return 1;
    }

    while (--n >= 0) {
        if (*s1 != *s2++)
            break;
        if (*s1++ == 0)
            return 0;
    }

    if (n < 0)
        return 0;
    return *s1 - s2[-1];
}
