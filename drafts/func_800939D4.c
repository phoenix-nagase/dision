#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/inline_c.h"
#include "psyq/libetc.h"

extern s16 D_800B7104[][2];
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
u_long *func_800939D4(u_long *ot, u_long *prim, int a2)
{
    u_long *p1;
    u_long *p2;
    int h1;
    int h2;
    int y;
    int yb;
    int b;
    int i;
    u_long *o;
    u_long tag;

    if (a2 <= 0)
    {
        return prim;
    }
    i = a2 >> 2;
    if (a2 >= 0x1000)
    {
        a2 = 0x1000;
    }
    else
    {
        a2 = D_800B7104[i][0];
    }
    h1 = (a2 << 5) >> 12;
    h2 = (a2 * 48) >> 12;
    b = 0xF0 - h2;
    yb = (D_800BCE60->f4 != 0) << 8;
    prim[0] = 0x02000000;
    y = yb + h1;
    prim[1] = ((y & 0x3FF) << 10) | 0xE3000000;
    prim[2] = (((y + (b - h1) - 1) & 0x3FF) << 10) | 0xE400013F;
    p2 = prim + 6;
    prim[0] = ot[0xFFF] | 0x02000000;
    ot[0xFFF] = (u_long)prim << 8 >> 8;
    p1 = prim + 3;
    p1[0] = ((u_long)p2 << 8 >> 8) | 0x02000000;
    p1[1] = (yb << 10) | 0xE3000000;
    p1[2] = ((yb + 0xEF) << 10) | 0xE400013F;
    p2[0] = 0x06000000;
    p2[1] = 0x60000000;
    p2[4] = 0x60000000;
    ((s16 *)p2)[10] = 0;
    ((s16 *)p2)[4] = 0;
    ((s16 *)p2)[5] = 0;
    ((s16 *)p2)[11] = b;
    p2[3] = (h1 << 16) | 0x140;
    p2[6] = (h2 << 16) | 0x140;
    o = ot + 1;
    addPrims_l(o, p1, p2, tag);
    return prim + 13;
}
