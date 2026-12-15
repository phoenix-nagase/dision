/* claude-sonnet-5-5, round 3 of 6: size differs: retail 304, built 368 (91 word(s) differ word by word) */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "psyq/inline_c.h"
#include "psyq/libgpu.h"

void func_801017A8(void *a, void *b, int n)
{
    int i = 0;
    SVECTOR *v = (SVECTOR *)a;
    long *out = (long *)((char *)b + 0x60);
    MATRIX *m = (MATRIX *)((char *)b + 0x40);

    gte_SetRotMatrix(m);
    gte_SetTransMatrix(m);
    do {
        gte_ldv0(v);
        v++;
        i++;
        if (i >= n) {
            gte_rtpt();
            gte_stsxy0(&out[i - 1]);
            return;
        }
        gte_ldv1(v);
        v++;
        i++;
        if (i >= n) {
            gte_rtpt();
            gte_stsxy0(&out[i - 2]);
            gte_stsxy1(&out[i - 1]);
            return;
        }
        gte_ldv2(v);
        v++;
        i++;
        gte_rtpt();
        gte_stsxy3(&out[i - 3], &out[i - 2], &out[i - 1]);
    } while (i < n);
}
