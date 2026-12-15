/* deepseek/deepseek-v4.1-flash-1214, round 4 of 7: 14 word(s) differ */
#include "common.h"

short *TransposeMatrix(short *src, short *dst)
{
    short *ret;
    int t1, t2, t3;

    ret = dst;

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
