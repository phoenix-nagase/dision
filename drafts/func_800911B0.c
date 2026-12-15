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
#include "psyq/libgpu.h"
u_long *func_800911B0(Unk80090A74 *a0, u_long *ot, u_long *a2)
{
    POLY_FT4 *prim = (POLY_FT4 *)a2;
    int s;
    int lim;
    int k;
    int z;
    int x;
    int y;
    int h;
    u_long *o;

    s = a0->fC;
    if (s < 0)
    {
        return (u_long *)prim;
    }
    {
        lim = (s16)D_800BCE54->f28->f24;
        k = lim * 20;
        lim >>= 1;
        gte_ldrgbdir(0x2E838383);
        gte_ldfc0();
        do
        {
            if (s != 0)
            {
                z = a0->fA;
                x = a0->f4;
                if (lim < z)
                {
                    y = x >> 16;
                    x = (s16)x;
                    if (abs(x) < 0xAB && abs(y) < 0x83)
                    {
                        if (s < 0x1C)
                        {
                            s = (0x1C - s) << 7;
                        }
                        else
                        {
                            s = 0;
                        }
                        gte_lddp(s);
                        o = (u_long *)((z >> 3) * 4 + (s32)ot);
                        prim->tag = *o | 0x09000000;
                        *o = (u_long)prim << 8 >> 8;
                        gte_dpcs_b();
                        z = k / z;
                        if (z < 2)
                        {
                            z = 2;
                        }
                        h = z >> 1;
                        x -= h;
                        y -= h;
                        prim->x1 = prim->x3 = x + z;
                        prim->y2 = prim->y3 = y + z;
                        *(s16 *)&prim->u2 = 0x7FE0;
                        prim->x0 = prim->x2 = x;
                        prim->y0 = prim->y1 = y;
                        *(s32 *)&prim->u0 = 0x451660E0;
                        *(s32 *)&prim->u1 = 0x003860FF;
                        *(s16 *)&prim->u3 = 0x7FFF;
                        gte_strgbo(prim, 4);
                        prim++;
                    }
                }
            }
            a0++;
            s = a0->fC;
        } while (s >= 0);
    }
    return (u_long *)prim;
}
