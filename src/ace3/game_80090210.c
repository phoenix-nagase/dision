#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/inline_c.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "ace3/packets.h"

/* Used by this file alone; defined in another. */
int D_800BD0C8;
Unk800BCF90 *D_800BCF90;
Unk800BCE48 *D_800BCE48;
int D_800BCE30;
int D_800BCE34;
RECT D_800BCE38;
Unk800BCE54 *D_800BCE54;
extern Unk800B445C D_800B445C[];
extern Unk800B445C D_800B44B0[];
extern Unk800B445C D_800B44EC[];
extern Unk800B445C D_800B457C[];

#define SET_LIGHT_IR(r, g, b) { gte_mtc2(r, 9); gte_mtc2(g, 10); gte_mtc2(b, 11); }

/* Rotate the light direction into the player frame and interpolate the
   selected colour. Cases 0 and 1 share both colour and attenuation. */
void func_80090210(int arg0, unsigned arg1, char *arg2)
{
    MATRIX *m;
    MATRIX *save;
    int y, z, a, b, u;
    if (arg0 < 0 || arg1 >= 6) return;
    save = (MATRIX *)(arg2 + 0x50);
    gte_ReadRotMatrix(save);
    gte_ReadRotMatrix_tr(save);
    m = (MATRIX *)(arg2 + 0x70);
    func_80030778(&D_800BCE5C[0]->f18, m);
    gte_SetRotMatrix(m);
    gte_mtc2(0xFF9C0000, 0);
    gte_mtc2(0xF38, 1);
    gte_rtv0();
    gte_mfc2(u, 25);
    gte_mfc2(y, 26);
    gte_mfc2(z, 27);
    D_800BCE54->f78.vx = u;
    D_800BCE54->f78.vy = y;
    D_800BCE54->f78.vz = z;
    gte_SetRotMatrix(save);
    switch (arg1) {
    case 0:
    case 1:
        SET_LIGHT_IR(0xA00, 0x600, 0x300);
        u = arg0 << 11;
        break;
    case 2:
        SET_LIGHT_IR(0xE00, 0x800, 0x200);
        u = arg0 << 11;
        break;
    case 3:
        SET_LIGHT_IR(0x800, 0x600, 0xA00);
        u = arg0 << 10;
        break;
    case 4:
        SET_LIGHT_IR(0x200, 0x400, 0xE00);
        u = arg0 << 10;
        break;
    case 5:
        SET_LIGHT_IR(0x200, 0xC00, 0x200);
        u = arg0 << 8;
        break;
    }
    gte_lddp(u);
    gte_ldfc0();
    gte_cfc2(a, 17);
    gte_cfc2(b, 18);
    a >>= 16;
    a <<= 16;
    gte_intpl_b();
    b &= 0xffff;
    gte_mfc2(u, 25);
    gte_mfc2(y, 26);
    gte_mfc2(z, 27);
    a |= u & 0xffff;
    gte_ctc2(a, 17);
    gte_ctc2(b | (y << 16), 18);
    gte_ctc2(z, 20);
}

#undef SET_LIGHT_IR

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_8009044C);

u_long *func_80090A74(Unk80090A74 *a0, u_long *ot, u_long *prim)
{
    int s;
    int lim;
    int z;
    int xy0;
    int xy1;
    int a;
    int b;
    u_long *o;
    int d;

    s = a0->fC;
    if (s < 0)
    {
        return prim;
    }
    gte_ldfc0();
    gte_ldrgbdir(0x52000000);
    lim = (s16)D_800BCE54->f28->f24 >> 2;
    do
    {
        if (s != 0 && lim < (z = a0->f8))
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
            gte_mtc2(0x6433D, 20);
            gte_mtc2(0x14CFBF, 21);
            xy0 = a0->f0;
            xy1 = a0->f4;
            gte_dpct_b();
            a = xy0 >> 16;
            b = xy1 >> 16;
            if ((a > 0x78 && b > 0x78) || (a < -0x78 && b < -0x78))
            {
                goto skip; /* FAKE(goto): both rejections share the read of MAC1 below */
            }
            a = (s16)xy0;
            b = (s16)xy1;
            if ((a > 0xA0 && b > 0xA0) || (a < -0xA0 && b < -0xA0))
            {
                goto skip;
            }
            prim[2] = xy0;
            prim[4] = xy1;
            xy0 = a0->fA;
            z = (z + xy0) >> 4;
            o = (u_long *)(z * 4 + (s32)ot); /* FAKE(expr): integer arithmetic puts the index first in the addu */
            prim[0] = *o | 0x04000000;
            *o = (u_long)prim << 8 >> 8;
            gte_swc2o(prim, 20, 4);
            gte_swc2o(prim, 21, 12);
            prim += 5;
            goto next;
        skip:
            gte_mfc2(d, 25); /* a read nothing uses: it waits for the GTE */
        }
    next:
        a0++;
        s = a0->fC;
    } while (s >= 0);
    return prim;
}

#define SPH(i) ((s16)((u16 *)sp)[i])

u_long *func_80090BF8(Unk80090A74 *a0, u_long *ot, POLY_FT4 *prim)
{
    s32 *sp;
    int s;
    int k;
    int lim;

    s = a0->fC;
    if (s < 0)
    {
        return (u_long *)prim;
    }
    sp = (s32 *)0x1F800000;
    gte_ldrgbdir(0x2E838383);
    gte_ldfc0();
    lim = (s16)D_800BCE54->f28->f24;
    k = lim << 1;
    lim >>= 2;
    for (;;)
    {
        int z0;
        int z1;
        int w0;
        int w1;
        int x;
        int y;
        u_long *o;

        if (s < 0)
        {
            break;
        }
        if (s != 0)
        {
            z0 = a0->f8;
            z1 = a0->fA;
            if (lim < z0 && lim < z1)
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
                w0 = a0->f0;
                w1 = a0->f4;
                gte_dpcs_b();
                sp[3] = w0;
                w0 = k / z0;
                sp[2] = w1;
                w1 = k / z1;
                if (w0 <= 0)
                {
                    w0 = 1;
                }
                if (w1 <= 0)
                {
                    w1 = 1;
                }
                sp[4] = w1;
                sp[5] = w0;
                gte_strgbo(prim, 4);
                x = SPH(4);
                if (x + w0 > 0xA0 && SPH(6) + w1 > 0xA0)
                {
                    goto next; /* FAKE(goto): every rejection jumps to the step at the end of the body */
                }
                if (x - w0 < -0xA0 && SPH(6) - w1 < -0xA0)
                {
                    goto next;
                }
                y = SPH(5);
                if (y + w0 > 0x78 && SPH(7) + w1 > 0x78)
                {
                    goto next;
                }
                if (y - w0 < -0x78 && SPH(7) - w1 < -0x78)
                {
                    goto next;
                }
                z0 = (z0 + z1) >> 4;
                o = (u_long *)(z0 * 4 + (s32)ot); /* FAKE(expr): integer arithmetic puts the index first in the addu */
                prim->tag = *o | 0x09000000;
                *o = (u_long)prim << 8 >> 8;
                *(s16 *)&prim->u2 = 0x9FB0;
                *(s32 *)&prim->u0 = 0x449660B0;
                *(s32 *)&prim->u1 = 0x003860BF;
                *(s16 *)&prim->u3 = 0x9FBF;
                func_8008DE18(prim, sp);
                prim++;
            }
        }
    next:
        a0++;
        s = a0->fC;
    }
    return (u_long *)prim;
}

u_long *func_80090ED0(Unk80090A74 *a0, u_long *ot, POLY_FT4 *prim)
{
    s32 *sp;
    int s;
    int k;
    int lim;

    s = a0->fC;
    if (s < 0)
    {
        /* FAKE(dead): a read of lim before it is set, in two arms that are the
           same; it raises lim's allocation priority over a0's (s5 against s6). */
        if (lim)
        {
            return (u_long *)prim;
        }
        else
        {
            return (u_long *)prim;
        }
    }
    sp = (s32 *)0x1F800000;
    gte_ldrgbdir(0x2E838383);
    gte_ldfc0();
    lim = (s16)D_800BCE54->f28->f24;
    k = lim * 3;
    lim >>= 2;
    for (;;)
    {
        int z0;
        int z1;
        int w0;
        int w1;
        int x;
        int y;
        u_long *o;

        if (s < 0)
        {
            break;
        }
        if (s != 0)
        {
            z0 = a0->f8;
            z1 = a0->fA;
            if (lim < z0 && lim < z1)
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
                w0 = a0->f0;
                w1 = a0->f4;
                gte_dpcs_b();
                sp[3] = w0;
                w0 = k / z0;
                sp[2] = w1;
                w1 = k / z1;
                if (w0 <= 0)
                {
                    w0 = 1;
                }
                if (w1 <= 0)
                {
                    w1 = 1;
                }
                sp[4] = w1;
                sp[5] = w0;
                gte_strgbo(prim, 4);
                x = SPH(4);
                if (x + w0 > 0xA0 && SPH(6) + w1 > 0xA0)
                {
                    goto next; /* FAKE(goto): every rejection jumps to the step at the end of the body */
                }
                if (x - w0 < -0xA0 && SPH(6) - w1 < -0xA0)
                {
                    goto next;
                }
                y = SPH(5);
                if (y + w0 > 0x78 && SPH(7) + w1 > 0x78)
                {
                    goto next;
                }
                if (y - w0 < -0x78 && SPH(7) - w1 < -0x78)
                {
                    goto next;
                }
                z0 = (z0 + z1) >> 4;
                o = (u_long *)(z0 * 4 + (s32)ot); /* FAKE(expr): integer arithmetic puts the index first in the addu */
                prim->tag = *o | 0x09000000;
                *o = (u_long)prim << 8 >> 8;
                *(s16 *)&prim->u2 = 0x9FC0;
                *(s32 *)&prim->u0 = 0x44D660C0;
                *(s32 *)&prim->u1 = 0x003860CF;
                *(s16 *)&prim->u3 = 0x9FCF;
                func_8008DE18(prim, sp);
                prim++;
            }
        }
    next:
        a0++;
        s = a0->fC;
    }
    return (u_long *)prim;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_800911B0);

