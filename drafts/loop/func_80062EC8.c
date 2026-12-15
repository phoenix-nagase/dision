/* claude-sonnet-5-5, round 1 of 4: size differs: retail 404, built 480 (120 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

void func_80062EC8(int *s)
{
    int *ot = (int *)s[0];
    int *prim = (int *)s[1];
    int *model = (int *)s[8 / 4];
    int *v = s + 4;
    short *z = (short *)((char *)s + 0x2A4);
    int n = model[0];
    int *f = model + 6;
    int i;

    for (i = 0; i < n; i++, f += 9) {
        unsigned w = f[-4];
        unsigned i0 = w & 0xFF;
        unsigned i1 = (w >> 8) & 0xFF;
        unsigned i2 = (w >> 16) & 0xFF;
        unsigned i3 = w >> 24;
        int a, d;

        gte_ldsxy3(v[i0], v[i1], v[i2]);
        gte_nclip();
        gte_stopz(&a);
        if (a <= 0) {
            gte_ldsxy0(v[i3]);
            gte_nclip();
            gte_stopz(&a);
            if (a < 0)
                continue;
        }
        d = (z[i0] + z[i1] + z[i2] + z[i3]) >> 2;
        d >>= s[3];
        if ((unsigned)(d - 0x1F) >= 0x77D9)
            continue;
        {
            int *o = ot + (d >> 3);
            prim[0] = *o | 0xC000000;
            *o = (unsigned)prim & 0xFFFFFF;
        }
        prim += 13;
    }
    s[1] = (int)prim;
}
