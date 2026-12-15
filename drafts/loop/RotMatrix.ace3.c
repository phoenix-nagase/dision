/* claude-sonnet-5-5, round 1 of 4: size differs: retail 656, built 548 (158 word(s) differ word by word) (retail has 4 byte(s) of paddi */
#include "common.h"

extern int D_800B7104[];

#define SINCOS(a, s, c) \
    { int v; \
      if ((a) < 0) { v = D_800B7104[(-(a)) & 0xFFF]; s = -(short)v; c = v >> 16; } \
      else { v = D_800B7104[(a) & 0xFFF]; s = (short)v; c = v >> 16; } }

short *RotMatrix(short *r, short *m)
{
    short *ret = m;
    int sx, cx, sy, cy, sz, cz;
    int a, b;
    int x = r[0];
    {
        int v;
        if (x < 0) { v = D_800B7104[(-x) & 0xFFF]; sx = -(short)v; cx = v >> 16; }
        else { v = D_800B7104[x & 0xFFF]; sx = (short)v; cx = v >> 16; }
    }
    x = r[1];
    {
        int v;
        if (x < 0) { v = D_800B7104[(-x) & 0xFFF]; sy = -(short)v; cy = v >> 16; }
        else { v = D_800B7104[x & 0xFFF]; sy = (short)v; cy = v >> 16; }
    }
    m[2] = -sy;
    m[5] = -(cy * sx) >> 12;
    x = r[2];
    {
        int v;
        if (x < 0) { v = D_800B7104[(-x) & 0xFFF]; sz = -(short)v; cz = v >> 16; }
        else { v = D_800B7104[x & 0xFFF]; sz = (short)v; cz = v >> 16; }
    }
    m[8] = (cy * cx) >> 12;
    m[0] = (cz * cy) >> 12;
    m[1] = -(sz * cy) >> 12;
    a = (cz * sy) >> 12;
    m[3] = ((sz * cx) >> 12) - ((a * sx) >> 12);
    b = (sz * sy) >> 12;
    m[6] = ((cz * sx) >> 12) + ((b * sx) >> 12);
    m[4] = ((cz * cx) >> 12) + ((b * sx) >> 12);
    m[7] = ((sz * sx) >> 12) - ((b * cx) >> 12);
    return ret;
}
