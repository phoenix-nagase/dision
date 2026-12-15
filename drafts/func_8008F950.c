#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

Unk800BCF90 *D_800BCF90;
Unk800BCEB0 *D_800BCEB0;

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

u_long *func_8008F950(u_long *ot, u_long *prim, u_long *a2)
{
    u_long *p;
    u_long *last;
    u_long tag;
    s32 f;
    s32 x;
    u_long v;

    prim[0] = ((u_long)(prim + 2) << 8 >> 8) | 0x01000000;
    prim[1] = 0xE6000001;
    f = D_800BCE60->f4 == 0;
    f <<= 8;
    p = prim + 2;
    if (a2 != 0) {
        p = prim + 5;
        prim[2] = ((u_long)(prim + 5) << 8 >> 8) | 0x02000000;
        prim[3] = (((f + 0x100) & 0x100) << 11) | 0xE5000000;
        prim[4] = 0;
    }
    for (x = 0; x < 0x140; x += 0x100) {
        p[0] = ((u_long)(p + 6) << 8 >> 8) | 0x05000000;
        p[1] = ((f & 0x100) >> 4) | (((x & 0x3FF) >> 6) | 0x100) | ((f & 0x200) << 2) | 0xE1000200;
        p[2] = 0x66838383;
        p[3] = x;
        *(u16 *)(p + 4) = 0;
        p[5] = 0x00F00100;
        p += 6;
    }
    if (a2 != 0) {
        last = p;
        p[0] = 0x02000000;
        p[2] = 0;
        v = a2[0];
        p[1] = (v & 0x7FF) | (((v << 5) >> 21) << 11) | 0xE5000000;
        p += 3;
    } else {
        last = p - 6;
    }
    addPrims_l(ot, prim, last, tag);
    return p;
}
