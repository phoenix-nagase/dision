/* z-ai/glm-5.3-flash, round 5 of 7: 6 word(s) differ */
#include "common.h"

int func_800ECD4C(int **p, int **out)
{
    int *a0 = *p;
    int n = a0[0];
    int i = 0;
    int *q;

    if (n > 0) {
        q = a0;
        do {
            int v = q[1];
            if (v >= 0)
                v = v >> 2;
            else
                v = (v + 3) >> 2;
            *out = a0 + v;
            out++;
            i++;
            q++;
        } while (i < n);
    }
    return n;
}
