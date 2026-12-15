/* claude-sonnet-5-5, round 3 of 6: size differs: retail 372, built 320 (93 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern s16 D_800104AC[];

void func_80030A68(SVECTOR *r, MATRIX *m)
{
    int x = r->vx & 0x3FFF;
    int z = r->vz & 0x3FFF;
    int y = r->vy & 0x3FFF;
    int cx = D_800104AC[x + 0x1000];
    int cz = D_800104AC[z + 0x1000];
    int sy = D_800104AC[y];
    int sz = D_800104AC[z];
    int sx = D_800104AC[x];
    int cy = D_800104AC[y + 0x1000];
    int t3, a2, t1, a0;

    m->m[0][2] = (cx * sy) >> 14;
    m->m[1][0] = (cx * sz) >> 14;
    m->m[1][1] = (cx * cz) >> 14;
    t3 = cy * sz;
    a2 = cy * cz;
    m->m[2][2] = (cy * cx) >> 14;
    m->m[1][2] = -sx;
    t1 = sy * cz;
    a0 = sy * sz;
    m->m[0][1] = (t1 - t3) >> 14;
    m->m[2][0] = (a0 - t1) >> 14;
    m->m[2][1] = (a0 + t3) >> 14;
    m->m[0][0] = (a2 + a0) >> 14;
}
