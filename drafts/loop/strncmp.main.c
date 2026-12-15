/* deepseek/deepseek-v4.1-flash-1214, round 2 of 5: size differs: retail 128, built 132 (19 word(s) differ word by word) */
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
        if (*s1 == 0)
            return 0;
        s1++;
    }

    if (n < 0)
        return 0;
    return *s1 - *(s2 - 1);
}
