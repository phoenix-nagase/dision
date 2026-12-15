/* z-ai/glm-5.3-flash, round 4 of 7: 23 word(s) differ */
#include "common.h"

int *func_8007FDB4(int *p, int n, int stride)
{
    int *r;
    int i;
    int w;
    int m;

    r = p + n;
    i = 0;
    if (n <= 0)
        return 0;
    for (;;) {
        w = *p;
        if (w == -1)
            goto next;
        m = 1;
        if (w & m) {
            do {
                m <<= 1;
                r += stride;
            } while (w & m);
        }
        *p = w | m;
        return r;
    next:
        p++;
        i++;
        r += stride << 7;
        if (i < n)
            continue;
        return 0;
    }
}
