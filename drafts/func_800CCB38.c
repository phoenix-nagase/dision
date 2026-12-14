#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
extern int abs(int);

TILE *func_800CCB38(u_long *ot, TILE *p)
{
    s32 t;

    setTile(p);
    p->x0 = 0x6E;
    p->y0 = 0xE5;
    p->w = 8;
    p->h = 16;
    t = abs(D_800BCE60->f20 % 120 - 60);
    p->r0 = t * -29 / 60 + 0xE5;
    p->g0 = t * -132 / 60 + 0xE4;
    p->b0 = t * -198 / 60 + 0xDE;
    addPrim(ot, p);
    return p + 1;
}
