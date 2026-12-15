#include "common.h"
#include "ovl2/structs.h"
#include "psyq/libgpu.h"

typedef struct {
    short x, y;
    char pad4[0x10];
    short x5, y5;
} Unk801018D8_V;

POLY_G4 *func_801018D8(void *arg0, Unk801018D8_V *v, int n, POLY_G4 *p)
{
    unsigned int *ot;
    int i;
    Unk801018D8_V *u;
    short c0, c1;
    int w;

    ot = *(unsigned int **)((char *)arg0 + 8);
    i = 1;
    u = (Unk801018D8_V *)((char *)v + 4);
    c0 = 0x40 - (n << 6) / 15;
    c1 = 0x40 - ((n + 1) << 6) / 15;
    do {
        i++;
        w = c0 | (c0 << 8) | (c0 << 16);
        *(int *)&p->r0 = w;
        *(int *)&p->r1 = w;
        w = c1 | (c1 << 8) | (c1 << 16);
        *(int *)&p->r2 = w;
        *(int *)&p->r3 = w;
        *(int *)&p->x0 = (v->y << 16) | (unsigned short)v->x;
        *(int *)&p->x1 = (u->y << 16) | (unsigned short)u->x;
        *(int *)&p->x2 = (v->y5 << 16) | (unsigned short)v->x5;
        *(int *)&p->x3 = (u->y5 << 16) | (unsigned short)u->x5;
        u = (Unk801018D8_V *)((char *)u + 4);
        p->code = 0x3A;
        *(unsigned int *)p = *ot | 0x08000000;
        *ot = ((unsigned int)p << 8) >> 8;
        p++;
    } while (i < 5);
    return p;
}
