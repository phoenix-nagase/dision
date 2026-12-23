#include "common.h"
#include "psyq/libgte.h"
#include "psyq/inline_c.h"

/* The depth cue goes to p. The return value is a quarter of SZ3. */
int RotTransPers(SVECTOR *v, int *xy, long *p, long *flag)
{
    int f, sz;

    gte_ldv0(v);
    gte_rtps_1();
    gte_stsxy(xy);
    gte_stdp(p);
    gte_cfc2(f, 31);
    gte_mfc2(sz, 19);
    *flag = f;
    return sz >> 2;
}
