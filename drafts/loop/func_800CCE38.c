/* claude-sonnet-5-5, round 2 of 5: 13 word(s) differ */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

int func_800CCE38(int **pp, int **out) {
    int *a = *pp;
    int n = *a;
    int *p;
    int i;

    i = 0;
    if (n > 0) {
        p = a;
        do {
            int v = p[1];
            *out++ = (int *)((char *)a + (v / 4) * 4);
            i++;
            p++;
        } while (i < *a);
    }
    return n;
}
