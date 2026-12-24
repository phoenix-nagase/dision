/* Earlier trial before updating the packet types. claude-sonnet-5-5, round 3 of 6: size differs: retail 312, built 264 (57 word(s) differ word by word) */
#include "common.h"
#include "psyq/inline_c.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern void SetGeomOffset(int, int);

u_long *func_800364C4(u_long *a0, u_long *a1)
{
    SVECTOR rot;
    MATRIX m;
    int t;
    int s;
    int v1, v2;
    int r;

    t = gameDisplayState->f20;
    s = (u16)angleSinTable[((u32)t << 1) & 0x3FFE];
    rot.vx = s;
    rot.vy = s;
    rot.vz = s;
    buildYxzRotationQ12(&rot, &m);

    gte_SetRotMatrix(&m);

    v1 = (u16)angleSinTable[((u32)t << 3) & 0x3FF8];
    t = (u32)t << 4;
    v2 = (u16)angleSinTable[t & 0x3FFF];
    rot.vy = (s16)s >> 1;
    rot.vx = (s16)v1 >> 1;
    rot.vz = (s16)v2 >> 1;
    gte_ldtr(rot.vx, rot.vy, rot.vz);
    r = rcos(t);
    r = (r >> 6) + 0x12C;
    SetGeomScreen(r);
    SetGeomOffset(0xA0, 0x78);
    return drawProjectedDotField(a0, a1);
}
