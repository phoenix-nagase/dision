/* claude-opus-5-5, round 1 of 2: 3 word(s) differ */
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
