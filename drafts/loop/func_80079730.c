/* claude-sonnet-5-5, round 3 of 6: 23 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

void func_80079730(s32 *a, s32 *b, int mode)
{
    Unk800BCE54 *g;
    Unk800BCE54_28 *p;
    s32 *d;
    s32 *e;

    if (a == 0) goto fail;
    if (mode == 0) goto fail;
    g = D_800BCE54;
    p = g->f28;
    p->f134 = a[0];
    d = &p->f134;
    d[1] = a[1];
    d[2] = a[2];
    ((u16 *)d)[8] = ((u16 *)a)[8];
    ((u16 *)d)[9] = ((u16 *)a)[9];
    ((u16 *)d)[10] = ((u16 *)a)[10];
    p->f14C = b[0];
    e = &p->f14C;
    e[1] = b[1];
    e[2] = b[2];
    p = g->f28;
    if (p->f15C == 0) {
        p->f15E = 1;
    }
    D_800BCE54->f28->f15C = mode;
    return;
fail:
    D_800BCE54->f28->f15C = 0;
}
