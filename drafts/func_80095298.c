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

#define q ((Unk1F80001C *)(a2 * 8 + (s32)a1))
void func_80095298(Unk1F800000_962B8 *a0, Unk1F80001C *a1, int a2)
{
    int n;
    int i;
    int c0;
    int c1;
    int col;
    int b0;
    int b1;
    int col4;
    u_long *p;
    Unk1F80001C *w;

    n = 0;
    c0 = a1->f7C[a2];
    c1 = a1->f7C[a2 + 1];
    for (i = 0; i < 4; i++, c0 >>= 2, c1 >>= 2)
    {
        b0 = c0 & 0xF;
        if (((c0 | c1) & 3) == 3)
        {
            a1->f114[n++] = a1->fE8[i].w;
        }
        b1 = c1 & 0xF;
        if (b0 == 9)
        {
            a1->f114[n++] = q->f2C[4][1];
        }
        if (b1 == 9)
        {
            a1->f114[n++] = q->f54[0][1];
        }
        if (b1 == 6)
        {
            a1->f114[n++] = q->f54[0][0];
        }
        if (b0 == 6)
        {
            a1->f114[n++] = q->f2C[4][0];
        }
    }
    if (n >= 3)
    {
        col = a1->gradient[a2];
        col4 = col | 0x28000000;
        col |= 0x20000000;
        do
        {
            if (n >= 4)
            {
                p = a0->f4;
                a0->f4 = p + 6;
                p[0] = ((u_long)(p + 6) << 8 >> 8) | 0x05000000;
                p[1] = col4;
                p[2] = a1->f114[0];
                w = (Unk1F80001C *)(n * 4 + (s32)a1);
                p[3] = w->f114[-3];
                p[4] = w->f114[-1];
                p[5] = (&w->f114[-3])[1];
                n -= 2;
            }
            if (n == 3)
            {
                p = a0->f4;
                a0->f4 = p + 5;
                p[0] = ((u_long)(p + 5) << 8 >> 8) | 0x04000000;
                p[1] = col;
                p[2] = a1->f114[0];
                p[3] = a1->f114[1];
                p[4] = a1->f114[2];
                break;
            }
        } while (n >= 3);
    }
}