u_long *func_80091370(Unk80090A74 *a0, u_long *ot, POLY_FT4 *prim)
{
    s32 *sp;
    int s;
    int k;
    int lim;

    s = a0->fC;
    if (s < 0)
    {
        /* FAKE(dead): a read of lim before it is set, in two arms that are the
           same; it raises lim's allocation priority over a0's (s5 against s6). */
        if (lim)
        {
            return (u_long *)prim;
        }
        else
        {
            return (u_long *)prim;
        }
    }
    sp = (s32 *)0x1F800000;
    gte_ldrgbdir(0x2E838383);
    gte_ldfc0();
    lim = (s16)D_800BCE54->f28->f24;
    k = lim * 6;
    lim >>= 2;
    for (;;)
    {
        int z0;
        int z1;
        int w0;
        int w1;
        int x;
        int y;
        u_long *o;

        if (s < 0)
        {
            break;
        }
        if (s != 0)
        {
            z0 = a0->f8;
            z1 = a0->fA;
            if (lim < z0 && lim < z1)
            {
                if (s < 0xE)
                {
                    s = (0xE - s) << 8;
                }
                else
                {
                    s = 0;
                }
                gte_lddp(s);
                w0 = a0->f0;
                w1 = a0->f4;
                gte_dpcs_b();
                sp[3] = w0;
                w0 = k / z0;
                sp[2] = w1;
                w1 = k / z1;
                if (w0 <= 0)
                {
                    w0 = 1;
                }
                if (w1 <= 0)
                {
                    w1 = 1;
                }
                sp[4] = w1;
                sp[5] = w0;
                gte_strgbo(prim, 4);
                x = SPH(4);
                if (x + w0 > 0xA0 && SPH(6) + w1 > 0xA0)
                {
                    goto next; /* FAKE(goto): every rejection jumps to the step at the end of the body */
                }
                if (x - w0 < -0xA0 && SPH(6) - w1 < -0xA0)
                {
                    goto next;
                }
                y = SPH(5);
                if (y + w0 > 0x78 && SPH(7) + w1 > 0x78)
                {
                    goto next;
                }
                if (y - w0 < -0x78 && SPH(7) - w1 < -0x78)
                {
                    goto next;
                }
                z0 = (z0 + z1) >> 4;
                o = (u_long *)(z0 * 4 + (s32)ot); /* FAKE(expr): integer arithmetic puts the index first in the addu */
                prim->tag = *o | 0x09000000;
                *o = (u_long)prim << 8 >> 8;
                *(s16 *)&prim->u2 = 0x9FD0;
                *(s32 *)&prim->u0 = 0x455660D0;
                *(s32 *)&prim->u1 = 0x003860DF;
                *(s16 *)&prim->u3 = 0x9FDF;
                func_8008DE18(prim, sp);
                prim++;
            }
        }
    next:
        a0++;
        s = a0->fC;
    }
    return (u_long *)prim;
}

void func_80091654(u16 *a0)
{
    u32 a;
    u32 b;
    u32 bit;
    u32 m;

    bit = 1;
    a = a0[0];
    if (a != 0)
    {
        b = a0[1];
        m = a;
        do
        {
            if (m & 1)
            {
                if (b & bit)
                {
                    b &= ~bit;
                }
                else
                {
                    a &= ~bit;
                }
            }
            bit <<= 1;
            m >>= 1;
        } while (m != 0);
        a0[0] = a;
        a0[1] = b;
    }
}

/* Takes the next 9-word primitive (a POLY_G4) and links it to the one after. */
#define QUAD(p) \
    p = prim; \
    prim += 9; \
    p[0] = ((u_long)prim << 8 >> 8) | 0x08000000

u_long *func_800916A8(u_long *prim, Unk80091A70 *a1, Unk80091CE8 *a2)
{
    int x;
    int y;
    int v;
    int clip;
    int w;
    u_long *p;

    x = a2->f0;
    y = a2->f8[0].f4;
    if (x == 0)
    {
        a2->f8[0].f0 = func_800965D4((short *)&a2->f8[0].f4);
        a2->f8[1] = a2->f8[2] = a2->f8[0];
        return prim;
    }
    v = a1->f20;
    gte_ctc2(y << 16 >> 16, 5);
    gte_ctc2(y >> 16, 6);
    y = ((s32 *)D_800B7104)[v & 0xFFF];
    gte_mtc2(x, 8);
    gte_mtc2(y << 16 >> 16, 9);
    gte_mtc2(y >> 16, 10);
    gte_gpf12();
    clip = func_800965D4((short *)&a2->f8[0].f4);
    gte_mfc2(y, 25);
    gte_mfc2_n(v, 26);
    w = v & 0xFFFF;
    gte_ctc2(w | (-y << 16), 0);
    gte_ctc2(w, 2);
    gte_ctc2(y << 16, 1);
    gte_ctc2z(3);
    gte_ctc2(0x1000, 4);
    gte_mtc2(0x10000000, 0);
    a2->f8[0].f0 = clip;
    v = a1->f24;
    gte_rtps_b();
    x = ((s32 *)D_800B7104)[(v / 3) & 0xFFF];
    y = ((s32 *)D_800B7104)[(v * 2 / 3) & 0xFFF];
    v = ((s32 *)D_800B7104)[v & 0xFFF];
    a1->f28 = x;
    a1->f2C = y;
    a1->f30 = v;
    gte_swc2o(a1, 14, 0x34);
    gte_lwc2o(a1, 0, 0x28);
    gte_lwc2o(a1, 2, 0x2C);
    gte_lwc2o(a1, 4, 0x30);
    x = *(s16 *)&a1->f28;
    y = *(s16 *)&a1->f2C;
    gte_rtpt_b();
    v = *(s16 *)&a1->f30;
    *(s16 *)&a1->f28 = -x;
    *(s16 *)&a1->f2C = -y;
    *(s16 *)&a1->f30 = -v;
    if (clip != 0)
    {
        a1->f40 = func_800965D4((short *)&a1->f34);
    }
    gte_swc2o(a1, 12, 0x38);
    gte_swc2o(a1, 13, 0x3C);
    gte_swc2o(a2, 14, 0x14);
    gte_lwc2o(a1, 0, 0x28);
    gte_lwc2o(a1, 2, 0x2C);
    gte_lwc2o(a1, 4, 0x30);
    x = func_800965D4((short *)&a2->f8[1].f4);
    gte_rtpt_b();
    a2->f8[1].f0 = x;
    if (clip != 0)
    {
        y = func_800965D4((short *)&a1->f38);
        a1->f44 = y;
        y &= clip & x;
        if (y != 0)
        {
            y &= func_800965D4((short *)&a1->f3C);
        }
    }
    if (!(clip & y))
    {
        QUAD(p);
        x = a2->f8[1].f4;
        y = a2->f8[0].f4;
        v = a2->f4;
        p[2] = x;
        p[4] = y;
        p[3] = v;
        x = a1->f3C;
        y = a1->f38;
        p[1] = p[5] = p[7] = 0x3A020202;
        p[6] = x;
        p[8] = y;
    }
    gte_swc2o(a1, 12, 0x3C);
    if (clip != 0)
    {
        clip &= func_800965D4((short *)&a1->f3C);
        x = a1->f40;
        y = a1->f44;
    }
    if (!(clip & x & y))
    {
        QUAD(p);
        x = a1->f38;
        y = a2->f8[0].f4;
        v = a2->f4;
        p[2] = x;
        p[4] = y;
        p[3] = v;
        x = a1->f34;
        y = a1->f3C;
        p[1] = p[5] = p[7] = 0x3A020202;
        p[6] = x;
        p[8] = y;
    }
    gte_swc2o(a1, 13, 0x38);
    gte_swc2o(a2, 14, 0x1C);
    clip &= a2->f8[2].f0 = func_800965D4((short *)&a2->f8[2].f4);
    if (clip == 0 || (clip &= func_800965D4((short *)&a1->f38)) == 0)
    {
        QUAD(p);
        x = a2->f8[2].f4;
        y = a2->f8[0].f4;
        v = a2->f4;
        p[2] = x;
        p[4] = y;
        p[3] = v;
        x = a1->f38;
        y = a1->f3C;
        p[1] = p[5] = p[7] = 0x3A020202;
        p[6] = x;
        p[8] = y;
    }
    return prim;
}

u_long *func_80091A70(u_long *prim, Unk80091A70 *a1, Unk80091CE8 *a2)
{
    int x;
    int y;
    int v;
    u_long *p;
    int i;
    int clip;
    int k;
    s32 *w;
    s32 *t2;
    s32 *q;

    x = a2->f0;
    y = a2->f8[0].f4;
    if (x == 0)
    {
        return prim;
    }
    v = a1->f20;
    gte_ctc2(y << 16 >> 16, 5);
    gte_ctc2(y >> 16, 6);
    y = ((s32 *)D_800B7104)[v & 0xFFF];
    gte_mtc2(x, 8);
    gte_mtc2(y << 16 >> 16, 9);
    gte_mtc2(y >> 16, 10);
    p = prim;
    a1->f28 = 0x10000000;
    gte_gpf12_b();
    clip = func_800965D4((short *)&a2->f8[0].f4);
    gte_mfc2(y, 25);
    gte_mfc2_n(v, 26);
    v &= 0xFFFF;
    gte_ctc2(v | (-y << 16), 0);
    gte_ctc2(v, 2);
    gte_ctc2(y << 16, 1);
    gte_ctc2z(3);
    gte_ctc2(0x1000, 4);
    a1->f2C = 0x0EC8061F;
    a1->f30 = 0x0B500B50;
    for (i = 0; i < 8; i++)
    {
        gte_lwc2o(a1, 0, 0x28);
        gte_lwc2o(a1, 2, 0x2C);
        gte_lwc2o(a1, 4, 0x30);
        x = a2->f4;
        y = a2->f8[0].f4;
        gte_rtpt_b();
        p[1] = 0x3A030303;
        p[5] = 0x30303;
        p[7] = 0x30303;
        p[3] = x;
        p[4] = y;
        if (i & 1)
        {
            q = (s32 *)D_800B7104;
            t2 = q + 0x200;
            k = (i + 1) * 0x100;
            x = q[k];
            w = q + 0x100;
            y = w[k];
            w = t2;
            v = w[k];
            a1->f28 = x;
            a1->f2C = y;
            a1->f30 = v;
        }
        else
        {
            x = *(s16 *)&a1->f28;
            y = *(s16 *)&a1->f2C;
            v = *(s16 *)&a1->f30;
            *(s16 *)&a1->f28 = -x;
            *(s16 *)&a1->f2C = -y;
            *(s16 *)&a1->f30 = -v;
        }
        if (clip != 0)
        {
            gte_swc2o(a1, 12, 0x34);
            gte_swc2o(a1, 13, 0x38);
            gte_swc2o(a1, 14, 0x3C);
            x = clip;
            x &= func_800965D4((short *)&a1->f34);
            if (x != 0)
            {
                x &= func_800965D4((short *)&a1->f38);
                if (x != 0)
                {
                    x &= func_800965D4((short *)&a1->f3C);
                    if (x != 0)
                    {
                        continue;
                    }
                }
            }
            x = a1->f34;
            y = a1->f38;
            v = a1->f3C;
            p[2] = x;
            p[6] = y;
            p[8] = v;
        }
        else
        {
            gte_swc2o(p, 12, 8);
            gte_swc2o(p, 13, 0x18);
            gte_swc2o(p, 14, 0x20);
        }
        p[0] = ((u_long)(p + 9) << 8 >> 8) | 0x08000000;
        p += 9;
    }
    return p;
}

/* One depth for the three vertices, and no Z translation. */
#define gte_ldvz3(m0) __asm__ volatile( \
    "lhu $8, %0\n\tnop\n\tmtc2 $8, $1\n\tmtc2 $8, $3\n\tmtc2 $8, $5\n\tctc2 $0, $7" \
    : : "m"(m0) : "$8")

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

