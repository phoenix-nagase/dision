#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/inline_c.h"
#include "psyq/libetc.h"

int D_800BD0C8;
Unk800BCF90 *D_800BCF90;
Unk800BCE48 *D_800BCE48;
int D_800BCE30;
int D_800BCE34;
RECT D_800BCE38;
Unk800BCE54 *D_800BCE54;
extern s16 D_800B6DD4[];
/* The game's own form of addPrims: the three address bytes of a tag moved
   with one lwl or swl, the length byte left alone. */
#define getaddr_l(p, t) __asm__ volatile("lwl %0, 2(%1)" : "=r"(t) : "r"(p))
#define setaddr_l(p, t) __asm__ volatile("swl %0, 2(%1)" : : "r"(t), "r"(p) : "memory")
#define addPrims_l(ot, p0, p1, t_) \
    { \
        u_long u_; \
        getaddr_l(ot, t_); \
        u_ = (u_long)(p0) << 8; \
        setaddr_l(p1, t_); \
        setaddr_l(ot, u_); \
    }

u_long *func_80093C90(u_long *ot, u_long *prim, int a2);
void func_8009211C(VECTOR *a0, s32 *a1, VECTOR *a2, int a3);
int func_80092014(VECTOR *a0, VECTOR *a1);
#include "psyq/libgte.h"
void func_8009757C(Unk8009757C *out, s16 *src, int a2)
{
    int c;
    int neg;
    int i;
    int x;
    int y;
    int flag;
    int p;
    int q;

    if (a2 < 9)
    {
        c = rcos(a2 * 100);
        a2 = a2 * 508;
    }
    else
    {
        c = rcos(0x35E);
        a2 = 0x1000;
    }
    neg = -c;
    c -= c >> 2;
    for (i = 0; i < 24; i++, out++)
    {
        y = a2 * -src[1];
        x = a2 * -src[0];
        q = y >> 12;
        q &= 0xFFFF;
        p = x >> 12;
        p <<= 16;
        p = q | p;
        gte_mtc2(p, 0);
        gte_mtc2(c, 1);
        q = y >> 16;
        p >>= 20;
        gte_rtps_b();
        src += 2;
        out->f8 = q;
        out->fA = p;
        gte_cfc2_n(flag, 31);
        if (flag < 0)
        {
            out->f0 = -1;
            continue;
        }
        gte_swc2o(out, 14, 4);
        gte_mtc2(neg, 1);
        gte_nccs();
        out->f0 = func_800965D4((short *)&out->f4);
        gte_swc2o(out, 22, 12);
    }
    *out = out[-24];
}
