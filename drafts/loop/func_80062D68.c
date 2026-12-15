/* claude-sonnet-5-5, round 2 of 5: size differs: retail 352, built 496 (124 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

void func_80062D68(int *c)
{
    unsigned *ot = (unsigned *)c[0];
    int *prim = (int *)c[1];
    int *model = (int *)c[2];
    int n = model[0];
    int i;
    int *f = model + 8;
    int *p = prim + 9;

    for (i = 0; i < n; i++, f += 8) {
        unsigned w = f[-6];
        unsigned a = w & 0xFF;
        unsigned b = (w >> 8) & 0xFF;
        unsigned d = w >> 16;
        int r;
        int z;
        unsigned *o;
        gte_ldsxy3(c[4 + a], c[4 + b], c[4 + d]);
        gte_nclip();
        gte_stopz(&r);
        if (r <= 0)
            continue;
        gte_ldsz3(((short *)((char *)c + 0x2A4))[a],
                  ((short *)((char *)c + 0x2A4))[b],
                  ((short *)((char *)c + 0x2A4))[d]);
        gte_avsz3();
        gte_stotz(&z);
        z >>= (c[3] + 10);
        if ((unsigned)(z - 0x1F) >= 0x77D9)
            continue;
        z >>= 3;
        o = ot + z;
        *prim = *o | 0x09000000;
        *o = (unsigned)prim & 0xFFFFFF;
        p[-8] = f[-5];
        gte_stsxy0(prim + 2);
        p[-6] = f[-2];
        p[-5] = f[-4];
        gte_stsxy1(prim + 5);
        p[-3] = f[-1];
        p[-2] = f[-3];
        gte_stsxy2(prim + 8);
        p[0] = f[0];
        prim += 10;
        p += 10;
    }
    c[1] = (int)prim;
}