int func_80092014(VECTOR *a0, VECTOR *a1)
{
    int x;
    int y;
    int z;
    int bx;
    int by;

    x = a0->vx;
    y = a0->vy;
    z = a0->vz;
    gte_mtc2(x, 9);
    gte_mtc2(y, 10);
    gte_mtc2(z, 11);
    bx = a1->vx;
    by = a1->vy;
    gte_sqr0_b();
    x = x * bx;
    bx = by * y;
    bx = x + bx + a1->vz * z;
    gte_mfc2(x, 25);
    gte_mfc2(y, 26);
    gte_mfc2(z, 27);
    x = x + y + z;
    gte_mtc2(x, 30);
    if (x <= 0)
    {
        return 0x7FFFFFFF;
    }
    gte_mfc2_n(y, 31);
    y &= 0xFE;
    if (y < 0x18)
    {
        x >>= 0x18 - y;
    }
    else
    {
        x <<= y - 0x18;
    }
    x = D_800B6DD4[x - 0x40];
    y = (0x1F - y) >> 1;
    x = (x << y) >> 12;
    return bx / x;
}

void func_8009211C(VECTOR *a0, s32 *a1, VECTOR *a2, int a3)
{
    gte_lddp(a3);
    gte_ldlvl(a0);
    gte_ldfc_v(a1);
    gte_intpl();
    gte_stlvnl(a2);
}

int func_80092168(VECTOR *a0, VECTOR *a1, int near, VECTOR *work)
{
    int z0;
    int z1;
    int t;
    int i;

    z0 = a0->vz;
    z1 = a1->vz;
    if (z0 < near)
    {
        if (z1 >= near)
        {
            goto clip; /* FAKE(goto): the first test's passing case jumps into the second's clip */
        }
        return 0;
    }
    else if (z1 < near)
    {
    clip:
        t = ((near - z0) << 12) / (z1 - z0);
        if (z0 < z1)
        {
            func_8009211C(a0, (s32 *)a1, a0, t);
        }
        else
        {
            func_8009211C(a0, (s32 *)a1, a1, t);
        }
    }
    gte_cfc2(z0, 26);
    work[0].vx = 0xB8;
    work[0].vy = 0x90;
    work[0].vz = z0;
    work[1].vx = -0xB8;
    work[1].vy = 0x90;
    work[1].vz = z0;
    work[2].vx = -0xB8;
    work[2].vy = -0x90;
    work[2].vz = z0;
    work[3].vx = 0xB8;
    work[3].vy = -0x90;
    work[3].vz = z0;
    for (i = 0; i < 4; i++)
    {
        OuterProduct0(&work[i], &work[(i + 1) & 3], &work[4]);
        z0 = func_80092014(&work[4], a0);
        z1 = func_80092014(&work[4], a1);
        if (z0 < 0)
        {
            if (z1 >= 0)
            {
                goto clip2;
            }
            return 0;
        }
        else if (z1 < 0)
        {
        clip2:
            t = (z0 << 12) / (z0 - z1);
            if (z0 < z1)
            {
                func_8009211C(a0, (s32 *)a1, a0, t);
            }
            else
            {
                func_8009211C(a0, (s32 *)a1, a1, t);
            }
        }
    }
    return 1;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_8009236C);

void func_80092850(u16 *a0)
{
    u32 m;
    char *p;
    void *q;
    void *sp;

    m = a0[0];
    p = (char *)a0 + 4;
    if (m != 0)
    {
        q = (void *)0x1F80001C;
        sp = (void *)0x1F800000;
        gte_ReadRotMatrix((MATRIX *)0x1F800118);
        do
        {
            if (m & 1)
            {
                func_8009236C(sp, q, p);
            }
            m >>= 1;
            p += 0x1C;
        } while (m != 0);
    }
}

void func_800928F4(Unk800928F4 *a0)
{
    Unk800BCF90_1098 *e;
    RECT *r;
    int t;
    int s;

    if (a0->f0 != 0)
    {
        t = a0->f6;
        if (t >= 0x31)
        {
            a0->f0 = 0;
            return;
        }
        a0->f6 = t + 1;
        if (t >= 4 && t <= 16)
        {
            if (t < 8)
            {
                s = (8 - t) << 8;
            }
            else
            {
                s = (t - 8) << 6;
            }
            func_80083054(a0->f20, a0->f14, s, 2);
        }
        if (t >= 4 && t <= 8)
        {
            r = (RECT *)0x1F800000;
            r->x = -160;
            r->y = -120;
            r->w = 0x140;
            r->h = 0xF0;
            D_800BCE54->f14 = func_80093B2C(D_800BCE54->f10 + 2, D_800BCE54->f14, (u_long *)0x1F800000, (0x400 >> (t - 4)) + 0x100);
        }
        if (t == 9)
        {
            e = (Unk800BCF90_1098 *)func_8007FDB4(&D_800BCF90->f33C0, 1, 6);
            if (e != 0)
            {
                e->f0 = 0;
                e->f2 = (rand() & 7) + 0x3C;
                e->f4 = a0->f8;
                e->f8 = a0->fC;
                e->fC = a0->f10;
                e->f10 = 0x400;
                e->f12 = 0;
                e->f14 = 1;
                e->f16 = (rand() & 0xFF) + 0x7D0;
            }
        }
        if (t >= 0x10)
        {
            s = (0x30 - t) << 5;
            D_800BCE54->f14 = func_80084474(D_800BCE54->f10 + 2, D_800BCE54->f14, s + (rand() & 0x1FF));
        }
    }
}

void func_80092AB8(void)
{
    int i;

    for (i = 0; i < 3; i++)
    {
        D_800BCF90->f600.f0[i] &= ~D_800BCF90->f600.fA8C[i];
        D_800BCF90->f600.fA8C[i] = 0;
    }
    D_800BCF90->f33C0 = 0;
    D_800BCF90->f3964 = 0;
    D_800BCF90->f3B28 = 0;
}

Unk800BCF90_60C *func_80092B04(void)
{
    int i;
    int bit;
    u32 m;
    Unk800BCF90_60C *e;
    Unk800BCF90_600 *q;

    q = &D_800BCF90->f600;
    for (i = 0; i < 3; i++)
    {
        m = q->f0[i];
        if (m != -1)
        {
            bit = 1;
            e = q->fC[i];
            while (m & bit)
            {
                bit <<= 1;
                e++;
            }
            q->f0[i] = m | bit;
            q->fA8C[i] |= bit;
            return e;
        }
    }
    return 0;
}

void func_80092B80(void *arg)
{
    Unk80093324 *p;
    Unk800BCF90_1098 *e;
    int s;
    int x;
    int y;
    int z;
    int vx;
    int vy;
    int vz;

    s = ((Unk80093324 *)arg)->fA;
    x = ((Unk80093324 *)arg)->fC + ((s * ((rand() & 0xFF) - 0x80)) >> 3);
    y = ((Unk80093324 *)arg)->f10 + ((s * ((rand() & 0xFF) - 0x80)) >> 3);
    z = ((Unk80093324 *)arg)->f14 + ((s * ((rand() & 0xFF) - 0x80)) >> 3);
    p = arg;
    /* FAKE(var): the parameter is reused for the slot, as retail's registers have it */
    arg = func_8007FDB4((s32 *)&D_800BCF90->f600, 3, 7);
    if (arg != 0)
    {
        ((Unk800BCF90_1098 *)arg)->f2 = 10;
        ((Unk800BCF90_1098 *)arg)->f0 = 0;
        ((Unk800BCF90_1098 *)arg)->f4 = x;
        ((Unk800BCF90_1098 *)arg)->f8 = y;
        ((Unk800BCF90_1098 *)arg)->fC = z;
        ((Unk800BCF90_1098 *)arg)->f16 = 0;
        ((Unk800BCF90_1098 *)arg)->f18 = 0x100;
        ((Unk800BCF90_1098 *)arg)->f1A = (s * ((rand() & 0x3F) + 0x4E)) >> 12;
    }
    if (((*(u32 *)p >> 13) & 1) && (rand() & 1))
    {
        e = (Unk800BCF90_1098 *)func_8007FDB4(&D_800BCF90->f1098, 10, 7);
        if (e != 0)
        {
            vx = (u16)p->f4 << 16;
            vy = (u16)p->f6 << 16;
            vz = (u16)p->f8 << 16;
            e->f0 = 0;
            e->f2 = (rand() & 7) + 0x14;
            e->f18 = 0;
            e->f1A = (rand() & 7) + 0xC;
            e->f4 = x + (vx >> 16);
            e->f8 = y + (vy >> 16);
            e->fC = z + (vz >> 16);
            e->f10 = (vx >> 17) + (rand() & 0xFF) - 0x80;
            e->f12 = (vy >> 17) + (rand() & 0xFF) - 0x80;
            e->f14 = (vz >> 17) + (rand() & 0xFF) - 0x80;
            e->f16 = 0x188;
        }
    }
}

void func_80092D90(Unk80093324 *a0)
{
    Unk800BCF90_1098 *e;
    Unk800BCF90_1098 *e2;
    int s;
    int x;
    int y;
    int z;
    int vx;
    int vy;
    int vz;

    if (((*(s32 *)&D_800BCE54->fC + a0->f2) & 1) == 0)
    {
        s = a0->fA;
        x = a0->fC + ((s * ((rand() & 0xFF) - 0x80)) >> 2);
        y = a0->f10 + ((s * ((rand() & 0xFF) - 0x80)) >> 2);
        z = a0->f14 + ((s * ((rand() & 0xFF) - 0x80)) >> 2);
        if (((*(u32 *)a0 >> 14) & 1) && (rand() & 3))
        {
            e = (Unk800BCF90_1098 *)func_8007FDB4((s32 *)&D_800BCF90->f600, 3, 7);
            if (e != 0)
            {
                e->f2 = 10;
                e->f0 = 0;
                e->f4 = x;
                e->f8 = y;
                e->fC = z;
                e->f16 = 0;
                e->f18 = 0x100;
                e->f1A = (s * ((rand() & 0x3F) + 0x3A)) >> 12;
            }
        }
        e = (Unk800BCF90_1098 *)func_8007FDB4((s32 *)&D_800BCF90->f600, 3, 7);
        if (e != 0)
        {
            e->f0 = -3;
            e->f2 = 0x28;
            e->f4 = x;
            e->f8 = y;
            e->fC = z;
            e->f16 = 0;
            e->f18 = 0x210;
            e->f1A = (s * ((rand() & 0x7F) + 0x4C)) >> 12;
        }
        if (((*(u32 *)a0 >> 13) & 1) && (rand() & 1))
        {
            e2 = (Unk800BCF90_1098 *)func_8007FDB4(&D_800BCF90->f1098, 10, 7);
            if (e2 != 0)
            {
                vx = (u16)a0->f4 << 16;
                vy = (u16)a0->f6 << 16;
                vz = (u16)a0->f8 << 16;
                e2->f0 = 0;
                e2->f2 = (rand() & 7) + 0x14;
                e2->f18 = 0;
                e2->f1A = (rand() & 7) + 0xC;
                e2->f4 = x + (vx >> 16);
                e2->f8 = y + (vy >> 16);
                e2->fC = z + (vz >> 16);
                e2->f10 = (vx >> 17) + (rand() & 0xFF) - 0x80;
                e2->f12 = (vy >> 17) + (rand() & 0xFF) - 0x80;
                e2->f14 = (vz >> 17) + (rand() & 0xFF) - 0x80;
                e2->f16 = 0x188;
            }
        }
    }
}

