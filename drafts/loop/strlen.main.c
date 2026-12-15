/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 52, built 44 (12 word(s) differ word by word) */
#include "common.h"

int strlen(char *s)
{
    int i = 0;

    if (s == 0)
        return 0;

    while (*s++)
        i++;

    return i;
}
