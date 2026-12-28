#include "common.h"
#include "psyq/libgte.h"

/* The packed little-endian swaps also support an in-place transpose.
 * Leave the translation and the halfword after m[2][2] untouched. */
MATRIX *TransposeMatrix(MATRIX *in, MATRIX *out)
{
    short *src = (short *)in, *dst = (short *)out;
    /* FAKE(asm): the SDK saves the result in v0 and stages pairs in t1-t3. */
    register MATRIX *ret __asm__("$2") = out;
    register int t1 __asm__("$9");
    register int t2 __asm__("$10");
    register int t3 __asm__("$11");

    /* FAKE(asm): keep the return copy ahead of the first load. */
    __asm__ volatile("" : "=r"(ret) : "0"(ret));

    t1 = *(int *)(src + 0);
    t2 = *(int *)(src + 2);
    *(int *)(dst + 2) = t1;
    *(int *)(dst + 0) = t2;
    *(short *)(dst + 0) = (short)t1;

    t3 = *(int *)(src + 4);
    t1 = *(int *)(src + 6);
    *(int *)(dst + 6) = t3;
    *(int *)(dst + 4) = t1;
    *(short *)(dst + 6) = (short)t2;
    *(short *)(dst + 4) = (short)t3;

    t2 = *(short *)(src + 8);
    *(short *)(dst + 2) = (short)t1;
    *(short *)(dst + 8) = t2;

    return ret;
}