void func_80093040(Unk8009351C *a0)
{
    Unk800BCF90_60C *e;
    int s;

    if (((*(s32 *)&D_800BCE54->fC + a0->f2) & 3) == 0)
    {
        s = a0->fA;
        e = (Unk800BCF90_60C *)func_8007FDB4((s32 *)&D_800BCF90->f600, 3, 7);
        if (e != 0)
        {
            e->f0 = 0x500000;
            e->f4 = a0->fC + ((s * ((rand() & 0x3F) - 0x20)) >> 1);
            e->f8 = a0->f10 + ((s * ((rand() & 0x3F) - 0x20)) >> 1);
            e->fC = a0->f14 + ((s * ((rand() & 0x3F) - 0x20)) >> 1);
            e->f10 = (s * ((rand() & 0x3F) - 0x20)) >> 12;
            e->f12 = -(s * 0x90) >> 12;
            e->f14 = (s * ((rand() & 0x3F) - 0x20)) >> 12;
            e->f16 = 0x80;
            e->f18 = 0x210;
            e->f1A = (s * ((rand() & 0x3F) + 0x58)) >> 12;
        }
    }
}

void func_8009319C(Unk80093324 *a0)
{
    Unk800BCF90_1098 *e;
    int t;
    int s;
    int x;
    int y;
    int z;

    if ((*(s32 *)&D_800BCE54->fC & 1) == 0)
    {
        e = (Unk800BCF90_1098 *)func_8007FDB4((s32 *)&D_800BCF90->f600, 3, 7);
        if (e != 0)
        {
            t = a0->f2;
            s = a0->fA;
            e->f0 = t / 1024;
            e->f2 = ((rand() & 0xF) + 0x40) * t / 4096;
            x = a0->f4;
            y = a0->f6;
            z = a0->f8;
            e->f16 = 6;
            e->f10 = x;
            e->f12 = y;
            e->f14 = z;
            x = a0->fC + (x << 9);
            y = a0->f10 + (y << 9);
            z = a0->f14 + (z << 9);
            e->f4 = x + ((((rand() & 0xFF) - 0x80) * s) >> 3);
            e->f8 = y + ((((rand() & 0xFF) - 0x80) * s) >> 3);
            e->fC = z + ((((rand() & 0xFF) - 0x80) * s) >> 3);
            e->f18 = 0x111;
            e->f1A = (((rand() & 0xF) + 0xF0) * s) >> 12;
        }
    }
}

void func_80093324(Unk80093324 *a0, int a1)
{
    Unk800BCF90_1098 *e;
    int x;
    int y;
    int z;

    e = (Unk800BCF90_1098 *)func_8007FDB4(&D_800BCF90->f1098, 10, 7);
    if (e != 0)
    {
        e->f0 = 0;
        x = a0->f4;
        y = a0->f6;
        z = a0->f8;
        e->f10 = x;
        e->f12 = y;
        e->f14 = z;
        e->f4 = a0->fC - (x << 8) - (x << 6);
        e->f8 = a0->f10 - (y << 8) - (y << 6);
        e->fC = a0->f14 - (z << 8) - (z << 6);
        e->f1A = ((rand() & 0x7F) + 0xA0) * a0->fA / 4096;
        if (a1 == 2)
        {
            e->f2 = a0->f2 / 256;
            e->f16 = 0x8C;
            e->f18 = 0xA04;
        }
        else
        {
            e->f2 = a0->f2 * 80 / 4096;
            e->f16 = 0x18D;
            if (a1 == 0)
            {
                e->f18 = 0x1600;
            }
            else
            {
                e->f18 = 0x1603;
            }
        }
    }
}

void func_80093484(Unk8009351C *a0, int a1)
{
    Unk800BCF90_33C0 *e;
    Unk8009351C *s;
    int x;
    int y;
    int z;

    e = func_8007FDB4(&D_800BCF90->f33C0, 1, 6);
    if (e != 0)
    {
        s = a0; /* FAKE(var): retail copies the saved argument to a0 after the call and reads through the copy */
        x = s->fC;
        y = s->f10;
        z = s->f14;
        e->f4 = x;
        e->f8 = y;
        e->fC = z;
        if (a1 != 0)
        {
            x = s->f4;
            e->f14 = 1;
            e->f10 = x;
        }
        else
        {
            e->f14 = 0;
        }
        x = s->f2;
        y = s->fA;
        e->f0 = x | 0x10000000;
        e->f16 = y;
    }
}

void func_8009351C(Unk8009351C *a0, int a1)
{
    Unk800BCF90_60C *e;
    int x;
    int y;

    e = func_80092B04();
    if (e != 0)
    {
        x = a0->fC;
        y = a0->f10;
        e->f4 = x;
        e->f8 = y;
        x = a0->f14;
        y = a0->f4;
        e->fC = x;
        e->f0 = y;
        x = a0->fA;
        e->f16 = 0;
        e->f1A = x;
        if (a1 < 4)
        {
            e->f18 = (a1 & 3) << 8;
        }
        else
        {
            e->f18 = (((a1 & 1) + 1) << 8) | 0x10;
        }
    }
}

void func_800935AC(Unk80093324 *a0, int n, int kind)
{
    Unk800BCF90_60C *e;
    int i;
    int px;
    int py;
    int pz;
    int seed;
    int t;
    int sp;
    int r;
    int rnd;
    int age;
    int a;
    int b;
    int c;

    if (n > 0)
    {
        seed = rand();
        srand(a0->f2);
        px = a0->fC;
        py = a0->f10;
        pz = a0->f14;
        t = a0->f4;
        sp = a0->f6;
        r = a0->fA;
        for (i = 0; i < n; i++)
        {
            rnd = rand();
            if (kind != 0)
            {
                age = t - (i + (rnd & 3));
                rnd = ((rnd >> 2) & 7) + 0x14;
            }
            else
            {
                age = t - (i + (rnd & 1));
                rnd = (rnd & 7) + 8;
            }
            if (age < 0 || age >= rnd)
            {
                rand();
                rand();
                continue;
            }
            e = func_80092B04();
            if (e != 0)
            {
                e->f0 = age | (rnd << 16);
                rnd = rand();
                a = ((rnd & 0x1FF) - 0x100) * sp;
                b = (((rnd >> 2) & 0x1FF) - 0x100) * sp;
                c = (((rnd >> 4) & 0x1FF) - 0x100) * sp;
                e->f16 = 0;
                e->f4 = px + (a << 4);
                e->f8 = py + (b << 4);
                e->fC = pz + (c << 4);
                rnd = rand();
                e->f1A = (r * (((rnd >> 3) & 0x7FF) + 0xC00)) >> 12;
                if (kind != 0)
                {
                    if (kind == 1)
                    {
                        e->f18 = 0x110;
                    }
                    else
                    {
                        e->f18 = 0x210;
                    }
                }
                else if (rnd & 3)
                {
                    e->f18 = 0x100;
                }
                else
                {
                    e->f18 = 0;
                }
            }
        }
        srand(seed);
    }
}

void func_800937D8(Unk80093324 *a0, int n)
{
    Unk800BCF90_1098 *e;
    int i;
    int px;
    int py;
    int pz;
    int t;
    int s;
    int r;
    int rnd;
    int a;
    int b;
    int c;

    if (n > 0)
    {
        px = a0->fC;
        py = a0->f10;
        pz = a0->f14;
        t = a0->f4;
        s = a0->f6;
        r = a0->fA;
        for (i = 0; i < n; i++)
        {
            e = (Unk800BCF90_1098 *)func_8007FDB4(&D_800BCF90->f1098, 10, 7);
            if (e == 0)
            {
                break;
            }
            *(s32 *)&e->f0 = (t + i * 2) << 16;
            rnd = rand();
            a = ((((rnd >> 2) & 0xFF) - 0x80) * s) >> 8;
            b = ((((rnd >> 4) & 0xFF) - 0x80) * s) >> 8;
            c = (((rnd & 0xFF) - 0x80) * s) >> 8;
            e->f16 = 0x188;
            e->f4 = px + (a << 9);
            e->f8 = py + (b << 9);
            e->fC = pz + (c << 9);
            e->f10 = c;
            e->f12 = a - (a >> 2);
            e->f14 = b;
            e->f1A = r * ((rand() & 0xFFF) + 0x800) / 4096;
        }
    }
}

