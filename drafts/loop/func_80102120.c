/* z-ai/glm-5.3-flash, round 2 of 5: 6 word(s) differ */
#include "common.h"

void func_80102120(unsigned short *a0)
{
    short t0, t1, t2, t3, t4, t5;

    t0 = (short)a0[0] >> 1;
    t1 = (short)a0[1] >> 1;
    t2 = (short)a0[7] >> 1;
    *(short *)(a0 + 0) = t0;
    t3 = (short)a0[2] >> 1;
    *(short *)(a0 + 1) = t1;
    t4 = (short)a0[6] >> 1;
    *(short *)(a0 + 7) = t2;
    *(short *)(a0 + 2) = t3;
    t5 = (short)a0[8] >> 1;
    *(short *)(a0 + 6) = t4;
    *(short *)(a0 + 8) = t5;
}
