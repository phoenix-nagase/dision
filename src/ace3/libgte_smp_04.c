#include "common.h"
#include "psyq/libgte.h"
#include "psyq/inline_c.h"

/* Keep all three MAC words, including values outside the IR range. */
void RotTrans(SVECTOR *v, VECTOR *out, long *flag)
{
    int f;

    gte_ldv0(v);
    gte_nop(); /* Load delay before MVMVA reads V0. */
    gte_rtv0tr_b();
    gte_stlvnl(out);
    gte_cfc2(f, 31);
    *flag = f;
}