void func_80093944(void *arg)
{
    Unk80093944 *a0 = arg;
    Unk800BCF90_3968 *e;
    int x;
    int y;
    int z;
    int b;
    int c;

    e = func_80082FF0();
    if (e != 0)
    {
        x = a0->f2;
        e->f2 = 3;
        e->f0 = x;
        x = a0->f8;
        y = a0->fC;
        z = a0->f10;
        b = a0->f4;
        c = a0->f6;
        e->f4 = ((x >> 8) << 8) | b;
        e->f8 = ((y >> 8) << 8) | (c & 0xFF);
        e->fC = z;
        x = a0->f14;
        y = a0->f18;
        z = a0->f1C;
        e->f10 = x;
        e->f14 = y;
        e->f18 = z;
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_800939D4);

u_long *func_80093B2C(u_long *ot, u_long *prim, u_long *a2, int a3)
{
    int mode;
    u_long y;

    if (a3 == 0)
    {
        return prim;
    }
    mode = 1;
    if (a3 < 0)
    {
        a3 = -a3;
        mode = 2;
    }
    gte_ldfc0();
    gte_ldrgbdir(0x62FFFFFF);
    gte_lddp(0x1000 - a3);
    prim[0] = *ot | 0x04000000;
    *ot = (u_long)prim << 8 >> 8;
    gte_dpcs_b();
    prim[1] = ((mode & 3) << 5) | 0xE1000200;
    mode = a2[0]; /* FAKE(var): mode reused for the first word; with a variable of its own the compiler knows mode is 1 or 2 and drops the & 3 above */
    y = a2[1];
    prim[3] = mode;
    prim[4] = y;
    gte_strgbo(prim, 8);
    return prim + 5;
}

u_long *func_80093BC4(u_long *ot, u_long *prim, int a2, int a3)
{
    u_long *p;
    s32 *r;

    if (a3 >= 0x1000)
    {
        return prim;
    }
    r = (s32 *)0x1F800000;
    r[0] = 0;
    r[1] = 0x00F00140;
    a3 = 0x1000 - a3;
    if (a2 == 0)
    {
        a3 = -a3;
    }
    D_800BCF90->f5C8 = 1;
    prim = func_80093B2C(ot, prim, (u_long *)0x1F800000, a3);
    p = prim;
    prim += 2;
    p[0] = 0x01000000;
    p[1] = 0xE6000001;
    addPrim(ot, p);
    return prim;
}

u_long *func_80093C90(u_long *ot, u_long *prim, int a2)
{
    u_long *p;

    if (a2 == 0)
    {
        return prim;
    }
    gte_ldrfc(0x30);
    gte_ldgfc(0);
    gte_ldbfc(0);
    gte_ldrgbdir(0x6203135F);
    gte_lddp(0x1000 - a2);
    p = prim;
    prim += 4;
    gte_dpcs_b();
    p[0] = *ot | 0x03000000;
    *ot = (u_long)p << 8 >> 8;
    p[2] = 0xFF88FF60;
    p[3] = 0x00F00140;
    gte_strgbo(p, 4);
    return prim;
}

void func_80093D1C(int x, int y, int z, int flag)
{
    Unk800BCF90_1098 *e;

    if ((flag & 1) && (e = (Unk800BCF90_1098 *)func_8007FDB4((s32 *)&D_800BCF90->f600, 3, 7)) != 0)
    {
        if (rand() & 1)
        {
            e->f0 = -1;
            e->f2 = (rand() & 7) + 0xC;
            e->f4 = x + ((rand() - 0x4000) << 9);
            e->f8 = y;
            e->fC = z + ((rand() - 0x4000) << 9);
            e->f16 = 0;
            e->f18 = 0x100;
            e->f1A = (rand() & 0x1FF) + 0x3E8;
        }
        else
        {
            e->f0 = -1;
            e->f2 = (rand() & 7) + 0x1E;
            e->f4 = x + ((rand() - 0x4000) << 9);
            e->f8 = y;
            e->fC = z + ((rand() - 0x4000) << 9);
            e->f16 = 0;
            e->f18 = 0x210;
            e->f1A = (rand() & 0xFF) + 0x640;
        }
    }
    if ((rand() & 1) && (e = (Unk800BCF90_1098 *)func_8007FDB4(&D_800BCF90->f1098, 10, 7)) != 0)
    {
        e->f0 = 0;
        e->f2 = (rand() & 0xF) + 0x3C;
        e->f4 = x + ((rand() - 0x4000) << 9);
        e->f8 = y - 0x320000;
        e->fC = z + ((rand() - 0x4000) << 9);
        e->f16 = 0x98;
        e->f10 = (rand() & 0xFF) - 0x80;
        e->f14 = (rand() & 0xFF) - 0x80;
        e->f12 = 0;
        e->f18 = 0;
        e->f1A = (rand() & 0xFF) + 0xF0;
    }
    e = (Unk800BCF90_1098 *)func_8007FDB4(&D_800BCF90->f1098, 10, 7);
    if (e != 0)
    {
        e->f0 = 0x1E;
        e->f2 = (rand() & 7) + 0x50;
        e->f4 = x + (((rand() - 0x4000) << 9) >> 1);
        e->f8 = y - 0xC8000;
        e->fC = z + (((rand() - 0x4000) << 9) >> 1);
        e->f16 = 0x98;
        e->f10 = (rand() & 0x7F) - 0x40;
        e->f14 = (rand() & 0x7F) - 0x40;
        e->f12 = 0;
        e->f18 = 0x1E04;
        e->f1A = (rand() & 0x3FF) + 0x7D0;
    }
}

void func_80093FC0(int t)
{
    int a;
    int k;
    int x;
    int y;
    int z;

    if (t < 0xB)
    {
        return;
    }
    if (t < 0x2E0)
    {
        a = rsin(t << 6);
        if (a < 0)
        {
            a = -a;
        }
        if (t >= 0x186)
        {
            a = (a >> 1) + 0x800;
        }
        D_800BCE54->f14 = func_80093C90(D_800BCE54->f10 + 2, D_800BCE54->f14, 0x1000 - a);
        D_800BCF90->f5C8 = 1;
        if (t < 0x187)
        {
            a = rand();
            if (a & 1)
            {
                D_800BCE54->f290 += (a >> 1) & 1;
                D_800BCE54->f292 += (a >> 3) & 7;
            }
            if (t & 1)
            {
                if (t < 0x6F)
                {
                    x = -9500 << 12;
                    y = -2400 << 12;
                    z = 0xFEC78000;
                }
                else if (t < 0xC9)
                {
                    x = 0xFE4A8000;
                    y = 0xFF63C000;
                    z = 0xFF254000;
                }
                else if (t < 0x119)
                {
                    k = ((t - 0xDC) << 12) / 50;
                    x = (-(k * 1000) / 4096 - 16000) << 12;
                    y = (k * 500 / 4096 - 2500) << 12;
                    z = (k * 12000 / 4096 + 55000) << 12;
                }
                else
                {
                    k = ((t - 0x140) << 12) / 40;
                    x = (k * 1000 / 4096 - 18000) << 12;
                    y = (k * 800 / 4096 - 2500) << 12;
                    z = (k * 7000 / 4096 + 63000) << 12;
                }
                func_80093D1C(x, y, z, t >> 1);
            }
        }
    }
}

void func_8009423C(int a0)
{
    Unk800BCF90_36C4 *e;
    Unk800B445C *tbl;
    int n;
    int i;

    switch (a0)
    {
    case 0:
        tbl = D_800B445C;
        n = 7;
        break;
    case 1:
        tbl = D_800B445C;
        n = 5;
        break;
    case 2:
        tbl = D_800B44B0;
        n = 5;
        break;
    case 3:
        tbl = D_800B44EC;
        n = 12;
        break;
    case 4:
        tbl = D_800B457C;
        n = 10;
        break;
    default:
        return;
    }
    for (i = 0; i < n; i++, tbl++)
    {
        e = (Unk800BCF90_36C4 *)func_8007FDB4(&D_800BCF90->f36C4, 1, 5);
        if (e == 0)
        {
            break;
        }
        e->f0 = i * 2 + (rand() & 1);
        e->f2 = 0x7FFF;
        e->f4 = tbl->f0;
        e->f8 = tbl->f4;
        e->fC = tbl->f8;
        e->f10 = func_80089CD8;
    }
}

void func_80094380(int a0)
{
    if (a0 == 500)
    {
        func_8009423C(0);
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_800943A8);

void func_80094718(Unk1F800000_962B8 *a0, Unk1F80001C *a1)
{
    a0->f8 = D_800BCE54->f28->f4 >> 12;
    a0->fC = D_800BCE54->f28->f8 >> 12;
    a0->f10 = D_800BCE54->f28->fC >> 12;
    a0->f14 = D_800BCE54->f28->f14;
    a0->f16 = D_800BCE54->f28->f16;
    a0->f18 = D_800BCE54->f28->f18;
    a0->f1A = D_800BCE54->f28->f24;
    *(s32 *)&a1->f0.vx = (u16)a0->f14;
    a1->f0.vz = a0->f18;
    func_800308F0(&a1->f0, &a1->f8);
    gte_SetRotMatrix(&a1->f8);
    gte_ctc2z(5);
    gte_ctc2z(6);
    gte_ctc2z(7);
    *(s32 *)&a1->f28 = 0;
    a1->fE8[0].v.x = a1->fE8[3].v.x = -160;
    a1->fE8[1].v.x = a1->fE8[2].v.x = 160;
    a1->fE8[0].v.y = a1->fE8[1].v.y = -120;
    a1->fE8[2].v.y = a1->fE8[3].v.y = 120;
    a1->f168 = D_800BCF90->f5C8;
    if ((a1->f168 & 1) || (D_800BCE54->f244.f0->f2 & 0x400))
    {
        a1->f16C = 1;
    }
    else
    {
        a1->f16C = 0;
    }
}

void func_800948A0(Unk1F80001C *a0, int n)
{
    s32 *p;
    s32 *q;
    s32 *z;
    int bad;
    int i;
    int t;

    gte_mtc2z(4);
    gte_mtc2z(5);
    p = a0->f2C[0];
    q = a0->f54[0];
    z = a0->f7C;
    bad = 1;
    for (i = 0; i < n; i++, p += 2, q += 2, z++)
    {
        t = *z;
        gte_lwc2o(p, 0, 0);
        gte_lwc2o(p, 2, 4);
        gte_mtc2(t, 1);
        gte_mtc2(t, 3);
        gte_rtpt();
        if (bad == 0)
        {
            func_8005F2B4(q - 2, q - 1, 0xA0, 0x78);
        }
        gte_cfc2_n(bad, 31);
        bad &= 0x6000;
        if (bad == 0)
        {
            gte_swc2o(p, 12, 0);
            gte_swc2o(p, 13, 4);
            gte_swc2o(q, 12, 0);
            gte_swc2o(q, 13, 4);
            a0->f28 |= 1 << i;
        }
    }
    if (bad == 0)
    {
        func_8005F2B4(q - 2, q - 1, 0xA0, 0x78);
    }
}

void func_800949AC(Unk1F80001C *a0)
{
    s32 *p;
    s32 *out;
    s32 *s;
    s32 *d;
    int i;
    int j;
    int m;

    p = a0->f2C[0];
    out = &a0->f7C[1];
    i = 0;
    m = (s16)a0->f28;
    a0->f7C[0] = 0xAAA;
    for (; m != 0; m >>= 1, i++, p += 2, out++)
    {
        if (i >= 5)
        {
            break;
        }
        *out = 0;
        if (m & 1)
        {
            gte_lwc2o(p, 12, 0);
            gte_lwc2o(p, 13, 4);
            s = &a0->fE8[0].w;
            d = a0->f98[i] - 1;
            for (j = 0; j < 8; j += 2)
            {
                gte_lwc2o(s, 14, 0);
                s++;
                d++;
                gte_nclip_b();
                gte_stopz(d);
                if (*d == 0)
                {
                    *out |= 3 << j;
                }
                else if (*d > 0)
                {
                    *out |= 2 << j;
                }
                else
                {
                    *out |= 1 << j;
                }
            }
            *out |= *out << 8;
        }
    }
    for (i++; i < 7; i++)
    {
        a0->f7C[i] = 0x555;
    }
}

#define PT(i, k) ((s16 *)a1->f2C[i])[k]

int func_80094AC8(Unk1F800000_962B8 *a0, Unk1F80001C *a1)
{
    int h;
    int sh;
    int w;
    int i;
    int x;
    int y;

    h = -a0->fC;
    sh = 2;
    if (h > 0x8FFE)
    {
        sh = 3;
    }
    PT(0, 1) = (h + D_800BCE54->f244.f0->f22 * 2) >> sh;
    PT(1, 1) = (h + D_800BCE54->f244.f0->f20 * 2) >> sh;
    PT(2, 1) = (h + D_800BCE54->f244.f0->f10 * 2) >> sh;
    PT(3, 1) = (h + (D_800BCE54->f244.f0->f10 >> 1)) >> sh;
    PT(4, 1) = h >> sh;
    w = 0x3BFF88 / a0->f1A;
    for (i = 0; i < 5; i++)
    {
        PT(i, 0) = -w;
        PT(i, 2) = w;
        PT(i, 3) = PT(i, 1);
        if (i == 2)
        {
            w >>= 1;
        }
    }
    a1->f7C[0] = a1->f7C[1] = 0x7FFF >> (sh - 1);
    a1->f7C[2] = 0x7800 >> (sh - 1);
    a1->f7C[3] = 0x7800 >> sh;
    if (a1->f170 != 0)
    {
        a1->f110 = 0x6800;
        PT(4, 1) = PT(4, 3) = PT(4, 1) + 0xC00;
    }
    else if (a1->f16C != 0)
    {
        a1->f110 = (D_800BCE54->f28->f28 + D_800BCE54->f28->f2A) >> 1;
        if (a1->f110 < 0x3400)
        {
            PT(4, 0) >>= 1;
            PT(4, 2) >>= 1;
        }
    }
    else
    {
        a1->f110 = 0x6800;
    }
    w = 4;
    if (h < a1->f110)
    {
        gte_mtc2(a1->f110, 9);
        gte_mtc2(h, 10);
        w = 5;
        gte_sqr0_1();
        gte_mfc2(x, 25);
        gte_mfc2(y, 26);
        a1->f7C[4] = func_80083D88(x - y) >> sh;
    }
    return w;
}

void func_80094D10(Unk1F800000_962B8 *a0, Unk1F80001C *a1)
{
    int k;
    int i;
    int c;

    a1->fF8[0] = D_800BCE54->f244.f0->f1C | 0x30303;
    if (a0->fC < -33000)
    {
        func_80094F50((u8 *)&a1->fF8[0], a0->fC);
    }
    k = (D_800BCE54->f244.f0->f3E * 2 - ((s16)a0->f16 >> 1)) & 0x1FFF;
    if (k > 0x1000)
    {
        k = 0x2000 - k;
    }
    a1->fF8[1] = D_800BCE54->f244.f0->f14;
    a1->fF8[2] = D_800BCE54->f244.f0->f24;
    a1->fF8[3] = D_800BCE54->f244.f0->f18;
    a1->fF8[4] = D_800BCE54->f244.f0->f28;
    if (k >= 0x1000)
    {
        a1->fF8[1] = a1->fF8[3];
        a1->fF8[2] = a1->fF8[4];
    }
    else if (k != 0)
    {
        for (i = 1; i < 3; i++)
        {
            if (a1->fF8[i] != a1->fF8[i + 2])
            {
                func_80095018(&a1->fF8[i], a1->fF8[i + 2], k);
            }
        }
    }
    a1->fF8[3] = a1->fF8[4] = D_800BCE54->f244.f0->f8;
    a1->f10C = D_800BCE54->f244.f0->f4;
    if ((a1->f168 & 2) && (k = D_800BCF90->f5CC) != 0)
    {
        gte_mtc2z(6);
        gte_mtc2(k, 8);
        for (i = 0; i < 3; i++)
        {
            k = a1->fF8[i];
            gte_ldir123(0x5B0);
            gte_mtc2((k & 0xFF) << 4, 25);
            k >>= 8;
            gte_mtc2((k & 0xFF) << 4, 26);
            gte_mtc2((k >> 4) & 0xFF0, 27);
            gte_gpl12();
            gte_mfc2_n(c, 22);
            a1->fF8[i] = c;
        }
    }
}

void func_80094F50(u8 *a0, int a1)
{
    if (a1 > -41192)
    {
        gte_ldrgb(a0);
        a1 = (-33000 - a1) >> 1;
    }
    else
    {
        gte_mtc2z(6);
        a1 = 0x1000 - ((-41192 - a1) >> 3);
    }
    gte_lddp(a1);
    a1 = a0[0] - 0x60;
    if (a1 < 0)
    {
        gte_ctc2z(21);
    }
    else
    {
        gte_ldrfc(a1 << 4);
    }
    a1 = a0[1] - 0x60;
    if (a1 < 0)
    {
        gte_ctc2z(22);
    }
    else
    {
        gte_ldgfc(a1 << 4);
    }
    a1 = a0[2] - 0x20;
    if (a1 < 0)
    {
        gte_ctc2z(23);
    }
    else
    {
        gte_ldbfc(a1 << 4);
    }
    gte_dpcs();
    gte_strgb(a0);
}

void func_80095018(s32 *a0, int a1, int a2)
{
    if (a2 > 0)
    {
        if (a2 >= 0x1000)
        {
            *a0 = a1;
            return;
        }
        gte_ldrfc((a1 & 0xFF) << 4);
        a1 >>= 8;
        gte_ldgfc((a1 & 0xFF) << 4);
        gte_ldbfc((a1 >> 4) & 0xFF0);
        gte_ldrgb(a0);
        gte_lddp(a2);
        gte_dpcs();
        gte_strgb(a0);
    }
}

void func_80095074(Unk1F800000_962B8 *a0, Unk1F80001C *a1)
{
    int k;
    int m;
    int col;
    u_long *p;

    if (D_800BCE54->f244.f0->f2 & 0x100)
    {
        k = D_800BCE54->f268->f1C;
        k++;
    }
    else
    {
        k = 0;
    }
    if ((s16)a1->f28 != 0)
    {
        m = (s16)a1->f28;
        if (m & 1)
        {
            func_80095298(a0, a1, 0);
        }
        if (m & 3)
        {
            func_8009546C(a0, a1, 1);
        }
        if (m & 6)
        {
            func_8009546C(a0, a1, 2);
        }
        if (k != 0)
        {
            func_80095CB8(a0, a1, k);
        }
        if (m & 0xC)
        {
            func_8009546C(a0, a1, 3);
        }
        if (m & 8)
        {
            if (a1->f170 != 0)
            {
                a1->fF8[4] = a1->f10C;
                func_8009546C(a0, a1, 4);
            }
            else
            {
                func_80095298(a0, a1, 4);
            }
        }
        if ((m & 0x10) && a1->f16C != 0)
        {
            func_80095298(a0, a1, 5);
        }
    }
    else
    {
        col = ratan2(a0->fC, 0x7FFF) << 2;
        if (col < a0->f14)
        {
            col = a1->fF8[0];
        }
        else
        {
            k = 0;
            if (-a0->fC >= a1->f110)
            {
                col = a1->fF8[4];
            }
            else
            {
                col = -1;
                if (a1->f16C != 0)
                {
                    col = a1->f10C;
                }
            }
        }
        if (col >= 0)
        {
            p = a0->f4;
            p[0] = ((u_long)(p + 4) << 8 >> 8) | 0x03000000;
            p[1] = col | 0x60000000;
            p[2] = a1->fE8[0].w;
            p[3] = 0x00F00140;
            a0->f4 = p + 4;
        }
        if (k != 0)
        {
            func_80095CB8(a0, a1, k);
        }
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80095298);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_8009546C);

u_long *func_800957A4(u_long *ot, u_long *prim)
{
    Unk1F800000_962B8 *sp;
    Unk1F80001C *r;
    u_long *p;
    int f;
    int t;
    u_long tag;

    r = (Unk1F80001C *)0x1F80001C;
    sp = (Unk1F800000_962B8 *)0x1F800000;
    sp->f0 = ot;
    sp->f4 = prim + 2;
    func_80094718((Unk1F800000_962B8 *)0x1F800000, (Unk1F80001C *)0x1F80001C);
    if (D_800BCE60->f38C == 6)
    {
        r->f170 = 1;
    }
    else
    {
        r->f170 = 0;
    }
    func_80094D10(sp, r);
    func_800948A0(r, func_80094AC8(sp, r));
    func_800949AC(r);
    func_80095074(sp, r);
    t = D_800BCE54->f244.f0->f2;
    if (t & 0x200)
    {
        func_80095930(sp, r);
    }
    f = 0;
    if (r->f168 & 4)
    {
        f = 1;
    }
    p = prim;
    if (sp->f4 == prim + 2)
    {
        p[0] = 0x01000000;
        p[1] = f | 0xE6000000;
        addPrims_l(ot, p, p, tag);
    }
    else
    {
        p[0] = ((u_long)(prim + 2) << 8 >> 8) | 0x01000000;
        p[1] = 0xE6000001;
        p = sp->f4;
        p[0] = 0x01000000;
        p[1] = f | 0xE6000000;
        addPrims_l(ot, prim, p, tag);
    }
    sp->f4 = p + 2;
    D_800BCF90->f5C8 = 0;
    return sp->f4;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80095930);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80095CB8);

void func_80095FA0(Unk1F800000_962B8 *a0, Unk1F80001C *a1)
{
    int h;
    int w;
    int x1;
    int x2;
    int y;
    int i;

    a1->fF8[0] = D_800BCE54->f244.f0->f1C;
    a1->fF8[1] = a1->fF8[2] = D_800BCE54->f244.f0->f8;
    a1->fF8[3] = a1->fF8[4] = D_800BCE54->f244.f0->f4;
    if (!(D_800BCE54->f244.f0->f2 & 0x400) && !(a1->f168 & 1))
    {
        a1->fF8[4] |= 0x01000000;
    }
    h = D_800BCE54->f28->f2A;
    if (h > 0x6800)
    {
        h = 0x6800;
    }
    w = D_800BCE54->f28->f28;
    if (w < 0x3E8)
    {
        w = 0x3E8;
    }
    h >>= 1;
    x1 = h * 200 / a0->f1A;
    w >>= 1;
    x2 = w * 200 / a0->f1A;
    y = (-a0->fC - 0xE00) >> 1;
    for (i = 0; i < 4; i++)
    {
        if (i == 1 || i == 2)
        {
            ((s16 *)a1->f2C[i])[0] = -x1;
            ((s16 *)a1->f2C[i])[2] = x1;
            a1->f7C[i] = h;
        }
        else
        {
            a1->f7C[i] = w;
            ((s16 *)a1->f2C[i])[0] = -x2;
            ((s16 *)a1->f2C[i])[2] = x2;
        }
        ((s16 *)a1->f2C[i])[3] = y;
        ((s16 *)a1->f2C[i])[1] = y;
        if (i == 1)
        {
            y = (-a0->fC + 0x200) >> 1;
        }
    }
}

void func_80096184(Unk1F800000_962B8 *a0, Unk1F80001C *a1)
{
    int m;
    u_long *p;
    u_long *next;

    m = (s16)a1->f28;
    if (m != 0)
    {
        if (a1->f10B == 0)
        {
            if (m & 1)
            {
                func_80095298(a0, a1, 0);
            }
            if (m & 8)
            {
                func_80095298(a0, a1, 4);
            }
            if (m & 1)
            {
                func_8009546C(a0, a1, 1);
            }
            if ((m >> 2) & 1)
            {
                func_8009546C(a0, a1, 3);
            }
        }
        if (m & 6)
        {
            func_80095298(a0, a1, 2);
        }
    }
    else if (a1->f10B != 0)
    {
        p = a0->f4;
        next = p + 4;
        p[0] = ((u_long)next << 8 >> 8) | 0x03000000;
        p[1] = a1->fF8[1] | 0x60000000;
        p[2] = a1->fE8[0].w;
        p[3] = 0x00F00140;
        a0->f4 = next;
    }
}

u_long *func_800962B8(u_long *ot, u_long *prim)
{
    Unk1F800000_962B8 *sp;
    u_long *q;
    u_long *p;
    int f;
    u_long tag;

    sp = (Unk1F800000_962B8 *)0x1F800000;
    q = prim + 2;
    sp->f0 = ot;
    sp->f4 = q;
    func_80094718((Unk1F800000_962B8 *)0x1F800000, (Unk1F80001C *)0x1F80001C);
    func_80095FA0((Unk1F800000_962B8 *)0x1F800000, (Unk1F80001C *)0x1F80001C);
    func_800948A0((Unk1F80001C *)0x1F80001C, 4);
    func_800949AC((Unk1F80001C *)0x1F80001C);
    func_80096184((Unk1F800000_962B8 *)0x1F800000, (Unk1F80001C *)0x1F80001C);
    f = 0;
    if (((Unk1F80001C *)0x1F80001C)->f168 & 4)
    {
        f = 1;
    }
    p = prim;
    if (sp->f4 == q)
    {
        p[0] = 0x01000000;
        p[1] = f | 0xE6000000;
        addPrims_l(ot, p, p, tag);
    }
    else
    {
        p[0] = ((u_long)q << 8 >> 8) | 0x01000000;
        p[1] = 0xE6000001;
        p = sp->f4;
        p[0] = 0x01000000;
        p[1] = f | 0xE6000000;
        addPrims_l(ot, prim, p, tag);
    }
    sp->f4 = p + 2;
    D_800BCF90->f5C8 = 0;
    return sp->f4;
}

#define MAX2(a, b) ((a) > (b) ? (a) : (b))
#define MIN2(a, b) ((a) < (b) ? (a) : (b))

int func_800963F8(int p0, int p1, int p2, int p3)
{
    int a;
    int b;
    int c;
    int d;

    a = p0 >> 16;
    b = p1 >> 16;
    c = p2 >> 16;
    d = p3 >> 16;
    if (MAX2(MAX2(a, b), MAX2(c, d)) - MIN2(MIN2(a, b), MIN2(c, d)) >= 0x200)
    {
        return 1;
    }
    a = (s16)p0;
    b = (s16)p1;
    c = (s16)p2;
    d = (s16)p3;
    return MAX2(MAX2(a, b), MAX2(c, d)) - MIN2(MIN2(a, b), MIN2(c, d)) >= 0x400;
}

#define AVG_BYTES(a, b) \
    (((((a) & 0xFF00FF) + ((b) & 0xFF00FF)) >> 1 & 0xFF00FF) | \
     ((((a) & ~0xFF00FF) + ((b) & ~0xFF00FF)) >> 1 & ~0xFF00FF))

void func_80096518(Unk80096518 *a0, Unk80096518 *a1, Unk80096518 *a2)
{
    a0->f0 = (a1->f0 + a2->f0) >> 1;
    a0->f2 = (a1->f2 + a2->f2) >> 1;
    a0->f4 = (a1->f4 + a2->f4) >> 1;
    a0->fC = AVG_BYTES(a1->fC, a2->fC);
    a0->f12 = AVG_BYTES(a1->f12, a2->f12);
}

int func_800965D4(short *a0)
{
    int r;
    int x;
    int y;

    x = a0[0];
    r = 0;
    if (x < -160)
    {
        r = 1;
    }
    else if (x > 160)
    {
        r = 2;
    }
    y = a0[1];
    if (y < -120)
    {
        r |= 4;
    }
    else if (y > 120)
    {
        r |= 8;
    }
    return r;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80096630);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80096A48);

