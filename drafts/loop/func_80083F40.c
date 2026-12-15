/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 160, built 208 (52 word(s) differ word by word) */
#include "common.h"

/* The mtc2/mfc2/sqr instructions are handwritten; the surrounding arithmetic
   is compiled C. GTE access goes through the intrinsics provided by
   common.h (declared there, not redefined here). */
extern short D_800B6DD4[];

int func_80083F40(int a0, int a1, int a2)
{
    int sum;
    int e;
    int t;

    gte_mtc2_9(a0);
    gte_mtc2_10(a1);
    gte_mtc2_11(a2);
    gte_sqr0();
    sum = gte_mfc2_25() + gte_mfc2_26() + gte_mfc2_27();
    gte_mtc2_30(sum);

    if (sum <= 0)
        return 0;

    e = gte_mfc2_31() & 0xFE;
    if (e < 0x18)
        t = sum >> (0x18 - e);
    else
        t = sum << (e - 0x18);

    sum = D_800B6DD4[t - 0x40];
    return (sum << ((0x1F - e) >> 1)) >> 12;
}
