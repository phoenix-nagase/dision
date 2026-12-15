/* claude-sonnet-5-5, round 3 of 6: size differs: retail 532, built 576 (143 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern int func_8006258C(void *a, void *b);

int func_80061C3C(int *ctx)
{
    int i;
    int n;
    int *ot;
    int *prim;
    int *list;
    int *p;
    char *v;
    unsigned w;
    int *a, *b, *c, *d;
    int z0, z1, z2, z;
    int mac;
    int *o;
    int sxy0;

    ot = (int *)ctx[0];
    prim = (int *)ctx[1];
    list = (int *)ctx[2];
    n = list[0];
    p = list + 1;
    v = (char *)(ctx + 8);
    for (i = 0; i < n; i++) {
        w = p[4];
        a = (int *)(v + (w & 0xFF) * 16);
        w >>= 8;
        b = (int *)(v + (w & 0xFF) * 16);
        w >>= 8;
        c = (int *)(v + (w & 0xFF) * 16);
        w >>= 8;
        d = (int *)(v + w * 16);
        sxy0 = a[0];
        gte_ldsxy3(sxy0, b[0], c[0]);
        gte_nclip();
        z0 = a[1];
        z1 = b[1];
        if (z1 < z0)
            z1 = z0;
        z2 = d[1];
        z = c[1];
        if (z < z2)
            z = z2;
        if (z < z1)
            z = z1;
        gte_stopz(&mac);
        if (mac <= 0) {
            gte_ldsxy0(d[0]);
            gte_nclip();
            gte_stopz(&mac);
        }
        if (mac > 0 || mac < 0) {
            if ((unsigned)(z - 0x79) < 0x777F) {
                z >>= 3;
                if (z >= 0x38F) {
                    ctx[0x264 / 4] = z;
                    ctx[1] = (int)prim;
                    prim = (int *)func_8006258C(p, ctx);
                } else {
                    prim[2] = sxy0;
                    gte_dpct();
                    o = ot + z;
                    prim[0] = *o | 0x0C000000;
                    *o = (int)prim & 0xFFFFFF;
                    prim[3] = p[5];
                    prim[6] = p[6];
                    prim[9] = p[7];
                    gte_dpcs();
                    prim[12] = (unsigned)p[7] >> 16;
                    prim += 13;
                }
            }
        }
        p += 12;
    }
    ctx[1] = (int)prim;
    return 0;
}
