/* claude-sonnet-5-5, round 7 of 7: size differs: retail 356, built 324 (87 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern short D_800B7106[];

void func_800867E4(unsigned short *a0, int a1, short *a2)
{
    short *t = D_800B7106;
    short *c = D_800B7106 - 1;
    int i0 = (a0[0] & 0xFFF) * 2;
    int i1 = (a0[1] & 0xFFF) * 2;
    int i2 = (a0[2] & 0xFFF) * 2;
    int s0 = t[i0];
    int c0 = c[i0];
    int s1 = t[i1];
    int c1 = c[i1];
    int s2 = t[i2];
    int c2 = c[i2];
    int x, y, z;

    x = (a1 * c0) >> 12;
    y = (a1 * s0) >> 12;
    z = (a1 * s1) >> 12;
    a2[5] = -x;
    a2[2] = (y * c1) >> 12;
    a2[3] = (y * s1) >> 12;
    a2[4] = (a1 * c1) >> 12;
    a2[8] = (z * s2) >> 12;
    a2[7] = (z * c2) >> 12;
    a2[1] = (x * s1) >> 12;
    a2[6] = (x * c1) >> 12;
    a2[0] = (y * s2) >> 12;
}
