/* claude-sonnet-5-5, round 1 of 4: size differs: retail 436, built 424 (107 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

void func_800633D8(int *p)
{
    char *b = (char *)p;
    int *vtx = (int *)(b + 0x10);
    short *zt = (short *)(b + 0x2A4);
    int *prim = (int *)p[1];
    int *model = (int *)p[2];
    int *ot = (int *)p[0xFE];
    char *nrm = (char *)p[0xFC];
    int n = model[0];
    int i;
    unsigned *rec = (unsigned *)(model + 2);
    int *dst = prim + 9;

    gte_ldrgb((void *)0x34808080);
    for (i = 0; i < n; i++, rec += 6, dst += 10) {
        unsigned w = rec[0];
        unsigned a = w & 0xFF, c = (w >> 8) & 0xFF, d = w >> 16;
        int z;
        int *o;
        d &= 0xFF;
        gte_ldsxy3(vtx[a], vtx[c], vtx[d]);
        gte_nclip();
        {
            int r;
            gte_stopz(&r);
            if (r <= 0)
                continue;
        }
        gte_ldsz3(zt[a], zt[c], zt[d]);
        gte_avsz3();
        gte_stotz(&z);
        z = (z >> (p[3] + 10)) - *(short *)(b + 0x3F6);
        if ((unsigned)(z + 0x4B) >= 0x98)
            continue;
        o = (int *)((char *)ot + ((z >> 2) << 2));
        *(int *)(prim) = *o | 0x9000000;
        *o = (unsigned)prim & 0xFFFFFF;
        prim += 10;
    }
    p[1] = (int)prim;
}
