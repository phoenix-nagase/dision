/* claude-sonnet-5-5, round 5 of 7: size differs: retail 376, built 312 (93 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern s16 D_800104AC[];

void func_80030BDC(u16 *a0, s16 *a1)
{
    int x, y, z;
    int sx, cx, sy, cy, sz, cz;

    x = a0[0] & 0x3FFF;
    y = a0[1] & 0x3FFF;
    z = a0[2] & 0x3FFF;
    cx = D_800104AC[x + 0x1000];
    cy = D_800104AC[y + 0x1000];
    cz = D_800104AC[z + 0x1000];
    sx = D_800104AC[x];
    sy = D_800104AC[y];
    sz = D_800104AC[z];

    a1[1] = -(cy * sz) >> 14;
    a1[6] = -(cx * sy) >> 14;
    a1[7] = sx;
    a1[8] = (cx * cy) >> 14;
    a1[4] = (cz * cy) >> 14;
    a1[3] = (sz * sy * sx >> 14) + (cz * cx) >> 14;
    a1[0] = (cz * cx - ((sz * sy >> 14) * sx >> 14)) >> 14;
    a1[5] = 0;
    a1[2] = 0;
}
