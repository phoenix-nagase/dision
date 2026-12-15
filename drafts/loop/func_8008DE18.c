/* claude-sonnet-5-5, round 2 of 5: size differs: retail 544, built 540 (129 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

void func_8008DE18(POLY_FT4 *p, s32 *v)
{
    short *s = (short *)v;
    short *o = (short *)p;

    s[0] = s[6] - s[4];
    s[1] = s[7] - s[5];
    s[2] = 0;
    if (*(int *)s != 0) {
        VectorNormalSS((SVECTOR *)s, (SVECTOR *)s);
    } else {
        s[0] = 0x1000;
    }
    if (v[4] != 0) {
        o[4] = s[4] + (((-s[0] - s[1]) * v[4]) >> 12);
        o[5] = s[5] + (((s[0] - s[1]) * v[4]) >> 12);
        o[8] = s[4] + (((-s[0] + s[1]) * v[4]) >> 12);
        o[9] = s[5] + (((-s[0] - s[1]) * v[4]) >> 12);
    } else {
        *(int *)&o[8] = v[2];
        *(int *)&o[4] = v[2];
    }
    if (v[5] != 0) {
        o[12] = s[6] + (((s[0] - s[1]) * v[5]) >> 12);
        o[13] = s[7] + (((s[0] + s[1]) * v[5]) >> 12);
        o[16] = s[6] + (((s[0] + s[1]) * v[5]) >> 12);
        o[17] = s[7] + (((s[1] - s[0]) * v[5]) >> 12);
    } else {
        *(int *)&o[16] = v[3];
        *(int *)&o[12] = v[3];
    }
}
