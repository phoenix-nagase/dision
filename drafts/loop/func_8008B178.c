/* claude-sonnet-5-5, round 3 of 6: size differs: retail 408, built 492 (121 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

void func_8008B178(int *out)
{
    short *sv = (short *)0x1F80001C;
    short *m = (short *)0x1F800024;
    short *o = (short *)((char *)out + 0x10);
    int i;
    int x, y, z;

    sv[2] = 0;
    *(int *)sv = *(int *)((char *)D_800BCE54->f244.f0 + 0x3C);
    RotMatrixYXZ((SVECTOR *)sv, (MATRIX *)m);

    out[0] = 0;
    sv[0] = (m[1] * 0x4000) >> 12;
    sv[1] = (m[4] * 0x4000) >> 12;
    sv[2] = (m[7] * 0x4000) >> 12;
    out[2] = *(int *)sv;
    out[3] = *(int *)(sv + 2);

    for (i = 0; i < 4; i++) {
        int a = ((i & 1) * 2 - 1) * 442;
        int b = ((i & 2) - 1) * 442;
        x = (m[0] * a + m[1] * b + m[2] * 0x4000) >> 12;
        y = (m[3] * a + m[4] * b + m[5] * 0x4000) >> 12;
        z = (m[6] * a + m[7] * b + m[8] * 0x4000) >> 12;
        o[0] = x;
        o[1] = y;
        o[2] = z;
        o += 4;
    }
    sv[0] = (m[1] * 0x1000) >> 12;
    sv[1] = (m[4] * 0x1000) >> 12;
    sv[2] = (m[7] * 0x1000) >> 12;
    *(int *)o = *(int *)sv;
    *(int *)(o + 2) = *(int *)(sv + 2);
}
