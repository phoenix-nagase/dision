/* claude-sonnet-5-5, round 2 of 5: size differs: retail 376, built 384 (95 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern s16 D_800104AC[];

void func_80030778(SVECTOR *arg0, MATRIX *arg1)
{
    int x = arg0->vx & 0x3FFF;
    int z = arg0->vz & 0x3FFF;
    int y = arg0->vy & 0x3FFF;
    int cx = D_800104AC[x + 0x1000];
    int cz = D_800104AC[z + 0x1000];
    int sy = D_800104AC[y];
    int sz = D_800104AC[z];
    int sx = D_800104AC[x];
    int cy = D_800104AC[y + 0x1000];
    int a, b, c, d;

    arg1->m[0][2] = (cx * sy) >> 16;
    arg1->m[1][0] = (cx * sz) >> 16;
    arg1->m[1][1] = (cx * cz) >> 16;
    a = cy * sz;
    b = cy * cz;
    arg1->m[2][2] = (cy * cx) >> 16;
    c = sy * cz;
    d = sy * sz;
    arg1->m[1][2] = -sx >> 2;
    arg1->m[0][1] = (sx * (c >> 14) - a) >> 16;
    arg1->m[2][0] = (sx * (d >> 14) - b) >> 16;
    arg1->m[2][1] = (sx * (b >> 14) + d) >> 16;
    arg1->m[0][0] = (a + sx * (a >> 14)) >> 16;
}
