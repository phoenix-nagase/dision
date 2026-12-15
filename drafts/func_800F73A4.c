#include "common.h"
#include "psyq/libgpu.h"
typedef struct { short x0, y0, x1, y1, x2, y2, x3, y3; u8 r, g, b, abe; } SrcL4;
typedef struct { short x0, y0, x1, y1, x2, y2; int pad; u8 r0, g0, b0, abe; u8 r1, g1, b1, p1; u8 r2, g2, b2, p2; } SrcG3;
POLY_G3 *func_800F73A4(SrcG3 *s, POLY_G3 *p, u_long *ot)
{
    POLY_G3 *q = p;
    p++;
    setlen(q, 6);
    setcode(q, 0x30);
    q->code = s->abe ? 0x32 : 0x30;
    q->r0 = s->r0; q->g0 = s->g0; q->b0 = s->b0;
    q->r1 = s->r1; q->g1 = s->g1; q->b1 = s->b1;
    q->r2 = s->r2; q->g2 = s->g2; q->b2 = s->b2;
    q->x0 = s->x0; q->y0 = s->y0; q->x1 = s->x1; q->y1 = s->y1; q->x2 = s->x2; q->y2 = s->y2;
    addPrim(ot, q);
    return p;
}
