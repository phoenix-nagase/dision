#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "ovl2/international_draw.h"

void doubleMenuMatrixY(MATRIX *m)
{
    m->m[1][0] = (u_short)m->m[1][0] * 2;
    m->m[1][1] = (u_short)m->m[1][1] * 2;
    m->m[1][2] = (u_short)m->m[1][2] * 2;
}

int clipMenuRectangle(MenuDrawRect *r, MenuEntry16 *e)
{
    switch (e->mode) {
    case 0:
        return 1;
    case 1:
        if (e->value <= e->start)
            return 0;
        if (e->value <= e->middle) {
            r->x = (r->x - e->originX) * (e->value - e->start) / (e->middle - e->start) + e->originX;
            if (r->y != e->originY)
                r->y = (r->y - e->originY) / __builtin_abs(r->y - e->originY) + e->originY;
            else
                r->y = e->originY;
            r->w = r->w * (e->value - e->start) / (e->middle - e->start);
            r->h = 2;
            return 1;
        } else if (e->value < e->end) {
            r->y = (r->y - e->originY) * (e->value - e->middle) / (e->end - e->middle) + e->originY;
            r->h = r->h * (e->value - e->middle) / (e->end - e->middle);
            return 1;
        }
        return 1;
    case 2:
        if (e->value <= e->start)
            return 0;
        if (e->value < e->middle) {
            /* Retail divides even at the origin, unlike the mode 1 Y path. */
            r->x = (r->x - e->originX) / __builtin_abs(r->x - e->originX) + e->originX;
            r->y = (r->y - e->originY) * (e->value - e->start) / (e->middle - e->start) + e->originY;
            r->w = 1;
            r->h = r->h * (e->value - e->start) / (e->middle - e->start);
            return 1;
        } else if (e->value < e->end) {
            r->x = (r->x - e->originX) * (e->value - e->middle) / (e->end - e->middle) + e->originX;
            r->w = r->w * (e->value - e->middle) / (e->end - e->middle);
            return 1;
        }
        return 1;
    case 3:
        if (e->value <= e->start)
            return 0;
        if (e->value < e->middle) {
            r->x = (r->x - e->originX) * (e->value - e->start) / (e->middle - e->start) + e->originX;
            r->y = (r->y - e->originY) * (e->value - e->start) / (e->middle - e->start) + e->originY;
            /* Only width uses the end threshold in this mode. */
            r->w = r->w * (e->value - e->start) / (e->end - e->start);
            r->h = r->h * (e->value - e->start) / (e->middle - e->start);
            return 1;
        }
        return 1;
    case 4:
        return e->value >= e->end;
    }
    return 1;
}

int placeMenuQuad(POLY_FT4 *p, MenuDrawRect *r, MenuEntry8 *e, int index)
{
    SVECTOR rot;
    VECTOR trans;
    MATRIX m;
    SVECTOR v[4];
    VECTOR out[4];
    long flag;

    if (!index) {
        p->x0 = r->x;
        p->y0 = r->y;
        p->x1 = r->x + r->w;
        p->y1 = r->y;
        p->x2 = r->x;
        p->y2 = r->y + r->h;
        p->x3 = r->x + r->w;
        p->y3 = r->y + r->h;
        return 2;
    }
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = e->angle % 4096;
    trans.vx = e->originX;
    trans.vy = e->originY;
    trans.vz = 0;
    RotMatrix(&rot, &m);
    func_800A6ED8(&m, &trans);
    doubleMenuMatrixY(&m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    {
        short left = r->x, top = r->y, right = r->x + r->w - 2, bottom = r->y + r->h - 2;
        v[0].vx = left - e->originX;
        v[0].vy = top - e->originY;
        v[0].vz = 0;
        v[1].vx = right - e->originX;
        v[1].vy = top - e->originY;
        v[1].vz = 0;
        v[2].vx = left - e->originX;
        v[2].vy = bottom - e->originY;
        v[2].vz = 0;
        v[3].vx = right - e->originX;
        v[3].vy = bottom - e->originY;
        v[3].vz = 0;
    }
    RotTrans(&v[0], &out[0], &flag);
    RotTrans(&v[1], &out[1], &flag);
    RotTrans(&v[2], &out[2], &flag);
    RotTrans(&v[3], &out[3], &flag);
    p->x0 = out[0].vx;
    p->y0 = out[0].vy;
    p->x1 = out[1].vx;
    p->y1 = out[1].vy;
    p->x2 = out[2].vx;
    p->y2 = out[2].vy;
    p->x3 = out[3].vx;
    p->y3 = out[3].vy;
    return 1;
}
