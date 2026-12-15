/* claude-sonnet-5-5, round 1 of 2: size differs: retail 228, built 248 (60 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern int *func_80084318();

int *func_800847A8(unsigned *s2, unsigned *s1, short *t0, int a3)
{
    unsigned *v0;

    if (t0[2] <= 0)
        return s1;
    if (t0[3] <= 0)
        return s1;

    s1[0] = ((unsigned)(s1 + 4) & 0xFFFFFF) | 0x3000000;
    s1[1] = 0xE1000218;
    s1[2] = 0xE20C4318;
    s1[3] = 0;
    v0 = (unsigned *)func_80084318(s1 + 4, 0x46D6, *(int *)&t0[0], *(int *)&t0[2]);
    v0[1] = 0xE1000220;
    v0[0] = 0x3000000;
    v0[2] = 0xE2000000;
    v0[3] = 0;
    v0[0] = (v0[0] & 0xFF000000) | (*s2 & 0xFFFFFF);
    *s2 = (*s2 & 0xFF000000) | ((unsigned)s1 & 0xFFFFFF);
    return v0 + 4;
}
