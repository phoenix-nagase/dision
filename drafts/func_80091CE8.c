#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/inline_c.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"

/* Used by this file alone; defined in another. */
int D_800BD0C8;
Unk800BCF90 *D_800BCF90;
Unk800BCE48 *D_800BCE48;
int D_800BCE30;
int D_800BCE34;
RECT D_800BCE38;
Unk800BCE54 *D_800BCE54;
extern s16 D_800B6DD4[];
extern Unk800B445C D_800B445C[];
extern Unk800B445C D_800B44B0[];
extern Unk800B445C D_800B44EC[];
extern Unk800B445C D_800B457C[];
extern s32 D_800B7104[];

/* GTE operations as this unit has them, without the nops of the library's macros. */
#define gte_gpf12_b() __asm__ volatile("gpf 1")
#define gte_rtpt_b() __asm__ volatile("rtpt")
#define gte_gpf12() __asm__ volatile("nop\n\tnop\n\tgpf 1")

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

u_long *func_800916A8(u_long *prim, Unk80091A70 *a1, Unk80091CE8 *a2);
u_long *func_80091A70(u_long *prim, Unk80091A70 *a1, Unk80091CE8 *a2);
int func_80030EB8(int a0);
extern int abs(int);
#define QUAD(p) \
    p = prim; \
    prim += 9; \
    p[0] = ((u_long)prim << 8 >> 8) | 0x08000000

/* The translation's half of the library's gte_ReadRotMatrix. */
#define gte_ReadRotMatrix_tr(r0) __asm__ volatile( \
    "cfc2 $12, $5\n\tcfc2 $13, $6\n\tcfc2 $14, $7\n\t" \
    "sw $12, 20(%0)\n\tsw $13, 24(%0)\n\tsw $14, 28(%0)" \
    : : "r"(r0) : "$12", "$13", "$14", "memory")
/* One depth for the three vertices, and no Z translation. */
#define gte_ldvz3(m0) __asm__ volatile( \
    "lhu $8, %0\n\tnop\n\tmtc2 $8, $1\n\tmtc2 $8, $3\n\tmtc2 $8, $5\n\tctc2 $0, $7" \
    : : "m"(m0) : "$8")


/* addPrims_l with its own temporary, declared after the shifted address. */
#define addPrims_lu(ot, p0, p1) \
    { \
        u_long u_; \
        u_long t_; \
        getaddr_l(ot, t_); \
        u_ = (u_long)(p0) << 8; \
        setaddr_l(p1, t_); \
        setaddr_l(ot, u_); \
    }

void func_80091CE8(u_long *ot, Unk80091CE8 *a1, Unk80091CE8 *a2, Unk80091A70 *a3)
{
    int x;
    int y;
    int len;
    u_long *prim;
    u_long *p;
    Unk1F800000_962B8 *sp;

    x = *(s16 *)&a1->f8[0].f4 - *(s16 *)&a2->f8[0].f4;
    y = ((s16 *)&a1->f8[0].f4)[1] - ((s16 *)&a2->f8[0].f4)[1];
    a3->f20 = ratan2(-x, y);
    len = func_80083F40(x, y, 0);
    sp = (Unk1F800000_962B8 *)0x1F800000;
    gte_ReadRotMatrix(a3);
    gte_ReadRotMatrix_tr(a3);
    gte_ldvz3(sp->f1A);
    prim = sp->f4;
    x = a1->f0 - a2->f0;
    if (abs(x) >= len)
    {
        if (x >= 0)
        {
            prim = func_80091A70(prim, a3, a1);
        }
        else
        {
            prim = func_80091A70(prim, a3, a2);
        }
    }
    else
    {
        y = func_80030EB8((x << 14) / len);
        a3->f24 = (y >> 2) + 0x400;
        prim = func_800916A8(prim, a3, a1);
        a3->f24 = 0x400 - (y >> 2);
        a3->f20 += 0x800;
        prim = func_800916A8(prim, a3, a2);
        len = a1->f8[0].f0 & a2->f8[0].f0;
        if (!(len & a1->f8[1].f0 & a2->f8[2].f0))
        {
            QUAD(p);
            x = a1->f8[0].f4;
            y = a2->f8[0].f4;
            p[2] = x;
            p[4] = y;
            x = a1->f8[1].f4;
            y = a2->f8[2].f4;
            p[6] = x;
            p[8] = y;
            x = a1->f4;
            y = a2->f4;
            p[5] = p[7] = 0x20202;
            p[1] = ((u_long)x << 8 >> 8) | 0x3A000000;
            p[3] = y;
        }
        if (!(len & a1->f8[2].f0 & a2->f8[1].f0))
        {
            QUAD(p);
            x = a1->f8[0].f4;
            y = a2->f8[0].f4;
            p[2] = x;
            p[4] = y;
            x = a1->f8[2].f4;
            y = a2->f8[1].f4;
            p[6] = x;
            p[8] = y;
            x = a1->f4;
            y = a2->f4;
            p[5] = p[7] = 0x20202;
            p[1] = ((u_long)x << 8 >> 8) | 0x3A000000;
            p[3] = y;
        }
    }
    p = prim - 9;
    if (sp->f4 != prim)
    {
        addPrims_lu(ot, sp->f4, p);
        sp->f4 = prim;
    }
    gte_SetRotMatrix(a3);
    gte_ctc2z(5);
    gte_ctc2z(6);
}
