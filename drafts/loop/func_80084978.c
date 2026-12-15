/* z-ai/glm-5.3-flash, round 1 of 4: 9 word(s) differ */
#include "common.h"

void func_80084978(int *base, int n)
{
    int v1;
    int a3;
    int t0;
    int *p;

    v1 = ((int)base << 8) >> 8;
    a3 = 0;
    t0 = 1;
    if (t0 < n) {
        p = base + 1;
        do {
            if (*p != v1) {
                if (a3 >= 5) {
                    p[-1] = v1 - a3;
                }
                a3 = 0;
            } else {
                a3 += 4;
            }
            p++;
            t0++;
            v1 += 4;
        } while (t0 < n);
    }
    if (a3 != 0) {
        *(int *)((char *)base + (t0 << 2) - 4) = v1 - a3;
    }
}
