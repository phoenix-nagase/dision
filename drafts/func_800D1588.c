#include "common.h"
#include "psyq/libgpu.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"

#define OVL2_GS ((Ovl2Gs *)D_80112DC4)

POLY_FT4 *func_800D1588(int x, int y, Ovl2TexRect *s, int abr, POLY_FT4 *p)
{
    POLY_FT4 *q;

    q = p;
    setlen(q, 9);
    setcode(q, 0x2E);
    q->x0 = x;
    q->y0 = y;
    q->x1 = s->w + (x - 1);
    q->y1 = y;
    q->x2 = x;
    q->y2 = s->h + (y - 1);
    q->x3 = s->w + (x - 1);
    q->y3 = s->h + (y - 1);
    p++;
    q->u0 = (((s->x % 64) << 16) >> 14);
    q->v0 = s->y % 256;
    q->u1 = (u8)(((u8 *)s)[4] - 1) + ((((s->x % 64) << 16) >> 14));
    q->v1 = s->y % 256;
    q->u2 = (((s->x % 64) << 16) >> 14);
    q->v2 = s->y % 256 + (((u8 *)s)[6] - 1);
    q->u3 = (u8)(((u8 *)s)[4] - 1) + ((((s->x % 64) << 16) >> 14));
    q->v3 = s->y % 256 + (((u8 *)s)[6] - 1);
    q->r0 = 0x80;
    q->g0 = 0x80;
    q->b0 = 0x80;
    q->clut = 0x55A;
    q->tpage = ((abr & 3) << 5) | (((s->y & 0x100) << 16) >> 20) | ((s->x & 0x3FF) >> 6) | ((s->y & 0x200) << 2);
    addPrim(OVL2_GS->f8 + 4, q);
    return p;
}