void func_8009754C(int a0, u_long *a1)
{
    u_long *t;
    t = (u_long *)func_80096A48(a0);
    func_800962B8(a1, t);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_8009757C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_800976F8);

u_long *func_80097EB4(u_long *ot, u_long *prim)
{
    Unk1F800000_962B8 *sp;
    u_long *q;
    u_long *p;
    int f;
    u_long tag;

    sp = (Unk1F800000_962B8 *)0x1F800000;
    q = prim + 2;
    sp->f0 = ot;
    sp->f4 = q;
    q[0] = ((u_long)(prim + 6) << 8 >> 8) | 0x03000000;
    *(s32 *)(q + 2) = 0xFF88FF60; /* FAKE(expr): stores through a cast, which keep the load of D_800BCE54 below them */
    *(s32 *)(q + 3) = 0x00F00140;
    q[1] = 0x60000000;
    sp->f4 = prim + 6;
    sp->f14 = D_800BCE54->f28->f14;
    sp->f16 = D_800BCE54->f28->f16;
    sp->f18 = D_800BCE54->f28->f18;
    sp->f1A = D_800BCE54->f28->f24;
    func_80095CB8((Unk1F800000_962B8 *)0x1F800000, (Unk1F80001C *)0x1F80001C, 0x100);
    func_800976F8();
    f = 0;
    if (D_800BCF90->f5C8 & 4)
    {
        f = 1;
    }
    p = prim;
    if (sp->f4 == q)
    {
        prim[0] = 0x01000000;
        prim[1] = f | 0xE6000000;
        addPrims_l(ot, prim, p, tag);
    }
    else
    {
        prim[0] = ((u_long)q << 8 >> 8) | 0x01000000;
        prim[1] = 0xE6000001;
        p = sp->f4;
        p[0] = 0x01000000;
        p[1] = f | 0xE6000000;
        addPrims_l(ot, prim, p, tag);
    }
    D_800BCF90->f5C8 = 0;
    prim = p + 2;
    return prim;
}

