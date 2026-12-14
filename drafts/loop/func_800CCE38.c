/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 96, built 104 (23 word(s) differ word by word) */
#include "common.h"

int func_800CCE38(int **pp, int **out) {
    int *a = (int *)*pp;
    int n = *a;
    int *p;
    int i;

    if (n <= 0) {
        return n;
    }
    p = a;
    for (i = 0; i < *a; i++) {
        int v = p[1];
        *out++ = &a[v / 4];
        p++;
    }
    return n;
}
