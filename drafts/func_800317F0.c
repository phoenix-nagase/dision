#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

#include "psyq/inline_c.h"

extern s32 func_80083F40(s32, s32, s32);

s32 func_800317F0(s32 *a0, s32 *a1, s16 *out)
{
    MATRIX m;
    VECTOR v;
    s32 x, y, z, len, a, b, sh;

    func_800308F0((SVECTOR *)(a0 + 4), &m);
    gte_SetRotMatrix(&m);
    x = (a0[0] - a1[0]) >> 12;
    y = (a0[1] - a1[1]) >> 12;
    z = (a0[2] - a1[2]) >> 12;
    a = (x < 0 ? -x : x) + (y < 0 ? -y : y) + (z < 0 ? -z : z);
    len = 0x100000;
    if (a <= 0xAFFF) {
        len = func_80083F40(x, y, z);
    }
    v.vx = x;
    v.vy = y;
    v.vz = z;
    ApplyRotMatrixLV(&v, &v);
    x = v.vx;
    y = v.vy;
    z = v.vz;
    a = (x < 0 ? -x : x) + (z < 0 ? -z : z);
    b = 0x100000;
    if (a <= 0x57FFF) {
        sh = 0;
        if (a > 0xAFFF) {
            sh = 3;
        }
        b = func_80083F40(x >> sh, 0, z >> sh) << sh;
    }
    out[0] = func_80030D54(y, b);
    out[1] = -func_80030D54(x, -z);
    out[2] = -func_80030D54(x, y);
    a = out[1];
    if (a < 0) {
        a = -a;
    }
    if (a > 0x1000) {
        len = -len;
    }
    return len;
}
