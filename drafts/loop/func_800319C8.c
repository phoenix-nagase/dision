/* claude-sonnet-5-5, round 2 of 5: size differs: retail 492, built 464 (118 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

int func_800319C8(VECTOR *a, VECTOR *b, short *out)
{
    SVECTOR sv;
    MATRIX m;
    VECTOR v;
    int x, y, z, d, s4, sh, a1, t;

    sv.vx = ((short *)a)[8];
    sv.vy = ((short *)a)[9];
    sv.vz = 0;
    func_800308F0(&sv, &m);
    SetRotMatrix(&m);
    x = (a->vx - b->vx) >> 12;
    y = (a->vy - b->vy) >> 12;
    z = (a->vz - b->vz) >> 12;
    d = abs(x) + abs(y) + abs(z);
    s4 = 0x100000;
    if (d <= 0xAFFF) {
        s4 = func_80083F40(x, y, z);
    }
    v.vx = x;
    v.vy = y;
    v.vz = z;
    ApplyRotMatrixLV(&v, &v);
    x = v.vx;
    y = v.vy;
    z = v.vz;
    d = abs(x) + abs(z);
    a1 = 0x100000;
    if (d <= 0x57FFF) {
        sh = 3;
        if (d <= 0xAFFF)
            sh = 0;
        a1 = func_80083F40(x >> sh, 0, z >> sh) << sh;
    }
    out[0] = func_80030D54(y, a1);
    out[1] = -func_80030D54(x, -z);
    t = func_80030D54(x, y);
    out[2] = -t;
    if (abs(out[1]) > 0x1000)
        s4 = -s4;
    return s4;
}
