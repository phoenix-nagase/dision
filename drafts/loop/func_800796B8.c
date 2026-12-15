/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 120, built 116 (30 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern void *D_800BCE54;

typedef struct {
    int w0, w4, w8;
    unsigned short h10, h12, h14;
} T_796B8;

typedef struct {
    int w0, w4, w8;
} T2_796B8;

void func_800796B8(T_796B8 *p, T2_796B8 *q)
{
    T_796B8 *d = (T_796B8 *)((char *)*(void **)&D_800BCE54 + 0x28);
    T2_796B8 *e = (T2_796B8 *)((char *)d + 0x18);

    d->w0 = p->w0;
    d->w4 = p->w4;
    d->w8 = p->w8;
    d->h10 = p->h10;
    d->h12 = p->h12;
    d->h14 = p->h14;

    e->w0 = q->w0;
    e->w4 = q->w4;
    e->w8 = q->w8;
}