void func_80084978(int *base, int n);
u_long *func_8008FAA8(u_long *ot, u_long *buf, u_long *a2, int a3);
void func_80098414(Unk1F800000_962B8 *sp, s32 t);
void func_80098850(Unk1F800000_962B8 *sp);

u_long *func_80098044(u_long *ot, u_long *prim)
{
    Unk1F800000_962B8 *sp;
    u_long *q;
    u_long *p;
    u_long *r;
    u_long *s;
    u_long *n;
    s32 t;
    s32 a;
    s32 w;
    int f;
    u_long tag;

    sp = (Unk1F800000_962B8 *)0x1F800000;
    t = (s32)D_800BCE60->f28;
    a = t * 0x1E00 / 450 % 0x1E00;
    if (a > 0x800)
    {
        a = 0x800;
    }
    w = ((s16 *)&((s32 *)D_800B7104)[a & 0xFFF])[1];
    if (w < 0)
    {
        w = -w;
    }
    w = 0x12AA - w;
    if (w < 0x72E)
    {
        w = 0x72E;
    }
    prim = func_8008FAA8(ot - 0xFFF, prim, 0, w);
    q = prim + 2;
    sp->f0 = ot;
    sp->f4 = q;
    sp->f8 = D_800BCE54->f28->f4;
    sp->fC = D_800BCE54->f28->f8;
    sp->f10 = D_800BCE54->f28->fC;
    sp->f1A = D_800BCE54->f28->f24;
    r = prim + 4;
    s = prim + 8;
    q[0] = ((u_long)r << 8 >> 8) | 0x01000000;
    q[1] = 0xE1000200;
    r[0] = ((u_long)s << 8 >> 8) | 0x04000000;
    r[1] = 0x60000000;
    r[2] = 0xFF88FF60;
    r[3] = 0x00F00140;
    sp->f4 = s;
    gte_SetRotMatrix(&D_800BCE54->f4C);
    gte_SetTransMatrix(&D_800BCE54->f4C);
    func_80098414((Unk1F800000_962B8 *)0x1F800000, t);
    func_80098850((Unk1F800000_962B8 *)0x1F800000);
    f = 0;
    if (D_800BCF90->f5C8 & 4)
    {
        f = 1;
    }
    p = prim;
    if (sp->f4 == q)
    {
        prim[0] = 0x01000000;
        prim[1] = f | 0xE6000000;
        addPrims_l(ot, prim, p, tag);
    }
    else
    {
        prim[0] = ((u_long)q << 8 >> 8) | 0x01000000;
        prim[1] = 0xE6000001;
        n = sp->f4;
        p = n + 2;
        n[0] = ((u_long)p << 8 >> 8) | 0x01000000;
        n[1] = 0xE1000220;
        p[0] = 0x01000000;
        p[1] = f | 0xE6000000;
        addPrims_l(ot, prim, p, tag);
    }
    prim = p + 2;
    D_800BCF90->f5C8 = 0;
    func_80084978((int *)(ot - 0xFFE), 0xFFF);
    return prim;
}

void func_8009830C(Unk8009830C *a0, Unk8009830C_Out *out, int a2)
{
    s32 *v;
    int i;
    int x;
    int y;
    int z;
    int flag;
    int code;

    gte_mtc2z(0);
    gte_mtc2(a2, 1);
    v = a0->f4C;
    gte_rtv0_1();
    gte_mfc2(z, 27);
    gte_mfc2(x, 25);
    gte_mfc2(y, 26);
    if (z < -0x800)
    {
        code = -1;
        for (i = 19; i >= 0; i--)
        {
            out[i].f0 = code;
        }
        return;
    }
    gte_ctc2(x, 5);
    gte_ctc2(y, 6);
    gte_ctc2(z, 7);
    gte_mtc2z(1);
    for (i = 0; i < 20; out++)
    {
        gte_lwc2o(v, 0, 0);
        v++;
        i++;
        gte_rtps_b();
        gte_cfc2_n(flag, 31);
        if (flag < 0)
        {
            out->f0 = -1;
            continue;
        }
        gte_swc2o(out, 14, 4);
        gte_dpcs();
        out->f0 = func_800965D4((short *)&out->f4);
        gte_swc2o(out, 22, 8);
    }
    *out = out[-20];
}

void func_80098414(Unk1F800000_962B8 *sp, s32 t)
{
    Unk8009830C *buf;
    u_long *prim;
    u_long *n;
    Unk8009830C_Out *p0;
    Unk8009830C_Out *p1;
    s32 i;
    s32 j;
    s32 v;
    s32 w; /* FAKE(var): the screen height, the table word and the second row's values share one variable; its use as the third argument is what puts the row values in a2 */
    s32 base;
    s32 a, c;
    s32 x0; /* FAKE(var): the screen distance and the first row's values share one variable, which puts the distance in a0 */
    s32 k; /* FAKE(var): a second counter indexes the tables so that i can be incremented first, as retail orders it */

    buf = (Unk8009830C *)((char *)sp + 0x1C);
    gte_ReadRotMatrix(buf);
    v = ((s16 *)D_800B7104)[((t << 6) & 0x1FC0) + 1];
    w = sp->f1A;
    x0 = (v + 0x1000) / 64 + 0x80;
    gte_ctc2(x0, 26);
    *(s32 *)((char *)buf + 0x48) = x0 << 11;
    func_8005E7EC(0x2710, 0x4E20, w);
    for (i = 0, k = 0; i < 20; k++)
    {
        i++;
        ((s16 *)buf)[k * 2 + 0x26] = (w = ((s32 *)D_800B7104)[k * 0xCC]) >> 17;
        ((s16 *)buf)[k * 2 + 0x27] = (s16)w >> 1;
    }
    ((s32 *)buf)[i + 0x13] = ((s32 *)buf)[0x13];
    gte_ldrgbdir(0x3C878787);
    gte_ldfc0();
    base = 0x3000 - ((t << 7) & 0x3FF);
    prim = sp->f4;
    func_8009830C(buf, (Unk8009830C_Out *)((char *)buf + 0xA0), base);
    for (i = 0; i < 24; i++)
    {
        p1 = (Unk8009830C_Out *)((char *)buf + (((i + 1) & 1) * 0xFC + 0xA0));
        p0 = (Unk8009830C_Out *)((char *)buf + ((i & 1) * 0xFC + 0xA0));
        base -= 0x400;
        func_8009830C(buf, p1, base);
        a = p0[0].f0;
        c = p1[0].f0;
        for (j = 0; j < 20; j++, p0++, p1++)
        {
            x0 = a;
            w = c;
            a = p0[1].f0;
            c = p1[1].f0;
            if (x0 != -1 && w != -1 && a != -1 && c != -1 && !(x0 & w & a & c))
            {
                n = prim + 13;
                prim[0] = ((u_long)n << 8 >> 8) | 0x0C000000;
                x0 = p0[0].f8;
                w = p0[1].f8;
                prim[1] = x0;
                prim[4] = w;
                x0 = p0[0].f4;
                w = p0[1].f4;
                prim[2] = x0;
                prim[5] = w;
                x0 = p1[0].f8;
                w = p1[1].f8;
                prim[7] = x0;
                prim[10] = w;
                x0 = p1[0].f4;
                w = p1[1].f4;
                prim[3] = 0x4ED68000;
                prim[6] = 0x0019803F;
                *(s16 *)&prim[9] = -0x4100;
                *(s16 *)&prim[12] = -0x40C1;
                prim[8] = x0;
                prim[11] = w;
                prim = n;
            }
        }
    }
    sp->f4 = prim;
    gte_SetRotMatrix(buf);
    gte_ctc2z(5);
    gte_ctc2z(6);
    gte_ctc2z(7);
    gte_ctc2((u16)sp->f1A, 26);
}

