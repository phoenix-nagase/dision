/* claude-sonnet-5-5, round 1 of 4: size differs: retail 380, built 532 (133 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

int func_800628BC(int *a0, int *a1, int *a2, int *a3, int shift)
{
    int i;
    int n = a0[0];
    int *rec = a0 + 1;
    int *out = a2;
    short *z = (short *)((char *)a1 + 0x294);

    for (i = 0; i < n; i++, rec += 6) {
        unsigned w = rec[1];
        unsigned i0 = w & 0xFF;
        unsigned i1 = (w >> 8) & 0xFF;
        unsigned i2 = (w >> 16) & 0xFF;
        unsigned i3 = w >> 24;
        int v0 = a1[i0];
        int op;
        int sz;
        unsigned *ot;

        gte_ldsxy3(v0, a1[i1], a1[i2]);
        gte_nclip();
        gte_stopz(&op);
        if (op <= 0) {
            gte_ldsxy0(a1[i3]);
            gte_nclip();
            gte_stopz(&op);
            if (op < 0)
                continue;
        }
        sz = (z[i0] + z[i1] + z[i2] + z[i3]) >> 2;
        sz >>= shift;
        if ((unsigned)(sz - 0x10) >= 0x77E8)
            continue;
        ot = (unsigned *)a3 + (sz >> 3);
        out[0] = *ot | 0x09000000;
        *ot = (unsigned)out & 0xFFFFFF;
        out[2] = v0;
        out[1] = rec[2];
        out[4] = rec[3];
        out[6] = rec[4];
        out[8] = rec[5];
        out += 10;
    }
    return (int)out;
}
