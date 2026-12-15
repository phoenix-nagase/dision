/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 196, built 484 (121 word(s) differ word by word) */
#include "common.h"

/* Handwritten GTE routine; gte macros come from common.h / gte.h */
void func_80086948(short *m)
{
    int a1, a2, a3, a0, t0, v1, v0;

    gteMTC2(m[0], 9);
    gteMTC2(m[3], 10);
    gteMTC2(m[6], 11);
    gteMVMVA(1, 0, 3, 3, 0);

    gteMTC2(m[1], 9);
    gteMTC2(m[4], 10);
    gteMTC2(m[7], 11);
    gteMFC2(a1, 9);
    gteMFC2(a2, 10);
    gteMFC2(a3, 11);
    a1 &= 0xFFFF;
    a3 &= 0xFFFF;
    gteMVMVA(1, 0, 3, 3, 0);
    a2 <<= 16;

    gteMTC2(m[2], 9);
    gteMTC2(m[5], 10);
    gteMTC2(m[8], 11);
    gteMFC2(v1, 9);
    gteMFC2(a0, 10);
    gteMFC2(v0, 11);
    v1 <<= 16;
    t0 = v0 << 16;
    gteMVMVA(1, 0, 3, 3, 0);
    a0 &= 0xFFFF;
    a1 |= v1;
    a3 |= t0;

    gteMFC2(v0, 9);
    gteMFC2(v1, 10);
    gteMFC2(t0, 11);
    v0 &= 0xFFFF;
    a2 |= v0;
    v1 <<= 16;
    a0 |= v1;

    gteCTC2(a1, 0);
    gteCTC2(a2, 1);
    gteCTC2(a0, 2);
    gteCTC2(a3, 3);
    gteCTC2(t0, 4);
}
