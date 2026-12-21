#include "common.h"
#include "psyq/string.h"

int strcmp(const char *a, const char *b)
{
    const signed char *s1 = (const signed char *)a;
    const signed char *s2 = (const signed char *)b;

    if (s1 == 0 || s2 == 0) {
        if (s1 == s2)
            return 0;
        if (s1 == 0)
            return -1;
        return 1;
    }

    while (*s1 == *s2++) {
        if (*s1 == 0)
            return 0;
        s1++;
    }

    return *s1 - s2[-1];
}
