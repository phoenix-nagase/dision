#include "common.h"
#include "psyq/string.h"

unsigned int strlen(const char *s)
{
    unsigned int n = 0;
    unsigned int length = 0;

    if (s != 0) {
        while (*(const signed char *)s++)
            n++;
        length = n;
    }
    return length;
}
