/* claude-sonnet-5-5, round 1 of 4: size differs: retail 376, built 308 (94 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern s16 D_800104AC[];

void func_800308F0(SVECTOR *arg0, MATRIX *arg1)
{
    int x = (u16)arg0->vx & 0x3FFF;
    int y = (u16)arg0->vy & 0x3FFF;
    int z = (u16)arg0->vz & 0x3FFF;
    int sx = D_800104AC[x];
    int cx = D_800104AC[x + 0x1000];
    int sy = D_800104AC[y];
    int cy = D_800104AC[y + 0x1000];
    int sz = D_800104AC[z];
    int cz = D_800104AC[z + 0x1000];

    arg1->m[0][0] = (cy * cz) >> 12;
    arg1->m[0][1] = (cy * sz) >> 12;
    arg1->m[0][2] = -sy >> 2;
    arg1->m[1][0] = (cx * sz) >> 12;
    arg1->m[1][1] = (cx * cz) >> 12;
    arg1->m[1][2] = (sx * cy) >> 12;
    arg1->m[2][0] = (sx * sz) >> 12;
    arg1->m[2][1] = (sx * cz) >> 12;
    arg1->m[2][2] = (cx * cy) >> 12;
}
