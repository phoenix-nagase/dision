/* claude-sonnet-5-5, round 2 of 5: size differs: retail 320, built 260 (80 word(s) differ word by word) (retail has 8 byte(s) of paddin */
#include "common.h"

int *ScaleMatrix(int *m, int *v)
{
    int x = v[0];
    int y = v[1];
    int z = v[2];
    int w;
    int lo, hi;

    w = m[0];
    lo = (short)w; hi = w >> 16;
    m[0] = (((int)((unsigned)lo * x) >> 12) & 0xFFFF) | ((int)((unsigned)hi * y) >> 12) << 16;
    w = m[1];
    lo = (short)w; hi = w >> 16;
    m[1] = (((int)((unsigned)lo * z) >> 12) & 0xFFFF) | ((int)((unsigned)hi * x) >> 12) << 16;
    w = m[2];
    lo = (short)w; hi = w >> 16;
    m[2] = (((int)((unsigned)lo * y) >> 12) & 0xFFFF) | ((int)((unsigned)hi * z) >> 12) << 16;
    w = m[3];
    lo = (short)w; hi = w >> 16;
    m[3] = (((int)((unsigned)lo * x) >> 12) & 0xFFFF) | ((int)((unsigned)hi * y) >> 12) << 16;
    w = m[4];
    lo = (short)w;
    m[4] = (int)((unsigned)lo * z) >> 12;
    return m;
}
