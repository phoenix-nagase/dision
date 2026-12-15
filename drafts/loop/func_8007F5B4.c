/* claude-sonnet-5-5, round 6 of 7: size differs: retail 596, built 592 (71 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

typedef struct { int pad[2]; int v[3]; int pad2[3]; } GE;
typedef struct {
    int f0, f4, f8;
    char pad0C[8];
    int f14;
    char pad18[0x1000 - 0x18];
    int f1018;
    int f101C;
    GE e[64];
    int f1820[3];
    int f182C;
    int f1830[3];
    int pad183C;
    int f1840;
    int f1844;
    int f1848;
} GS;
GS *D_800BD0B8;
extern int func_8007F1D4(int);
extern void func_800796B8(int *, int *);
extern void func_80079730(int *, int *, int);

int func_8007F5B4(void)
{
    int a0, s0, s1, i, k;

    if (!(D_800BD0B8->f1018 < D_800BD0B8->f0)) return 1;
    s0 = D_800BD0B8->f1840;
    a0 = D_800BD0B8->f101C;
    D_800BD0B8->f1018 = D_800BD0B8->f1018 + 1;
    D_800BD0B8->f14 = 0;
    do {
        if (!(a0 < D_800BD0B8->f8)) a0 = D_800BD0B8->f4;
        a0 = func_8007F1D4(a0);
    } while (D_800BD0B8->f14 == 0);
    D_800BD0B8->f101C = a0;
    if (s0 != D_800BD0B8->f1840) {
        D_800BD0B8->f1848 = 0x96;
        if (s0 == -1) D_800BD0B8->f1844 = D_800BD0B8->f1840;
    }
    if (D_800BD0B8->f1848) D_800BD0B8->f1848 = D_800BD0B8->f1848 - 1;
    else D_800BD0B8->f1844 = D_800BD0B8->f1840;
    {
        Unk800BCE4C **e = D_800BCE5C;
        Unk800BCE4C *q = e[0];
        int x = q->f8.vx, y = q->f8.vy, z = q->f8.vz;
        GS *g = D_800BD0B8;
        GE *p = &g->e[0];
        int px = p->v[0], py = p->v[1], pz = p->v[2];
        px -= x;
        py -= y;
        g->f1820[0] = px;
        g->f1820[1] = py;
        pz -= z;
        k = g->f1844;
        g->f1820[2] = pz;
        if (k >= 0) {
            Unk800BCE4C *r = e[k];
            int rx = r->f8.vx, ry = r->f8.vy, rz = r->f8.vz;
            GE *pe = &g->e[k];
            rx = pe->v[0] - rx;
            rz = pe->v[2] - rz;
            g->f1830[0] = rx;
            g->f1830[2] = rz;
            g->f1830[1] = pe->v[1] - ry;
        }
    }
    for (i = 0; i < 0x40; i++)
        func_8002759C((int *)D_800BCE5C[i], (int *)&D_800BD0B8->e[i], 8);
    func_800796B8((int *)&(*D_800BCE5C)->f8, D_800BD0B8->f1820);
    s1 = 0;
    k = D_800BD0B8->f1844;
    s0 = s1;
    if (k >= 0) {
        Unk800BCE4C *q = D_800BCE5C[k];
        s1 = (int)&q->f8;
        if (k < 0x20 || q->f48 == 0x23 || q->f48 == 0x24 || q->f48 == 0x2B)
            s0 = 1;
        else if (q->f48 == 0x3D)
            s0 = 1;
        else
            s0 = 2;
    }
    func_80079730((int *)s1, D_800BD0B8->f1830, s0);
    return 0;
}
