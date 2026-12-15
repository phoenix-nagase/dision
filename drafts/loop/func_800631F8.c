/* claude-sonnet-5-5, round 4 of 7: size differs: retail 480, built 416 (120 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

void func_800631F8(int *ctx)
{
    int *mesh = (int *)ctx[2];
    int *out = (int *)ctx[1];
    int *ot = (int *)ctx[0x3F8 / 4];
    int n = mesh[0];
    int *vt = ctx + 4;
    short *z = (short *)((char *)ctx + 0x2A4);
    int *rec = mesh + 1;
    int i;

    for (i = 0; i < n; i++) {
        unsigned w = rec[1];
        unsigned a = w & 0xFF;
        unsigned b = (w >> 8) & 0xFF;
        unsigned c = (w >> 16) & 0xFF;
        unsigned d = (w >> 24);
        int sz;
        int cross;

        gte_ldsxy3(vt[a], vt[b], vt[c]);
        gte_nclip();
        gte_stopz(&cross);
        if (cross <= 0) {
            gte_nclip();
            gte_stopz(&cross);
            if (cross >= 0)
                goto next;
        }
        sz = (z[a] + z[b] + z[c] + z[d]) >> 2;
        sz = (sz >> ctx[3]) + 4 - *(short *)((char *)ctx + 0x3F6);
        if ((unsigned)(sz + 0x4B) < 0x98) {
            int *slot = ot + (sz >> 2);
            out[0] = *slot | 0x0C000000;
            *slot = (unsigned)out & 0xFFFFFF;
            out[2] = vt[a];
            out[5] = rec[6];
            out[8] = rec[7];
            out[11] = rec[8];
            out += 13;
        }
    next:
        rec += 9;
    }
    ctx[1] = (int)out;
}