void func_80098714(Unk80098714 *a0, Unk8009830C_Out *out, int a2)
{
    int x;
    int y;
    int z;
    int s;
    int i;
    int flag;
    int t;
    int xx;
    int yy;

    a2 <<= 10;
    x = a0->f20;
    z = a0->f28;
    y = a0->f24;
    t = z + 0x2000;
    t -= a2;
    gte_mtc2(t, 1);
    s = abs(t);
    s = 0x1000 - s * 0xF00 / 0x2000;
    xx = x - 0x2000;
    yy = (y * s / 0x1000) << 16;
    for (i = 0; i < 16; i++, out++)
    {
        x = xx * s / 0x1000;
        x = (x & 0xFFFF) | yy;
        gte_mtc2(x, 0);
        xx += 0x400;
        gte_rtps_1();
        gte_cfc2_n(flag, 31);
        if (flag < 0)
        {
            out->f0 = -1;
            continue;
        }
        gte_mfc2(x, 14);
        z = 0;
        y = x >> 16;
        gte_dpcs_b();
        out->f4 = x;
        x = (s16)x;
        if (x < -160)
        {
            z = 1;
        }
        else if (x > 160)
        {
            z = 2;
        }
        if (y < -120)
        {
            z |= 4;
        }
        else if (y > 120)
        {
            z |= 8;
        }
        out->f0 = z;
        gte_swc2o(out, 22, 8);
    }
    out->f0 = -1;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80098850);

int func_80098C68(VECTOR *a0, SVECTOR *a1, int a2, VECTOR *out)
{
    int y0;
    int dx;
    int dy;
    int dz;
    int d;
    int c;

    y0 = a0->vy;
    dx = a1->vx;
    dy = a1->vy;
    dz = a1->vz;
    d = a2 - y0;
    if (dy > 0)
    {
        if (a2 >= y0)
        {
            goto calc; /* FAKE(goto): the positive case jumps into the negative case's division */
        }
        return 0;
    }
    else if (dy < 0)
    {
        if (y0 < a2)
        {
            return 0;
        }
    calc:
        out->vx = dx * d / dy;
        out->vz = dz * d / dy;
        out->vy = d;
    }
    else
    {
        if (a2 != y0)
        {
            return 0;
        }
        out->vx = dx;
        out->vz = dz;
        out->vy = d;
    }
    if (dx >= 0)
    {
        c = dx < out->vx;
    }
    else
    {
        c = out->vx < dx;
    }
    if (c)
    {
        out->vx = dx;
        out->vy = dy;
    }
    if (dz >= 0)
    {
        c = dz < out->vz;
    }
    else
    {
        c = out->vz < dz;
    }
    if (c)
    {
        out->vz = dz;
        out->vy = dy;
    }
    return out->vy != dy;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80098DBC);

#define IDENT(m_) \
    (m_)->m[0][0] = 0x1000; (m_)->m[0][1] = 0; (m_)->m[0][2] = 0; \
    (m_)->m[1][0] = 0; (m_)->m[1][1] = 0x1000; (m_)->m[1][2] = 0; \
    (m_)->m[2][0] = 0; (m_)->m[2][1] = 0; (m_)->m[2][2] = 0x1000

void func_80099428(MATRIX *m, SVECTOR *v)
{
    MATRIX t;
    s32 d;
    s32 y; /* FAKE(var): the height and the negated cosine share one variable; that is what puts d in a0 and it in a1 */
    s32 c;
    s32 s;

    IDENT(m);
    d = func_80083F40(v->vx, 0, v->vz);
    y = v->vy;
    IDENT(&t);
    t.m[1][1] = d;
    t.m[2][2] = d;
    t.m[1][2] = -y;
    t.m[2][1] = y;
    gte_MulMatrix0(m, &t, m);
    if (d != 0)
    {
        c = (v->vx << 12) / d;
        s = (v->vz << 12) / d;
        IDENT(&t);
        y = -c;
        t.m[0][2] = y;
        t.m[2][0] = c;
        t.m[0][0] = s;
        t.m[2][2] = s;
        gte_MulMatrix0(m, &t, m);
    }
}

#undef IDENT

typedef struct {
    s16 xy[3][2];
    s16 z[3];
    s16 pad;
} Unk80099750_Tri;

#define LDV(p, i, r0, r1) \
    { \
        int xy_; \
        int z_; \
        xy_ = ((p->xy[i][0] + tx) & 0xFFFF) | ((p->xy[i][1] + ty) << 16); \
        z_ = p->z[i] + tz; \
        gte_mtc2_2(xy_, z_, r0, r1); \
    }
void func_80099750(s32 *a0, s16 *a1, SVECTOR *out)
{
    Unk80099750_Tri *p;
    int n;
    int tx;
    int ty;
    int tz;

    tx = a1[0];
    n = *a0++;
    p = (Unk80099750_Tri *)a0;
    ty = a1[1];
    tz = a1[2];
    LDV(p, 0, 0, 1);
    gte_nop();
    do
    {
        gte_rtv0_b();
        LDV(p, 1, 2, 3);
        gte_stsv(out);
        out++;
        gte_rtv1_b();
        LDV(p, 2, 4, 5);
        gte_stsv(out);
        out++;
        gte_rtv2_b();
        p++;
        n -= 3;
        LDV(p, 0, 0, 1);
        gte_stsv(out);
        out++;
    } while (n > 0);
}

#undef LDV

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80099894);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_8009A484);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_8009A5D0);

int func_8009A800(VECTOR *a0, VECTOR *a1, VECTOR *out, int a3)
{
    char buf[0x240];
    VECTOR v0;
    VECTOR v1;
    int r;
    u16 *t;
    Unk800BCE54_244 *q;

    q = &D_800BCE54->f244;
    t = q->f4;
    v0.vx = a0->vx >> 12;
    v0.vy = a0->vy >> 12;
    v0.vz = a0->vz >> 12;
    v1.vx = a1->vx >> 12;
    v1.vy = a1->vy >> 12;
    v1.vz = a1->vz >> 12;
    func_80098DBC(&v0, &v1, a3, buf, t);
    v1.vx -= v0.vx;
    v1.vy -= v0.vy;
    v1.vz -= v0.vz;
    r = func_80099894(&v1, out, a3, q->f8, buf);
    out->vx += a0->vx;
    out->vy += a0->vy;
    out->vz += a0->vz;
    return r;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_8009A944);

int func_8009B4EC(VECTOR *a0, VECTOR *a1, Unk8009B4EC *a2, VECTOR *out, u_long *a4)
{
    VECTOR v;
    SVECTOR sv;
    Unk800BCE54_258 **tbl;
    Unk800BCE54_258 *m;
    void *d;
    int k;
    int k2;
    int frac;

    v.vx = a1->vx >> 12;
    v.vy = a1->vy >> 12;
    v.vz = a1->vz >> 12;
    sv.vx = (a2->f8 - a0->vx) >> 12;
    sv.vy = (a2->fC - a0->vy) >> 12;
    sv.vz = (a2->f10 - a0->vz) >> 12;
    tbl = (Unk800BCE54_258 **)(a2->f4 * 4 + (s32)D_800BCE54->f258); /* FAKE(expr): integer arithmetic puts the index first in the addu */
    if (a2->f5 & 4)
    {
        k = (s16)a2->f6 >> 12;
        frac = a2->f6 & 0xFFF;
        if (k < 0)
        {
            k = 0;
        }
        if (k >= 5)
        {
            k = 4;
        }
        if (frac != 0)
        {
            k2 = 4;
            d = a4;
            if (k < k2)
            {
                k2 = k + 1;
            }
            m = tbl[k];
            a4 = func_80066A9C(frac, m->f4, tbl[k2]->f4, d);
        }
        else
        {
            m = tbl[k];
            d = m->f4;
        }
    }
    else
    {
        m = tbl[0];
        d = m->f4;
    }
    /* FAKE(var): d takes the result; with a variable of its own, cse passes a4
       to func_80066A9C and a4 lands in a3 where retail has the table. */
    d = (void *)func_8009A944(&v, out, a4, m, d, &sv);
    out->vx += a0->vx;
    out->vy += a0->vy;
    out->vz += a0->vz;
    return (int)d;
}

void func_8009B6AC(void)
{
    D_800BD0C8 = 0;
}

int func_8009B6B8(int a0, int a1)
{
    int h;

    D_800BCE48->f14 = 0;
    D_800BCE48->f0 |= 5;
    if (D_800BCE48->f4 == 0)
    {
        h = 0xF0;
        if (D_800BCE60->f4 != 0)
        {
            D_800BCE60->f14 = func_800363B0(D_800BCE60->f10, D_800BCE60->f14, 0, 0x100, 0, 0, 0x140, h);
        }
        else
        {
            D_800BCE60->f14 = func_800363B0(D_800BCE60->f10, D_800BCE60->f14, 0, 0, 0, 0x100, 0x140, h);
        }
        D_800BCE30 = 1;
    }
    else if (D_800BCE48->f4 == 1)
    {
        D_800BCE30 = 2;
    }
    else
    {
        D_800BCE30 = 0;
    }
    D_800BCE34 = a0;
    D_800BD0C8 = 1;
    func_8002C8B8(a0, a1, func_8009B6AC);
    return 0x4000000;
}

int func_8009B7CC(void)
{
    int t;
    RECT *r;

    if (func_8002CAD0() == D_800BCE34)
    {
        r = (RECT *)0x1F800000;
        t = func_8002CA2C(0);
        switch (D_800BCE30)
        {
        case 1:
            r->x = 0;
            r->y = 0;
            r->w = 0x140;
            r->h = 0xF0;
            D_800BCE60->f14 = func_80093B2C(D_800BCE60->fC, D_800BCE60->f14, (u_long *)0x1F800000, -t);
            break;
        case 2:
            r->x = 0;
            r->y = 0;
            r->w = 0x140;
            r->h = 0x1E0;
            D_800BCE60->f14 = func_80093B2C(D_800BCE60->fC, D_800BCE60->f14, (u_long *)0x1F800000, -t);
            break;
        }
    }
    if (D_800BD0C8 != 0)
    {
        return 0;
    }
    if (D_800BCE48->f4 == 0)
    {
        VSync(0);
        ClearImage(&D_800BCE38, 0, 0, 0);
        DrawSync(0);
    }
    D_800BCE48->f10 = 0;
    D_800BCE48->f11 = 0;
    D_800BCE48->f12 = 0;
    D_800BCE48->f0 |= 8;
    return 0x2000000;
}

void func_8009B904(void)
{
    D_800BCE60->f44 = 0;
}
