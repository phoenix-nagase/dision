/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 136, built 128 (32 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"

typedef struct { int pad0, pad1, count; } Ctl;
typedef struct { int pad0; unsigned char f4, f5, f6; int x, y, z, pad3; } Rec;

extern Ctl *D_800BCFE0;
extern Rec D_800BCFE4[];

int func_80043E74(int a0, int a1, int a2, int a3)
{
    Ctl *c;
    Rec *r;

    c = D_800BCFE0;
    r = &D_800BCFE4[c->count];
    r->f4 = 0;
    r->f5 = 0xFF;
    r->f6 = 0;
    r->x = a0;
    r->y = a1;
    r->z = a3;
    c->count = c->count + 1;
    r++;
    r->f4 = 0;
    r->f5 = 0xFF;
    r->f6 = 0;
    r->x = a0;
    r->y = a2;
    r->z = a3;
    c->count = c->count + 1;
    return c->count;
}
