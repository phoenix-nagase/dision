/* claude-sonnet-5-5, round 2 of 5: size differs: retail 656, built 568 (155 word(s) differ word by word) (retail has 4 byte(s) of paddi */
#include "common.h"

extern int D_800B7104[];

#define SINCOS(ang, s, c) \
    { int a_ = (ang); int v_; \
      if (a_ >= 0) { v_ = D_800B7104[a_ & 0xFFF]; s = (short)v_; } \
      else { a_ = -a_; v_ = D_800B7104[a_ & 0xFFF]; s = -(short)v_; } \
      c = v_ >> 16; }

#define MUL(a, b) (((int)((unsigned)(a) * (unsigned)(b))) >> 12)

short *RotMatrixYXZ(short *r, short *m)
{
    int sx, cx, sy, cy, sz, cz, t, u;
    SINCOS(r[0], sx, cx);
    SINCOS(r[1], sy, cy);
    m[5] = -sx;
    m[2] = MUL(sy, cx);
    m[4 + 4] = 0;
    m[8] = MUL(cy, cx);
    SINCOS(r[2], sz, cz);
    m[3] = MUL(sz, cx);
    m[4] = MUL(cz, cx);
    t = MUL(sy, sx);
    u = MUL(t, sz);
    m[0] = MUL(cy, cz) + u;
    m[1] = -MUL(cy, sz) + MUL(t, cz);
    t = MUL(cy, sx);
    m[7] = MUL(sy, sz) + MUL(t, cz);
    m[6] = -MUL(sy, cz) + MUL(t, sz);
    return m;
}
