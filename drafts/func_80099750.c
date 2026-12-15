#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/inline_c.h"
#include "psyq/libetc.h"

typedef struct {
    s16 xy[3][2];
    s16 z[3];
    s16 pad;
} Unk80099750_Tri;

#define LDV(p, i, r0, r1) \
    { \
        int xy_; \
        int z_; \
        xy_ = ((p->xy[i][0] + tx) & 0xFFFF) | ((p->xy[i][1] + ty) << 16); \
        z_ = p->z[i] + tz; \
        gte_mtc2(xy_, r0); \
        gte_mtc2(z_, r1); \
    }
void func_80099750(s32 *a0, s16 *a1, SVECTOR *out)
{
    Unk80099750_Tri *p;
    int n;
    int tx;
    int ty;
    int tz;

    tx = a1[0];
    n = *a0++;
    p = (Unk80099750_Tri *)a0;
    ty = a1[1];
    tz = a1[2];
    LDV(p, 0, 0, 1);
    gte_nop();
    do
    {
        gte_rtv0_b();
        LDV(p, 1, 2, 3);
        gte_stsv(out);
        out++;
        gte_rtv1_b();
        LDV(p, 2, 4, 5);
        gte_stsv(out);
        out++;
        gte_rtv2_b();
        p++;
        n -= 3;
        LDV(p, 0, 0, 1);
        gte_stsv(out);
        out++;
    } while (n > 0);
}
