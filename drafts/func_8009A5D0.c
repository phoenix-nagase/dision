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
int func_8009A5D0(VECTOR *a0, VECTOR *a1, VECTOR *out, int a3)
{
    VECTOR va;
    VECTOR vb;
    VECTOR vc;
    Unk8009A484 s;
    Unk8009A484 *p;
    Unk800BCE54_244 *q;
    s16 *grid;
    int r;
    int x;
    int z;
    int y;
    s16 gx;
    s16 gz;

    q = &D_800BCE54->f244;
    grid = (s16 *)q->f4;
    va.vx = a0->vx >> 12;
    va.vy = a0->vy >> 12;
    va.vz = a0->vz >> 12;
    vb.vx = a0->vx >> 12;
    vb.vy = a0->vy >> 12;
    vb.vz = a0->vz >> 12;
    vc.vx = a1->vx >> 12;
    vc.vy = a1->vy >> 12;
    vc.vz = a1->vz >> 12;
    gx = (va.vx >> 11) + 0x80;
    gz = (va.vz >> 11) + 0x80;
    x = va.vx & 0x7FF;
    z = va.vz & 0x7FF;
    if (gx < 0)
    {
        gx &= 7;
    }
    if (gz < 0)
    {
        gz &= 7;
    }
    if (gx >= 0x100)
    {
        gx = (gx & 7) | 0xF8;
    }
    if (gz >= 0x100)
    {
        gz = (gz & 7) | 0xF8;
    }
    gz = *(s16 *)((gz << 9) + ((gx << 1) + (s32)grid)) & 0x1FF;
    if (gz != 0)
    {
        p = &s;
        p->f0 = -x + 0x400;
        y = a0->vy;
        p->f4 = -z + 0x400;
        p->f8 = gz;
        p->f2 = -y >> 12;
        s.f14 = 0x200000;
        va.vx = (a1->vx - a0->vx) >> 12;
        va.vy = (a1->vy - a0->vy) >> 12;
        va.vz = (a1->vz - a0->vz) >> 12;
        r = func_80099894(&va, out, a3, q->f8, &s);
        out->vx += a0->vx;
        out->vy += a0->vy;
        out->vz += a0->vz;
        return r;
    }
    out->vx = a0->vx;
    out->vy = a0->vy;
    out->vz = a0->vz;
    return 0x7FFFFFFF;
}
