/* claude-sonnet-5-5, round 1 of 4: 85 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern void func_80031CD8(int *a, void *b);

typedef struct {
    int *p0;
    int *p1;
    int pad;
    short *sv;
} Sa;

void func_80079DAC(Sa *a, int *b, int *c)
{
    int v[3];
    MATRIX m;
    SVECTOR s;
    short *sv;

    v[0] = a->p1[0] - a->p0[0];
    v[1] = a->p1[1] - a->p0[1];
    v[2] = a->p1[2] - a->p0[2];
    func_80031CD8(v, c + 4);
    func_80030778((SVECTOR *)(c + 4), &m);
    gte_SetRotMatrix(&m);
    sv = a->sv;
    s.vx = sv[0] + (b[0] >> 6);
    s.vy = sv[1] + (b[1] >> 6);
    s.vz = sv[2] + (b[2] >> 6);
    gte_ldv0(&s);
    gte_rtv0();
    gte_stlvnl(v);
    c[0] = (v[0] << 6) + a->p0[0];
    c[1] = (v[1] << 6) + a->p0[1];
    c[2] = (v[2] << 6) + a->p0[2];
}
