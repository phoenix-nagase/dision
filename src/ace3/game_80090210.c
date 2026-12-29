#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/inline_c.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "ace3/packets.h"

/* Shared common with overlay_pending.c for GP-relative accesses. */
int overlayReadPending;

/* Used by this file alone and defined in another. */
u16 *hitNormal;
s32 hitSurface;
DisplayControl *displayControl;
StageScene *stageScene;

int overlayCopyMode = 0;
int requestedOverlay = 0;
RECT overlayClearRect = {0, 240, 320, 16};

/* Whole world coordinates stored with 12 fractional bits. */
#define EFFECT_POS(x, y, z) { (x) * 4096, (y) * 4096, (z) * 4096 }

EffectPosition effectPositions0[] = {
    EFFECT_POS(-7416, -700, -3380),
    EFFECT_POS(-7490, -400, -7465),
    EFFECT_POS(-7477, -400, 7367),
    EFFECT_POS(3324, -700, -7472),
    EFFECT_POS(7478, -400, -7557),
    EFFECT_POS(-12000, -250, -2500),
    EFFECT_POS(0, -700, -10500),
};

EffectPosition effectPositions2[] = {
    EFFECT_POS(2636, -300, -200),
    EFFECT_POS(-2900, -200, -7350),
    EFFECT_POS(-5700, -300, 5240),
    EFFECT_POS(7700, -100, -3340),
    EFFECT_POS(7530, -130, 1374),
};

EffectPosition effectPositions3[] = {
    EFFECT_POS(88972, -400, 77371),
    EFFECT_POS(86666, -240, 87256),
    EFFECT_POS(74481, -350, 74900),
    EFFECT_POS(68000, -1200, 69500),
    EFFECT_POS(20510, -400, 36000),
    EFFECT_POS(20375, -500, 23886),
    EFFECT_POS(1000, -1150, -2650),
    EFFECT_POS(-8270, -540, 9600),
    EFFECT_POS(4664, -820, 4098),
    EFFECT_POS(9000, -360, -2610),
    EFFECT_POS(-7412, -400, -4950),
    EFFECT_POS(-1543, -500, -48052),
};

EffectPosition effectPositions4[] = {
    EFFECT_POS(53224, -200, -1000),
    EFFECT_POS(1000, -1150, -2650),
    EFFECT_POS(-8270, -540, 9600),
    EFFECT_POS(4664, -820, 4098),
    EFFECT_POS(9000, -360, -2610),
    EFFECT_POS(-7412, -400, -4950),
    EFFECT_POS(21503, -200, 47867),
    EFFECT_POS(951, -200, 36362),
    EFFECT_POS(-34927, -400, 2308),
    EFFECT_POS(-31475, -750, 27869),
};

#undef EFFECT_POS

/* Sixteen four-bit colour indices per row, low nibble first. */
u32 cellColourRows[16][2] = {
    {0x482848FF, 0xFF884828},
    {0xD484D48F, 0xF884D484},
    {0x48284828, 0x88284828},
    {0x82028202, 0x82028202},
    {0x48284828, 0x48284848},
    {0xD484D484, 0xD484D488},
    {0xF8484828, 0x4828488F},
    {0xFF828202, 0x820288FF},
    {0xFF884828, 0x482848FF},
    {0xF884D484, 0xD484D48F},
    {0xD8284828, 0x48284848},
    {0x82028202, 0x82028202},
    {0x48284828, 0x48284828},
    {0xD484D488, 0x8484D484},
    {0x4828488F, 0xF8284828},
    {0x820288FF, 0xFF828202},
};

#define SET_LIGHT_IR(r, g, b) { gte_mtc2(r, 9); gte_mtc2(g, 10); gte_mtc2(b, 11); }

/* Rotate the light direction into the player frame and interpolate the
   selected colour. Cases 0 and 1 share both colour and attenuation. */
void applyGunFlashLighting(int arg0, unsigned arg1, char *arg2)
{
    MATRIX *m;
    MATRIX *save;
    int y, z, a, b, u;
    if (arg0 < 0 || arg1 >= 6) return;
    save = (MATRIX *)(arg2 + 0x50);
    gte_ReadRotMatrix(save);
    gte_ReadRotMatrix_tr(save);
    m = (MATRIX *)(arg2 + 0x70);
    buildYxzRotationQ12(&sceneObjectSlots[0]->rotation, m);
    gte_SetRotMatrix(m);
    gte_mtc2(0xFF9C0000, 0);
    gte_mtc2(0xF38, 1);
    gte_rtv0();
    gte_mfc2(u, 25);
    gte_mfc2(y, 26);
    gte_mfc2(z, 27);
    stageScene->lightMatrix.m[2][0] = u;
    stageScene->lightMatrix.m[2][1] = y;
    stageScene->lightMatrix.m[2][2] = z;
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

/* The scratchpad from 0x1F80001C as drawGunFlash lays it out. */
typedef struct {
    s32 kind;
    s32 flashStep;
    s32 frameCounter;
    s32 variationBits;
    s32 segmentDirection[2];
    s32 segmentEndpointsXY[2];
    s32 startHalfWidth;
    s32 endHalfWidth;
    s32 quadScratch[2];
    s32 corner0OrCenterXY[2];
    s32 corner1OrMinXY[2];
    s32 corner2OrMaxXY[2];
    s32 corner3XY;
} Unk8009044C_r;

/* A byte and a halfword of a packet, signed and not. */
#define PKT_B(p, n) (((u8 *)(p))[n])
#define PKT_H(p, n) (((s16 *)(p))[n])
#define PKT_UH(p, n) (((u16 *)(p))[n])

void drawGunFlash(GunEffect *arg0)
{
    Unk8009044C_r *r;
    SkyEffectDrawHeader *sp;
    u_long *prim;
    u_long *p;
    s32 a; /* FAKE(var): retail keeps s1 for the kind, the counter, the fade, a corner and the loop index in turn */
    s32 b; /* FAKE(var): retail keeps s2 for the index, the texture column, a corner, the half height and the faded colour in turn */
    s32 c; /* FAKE(var): retail keeps a2 for a corner in one branch and the centre in the other */
    s32 d;
    s32 kind;

    r = (Unk8009044C_r *)0x1F80001C;
    a = arg0->command.parts.kind;
    b = arg0->tick - 2;
    r->kind = a;
    r->flashStep = b;
    sp = (SkyEffectDrawHeader *)0x1F800000;
    if (stageScene->activeCamera->mode != 1)
    {
        applyGunFlashLighting(b, a, (char *)0x1F80001C);
    }
    if (a >= 5 || b < 0)
    {
        return;
    }
    if (stageScene->activeCamera->mode != 1)
    {
        return;
    }
    if (stageScene->activeCamera->flagsAndSlot & 0x200)
    {
        return;
    }
    prim = sp->packetCursor;
    a = gameDisplayState->frameCounter;
    r->variationBits = ((s32 *)stageEffects)[a & 0xFF];
    r->frameCounter = a;
    if (r->flashStep == 0 && r->kind != 3)
    {
        POLY_FT4 *q;

        if (r->kind >= 5)
        {
            goto end; /* FAKE(goto): an early leave that still stores the packet pointer; the kind is tested again below */
        }
        prim[0] = sp->orderingTable[2] | 0x09000000;
        sp->orderingTable[2] = (u_long)prim << 8 >> 8;
        PKT_UH(r, 12) = arg0->params.draw.streakX0;
        PKT_UH(r, 13) = arg0->params.draw.streakY0;
        PKT_UH(r, 14) = arg0->params.draw.streakX1;
        q = (POLY_FT4 *)prim;
        PKT_UH(r, 15) = arg0->params.draw.streakY1;
        prim += 10;
        switch (r->kind)
        {
        case 0:
            r->startHalfWidth = 1;
            r->endHalfWidth = 3;
            *(s32 *)&q->r0 = 0x2E838383;
            *(s32 *)&q->u0 = 0x445660A0;
            *(s32 *)&q->u1 = 0x003860AF;
            *(s16 *)&q->u2 = 0x9FA0;
            *(s16 *)&q->u3 = 0x9FAF;
            PKT_UH(r, 12) += r->variationBits & 1;
            PKT_UH(r, 13) += (r->variationBits >> 1) & 1;
            break;
        case 1:
            r->startHalfWidth = 2;
            r->endHalfWidth = 4;
            *(s16 *)&q->u2 = 0x9FB0;
            *(s32 *)&q->r0 = 0x2E838383;
            *(s32 *)&q->u0 = 0x449660B0;
            *(s32 *)&q->u1 = 0x003860BF;
            *(s16 *)&q->u3 = 0x9FBF;
            PKT_UH(r, 12) += r->variationBits & 1;
            PKT_UH(r, 13) += (r->variationBits >> 1) & 1;
            break;
        case 2:
            r->startHalfWidth = 3;
            r->endHalfWidth = 4;
            *(s16 *)&q->u2 = 0x9FC0;
            *(s32 *)&q->r0 = 0x2E838383;
            *(s32 *)&q->u0 = 0x44D660C0;
            *(s32 *)&q->u1 = 0x003860CF;
            *(s16 *)&q->u3 = 0x9FCF;
            break;
        case 4:
            r->startHalfWidth = 6;
            r->endHalfWidth = 7;
            *(s16 *)&q->u2 = 0x9FD0;
            *(s32 *)&q->r0 = 0x2E838383;
            *(s32 *)&q->u0 = 0x455660D0;
            *(s32 *)&q->u1 = 0x003860DF;
            *(s16 *)&q->u3 = 0x9FDF;
            break;
        }
        setSegmentQuadVertices(q, r->segmentDirection);
    }
    kind = r->kind;
    if (kind < 5)
    {
        gte_ctc2z(21);
        gte_ctc2z(22);
        gte_ctc2z(23);
        if (kind < 3)
        {
            a = r->variationBits & 0x7FF;
            gte_lddp(a);
            if (kind == 0)
            {
                gte_mtc2(0x2E838383, 6);
                r->startHalfWidth = 0xE;
                r->endHalfWidth = 0x10;
            }
            else if (kind == 1)
            {
                gte_mtc2(0x2E738393, 6);
                r->startHalfWidth = 0x13;
                r->endHalfWidth = 0x15;
            }
            else
            {
                gte_mtc2(0x2E737383, 6);
                r->startHalfWidth = 0xF;
                r->endHalfWidth = 0x12;
            }
            p = prim;
            prim += 10;
            gte_dpcs_b();
            p[0] = sp->orderingTable[2] | 0x09000000;
            sp->orderingTable[2] = (u_long)p << 8 >> 8;
            b = (r->frameCounter % 5) << 5;
            p[3] = b | 0x40566000;
            p[5] = (b + 0x1F) | 0x00386000;
            PKT_H(p, 14) = b | 0x9F00;
            PKT_H(p, 18) = (b + 0x1F) | 0x9F00;
            a = arg0->params.draw.flashStartXY;
            b = arg0->params.draw.flashEndXY;
            r->segmentEndpointsXY[0] = a;
            r->segmentEndpointsXY[1] = b;
            gte_swc2o(p, 22, 4);
            setSegmentQuadVertices((POLY_FT4 *)r->quadScratch, r->segmentDirection);
            if (r->frameCounter & 1)
            {
                a = r->corner1OrMinXY[0];
                b = r->corner0OrCenterXY[0];
                c = r->corner3XY;
                d = r->corner2OrMaxXY[0];
            }
            else
            {
                a = r->corner0OrCenterXY[0];
                b = r->corner1OrMinXY[0];
                c = r->corner2OrMaxXY[0];
                d = r->corner3XY;
            }
            p[2] = a;
            p[4] = b;
            p[6] = c;
            p[8] = d;
        }
        else
        {
            a = (r->flashStep << 10) + (r->variationBits & 0x3FF);
            gte_lddp(a);
            if (kind == 3)
            {
                gte_mtc2(0x2E231333, 6);
            }
            else
            {
                gte_mtc2(0x2E332313, 6);
            }
            p = prim;
            c = arg0->params.draw.flashCenterXY;
            gte_dpcs_b();
            a = 100 - ((r->variationBits >> 7) & 7);
            b = 90 - ((r->variationBits >> 7) & 7);
            r->corner0OrCenterXY[0] = c;
            PKT_UH(r, 0x1C) = PKT_UH(r, 0x18) - a;
            PKT_UH(r, 0x20) = PKT_UH(r, 0x18) + a;
            PKT_UH(r, 0x1D) = PKT_UH(r, 0x19) - b;
            PKT_UH(r, 0x21) = PKT_UH(r, 0x19) + b;
            gte_mfc2(b, 22);
            for (a = 0; a < 4; a++, p += 10)
            {
                p[0] = ((u_long)(p + 10) << 8 >> 8) | 0x09000000;
                p[1] = b;
                p[3] = 0x459680E0;
                p[5] = 0x003880FF;
                PKT_H(p, 14) = 0x9FE0;
                PKT_H(p, 18) = 0x9FFF;
                p[2] = c;
                PKT_UH(p, 12) = PKT_UH(r, 0x18);
                PKT_UH(p, 9) = PKT_UH(r, 0x19);
                if (a & 1)
                {
                    PKT_UH(p, 8) = PKT_UH(p, 16) = PKT_UH(r, 0x20);
                }
                else
                {
                    PKT_UH(p, 8) = PKT_UH(p, 16) = PKT_UH(r, 0x1C);
                }
                if (a & 2)
                {
                    PKT_UH(p, 13) = PKT_UH(p, 17) = PKT_UH(r, 0x21);
                }
                else
                {
                    PKT_UH(p, 13) = PKT_UH(p, 17) = PKT_UH(r, 0x1D);
                }
            }
            {
                u_long *ot;
                u_long *first;
                u_long *last;
                u_long t;

                ot = sp->orderingTable;
                first = p - 40;
                last = p - 10;
                ot += 2; /* FAKE(expr): the offset added after the two packet addresses gives retail's registers */
                addPrims_l(ot, first, last, t);
            }
            prim = p;
        }
    }
end:
    sp->packetCursor = prim;
}

u_long *drawGun1TracerLines(Unk80090A74 *a0, u_long *ot, u_long *prim)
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

    s = a0->drawLife;
    if (s < 0)
    {
        return prim;
    }
    gte_ldfc0();
    gte_ldrgbdir(0x52000000);
    lim = (s16)stageScene->activeCamera->projectionScale >> 2;
    do
    {
        if (s != 0 && lim < (z = a0->startDepth))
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
            xy0 = a0->startXY;
            xy1 = a0->endXY;
            gte_dpct_b();
            a = xy0 >> 16;
            b = xy1 >> 16;
            if ((a > RENDER_CENTER_Y && b > RENDER_CENTER_Y) || (a < -RENDER_CENTER_Y && b < -RENDER_CENTER_Y))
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
            xy0 = a0->endDepth;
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
        s = a0->drawLife;
    } while (s >= 0);
    return prim;
}

#define SPH(i) ((s16)((u16 *)sp)[i])

u_long *drawGun2TracerQuads(Unk80090A74 *a0, u_long *ot, POLY_FT4 *prim)
{
    s32 *sp;
    int s;
    int k;
    int lim;

    s = a0->drawLife;
    if (s < 0)
    {
        return (u_long *)prim;
    }
    sp = (s32 *)0x1F800000;
    gte_ldrgbdir(0x2E838383);
    gte_ldfc0();
    lim = (s16)stageScene->activeCamera->projectionScale;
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
            z0 = a0->startDepth;
            z1 = a0->endDepth;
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
                w0 = a0->startXY;
                w1 = a0->endXY;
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
                if (y + w0 > RENDER_CENTER_Y && SPH(7) + w1 > RENDER_CENTER_Y)
                {
                    goto next;
                }
                if (y - w0 < -RENDER_CENTER_Y && SPH(7) - w1 < -RENDER_CENTER_Y)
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
                setSegmentQuadVertices(prim, sp);
                prim++;
            }
        }
    next:
        a0++;
        s = a0->drawLife;
    }
    return (u_long *)prim;
}

u_long *drawGun3TracerQuads(Unk80090A74 *a0, u_long *ot, POLY_FT4 *prim)
{
    s32 *sp;
    int s;
    int k;
    int lim;

    s = a0->drawLife;
    if (s < 0)
        return (u_long *)prim;
    sp = (s32 *)0x1F800000;
    gte_ldrgbdir(0x2E838383);
    gte_ldfc0();
    lim = (s16)stageScene->activeCamera->projectionScale;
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
            z0 = a0->startDepth;
            z1 = a0->endDepth;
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
                w0 = a0->startXY;
                w1 = a0->endXY;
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
                if (y + w0 > RENDER_CENTER_Y && SPH(7) + w1 > RENDER_CENTER_Y)
                {
                    goto next;
                }
                if (y - w0 < -RENDER_CENTER_Y && SPH(7) - w1 < -RENDER_CENTER_Y)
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
                setSegmentQuadVertices(prim, sp);
                prim++;
            }
        }
    next:
        a0++;
        s = a0->drawLife;
    }
    /* FAKE(dead): keeps the initialized depth limit in s5 and a0 in s6. */
    if (lim)
        return (u_long *)prim;
    return (u_long *)prim;
}

u_long *drawGun4ProjectileQuads(Unk80090A74 *a0, u_long *ot, u_long *a2)
{
    POLY_FT4 *prim;
    int s;
    int lim;
    int k;
    int z;
    int x;
    int y;
    int h;
    u_long *o;

    s = a0->drawLife;
    if (s < 0)
    {
        return a2;
    }
    prim = (POLY_FT4 *)a2;
    lim = (s16)stageScene->activeCamera->projectionScale;
    k = lim * 20;
    lim >>= 1;
    gte_ldrgbdir(0x2E838383);
    gte_ctc2z(21);
    gte_ctc2z(22);
    gte_ctc2z(23);
    do
    {
        if (s != 0)
        {
            z = a0->endDepth;
            x = a0->endXY;
            if (lim < z)
            {
                y = x >> 16;
                x = (s16)x;
                if (abs(x) < 0xAB && abs(y) < RENDER_CENTER_Y + 11)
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
                    o = (u_long *)((z >> 3) * 4 + (s32)ot); /* FAKE(expr): integer arithmetic puts the index first in the addu */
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
                    prim->x0 = prim->x2 = x;
                    prim->x1 = prim->x3 = x + z;
                    prim->y0 = prim->y1 = y;
                    prim->y2 = prim->y3 = y + z;
                    *(s16 *)&prim->u2 = 0x7FE0;
                    *(s32 *)&prim->u0 = 0x451660E0;
                    *(s32 *)&prim->u1 = 0x003860FF;
                    *(s16 *)&prim->u3 = 0x7FFF;
                    gte_strgbo(prim, 4);
                    prim++;
                }
            }
        }
        a0++;
        s = a0->drawLife;
    } while (s >= 0);
    return (u_long *)prim;
}

u_long *drawGun6TracerQuads(Unk80090A74 *a0, u_long *ot, POLY_FT4 *prim)
{
    s32 *sp;
    int s;
    int k;
    int lim;

    s = a0->drawLife;
    if (s < 0)
        return (u_long *)prim;
    sp = (s32 *)0x1F800000;
    gte_ldrgbdir(0x2E838383);
    gte_ldfc0();
    lim = (s16)stageScene->activeCamera->projectionScale;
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
            z0 = a0->startDepth;
            z1 = a0->endDepth;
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
                w0 = a0->startXY;
                w1 = a0->endXY;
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
                if (y + w0 > RENDER_CENTER_Y && SPH(7) + w1 > RENDER_CENTER_Y)
                {
                    goto next;
                }
                if (y - w0 < -RENDER_CENTER_Y && SPH(7) - w1 < -RENDER_CENTER_Y)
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
                setSegmentQuadVertices(prim, sp);
                prim++;
            }
        }
    next:
        a0++;
        s = a0->drawLife;
    }
    /* FAKE(dead): keeps the initialized depth limit in s5 and a0 in s6. */
    if (lim)
        return (u_long *)prim;
    return (u_long *)prim;
}

void ageLineEffectMasks(u16 *a0)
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

u_long *emitLineEffectCap(u_long *prim, Unk80091A70 *a1, Unk80091CE8 *a2)
{
    int x;
    int y;
    int v;
    int clip;
    int w;
    u_long *p;

    x = a2->radius;
    y = a2->vertices[0].screenXY;
    if (x == 0)
    {
        a2->vertices[0].outcode = getCenteredScreenOutcode((short *)&a2->vertices[0].screenXY);
        a2->vertices[1] = a2->vertices[2] = a2->vertices[0];
        return prim;
    }
    v = a1->rotationAngle;
    gte_ctc2(y << 16 >> 16, 5);
    gte_ctc2(y >> 16, 6);
    y = ((s32 *)anglePairs)[v & 0xFFF];
    gte_mtc2(x, 8);
    gte_mtc2(y << 16 >> 16, 9);
    gte_mtc2(y >> 16, 10);
    gte_gpf12();
    clip = getCenteredScreenOutcode((short *)&a2->vertices[0].screenXY);
    gte_mfc2(y, 25);
    gte_mfc2_n(v, 26);
    w = v & 0xFFFF;
    gte_ctc2(w | (-y << 16), 0);
    gte_ctc2(w, 2);
    gte_ctc2(y << 16, 1);
    gte_ctc2z(3);
    gte_ctc2(0x1000, 4);
    gte_mtc2(0x10000000, 0);
    a2->vertices[0].outcode = clip;
    v = a1->capHalfAngle;
    gte_rtps_b();
    x = ((s32 *)anglePairs)[(v / 3) & 0xFFF];
    y = ((s32 *)anglePairs)[(v * 2 / 3) & 0xFFF];
    v = ((s32 *)anglePairs)[v & 0xFFF];
    a1->localXY0 = x;
    a1->localXY1 = y;
    a1->localXY2 = v;
    gte_swc2o(a1, 14, 0x34);
    gte_lwc2o(a1, 0, 0x28);
    gte_lwc2o(a1, 2, 0x2C);
    gte_lwc2o(a1, 4, 0x30);
    x = *(s16 *)&a1->localXY0;
    y = *(s16 *)&a1->localXY1;
    gte_rtpt_b();
    v = *(s16 *)&a1->localXY2;
    *(s16 *)&a1->localXY0 = -x;
    *(s16 *)&a1->localXY1 = -y;
    *(s16 *)&a1->localXY2 = -v;
    if (clip != 0)
    {
        a1->outcode0 = getCenteredScreenOutcode((short *)&a1->screenXY0);
    }
    gte_swc2o(a1, 12, 0x38);
    gte_swc2o(a1, 13, 0x3C);
    gte_swc2o(a2, 14, 0x14);
    gte_lwc2o(a1, 0, 0x28);
    gte_lwc2o(a1, 2, 0x2C);
    gte_lwc2o(a1, 4, 0x30);
    x = getCenteredScreenOutcode((short *)&a2->vertices[1].screenXY);
    gte_rtpt_b();
    a2->vertices[1].outcode = x;
    if (clip != 0)
    {
        y = getCenteredScreenOutcode((short *)&a1->screenXY1);
        a1->outcode1 = y;
        y &= clip & x;
        if (y != 0)
        {
            y &= getCenteredScreenOutcode((short *)&a1->screenXY2);
        }
    }
    if (!(clip & y))
    {
        QUAD(p);
        x = a2->vertices[1].screenXY;
        y = a2->vertices[0].screenXY;
        v = a2->centerColor;
        p[2] = x;
        p[4] = y;
        p[3] = v;
        x = a1->screenXY2;
        y = a1->screenXY1;
        p[1] = p[5] = p[7] = 0x3A020202;
        p[6] = x;
        p[8] = y;
    }
    gte_swc2o(a1, 12, 0x3C);
    if (clip != 0)
    {
        clip &= getCenteredScreenOutcode((short *)&a1->screenXY2);
        x = a1->outcode0;
        y = a1->outcode1;
    }
    if (!(clip & x & y))
    {
        QUAD(p);
        x = a1->screenXY1;
        y = a2->vertices[0].screenXY;
        v = a2->centerColor;
        p[2] = x;
        p[4] = y;
        p[3] = v;
        x = a1->screenXY0;
        y = a1->screenXY2;
        p[1] = p[5] = p[7] = 0x3A020202;
        p[6] = x;
        p[8] = y;
    }
    gte_swc2o(a1, 13, 0x38);
    gte_swc2o(a2, 14, 0x1C);
    clip &= a2->vertices[2].outcode = getCenteredScreenOutcode((short *)&a2->vertices[2].screenXY);
    if (clip == 0 || (clip &= getCenteredScreenOutcode((short *)&a1->screenXY1)) == 0)
    {
        QUAD(p);
        x = a2->vertices[2].screenXY;
        y = a2->vertices[0].screenXY;
        v = a2->centerColor;
        p[2] = x;
        p[4] = y;
        p[3] = v;
        x = a1->screenXY1;
        y = a1->screenXY2;
        p[1] = p[5] = p[7] = 0x3A020202;
        p[6] = x;
        p[8] = y;
    }
    return prim;
}

u_long *emitLineEffectDisc(u_long *prim, Unk80091A70 *a1, Unk80091CE8 *a2)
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

    x = a2->radius;
    y = a2->vertices[0].screenXY;
    if (x == 0)
    {
        return prim;
    }
    v = a1->rotationAngle;
    gte_ctc2(y << 16 >> 16, 5);
    gte_ctc2(y >> 16, 6);
    y = ((s32 *)anglePairs)[v & 0xFFF];
    gte_mtc2(x, 8);
    gte_mtc2(y << 16 >> 16, 9);
    gte_mtc2(y >> 16, 10);
    p = prim;
    a1->localXY0 = 0x10000000;
    gte_gpf12_b();
    clip = getCenteredScreenOutcode((short *)&a2->vertices[0].screenXY);
    gte_mfc2(y, 25);
    gte_mfc2_n(v, 26);
    v &= 0xFFFF;
    gte_ctc2(v | (-y << 16), 0);
    gte_ctc2(v, 2);
    gte_ctc2(y << 16, 1);
    gte_ctc2z(3);
    gte_ctc2(0x1000, 4);
    a1->localXY1 = 0x0EC8061F;
    a1->localXY2 = 0x0B500B50;
    for (i = 0; i < 8; i++)
    {
        gte_lwc2o(a1, 0, 0x28);
        gte_lwc2o(a1, 2, 0x2C);
        gte_lwc2o(a1, 4, 0x30);
        x = a2->centerColor;
        y = a2->vertices[0].screenXY;
        gte_rtpt_b();
        p[1] = 0x3A030303;
        p[5] = 0x30303;
        p[7] = 0x30303;
        p[3] = x;
        p[4] = y;
        if (i & 1)
        {
            q = (s32 *)anglePairs;
            t2 = q + 0x200;
            k = (i + 1) * 0x100;
            x = q[k];
            w = q + 0x100;
            y = w[k];
            w = t2;
            v = w[k];
            a1->localXY0 = x;
            a1->localXY1 = y;
            a1->localXY2 = v;
        }
        else
        {
            x = *(s16 *)&a1->localXY0;
            y = *(s16 *)&a1->localXY1;
            v = *(s16 *)&a1->localXY2;
            *(s16 *)&a1->localXY0 = -x;
            *(s16 *)&a1->localXY1 = -y;
            *(s16 *)&a1->localXY2 = -v;
        }
        if (clip != 0)
        {
            gte_swc2o(a1, 12, 0x34);
            gte_swc2o(a1, 13, 0x38);
            gte_swc2o(a1, 14, 0x3C);
            x = clip;
            x &= getCenteredScreenOutcode((short *)&a1->screenXY0);
            if (x != 0)
            {
                x &= getCenteredScreenOutcode((short *)&a1->screenXY1);
                if (x != 0)
                {
                    x &= getCenteredScreenOutcode((short *)&a1->screenXY2);
                    if (x != 0)
                    {
                        continue;
                    }
                }
            }
            x = a1->screenXY0;
            y = a1->screenXY1;
            v = a1->screenXY2;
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

void drawRoundedLineEffect(u_long *ot, Unk80091CE8 *a1, Unk80091CE8 *a2, Unk80091A70 *a3)
{
    int x;
    int y;
    int len;
    u_long *prim;
    u_long *p;
    SkyEffectDrawHeader *sp;

    x = *(s16 *)&a1->vertices[0].screenXY - *(s16 *)&a2->vertices[0].screenXY;
    y = ((s16 *)&a1->vertices[0].screenXY)[1] - ((s16 *)&a2->vertices[0].screenXY)[1];
    a3->rotationAngle = ratan2(-x, y);
    len = gteVectorLength(x, y, 0);
    sp = (SkyEffectDrawHeader *)0x1F800000;
    gte_ReadRotMatrix(a3);
    gte_ReadRotMatrix_tr(a3);
    gte_ldvz3(sp->projectionScale);
    prim = sp->packetCursor;
    x = a1->radius - a2->radius;
    if (abs(x) >= len)
    {
        if (x >= 0)
        {
            prim = emitLineEffectDisc(prim, a3, a1);
        }
        else
        {
            prim = emitLineEffectDisc(prim, a3, a2);
        }
    }
    else
    {
        y = angleAsin((x << 14) / len);
        a3->capHalfAngle = (y >> 2) + 0x400;
        prim = emitLineEffectCap(prim, a3, a1);
        a3->capHalfAngle = 0x400 - (y >> 2);
        a3->rotationAngle += 0x800;
        prim = emitLineEffectCap(prim, a3, a2);
        len = a1->vertices[0].outcode & a2->vertices[0].outcode;
        if (!(len & a1->vertices[1].outcode & a2->vertices[2].outcode))
        {
            QUAD(p);
            x = a1->vertices[0].screenXY;
            y = a2->vertices[0].screenXY;
            p[2] = x;
            p[4] = y;
            x = a1->vertices[1].screenXY;
            y = a2->vertices[2].screenXY;
            p[6] = x;
            p[8] = y;
            x = a1->centerColor;
            y = a2->centerColor;
            p[5] = p[7] = 0x20202;
            p[1] = ((u_long)x << 8 >> 8) | 0x3A000000;
            p[3] = y;
        }
        if (!(len & a1->vertices[2].outcode & a2->vertices[1].outcode))
        {
            QUAD(p);
            x = a1->vertices[0].screenXY;
            y = a2->vertices[0].screenXY;
            p[2] = x;
            p[4] = y;
            x = a1->vertices[2].screenXY;
            y = a2->vertices[1].screenXY;
            p[6] = x;
            p[8] = y;
            x = a1->centerColor;
            y = a2->centerColor;
            p[5] = p[7] = 0x20202;
            p[1] = ((u_long)x << 8 >> 8) | 0x3A000000;
            p[3] = y;
        }
    }
    p = prim - 9;
    if (sp->packetCursor != prim)
    {
        addPrims_lu(ot, sp->packetCursor, p);
        sp->packetCursor = prim;
    }
    gte_SetRotMatrix(a3);
    gte_ctc2z(5);
    gte_ctc2z(6);
}

int signedDistanceToOriginPlane(VECTOR *a0, VECTOR *a1)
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
    x = sqrtMantissas[x - 0x40];
    y = (0x1F - y) >> 1;
    x = (x << y) >> 12;
    return bx / x;
}

void interpolateEffectVectorQ12(VECTOR *a0, s32 *a1, VECTOR *a2, int a3)
{
    gte_lddp(a3);
    gte_ldlvl(a0);
    gte_ldfc_v(a1);
    gte_intpl();
    gte_stlvnl(a2);
}

int clipLineEffectToFrustum(VECTOR *a0, VECTOR *a1, int near, VECTOR *work)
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
            interpolateEffectVectorQ12(a0, (s32 *)a1, a0, t);
        }
        else
        {
            interpolateEffectVectorQ12(a0, (s32 *)a1, a1, t);
        }
    }
    gte_cfc2(z0, 26);
    work[0].vx = 0xB8;
    work[0].vy = (RENDER_CENTER_Y + 24);
    work[0].vz = z0;
    work[1].vx = -0xB8;
    work[1].vy = (RENDER_CENTER_Y + 24);
    work[1].vz = z0;
    work[2].vx = -0xB8;
    work[2].vy = -(RENDER_CENTER_Y + 24);
    work[2].vz = z0;
    work[3].vx = 0xB8;
    work[3].vy = -(RENDER_CENTER_Y + 24);
    work[3].vz = z0;
    for (i = 0; i < 4; i++)
    {
        OuterProduct0(&work[i], &work[(i + 1) & 3], &work[4]);
        z0 = signedDistanceToOriginPlane(&work[4], a0);
        z1 = signedDistanceToOriginPlane(&work[4], a1);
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
                interpolateEffectVectorQ12(a0, (s32 *)a1, a0, t);
            }
            else
            {
                interpolateEffectVectorQ12(a0, (s32 *)a1, a1, t);
            }
        }
    }
    return 1;
}

/* The scratchpad from 0x1F80001C as drawLineEffectSlot lays it out. */
typedef struct {
    u_long *orderingTableEntry;
    VECTOR viewStart;
    VECTOR viewEnd;
    VECTOR frustumScratch;
    char pad34[0x40];
    Unk80091CE8 projectedStart;
    Unk80091CE8 projectedEnd;
    Unk80091A70 capScratch;
    MATRIX savedRotation;
    s32 identityRotation[5];
} Unk8009236C_w;

#define EFFECT_VIEW ((SkyEffectDrawHeader *)view)
#define EFFECT_WORK ((Unk8009236C_w *)work)
#define EFFECT_SLOT ((LineEffect *)slot)

void drawLineEffectSlot(void *view, void *work, void *slot)
{
    s32 kind;
    s32 ang;
    s32 sh;
    s32 x;
    s32 y;
    s32 z;
    s32 n;
    s32 m;

    kind = EFFECT_SLOT->kind;
    ang = EFFECT_SLOT->colorAngleOrCue;
    sh = 0xC;
    if (kind == 2)
    {
        sh = 0xF;
    }
    x = (EFFECT_SLOT->startX - EFFECT_VIEW->cameraX) >> sh;
    if ((u32)(x + 0x8000) > 0xFFFF)
    {
        return;
    }
    y = (EFFECT_SLOT->startY - EFFECT_VIEW->cameraY) >> sh;
    if ((u32)(y + 0x8000) > 0xFFFF)
    {
        return;
    }
    z = (EFFECT_SLOT->startZ - EFFECT_VIEW->cameraZ) >> sh;
    if ((u32)(z + 0x8000) > 0xFFFF)
    {
        return;
    }
    gte_mtc2(x, 9);
    gte_mtc2(y, 10);
    gte_mtc2(z, 11);
    x = (EFFECT_SLOT->endX - EFFECT_VIEW->cameraX) >> sh;
    gte_rtir_b();
    if ((u32)(x + 0x8000) > 0xFFFF)
    {
        return;
    }
    y = (EFFECT_SLOT->endY - EFFECT_VIEW->cameraY) >> sh;
    if ((u32)(y + 0x8000) > 0xFFFF)
    {
        return;
    }
    z = (EFFECT_SLOT->endZ - EFFECT_VIEW->cameraZ) >> sh;
    if ((u32)(z + 0x8000) > 0xFFFF)
    {
        return;
    }
    gte_swc2o(work, 25, 4);
    gte_swc2o(work, 26, 8);
    gte_swc2o(work, 27, 12);
    gte_mtc2(x, 9);
    gte_mtc2(y, 10);
    gte_mtc2(z, 11);
    n = EFFECT_VIEW->projectionScale >> 2;
    gte_rtir_b();
    if (n <= 0)
    {
        n = 1;
    }
    gte_swc2o(work, 25, 20);
    gte_swc2o(work, 26, 24);
    gte_swc2o(work, 27, 28);
    if (clipLineEffectToFrustum(&EFFECT_WORK->viewStart, &EFFECT_WORK->viewEnd, n, &EFFECT_WORK->frustumScratch) == 0)
    {
        return;
    }

    /* Project both clipped points with an identity rotation. */
    EFFECT_WORK->identityRotation[0] = 0x1000;
    EFFECT_WORK->identityRotation[2] = 0x1000;
    EFFECT_WORK->identityRotation[4] = 0x1000;
    EFFECT_WORK->identityRotation[1] = 0;
    EFFECT_WORK->identityRotation[3] = 0;
    gte_SetRotMatrix(EFFECT_WORK->identityRotation);
    y = EFFECT_WORK->viewStart.vy;
    z = EFFECT_WORK->viewStart.vz;
    gte_mtc2((u16)EFFECT_WORK->viewStart.vx | ((u32)y << 16), 0);
    gte_mtc2(z, 1);
    y = EFFECT_WORK->viewEnd.vy;
    n = EFFECT_WORK->viewEnd.vz;
    gte_mtc2((u16)EFFECT_WORK->viewEnd.vx | ((u32)y << 16), 2);
    gte_mtc2(n, 3);
    m = n;
    if (z < n)
    {
        m = z;
    }
    gte_rtpt_b();
    m >>= 0xF - sh;
    if (m >= 0xFFF)
    {
        m = 0xFFE;
    }
    else if (m < 0)
    {
        m = 0;
    }
    EFFECT_WORK->orderingTableEntry = EFFECT_VIEW->orderingTable + m;
    if (kind == 3)
    {
        m = ang;
    }
    else
    {
        /* FAKE(expr): index before the table base puts the mask in the branch delay slot. */
        m = *(s16 *)((ang & 0xFFF) * 4 + (int)anglePairs);
        if (m == 0)
        {
            m = -0x1000;
        }
    }
    gte_swc2o(work, 12, 0x80);
    gte_swc2o(work, 13, 0xA0);
    gte_SetRotMatrix(&EFFECT_WORK->savedRotation);
    gte_ctc2(0x30, 21);
    gte_ctc2(0x30, 22);
    gte_ctc2(0x30, 23);
    gte_lddp(m);
    gte_mtc2z(6);
    gte_mtc2(0x279327, 20);
    gte_mtc2(0x838383, 21);
    if (z == 0)
    {
        z = 1;
    }
    if (n == 0)
    {
        n = 1;
    }
    gte_dpct_b();
    if (kind == 3)
    {
        /* Kind 3 also uses the low bytes of the first point as widths. */
        z = (((u8 *)slot)[4] * EFFECT_VIEW->projectionScale) / z;
        n = (((u8 *)slot)[8] * EFFECT_VIEW->projectionScale) / n;
    }
    else
    {
        sh = 8;
        if (kind == 2)
        {
            sh = 0xC;
        }
        sh *= EFFECT_VIEW->projectionScale;
        z = sh / z;
        n = sh / n;
    }
    if (z < 2)
    {
        z = 2;
    }
    if (n < 2)
    {
        n = 2;
    }

    /* Draw the full width first, then the half-width strip. */
    EFFECT_WORK->projectedStart.radius = z;
    EFFECT_WORK->projectedEnd.radius = n;
    gte_mfc2(m, 20);
    gte_mfc2(y, 21);
    EFFECT_WORK->projectedStart.centerColor = EFFECT_WORK->projectedEnd.centerColor = m;
    drawRoundedLineEffect(EFFECT_WORK->orderingTableEntry, &EFFECT_WORK->projectedStart, &EFFECT_WORK->projectedEnd, &EFFECT_WORK->capScratch);
    EFFECT_WORK->projectedStart.centerColor = EFFECT_WORK->projectedEnd.centerColor = y;
    EFFECT_WORK->projectedStart.radius = z >> 1;
    EFFECT_WORK->projectedEnd.radius = n >> 1;
    drawRoundedLineEffect(EFFECT_WORK->orderingTableEntry, &EFFECT_WORK->projectedStart, &EFFECT_WORK->projectedEnd, &EFFECT_WORK->capScratch);
}

#undef EFFECT_SLOT
#undef EFFECT_WORK
#undef EFFECT_VIEW

void drawActiveLineEffects(u16 *a0)
{
    u32 m;
    LineEffect *p;
    void *q;
    void *sp;

    m = a0[0];
    p = (LineEffect *)(a0 + 2);
    if (m != 0)
    {
        q = (void *)0x1F80001C;
        sp = (void *)0x1F800000;
        gte_ReadRotMatrix((MATRIX *)0x1F800118);
        do
        {
            if (m & 1)
            {
                drawLineEffectSlot(sp, q, p);
            }
            m >>= 1;
            p++;
        } while (m != 0);
    }
}

void stepTerrainStrikeEffect(TerrainStrike *a0)
{
    Unk800BCF90_1098 *e;
    RECT *r;
    int t;
    int s;

    if (a0->active != 0)
    {
        t = a0->age;
        if (t >= 0x31)
        {
            a0->active = 0;
            return;
        }
        a0->age = t + 1;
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
            spawnLineEffect(a0->lower, a0->upper, s, 2);
        }
        if (t >= 4 && t <= 8)
        {
            r = (RECT *)0x1F800000;
            r->x = -160;
            r->y = -RENDER_CENTER_Y;
            r->w = 0x140;
            r->h = RENDER_HEIGHT;
            stageScene->packetCursor = drawSignedFadeRect(stageScene->activeOrderingTable + 2, stageScene->packetCursor, (u_long *)0x1F800000, (0x400 >> (t - 4)) + 0x100);
        }
        if (t == 9)
        {
            e = (Unk800BCF90_1098 *)reserveEffectPoolSlot(&stageEffects->burstMask, 1, 6);
            if (e != 0)
            {
                e->age = 0;
                e->lifetime = (rand() & 7) + 0x3C;
                e->x = a0->center[0];
                e->y = a0->center[1];
                e->z = a0->center[2];
                e->velocityXOrBurstPitch = 0x400;
                e->velocityYOrBurstYaw = 0;
                e->velocityZOrBurstKind = 1;
                e->motionFlagsOrBurstSize = (rand() & 0xFF) + 0x7D0;
            }
        }
        if (t >= 0x10)
        {
            s = (0x30 - t) << 5;
            stageScene->packetCursor = drawScreenNoise(stageScene->activeOrderingTable + 2, stageScene->packetCursor, s + (rand() & 0x1FF));
        }
    }
}

void clearMovieFrameEffects(void)
{
    int i;

    for (i = 0; i < 3; i++)
    {
        stageEffects->pointPool.activeMasks[i] &= ~stageEffects->pointPool.movieFrameMasks[i];
        stageEffects->pointPool.movieFrameMasks[i] = 0;
    }
    stageEffects->burstMask = 0;
    stageEffects->lineMasks = 0;
    stageEffects->strike.active = 0;
}

Unk800BCF90_60C *reserveMovieFramePoint(void)
{
    int i;
    int bit;
    u32 m;
    Unk800BCF90_60C *e;
    Unk800BCF90_600 *q;

    q = &stageEffects->pointPool;
    for (i = 0; i < 3; i++)
    {
        m = q->activeMasks[i];
        if (m != -1)
        {
            bit = 1;
            e = q->slots[i];
            while (m & bit)
            {
                bit <<= 1;
                e++;
            }
            q->activeMasks[i] = m | bit;
            q->movieFrameMasks[i] |= bit;
            return e;
        }
    }
    return 0;
}

void emitShortMoviePoint(void *arg)
{
    MoviePointSource *p;
    Unk800BCF90_1098 *e;
    int s;
    int x;
    int y;
    int z;
    int vx;
    int vy;
    int vz;

    s = ((MoviePointSource *)arg)->sizeScale;
    x = ((MoviePointSource *)arg)->originX + ((s * ((rand() & 0xFF) - 0x80)) >> 3);
    y = ((MoviePointSource *)arg)->originY + ((s * ((rand() & 0xFF) - 0x80)) >> 3);
    z = ((MoviePointSource *)arg)->originZ + ((s * ((rand() & 0xFF) - 0x80)) >> 3);
    p = arg;
    /* FAKE(var): the parameter is reused for the slot, as retail's registers have it */
    arg = reserveEffectPoolSlot((s32 *)&stageEffects->pointPool, 3, 7);
    if (arg != 0)
    {
        ((Unk800BCF90_1098 *)arg)->lifetime = 10;
        ((Unk800BCF90_1098 *)arg)->age = 0;
        ((Unk800BCF90_1098 *)arg)->x = x;
        ((Unk800BCF90_1098 *)arg)->y = y;
        ((Unk800BCF90_1098 *)arg)->z = z;
        ((Unk800BCF90_1098 *)arg)->motionFlagsOrBurstSize = 0;
        ((Unk800BCF90_1098 *)arg)->drawParams = 0x100;
        ((Unk800BCF90_1098 *)arg)->baseSize = (s * ((rand() & 0x3F) + 0x4E)) >> 12;
    }
    if (((*(u32 *)p >> 13) & 1) && (rand() & 1))
    {
        e = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);
        if (e != 0)
        {
            vx = (u16)p->f4 << 16;
            vy = (u16)p->f6 << 16;
            vz = (u16)p->f8 << 16;
            e->age = 0;
            e->lifetime = (rand() & 7) + 0x14;
            e->drawParams = 0;
            e->baseSize = (rand() & 7) + 0xC;
            e->x = x + (vx >> 16);
            e->y = y + (vy >> 16);
            e->z = z + (vz >> 16);
            e->velocityXOrBurstPitch = (vx >> 17) + (rand() & 0xFF) - 0x80;
            e->velocityYOrBurstYaw = (vy >> 17) + (rand() & 0xFF) - 0x80;
            e->velocityZOrBurstKind = (vz >> 17) + (rand() & 0xFF) - 0x80;
            e->motionFlagsOrBurstSize = 0x188;
        }
    }
}

void emitDelayedMoviePoint(MoviePointSource *a0)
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

    if (((*(s32 *)&stageScene->sceneTicks + a0->f2) & 1) == 0)
    {
        s = a0->sizeScale;
        x = a0->originX + ((s * ((rand() & 0xFF) - 0x80)) >> 2);
        y = a0->originY + ((s * ((rand() & 0xFF) - 0x80)) >> 2);
        z = a0->originZ + ((s * ((rand() & 0xFF) - 0x80)) >> 2);
        if (((*(u32 *)a0 >> 14) & 1) && (rand() & 3))
        {
            e = (Unk800BCF90_1098 *)reserveEffectPoolSlot((s32 *)&stageEffects->pointPool, 3, 7);
            if (e != 0)
            {
                e->lifetime = 10;
                e->age = 0;
                e->x = x;
                e->y = y;
                e->z = z;
                e->motionFlagsOrBurstSize = 0;
                e->drawParams = 0x100;
                e->baseSize = (s * ((rand() & 0x3F) + 0x3A)) >> 12;
            }
        }
        e = (Unk800BCF90_1098 *)reserveEffectPoolSlot((s32 *)&stageEffects->pointPool, 3, 7);
        if (e != 0)
        {
            e->age = -3;
            e->lifetime = 0x28;
            e->x = x;
            e->y = y;
            e->z = z;
            e->motionFlagsOrBurstSize = 0;
            e->drawParams = 0x210;
            e->baseSize = (s * ((rand() & 0x7F) + 0x4C)) >> 12;
        }
        if (((*(u32 *)a0 >> 13) & 1) && (rand() & 1))
        {
            e2 = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);
            if (e2 != 0)
            {
                vx = (u16)a0->f4 << 16;
                vy = (u16)a0->f6 << 16;
                vz = (u16)a0->f8 << 16;
                e2->age = 0;
                e2->lifetime = (rand() & 7) + 0x14;
                e2->drawParams = 0;
                e2->baseSize = (rand() & 7) + 0xC;
                e2->x = x + (vx >> 16);
                e2->y = y + (vy >> 16);
                e2->z = z + (vz >> 16);
                e2->velocityXOrBurstPitch = (vx >> 17) + (rand() & 0xFF) - 0x80;
                e2->velocityYOrBurstYaw = (vy >> 17) + (rand() & 0xFF) - 0x80;
                e2->velocityZOrBurstKind = (vz >> 17) + (rand() & 0xFF) - 0x80;
                e2->motionFlagsOrBurstSize = 0x188;
            }
        }
    }
}

void emitRisingMoviePoint(Unk8009351C *a0)
{
    Unk800BCF90_60C *e;
    int s;

    if (((*(s32 *)&stageScene->sceneTicks + a0->ageOrPhase) & 3) == 0)
    {
        s = a0->sizeScale;
        e = (Unk800BCF90_60C *)reserveEffectPoolSlot((s32 *)&stageEffects->pointPool, 3, 7);
        if (e != 0)
        {
            e->packedAgeLifetime = 0x500000;
            e->x = a0->originX + ((s * ((rand() & 0x3F) - 0x20)) >> 1);
            e->y = a0->originY + ((s * ((rand() & 0x3F) - 0x20)) >> 1);
            e->z = a0->originZ + ((s * ((rand() & 0x3F) - 0x20)) >> 1);
            e->velocityX = (s * ((rand() & 0x3F) - 0x20)) >> 12;
            e->velocityY = -(s * 0x90) >> 12;
            e->velocityZ = (s * ((rand() & 0x3F) - 0x20)) >> 12;
            e->motionFlags = 0x80;
            e->drawParams = 0x210;
            e->baseSize = (s * ((rand() & 0x3F) + 0x58)) >> 12;
        }
    }
}

void emitMovingMoviePoint(MoviePointSource *a0)
{
    Unk800BCF90_1098 *e;
    int t;
    int s;
    int x;
    int y;
    int z;

    if ((*(s32 *)&stageScene->sceneTicks & 1) == 0)
    {
        e = (Unk800BCF90_1098 *)reserveEffectPoolSlot((s32 *)&stageEffects->pointPool, 3, 7);
        if (e != 0)
        {
            t = a0->f2;
            s = a0->sizeScale;
            e->age = t / 1024;
            e->lifetime = ((rand() & 0xF) + 0x40) * t / 4096;
            x = a0->f4;
            y = a0->f6;
            z = a0->f8;
            e->motionFlagsOrBurstSize = 6;
            e->velocityXOrBurstPitch = x;
            e->velocityYOrBurstYaw = y;
            e->velocityZOrBurstKind = z;
            x = a0->originX + (x << 9);
            y = a0->originY + (y << 9);
            z = a0->originZ + (z << 9);
            e->x = x + ((((rand() & 0xFF) - 0x80) * s) >> 3);
            e->y = y + ((((rand() & 0xFF) - 0x80) * s) >> 3);
            e->z = z + ((((rand() & 0xFF) - 0x80) * s) >> 3);
            e->drawParams = 0x111;
            e->baseSize = (((rand() & 0xF) + 0xF0) * s) >> 12;
        }
    }
}

void emitTrailingMovieParticle(MoviePointSource *a0, int a1)
{
    Unk800BCF90_1098 *e;
    int x;
    int y;
    int z;

    e = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);
    if (e != 0)
    {
        e->age = 0;
        x = a0->f4;
        y = a0->f6;
        z = a0->f8;
        e->velocityXOrBurstPitch = x;
        e->velocityYOrBurstYaw = y;
        e->velocityZOrBurstKind = z;
        e->x = a0->originX - (x << 8) - (x << 6);
        e->y = a0->originY - (y << 8) - (y << 6);
        e->z = a0->originZ - (z << 8) - (z << 6);
        e->baseSize = ((rand() & 0x7F) + 0xA0) * a0->sizeScale / 4096;
        if (a1 == 2)
        {
            e->lifetime = a0->f2 / 256;
            e->motionFlagsOrBurstSize = 0x8C;
            e->drawParams = 0xA04;
        }
        else
        {
            e->lifetime = a0->f2 * 80 / 4096;
            e->motionFlagsOrBurstSize = 0x18D;
            if (a1 == 0)
            {
                e->drawParams = 0x1600;
            }
            else
            {
                e->drawParams = 0x1603;
            }
        }
    }
}

void emitMovieBurst(Unk8009351C *a0, int a1)
{
    Unk800BCF90_33C0 *e;
    Unk8009351C *s;
    int x;
    int y;
    int z;

    e = reserveEffectPoolSlot(&stageEffects->burstMask, 1, 6);
    if (e != 0)
    {
        s = a0; /* FAKE(var): retail copies the saved argument to a0 after the call and reads through the copy */
        x = s->originX;
        y = s->originY;
        z = s->originZ;
        e->x = x;
        e->y = y;
        e->z = z;
        if (a1 != 0)
        {
            x = s->packedAgeLifetimeOrAngles;
            e->drawKind = 1;
            e->packedPitchYawOrCallback = x;
        }
        else
        {
            e->drawKind = 0;
        }
        x = s->ageOrPhase;
        y = s->sizeScale;
        e->packedAgeLifetime = x | 0x10000000;
        e->baseSize = y;
    }
}

void emitMovieFramePoint(Unk8009351C *a0, int a1)
{
    Unk800BCF90_60C *e;
    int x;
    int y;

    e = reserveMovieFramePoint();
    if (e != 0)
    {
        x = a0->originX;
        y = a0->originY;
        e->x = x;
        e->y = y;
        x = a0->originZ;
        y = a0->packedAgeLifetimeOrAngles;
        e->z = x;
        e->packedAgeLifetime = y;
        x = a0->sizeScale;
        e->motionFlags = 0;
        e->baseSize = x;
        if (a1 < 4)
        {
            e->drawParams = (a1 & 3) << 8;
        }
        else
        {
            e->drawParams = (((a1 & 1) + 1) << 8) | 0x10;
        }
    }
}

void emitSeededMoviePoints(MoviePointSource *a0, int n, int kind)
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
        px = a0->originX;
        py = a0->originY;
        pz = a0->originZ;
        t = a0->f4;
        sp = a0->f6;
        r = a0->sizeScale;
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
            e = reserveMovieFramePoint();
            if (e != 0)
            {
                e->packedAgeLifetime = age | (rnd << 16);
                rnd = rand();
                a = ((rnd & 0x1FF) - 0x100) * sp;
                b = (((rnd >> 2) & 0x1FF) - 0x100) * sp;
                c = (((rnd >> 4) & 0x1FF) - 0x100) * sp;
                e->motionFlags = 0;
                e->x = px + (a << 4);
                e->y = py + (b << 4);
                e->z = pz + (c << 4);
                rnd = rand();
                e->baseSize = (r * (((rnd >> 3) & 0x7FF) + 0xC00)) >> 12;
                if (kind != 0)
                {
                    if (kind == 1)
                    {
                        e->drawParams = 0x110;
                    }
                    else
                    {
                        e->drawParams = 0x210;
                    }
                }
                else if (rnd & 3)
                {
                    e->drawParams = 0x100;
                }
                else
                {
                    e->drawParams = 0;
                }
            }
        }
        srand(seed);
    }
}

void emitScatteredMovieParticles(MoviePointSource *a0, int n)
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
        px = a0->originX;
        py = a0->originY;
        pz = a0->originZ;
        t = a0->f4;
        s = a0->f6;
        r = a0->sizeScale;
        for (i = 0; i < n; i++)
        {
            e = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);
            if (e == 0)
            {
                break;
            }
            *(s32 *)&e->age = (t + i * 2) << 16;
            rnd = rand();
            a = ((((rnd >> 2) & 0xFF) - 0x80) * s) >> 8;
            b = ((((rnd >> 4) & 0xFF) - 0x80) * s) >> 8;
            c = (((rnd & 0xFF) - 0x80) * s) >> 8;
            e->motionFlagsOrBurstSize = 0x188;
            e->x = px + (a << 9);
            e->y = py + (b << 9);
            e->z = pz + (c << 9);
            e->velocityXOrBurstPitch = c;
            e->velocityYOrBurstYaw = a - (a >> 2);
            e->velocityZOrBurstKind = b;
            e->baseSize = r * ((rand() & 0xFFF) + 0x800) / 4096;
        }
    }
}

/* Kind 3 stores the two widths in the low bytes of the first point. */
void emitMovieLineEffect(void *arg)
{
    Unk80093944 *a0 = arg;
    LineEffect *e;
    int x;
    int y;
    int z;
    int b;
    int c;

    e = allocateEffectSlot();
    if (e != 0)
    {
        x = a0->colorCue;
        e->kind = 3;
        e->colorAngleOrCue = x;
        x = a0->startX;
        y = a0->startY;
        z = a0->startZ;
        b = a0->startWidth;
        c = a0->endWidth;
        e->startX = ((u32)(x >> 8) << 8) | b;
        e->startY = ((u32)(y >> 8) << 8) | (c & 0xFF);
        e->startZ = z;
        x = a0->endX;
        y = a0->endY;
        z = a0->endZ;
        e->endX = x;
        e->endY = y;
        e->endZ = z;
    }
}

#ifdef REGION_INTERNATIONAL
INCLUDE_ASM(RESIDENT_ASM "/game_80090210", drawLetterbox);
#else
u_long *drawLetterbox(u_long *ot, u_long *prim, int amount)
{
    u_long *p1;
    u_long *p2;
    int h1;
    int h2;
    int y;
    int pageY;
    int b;
    u_long *o;
    u_long tag, link;

    if (amount <= 0)
        return prim;
    if (amount >= 0x1000)
        amount = 0x1000;
    else
        amount = ((const s16 (*)[2])anglePairs)[amount >> 2][0];
    h1 = (amount << 5) >> 12;
    h2 = (amount * 48) >> 12;
    b = RENDER_HEIGHT - h2;
    pageY = (gameDisplayState->displayBufferIndex != 0) << 8;
    prim[0] = 0x02000000;
    y = pageY + h1;
    prim[1] = ((y & 0x3FF) << 10) | 0xE3000000;
    prim[2] = (((y + (b - h1) - 1) & 0x3FF) << 10) | 0xE400013F;
    p2 = prim + 6;
    prim[0] = ot[0xFFF] | 0x02000000;
    ot[0xFFF] = (u_long)prim << 8 >> 8;
    p1 = prim + 3;
    p1[0] = ((u_long)p2 << 8 >> 8) | 0x02000000;
    p1[1] = (pageY << 10) | 0xE3000000;
    p1[2] = ((pageY + 0xEF) << 10) | 0xE400013F;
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
    getaddr_l(o, tag);
    link = (u_long)p1 << 8;
    setaddr_l(p2, tag);
    linkOrderingEntry(o, link);
    return prim + 13;
}
#endif

u_long *drawSignedFadeRect(u_long *ot, u_long *prim, u_long *a2, int a3)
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

u_long *drawMovieFade(u_long *ot, u_long *prim, int a2, int a3)
{
    u_long *p;
    s32 *r;

    if (a3 >= 0x1000)
    {
        return prim;
    }
    r = (s32 *)0x1F800000;
    r[0] = 0;
    r[1] = RENDER_SIZE_WH;
    a3 = 0x1000 - a3;
    if (a2 == 0)
    {
        a3 = -a3;
    }
    stageEffects->effectFlags = 1;
    prim = drawSignedFadeRect(ot, prim, (u_long *)0x1F800000, a3);
    p = prim;
    prim += 2;
    p[0] = 0x01000000;
    p[1] = 0xE6000001;
    addPrim(ot, p);
    return prim;
}

u_long *drawRedScreenFlash(u_long *ot, u_long *prim, int a2)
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
    p[2] = RENDER_ORIGIN_XY;
    p[3] = RENDER_SIZE_WH;
    gte_strgbo(p, 4);
    return prim;
}

void emitMoviePulseParticles(int x, int y, int z, int flag)
{
#ifdef REGION_INTERNATIONAL
    enum { PULSE_SHORT_LIFE = 9, PULSE_LONG_LIFE = 20, PULSE_BASE_SIZE = 1200 };
#else
    enum { PULSE_SHORT_LIFE = 12, PULSE_LONG_LIFE = 30, PULSE_BASE_SIZE = 1600 };
#endif
    Unk800BCF90_1098 *e;

    if ((flag & 1) && (e = (Unk800BCF90_1098 *)reserveEffectPoolSlot((s32 *)&stageEffects->pointPool, 3, 7)) != 0)
    {
        if (rand() & 1)
        {
            e->age = -1;
            e->lifetime = (rand() & 7) + PULSE_SHORT_LIFE;
            e->x = x + ((rand() - 0x4000) << 9);
            e->y = y;
            e->z = z + ((rand() - 0x4000) << 9);
            e->motionFlagsOrBurstSize = 0;
            e->drawParams = 0x100;
            e->baseSize = (rand() & 0x1FF) + 0x3E8;
        }
        else
        {
            e->age = -1;
            e->lifetime = (rand() & 7) + PULSE_LONG_LIFE;
            e->x = x + ((rand() - 0x4000) << 9);
            e->y = y;
            e->z = z + ((rand() - 0x4000) << 9);
            e->motionFlagsOrBurstSize = 0;
            e->drawParams = 0x210;
            e->baseSize = (rand() & 0xFF) + PULSE_BASE_SIZE;
        }
    }
    if ((rand() & 1) && (e = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7)) != 0)
    {
        e->age = 0;
        e->lifetime = (rand() & 0xF) + 0x3C;
        e->x = x + ((rand() - 0x4000) << 9);
        e->y = y - 0x320000;
        e->z = z + ((rand() - 0x4000) << 9);
        e->motionFlagsOrBurstSize = 0x98;
        e->velocityXOrBurstPitch = (rand() & 0xFF) - 0x80;
        e->velocityZOrBurstKind = (rand() & 0xFF) - 0x80;
        e->velocityYOrBurstYaw = 0;
        e->drawParams = 0;
        e->baseSize = (rand() & 0xFF) + 0xF0;
    }
    e = (Unk800BCF90_1098 *)reserveEffectPoolSlot(stageEffects->particleMasks, 10, 7);
    if (e != 0)
    {
        e->age = 0x1E;
        e->lifetime = (rand() & 7) + 0x50;
        e->x = x + (((rand() - 0x4000) << 9) >> 1);
        e->y = y - 0xC8000;
        e->z = z + (((rand() - 0x4000) << 9) >> 1);
        e->motionFlagsOrBurstSize = 0x98;
        e->velocityXOrBurstPitch = (rand() & 0x7F) - 0x40;
        e->velocityZOrBurstKind = (rand() & 0x7F) - 0x40;
        e->velocityYOrBurstYaw = 0;
        e->drawParams = 0x1E04;
        e->baseSize = (rand() & 0x3FF) + 0x7D0;
    }
}

void stepRedMoviePulse(int t)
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
        stageScene->packetCursor = drawRedScreenFlash(stageScene->activeOrderingTable + 2, stageScene->packetCursor, 0x1000 - a);
        stageEffects->effectFlags = 1;
        if (t < 0x187)
        {
            a = rand();
            if (a & 1)
            {
                stageScene->centerOffsetX += (a >> 1) & 1;
                stageScene->centerOffsetY += (a >> 3) & 7;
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
                emitMoviePulseParticles(x, y, z, t >> 1);
            }
        }
    }
}

void schedulePositionEffectGroup(int a0)
{
    Unk800BCF90_36C4 *e;
    EffectPosition *tbl;
    int n;
    int i;

    switch (a0)
    {
    case 0:
        tbl = effectPositions0;
        n = 7;
        break;
    case 1:
        tbl = effectPositions0;
        n = 5;
        break;
    case 2:
        tbl = effectPositions2;
        n = 5;
        break;
    case 3:
        tbl = effectPositions3;
        n = 12;
        break;
    case 4:
        tbl = effectPositions4;
        n = 10;
        break;
    default:
        return;
    }
    for (i = 0; i < n; i++, tbl++)
    {
        e = (Unk800BCF90_36C4 *)reserveEffectPoolSlot(&stageEffects->callbackMask, 1, 5);
        if (e == 0)
        {
            break;
        }
        e->age = i * 2 + (rand() & 1);
        e->lifetime = 0x7FFF;
        e->x = tbl->x;
        e->y = tbl->y;
        e->z = tbl->z;
        e->callback = emitPeriodicSpark;
    }
}

void triggerMovieSparkGroup(int a0)
{
    if (a0 == 500)
    {
        schedulePositionEffectGroup(0);
    }
}

#ifdef REGION_INTERNATIONAL
INCLUDE_ASM(RESIDENT_ASM "/game_80090210", queueRangeCopies);
#else
u_long *queueRangeCopies(u_long *ot, u_long *p, DRAWENV *env, s16 *offset)
{
    s16 *depth = stageScene->rangeThresholds;
    u_long mask = stageEffects->effectFlags & 4 ? 0xE6000001 : 0xE6000000;
    int i, x, y;
    int word;
    u32 hi;
    typedef struct { u_long tag, areaStart, areaEnd, drawOffset, pad; } Area;
    typedef struct { u_long tag, maskOn, color, pos, size, maskOff; } Fill;
    typedef struct { u_long tag, code[12]; } DoubleMove;
    typedef struct { u_long tag, code[7]; } SingleMove;
    Area *area, *restore;
    Fill *fill;

    /* Alternate one tall VRAM copy with two packets of two square copies each. */
    for (i = 0; i < 16; i++) {
        x = *depth;
        if (i & 1) {
            DoubleMove *first, *last;
            u_long tag, old;
            u_long *slot;

            first = (DoubleMove *)p;
            last = first + 1;
            tag = ((u_long)last << 8 >> 8) | 0x0C000000;
            /* FAKE(expr): byte arithmetic keeps the depth first in both additions. */
            slot = (u_long *)(x * sizeof(*ot) + (u_long)ot);
            first->tag = tag;
            last->tag = 0x0C000000;
            linkPacketChainBlock_l(slot, first, last, old);
            p = (u_long *)(last + 1);

            x = (i & 6) << 5;
            y = (((i & 8) << 5) + 240) << 16;
            first->code[0] = last->code[0] = 0xE6000000;
            first->code[11] = last->code[11] = mask;
            first->code[1] = first->code[6] = last->code[1] = last->code[6] = 0x01000000;
            first->code[2] = first->code[7] = last->code[2] = last->code[7] = 0x80000000;
            first->code[3] = x | y;
            first->code[8] = (x + 16) | y;
            last->code[3] = (x + 32) | y;
            last->code[8] = (x + 48) | y;
            first->code[4] = 0x01000140;
            first->code[9] = 0x01100140;
            last->code[4] = 0x01200140;
            last->code[9] = 0x01300140;
            first->code[5] = first->code[10] = last->code[5] = last->code[10] = 0x100010;
        } else {
            int sourceY;
            u_long *slot = (u_long *)(x * sizeof(*ot) + (u_long)ot);
            SingleMove *move = (SingleMove *)p;

            move->tag = *slot | 0x07000000;
            *slot = (u_long)move << 8 >> 8;
            p = (u_long *)(move + 1);

            x = (i & 6) << 3;
            sourceY = (i & 8) << 3;
            move->code[0] = 0xE6000000;
            move->code[6] = mask;
            move->code[1] = 0x01000000;
            move->code[2] = 0x80000000;
            move->code[3] = (x + 320) | ((sourceY + 384) << 16);
            move->code[4] = 0x01000140;
            move->code[5] = 0x400010;
        }
        depth++;
    }

    /* Set the drawing area for the fill, then restore the caller's clip and offset. */
    area = (Area *)p;
    fill = (Fill *)(p + 5);
    restore = (Area *)(p + 11);
    area->tag = ((u_long)fill << 8 >> 8) | 0x04000000;
    area->areaStart = 0xE3040140;
    area->areaEnd = 0xE404FD4F;
    area->drawOffset = 0xE5080140;
    area->pad = 0;

    /* FAKE(var): x holds the fill color in a3 before the clip coordinates. */
    x = stageScene->terrain.environment->farColor;
    fill->tag = ((u_long)restore << 8 >> 8) | 0x05000000;
    fill->maskOn = 0xE6000001;
    fill->color = ((u32)x << 8 >> 8) | 0x60000000;
    fill->pos = 0;
    fill->size = 0x400010;
    fill->maskOff = mask;

    /* FAKE(var): the loop counter and the three packed coordinate pairs share t1. */
    i = *(s32 *)&env->clip.x;
    restore->tag = 0x04000000;
    x = ((s32)((u32)i << 16) >> 16);
    y = i >> 16;
    i = *(s32 *)&env->clip.w;
    word = x & 0x3FF;
    hi = ((y & 0x3FF) << 10) | 0xE3000000;
    word |= hi;
    restore->areaStart = word;
    x = x + ((s32)((u32)i << 16) >> 16) - 1;
    y = y + (i >> 16) - 1;
    word = x & 0x3FF;
    hi = ((y & 0x3FF) << 10) | 0xE4000000;
    word |= hi;
    i = *(s32 *)offset;
    restore->areaEnd = word;
    word = i & 0x7FF;
    hi = ((i >> 5) & 0x3FF800) | 0xE5000000;
    word |= hi;
    x = *depth;
    restore->drawOffset = word;
    restore->pad = 0;
    addPrims(ot + x, area, restore);
    p = (u_long *)(restore + 1);
    return p;
}
#endif

void initSkyBandView(SkyEffectDrawHeader *a0, SkyEffectScratch *a1)
{
#ifdef REGION_INTERNATIONAL
    /* The PSX groups the position loads and copies the first two angles as a word. */
    Unk800BCE54_28 *camera = stageScene->activeCamera;
    s32 x, y, z;

    x = camera->positionX;
    y = camera->positionY;
    z = camera->positionZ;
    a0->cameraX = x >> 12;
    a0->cameraY = y >> 12;
    a0->cameraZ = z >> 12;
    x = *(u32 *)&camera->angleX;
    y = camera->angleZ;
    z = camera->projectionScale;
    *(u32 *)&a0->cameraAngleX = x;
    a0->cameraAngleZ = y;
    a0->projectionScale = z;
#else
    a0->cameraX = stageScene->activeCamera->positionX >> 12;
    a0->cameraY = stageScene->activeCamera->positionY >> 12;
    a0->cameraZ = stageScene->activeCamera->positionZ >> 12;
    a0->cameraAngleX = stageScene->activeCamera->angleX;
    a0->cameraAngleY = stageScene->activeCamera->angleY;
    a0->cameraAngleZ = stageScene->activeCamera->angleZ;
    a0->projectionScale = stageScene->activeCamera->projectionScale;
#endif
    *(s32 *)&a1->angleOrPoint.vx = (u16)a0->cameraAngleX;
    a1->angleOrPoint.vz = a0->cameraAngleZ;
    buildTransposedYxzRotationQ12(&a1->angleOrPoint, &a1->bandRotation);
    gte_SetRotMatrix(&a1->bandRotation);
    gte_ctc2z(5);
    gte_ctc2z(6);
    gte_ctc2z(7);
    *(s32 *)&a1->projectedEdgeMask = 0;
    a1->screenCorners[0].v.x = a1->screenCorners[3].v.x = -160;
    a1->screenCorners[1].v.x = a1->screenCorners[2].v.x = 160;
    a1->screenCorners[0].v.y = a1->screenCorners[1].v.y = -RENDER_CENTER_Y;
    a1->screenCorners[2].v.y = a1->screenCorners[3].v.y = RENDER_CENTER_Y;
    a1->effectFlags = stageEffects->effectFlags;
    if ((a1->effectFlags & 1) || (stageScene->terrain.environment->skyFlags & 0x400))
    {
        a1->enableBand5 = 1;
    }
    else
    {
        a1->enableBand5 = 0;
    }
}

void projectAndClipSkyEdges(SkyEffectScratch *a0, int n)
{
    s32 *p;
    s32 *q;
    s32 *z;
    int bad;
    int i;
    int t;

    gte_mtc2z(4);
    gte_mtc2z(5);
    p = a0->edgeXY[0];
    q = a0->clipEdgeXY[0];
    z = a0->edgeDepthOrCornerCodes;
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
            clipCenteredScreenSegment(q - 2, q - 1, 0xA0, RENDER_CENTER_Y);
        }
        gte_cfc2_n(bad, 31);
        bad &= 0x6000;
        if (bad == 0)
        {
            gte_swc2o(p, 12, 0);
            gte_swc2o(p, 13, 4);
            gte_swc2o(q, 12, 0);
            gte_swc2o(q, 13, 4);
            a0->projectedEdgeMask |= 1 << i;
        }
    }
    if (bad == 0)
    {
        clipCenteredScreenSegment(q - 2, q - 1, 0xA0, RENDER_CENTER_Y);
    }
}

void classifySkyBandCorners(SkyEffectScratch *a0)
{
    s32 *p;
    s32 *out;
    s32 *s;
    s32 *d;
    int i;
    int j;
    int m;

    p = a0->edgeXY[0];
    out = &a0->edgeDepthOrCornerCodes[1];
    i = 0;
    m = (s16)a0->projectedEdgeMask;
    a0->edgeDepthOrCornerCodes[0] = 0xAAA;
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
            s = &a0->screenCorners[0].w;
            d = a0->cornerNclip[i] - 1;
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
        a0->edgeDepthOrCornerCodes[i] = 0x555;
    }
}

#define PT(i, k) ((s16 *)a1->edgeXY[i])[k]

int buildGradientSkyEdges(SkyEffectDrawHeader *a0, SkyEffectScratch *a1)
{
#ifdef REGION_INTERNATIONAL
    StageScene *scene = stageScene;
    StageEnvironment *env;
    s32 top, middle, bottom;
#endif
    int h;
    int sh;
    int w;
    int i;
    int x;
    int y;

    h = -a0->cameraY;
    sh = 2;
    if (h > 0x8FFE)
    {
        sh = 3;
    }
#ifdef REGION_INTERNATIONAL
    env = scene->terrain.environment;
    top = env->skyEdge0Y;
    middle = env->skyEdge1Y;
    bottom = env->skyEdge2Y;
    PT(0, 1) = (h + top * 2) >> sh;
    PT(1, 1) = (h + middle * 2) >> sh;
    PT(2, 1) = (h + bottom * 2) >> sh;
    PT(3, 1) = (h + (bottom >> 1)) >> sh;
#else
    PT(0, 1) = (h + stageScene->terrain.environment->skyEdge0Y * 2) >> sh;
    PT(1, 1) = (h + stageScene->terrain.environment->skyEdge1Y * 2) >> sh;
    PT(2, 1) = (h + stageScene->terrain.environment->skyEdge2Y * 2) >> sh;
    PT(3, 1) = (h + (stageScene->terrain.environment->skyEdge2Y >> 1)) >> sh;
#endif
    PT(4, 1) = h >> sh;
    w = 0x3BFF88 / a0->projectionScale;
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
    a1->edgeDepthOrCornerCodes[0] = a1->edgeDepthOrCornerCodes[1] = 0x7FFF >> (sh - 1);
    a1->edgeDepthOrCornerCodes[2] = 0x7800 >> (sh - 1);
    a1->edgeDepthOrCornerCodes[3] = 0x7800 >> sh;
    if (a1->useMission6Gradient != 0)
    {
        a1->fifthEdgeRadius = 0x6800;
        PT(4, 1) = PT(4, 3) = PT(4, 1) + 0xC00;
    }
    else
    {
#ifdef REGION_INTERNATIONAL
        Unk800BCE54_28 *camera = scene->activeCamera;
#endif
        if (a1->enableBand5 != 0)
        {
#ifdef REGION_INTERNATIONAL
            a1->fifthEdgeRadius = (camera->depthCueNear + camera->depthCueFar) >> 1;
#else
            a1->fifthEdgeRadius = (stageScene->activeCamera->depthCueNear + stageScene->activeCamera->depthCueFar) >> 1;
#endif
            if (a1->fifthEdgeRadius < 0x3400)
            {
                PT(4, 0) >>= 1;
                PT(4, 2) >>= 1;
            }
        }
        else
        {
            a1->fifthEdgeRadius = 0x6800;
        }
    }
    w = 4;
    if (h < a1->fifthEdgeRadius)
    {
        gte_mtc2(a1->fifthEdgeRadius, 9);
        gte_mtc2(h, 10);
        w = 5;
        gte_sqr0_1();
        gte_mfc2(x, 25);
        gte_mfc2(y, 26);
        a1->edgeDepthOrCornerCodes[4] = approximateSquareRoot(x - y) >> sh;
    }
    return w;
}

void buildSkyGradientColors(SkyEffectDrawHeader *a0, SkyEffectScratch *a1)
{
#ifdef REGION_INTERNATIONAL
    StageEnvironment *env = stageScene->terrain.environment;
#define SKY_ENV env
#else
#define SKY_ENV stageScene->terrain.environment
#endif
    int k;
    int i;
    int c;

    a1->gradient[0] = SKY_ENV->skyColor0 | 0x30303;
    if (a0->cameraY < -33000)
    {
        fadeSkyColorByAltitude((u8 *)&a1->gradient[0], a0->cameraY);
    }
    k = (SKY_ENV->skyReferenceYaw * 2 - ((s16)a0->cameraAngleY >> 1)) & 0x1FFF;
    if (k > 0x1000)
    {
        k = 0x2000 - k;
    }
    a1->gradient[1] = SKY_ENV->skyColor1;
    a1->gradient[2] = SKY_ENV->skyColor2;
    a1->gradient[3] = SKY_ENV->oppositeSkyColor1;
    a1->gradient[4] = SKY_ENV->oppositeSkyColor2;
    if (k >= 0x1000)
    {
        a1->gradient[1] = a1->gradient[3];
        a1->gradient[2] = a1->gradient[4];
    }
    else if (k != 0)
    {
        for (i = 1; i < 3; i++)
        {
            if (a1->gradient[i] != a1->gradient[i + 2])
            {
                blendSkyColor(&a1->gradient[i], a1->gradient[i + 2], k);
            }
        }
    }
    a1->gradient[3] = a1->gradient[4] = SKY_ENV->farColor;
    a1->gradient[5] = SKY_ENV->outerSkyColor;
    if ((a1->effectFlags & 2) && (k = stageEffects->gradientStrength) != 0)
    {
        gte_mtc2z(6);
        gte_mtc2(k, 8);
        for (i = 0; i < 3; i++)
        {
            k = a1->gradient[i];
            gte_ldir123(0x5B0);
            gte_mtc2((k & 0xFF) << 4, 25);
            k >>= 8;
            gte_mtc2((k & 0xFF) << 4, 26);
            gte_mtc2((k >> 4) & 0xFF0, 27);
            gte_gpl12();
            gte_mfc2_n(c, 22);
            a1->gradient[i] = c;
        }
    }
#undef SKY_ENV
}

void fadeSkyColorByAltitude(u8 *a0, int a1)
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

void blendSkyColor(s32 *a0, int a1, int a2)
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

void emitGradientSkyBands(SkyEffectDrawHeader *a0, SkyEffectScratch *a1)
{
    int k;
    int m;
    int col;
    u_long *p;

    if (stageScene->terrain.environment->skyFlags & 0x100)
    {
        k = stageScene->effectSettings->horizontalQuadAndSkyPointCount;
        k++;
    }
    else
    {
        k = 0;
    }
    if ((s16)a1->projectedEdgeMask != 0)
    {
        m = (s16)a1->projectedEdgeMask;
        if (m & 1)
        {
            drawFlatBand(a0, a1, 0);
        }
        if (m & 3)
        {
            drawGouraudBand(a0, a1, 1);
        }
        if (m & 6)
        {
            drawGouraudBand(a0, a1, 2);
        }
        if (k != 0)
        {
            emitSkyPoints(a0, a1, k);
        }
        if (m & 0xC)
        {
            drawGouraudBand(a0, a1, 3);
        }
        if (m & 8)
        {
            if (a1->useMission6Gradient != 0)
            {
                a1->gradient[4] = a1->gradient[5];
                drawGouraudBand(a0, a1, 4);
            }
            else
            {
                drawFlatBand(a0, a1, 4);
            }
        }
        if ((m & 0x10) && a1->enableBand5 != 0)
        {
            drawFlatBand(a0, a1, 5);
        }
    }
    else
    {
        col = ratan2(a0->cameraY, 0x7FFF) << 2;
        if (col < a0->cameraAngleX)
        {
            col = a1->gradient[0];
        }
        else
        {
            k = 0;
            if (-a0->cameraY >= a1->fifthEdgeRadius)
            {
                col = a1->gradient[4];
            }
            else
            {
                col = -1;
                if (a1->enableBand5 != 0)
                {
                    col = a1->gradient[5];
                }
            }
        }
        if (col >= 0)
        {
            p = a0->packetCursor;
            p[0] = ((u_long)(p + 4) << 8 >> 8) | 0x03000000;
            p[1] = col | 0x60000000;
            p[2] = a1->screenCorners[0].w;
            p[3] = RENDER_SIZE_WH;
            a0->packetCursor = p + 4;
        }
        if (k != 0)
        {
            emitSkyPoints(a0, a1, k);
        }
    }
}

void drawFlatBand(SkyEffectDrawHeader *draw, SkyEffectScratch *view, int band)
{
    int n;
    int i;
    int c0;
    int c1;
    int triangle;
    int code;
    int nextCode;
    int quad;
    u_long *p;
    u8 *tail;

    n = 0;
    c0 = view->edgeDepthOrCornerCodes[band];
    c1 = view->edgeDepthOrCornerCodes[band + 1];
    for (i = 0; i < 4; i++, c0 >>= 2, c1 >>= 2)
    {
        code = c0 & 0xF;
        if (((c0 | c1) & 3) == 3)
        {
            view->vertexXY[n++] = view->screenCorners[i].w;
        }
        nextCode = c1 & 0xF;
        /* The paired rows start at 0x54. Band zero uses the preceding pair. */
        if (code == 9)
        {
            view->vertexXY[n++] = *(s32 *)(((u8 *)view + band * 8) + 0x50);
        }
        if (nextCode == 9)
        {
            view->vertexXY[n++] = *(s32 *)(((u8 *)view + band * 8) + 0x58);
        }
        if (nextCode == 6)
        {
            view->vertexXY[n++] = *(s32 *)(((u8 *)view + band * 8) + 0x54);
        }
        if (code == 6)
        {
            view->vertexXY[n++] = *(s32 *)(((u8 *)view + band * 8) + 0x4C);
        }
    }
    if (n >= 3)
    {
        /* FAKE(var): reusing the first edge code for color preserves register allocation. */
        code = view->gradient[band];
        quad = code | 0x28000000;
        triangle = code | 0x20000000;
        do
        {
            if (n >= 4)
            {
                p = draw->packetCursor;
                draw->packetCursor = p + 6;
                p[0] = ((u32)(u_long)(p + 6) << 8 >> 8) | 0x05000000;
                p[1] = quad;
                p[2] = view->vertexXY[0];
                /* The fan consumes the last three vertices in order -3, -1, -2. */
                tail = (u8 *)view + n * 4;
                p[3] = *(s32 *)(tail + (0x114 - 12));
                p[4] = *(s32 *)(tail + (0x114 - 4));
                p[5] = *(s32 *)(tail + (0x114 - 8));
                n -= 2;
            }
            if (n == 3)
            {
                p = draw->packetCursor;
                draw->packetCursor = p + 5;
                p[0] = ((u32)(u_long)(p + 5) << 8 >> 8) | 0x04000000;
                p[1] = triangle;
                p[2] = view->vertexXY[0];
                p[3] = view->vertexXY[1];
                p[4] = view->vertexXY[2];
                break;
            }
        } while (n >= 3);
    }
}

void drawGouraudBand(SkyEffectDrawHeader *a0, SkyEffectScratch *a1, int n)
{
    s32 c1;
    s32 c0;
    s32 m0;
    s32 m1;
    s32 opz;
    s32 v;
    int i;
    int cnt;
    s32 *q;

    c0 = a1->gradient[n - 1];
    c1 = a1->gradient[n];
    gte_ldrfc((c1 & 0xFF) << 4);
    gte_ldgfc((c1 >> 4) & 0xFF0);
    gte_ldbfc((c1 >> 12) & 0xFF0);
    gte_ldrgbdir(c0);
    q = a1->edgeXY[n - 1];
    gte_lwc2o(q, 12, 0);
    gte_lwc2o(q, 13, 4);
    gte_lwc2o(q, 14, 8);
    m0 = a1->edgeDepthOrCornerCodes[n];
    m1 = a1->edgeDepthOrCornerCodes[n + 1];
    gte_nclip_b();
    cnt = 0;
    gte_mfc2_n(opz, 24);
    opz >>= 4;
    for (i = 0; i < 4; i++, m0 >>= 2, m1 >>= 2)
    {
        if (((m0 | m1) & 3) == 3)
        {
            a1->vertexXY[cnt] = a1->screenCorners[i].w;
            if (opz != 0 && (v = a1->cornerNclip[n - 1][i]) > 0)
            {
                v = (v << 8) / opz;
                gte_lddp(v);
                gte_dpcs();
                gte_strgb(&a1->vertexColors[cnt]);
            }
            else
            {
                a1->vertexColors[cnt] = c0;
            }
            cnt++;
        }
        if ((m0 & 0xF) == 9)
        {
            a1->vertexXY[cnt] = (a1->clipEdgeXY + n)[-1][1];
            a1->vertexColors[cnt] = c0;
            cnt++;
        }
        if ((m1 & 0xF) == 9)
        {
            a1->vertexXY[cnt] = (a1->clipEdgeXY + n)[0][1];
            a1->vertexColors[cnt] = c1;
            cnt++;
        }
        if ((m1 & 0xF) == 6)
        {
            a1->vertexXY[cnt] = (a1->clipEdgeXY + n)[0][0];
            a1->vertexColors[cnt] = c1;
            cnt++;
        }
        if ((m0 & 0xF) == 6)
        {
            a1->vertexXY[cnt] = (a1->clipEdgeXY + n)[-1][0];
            a1->vertexColors[cnt] = c0;
            cnt++;
        }
    }
    while (cnt >= 3)
    {
        if (cnt >= 4)
        {
            u_long *p;

            p = a0->packetCursor;
            a0->packetCursor = p + 9;
            p[0] = ((u_long)(p + 9) << 8 >> 8) | 0x08000000;
            p[1] = a1->vertexColors[0] | 0x38000000;
            p[2] = a1->vertexXY[0];
            p[3] = a1->vertexColors[cnt - 3];
            p[4] = (&a1->vertexXY[cnt])[-3];
            p[5] = a1->vertexColors[cnt - 1];
            p[6] = (&a1->vertexXY[cnt])[-1];
            p[7] = a1->vertexColors[cnt - 2];
            p[8] = (&a1->vertexXY[cnt])[-2];
            cnt -= 2;
        }
        if (cnt == 3)
        {
            u_long *p;

            p = a0->packetCursor;
            a0->packetCursor = p + 7;
            p[0] = ((u_long)(p + 7) << 8 >> 8) | 0x06000000;
            p[1] = a1->vertexColors[0] | 0x30000000;
            p[2] = a1->vertexXY[0];
            p[3] = a1->vertexColors[1];
            p[4] = a1->vertexXY[1];
            p[5] = a1->vertexColors[2];
            p[6] = a1->vertexXY[2];
            break;
        }
    }
}

u_long *drawGradientSky(u_long *ot, u_long *prim)
{
    SkyEffectDrawHeader *sp;
    SkyEffectScratch *r;
    u_long *p;
    int f;
    int t;
    u_long tag;

    r = (SkyEffectScratch *)0x1F80001C;
    sp = (SkyEffectDrawHeader *)0x1F800000;
    sp->orderingTable = ot;
    sp->packetCursor = prim + 2;
    initSkyBandView((SkyEffectDrawHeader *)0x1F800000, (SkyEffectScratch *)0x1F80001C);
    if (gameDisplayState->missionSlot == 6)
    {
        r->useMission6Gradient = 1;
    }
    else
    {
        r->useMission6Gradient = 0;
    }
    buildSkyGradientColors(sp, r);
    projectAndClipSkyEdges(r, buildGradientSkyEdges(sp, r));
    classifySkyBandCorners(r);
    emitGradientSkyBands(sp, r);
    t = stageScene->terrain.environment->skyFlags;
    if (t & 0x200)
    {
        emitTexturedSkyArc(sp, r);
    }
    f = 0;
    if (r->effectFlags & 4)
    {
        f = 1;
    }
    p = prim;
    if (sp->packetCursor == prim + 2)
    {
        p[0] = 0x01000000;
        p[1] = f | 0xE6000000;
        addPrims_l(ot, p, p, tag);
    }
    else
    {
        p[0] = ((u_long)(prim + 2) << 8 >> 8) | 0x01000000;
        p[1] = 0xE6000001;
        p = sp->packetCursor;
        p[0] = 0x01000000;
        p[1] = f | 0xE6000000;
        addPrims_l(ot, prim, p, tag);
    }
    sp->packetCursor = p + 2;
    stageEffects->effectFlags = 0;
    return sp->packetCursor;
}

/* The words of stageScene->effectSettings that emitTexturedSkyArc reads. */
typedef struct {
    char pad0[4];
    s32 heightAndFlags;
    char pad8[0x10];
    s32 colorAndPageFlag;
} Unk80095930_268;

/* A halfword of the work words. */
#define R_H(r, n) (((s16 *)(r)->vertexXY)[n])

#ifdef REGION_INTERNATIONAL
void emitTexturedSkyArc(SkyEffectDrawHeader *sp, SkyEffectScratch *r);
INCLUDE_ASM(RESIDENT_ASM "/game_80090210", emitTexturedSkyArc);
#else
void emitTexturedSkyArc(SkyEffectDrawHeader *sp, SkyEffectScratch *r)
{
    StageScene *ctx;
    Unk80095930_268 *src;
    u_long *p;
    u_long *next;
    u_long *head;
    s32 h;
    s32 col;
    s32 wide;
    s32 tp;
    s32 ang; /* FAKE(var): retail keeps a1 for the arc angle and then the texture step */
    s32 a;
    s32 flag;
    s32 cnt;
    s32 v0; /* FAKE(var): retail keeps v0 for the table x, the texture u and v bytes and the list head in turn; apart they take other registers and the last test is threaded away */
    s32 v1; /* FAKE(var): retail keeps v1 for the depth cue, the half width, the table z, the screen words and the texture v byte in turn */
    s16 *tbl2;

    ctx = stageScene;
    src = (Unk80095930_268 *)ctx->effectSettings;
    h = src->heightAndFlags;
    col = src->colorAndPageFlag;
    wide = h & 1;
    h >>= 16;
    h -= sp->cameraY;
    v1 = (h - 0xFA0) >> 3;
    if (v1 >= 0x1000)
        return;
    gte_SetRotMatrix(&ctx->viewMatrix);
    gte_ctc2z(5);
    gte_ctc2z(6);
    gte_ctc2z(7);
    tp = 0x39;
    if (col >> 24)
        tp = 0x59;
    gte_lddp(v1);
    gte_ctc2z(21);
    gte_ctc2z(22);
    gte_ctc2z(23);
    col = ((u32)(col << 8) >> 8) | 0x2E000000;
    gte_mtc2(col, 6);
    gte_dpcs();
    ang = ratan2(0xC8, sp->projectionScale);
    a = ((((u16)sp->cameraAngleY << 16) >> 18) - ang) & 0xF80;
    gte_mfc2(col, 22);
    v1 = -0xC00;
    if (wide)
        v1 = -0x1800;
    R_H(r, 1) = (h + v1) >> 2;
    R_H(r, 3) = (h - v1) >> 2;
    v0 = anglePairs[a * 2] << 2;
    tbl2 = (s16 *)(anglePairs + 1);
    R_H(r, 2) = v0;
    R_H(r, 0) = v0;
    v1 = tbl2[a * 2] << 2;
    gte_lwc2o(r, 0, 0x114);
    gte_lwc2o(r, 2, 0x118);
    gte_mtc2(v1, 1);
    gte_mtc2(v1, 3);
    gte_mtc2z(4);
    gte_mtc2z(5);
    flag = 0;
    p = sp->packetCursor;
    gte_rtpt_b();
    cnt = (ang >> 6) + 2;
    ang = (a >> 7) - 1;
    gte_swc2o(r, 12, 0x11C);
    gte_swc2o(r, 13, 0x120);
    for (; cnt > 0; cnt--) {
        a = (a + 0x80) & 0xFFF;
        v0 = anglePairs[a * 2] << 2;
        R_H(r, 2) = v0;
        R_H(r, 0) = v0;
        v1 = tbl2[a * 2] << 2;
        gte_lwc2o(r, 0, 0x114);
        gte_lwc2o(r, 2, 0x118);
        gte_mtc2(v1, 1);
        gte_mtc2(v1, 3);
        v0 = ang + 1;
        ang = v0 & 0xF;
        gte_rtpt_b();
        v1 = r->vertexXY[2];
        v0 &= 3;
        p[2] = v1;
        v1 = r->vertexXY[3];
        v0 <<= 6;
        PKT_B(p, 0x1C) = v0;
        PKT_B(p, 0xC) = v0;
        v0 += 0x3F;
        PKT_B(p, 0x24) = v0;
        PKT_B(p, 0x14) = v0;
        p[6] = v1;
        if (wide) {
            v0 = (ang << 4) & 0x40;
            v1 = v0 - 0x80;
            v0 -= 0x41;
        } else {
            v0 = (ang << 3) & 0x60;
            v1 = v0 - 0x80;
            v0 -= 0x61;
        }
        PKT_B(p, 0x15) = v1;
        PKT_B(p, 0xD) = v1;
        PKT_B(p, 0x25) = v0;
        PKT_B(p, 0x1D) = v0;
        gte_swc2o(r, 12, 0x11C);
        gte_swc2o(r, 13, 0x120);
        if (abs(R_H(r, 4)) + abs(R_H(r, 6)) > 0x168 || abs(R_H(r, 5)) + abs(R_H(r, 7)) > 0x118) {
            if (flag == 0) {
                if (p != sp->packetCursor)
                    break;
                continue;
            }
            flag = 0;
        } else {
            flag = 1;
        }
        next = p + 10;
        p[0] = ((u_long)next << 8 >> 8) | 0x09000000;
        p[1] = col;
        PKT_H(p, 7) = 0x4ED6;
        PKT_H(p, 11) = tp;
        p[4] = r->vertexXY[2];
        p[8] = r->vertexXY[3];
        p = next;
    }
    v0 = (s32)sp->packetCursor;
    if ((s32)p == v0)
        return;
    if (tp == 0x59) {
        head = p;
        p += 2;
        head[0] = ((u_long)p << 8 >> 8) | 0x01000000;
        head[1] = 0xE1000220;
    }
    sp->packetCursor = p;
}
#endif

void emitSkyPoints(SkyEffectDrawHeader *a0, SkyEffectScratch *a1, int a2)
{
    u_long *first;
    u_long *cur;
    u_long *rnd;
    int i;
    int n; /* FAKE(var): the fade factor and the point count share one variable (t0) */
    s32 t; /* FAKE(var): the first MAC1 read, the shaded colour, the random word and the screen point share one variable; apart they leave a3 */
    s32 x, y, z;
    s32 gy, gz;
    s32 depth;
    s32 d;
    s32 vx, vy;
    u_long *p;
    unsigned shade;
    StageScene *ctx;

    if (a2 <= 0) {
        return;
    }
    if (a2 > 0x100) {
        a2 = 0x100;
    }
    ctx = stageScene;
    gte_SetRotMatrix(&ctx->cameraMatrix);
    gte_mtc2z(0);
    gte_mtc2(0x2000, 1);
    first = a0->packetCursor;
    cur = first + 2;
    gte_rtv0_b();
    *first = (((u32)cur << 8) >> 8) | 0x01000000;
    first[1] = 0xE1000220;
    rnd = (u_long *)stageEffects;
    n = *((u8 *)ctx->effectSettings + 0x13);
    n = (0x80 - n) << 5;
    gte_mfc2(t, 25);
    gte_mfc2(gy, 26);
    gte_mfc2(gz, 27);
    gte_ctc2(0x60, 21);
    gte_ctc2(0x70, 22);
    gte_ctc2(0x80, 23);
    gte_ldrgbdir(0x6A807060);
    gte_lddp(n);
    x = -t;
    y = -gy;
    a1->pointOffset[0] = x;
    a1->pointOffset[1] = y;
    gte_dpcs_b();
    z = -gz;
    a1->pointOffset[2] = z;
    a1->angleOrPoint.vx = (x & 0x1FFF) - 0x1000;
    a1->angleOrPoint.vy = (y & 0x1FFF) - 0x1000;
    a1->angleOrPoint.vz = (z & 0x1FFF) - 0x1000;
    gte_mfc2_n(t, 22);
    gte_ldrgbdir(t);
    shade = (unsigned)t >> 8;
    gte_SetRotMatrix(&ctx->viewMatrix);
    gte_ctc2z(5);
    gte_ctc2z(6);
    gte_ctc2(0x2000, 7);
    i = 0;
    n = i; /* FAKE(expr): the count is copied from the counter, not cleared on its own */
    for (; i < a2; i++) {
        gte_ldv0(&a1->angleOrPoint);
        t = *rnd++;
        gte_rtps_b();
        vx = (u16)a1->pointOffset[0] + t;
        t >>= 8;
        vy = (u16)a1->pointOffset[1] + t;
        t >>= 8;
        a1->angleOrPoint.vx = (vx & 0x1FFF) - 0x1000;
        a1->angleOrPoint.vy = (vy & 0x1FFF) - 0x1000;
        a1->angleOrPoint.vz = (((u16)a1->pointOffset[2] + t) & 0x1FFF) - 0x1000;
        gte_mfc2(t, 14);
        gte_mfc2(depth, 19);
        if (abs(t >> 16) < RENDER_CENTER_Y + 1 && abs((short)t) < 0xA1) {
            d = depth - 0x2000;
            if (d < 0) {
                d = 0x2000 - depth;
            }
            depth = d;
            if (depth < 0x1001) {
                gte_lddp(depth);
                p = (u_long *)((char *)cur + (n * 8 + 4));
                gte_dpcs_b();
                n++;
                p[1] = t;
                if (n >= 7) {
                    u_long *nx = cur + 15;
                    *cur = (((u32)nx << 8) >> 8) | 0x0E000000;
                    cur = nx;
                    n = 0;
                }
                gte_swc2o(p, 22, 0);
                if ((i & 0xF) == 0) {
                    *(u8 *)p = shade;
                }
            }
        }
    }
    if (n != 0) {
        u_long *out = (u_long *)((char *)cur + (n * 8 + 4));
        a0->packetCursor = out;
        *cur = (n << 25) | (((u32)out << 8) >> 8);
    } else if (first + 2 != cur) {
        a0->packetCursor = cur;
    }
}

void prepareCellSkyBands(SkyEffectDrawHeader *a0, SkyEffectScratch *a1)
{
    int h;
    int w;
    int x1;
    int x2;
    int y;
    int i;

    a1->gradient[0] = stageScene->terrain.environment->skyColor0;
    a1->gradient[1] = a1->gradient[2] = stageScene->terrain.environment->farColor;
    a1->gradient[3] = a1->gradient[4] = stageScene->terrain.environment->outerSkyColor;
    if (!(stageScene->terrain.environment->skyFlags & 0x400) && !(a1->effectFlags & 1))
    {
        a1->gradient[4] |= 0x01000000;
    }
    h = stageScene->activeCamera->depthCueFar;
    if (h > 0x6800)
    {
        h = 0x6800;
    }
    w = stageScene->activeCamera->depthCueNear;
    if (w < 0x3E8)
    {
        w = 0x3E8;
    }
    h >>= 1;
    x1 = h * 200 / a0->projectionScale;
    w >>= 1;
    x2 = w * 200 / a0->projectionScale;
    y = (-a0->cameraY - 0xE00) >> 1;
    for (i = 0; i < 4; i++)
    {
        if (i == 1 || i == 2)
        {
            ((s16 *)a1->edgeXY[i])[0] = -x1;
            ((s16 *)a1->edgeXY[i])[2] = x1;
            a1->edgeDepthOrCornerCodes[i] = h;
        }
        else
        {
            a1->edgeDepthOrCornerCodes[i] = w;
            ((s16 *)a1->edgeXY[i])[0] = -x2;
            ((s16 *)a1->edgeXY[i])[2] = x2;
        }
        ((s16 *)a1->edgeXY[i])[3] = y;
        ((s16 *)a1->edgeXY[i])[1] = y;
        if (i == 1)
        {
            y = (-a0->cameraY + 0x200) >> 1;
        }
    }
}

void emitCellSkyBands(SkyEffectDrawHeader *a0, SkyEffectScratch *a1)
{
    int m;
    u_long *p;
    u_long *next;

    m = (s16)a1->projectedEdgeMask;
    if (m != 0)
    {
        if (((s8 *)&a1->gradient[4])[3] == 0)
        {
            if (m & 1)
            {
                drawFlatBand(a0, a1, 0);
            }
            if (m & 8)
            {
                drawFlatBand(a0, a1, 4);
            }
            if (m & 1)
            {
                drawGouraudBand(a0, a1, 1);
            }
            if ((m >> 2) & 1)
            {
                drawGouraudBand(a0, a1, 3);
            }
        }
        if (m & 6)
        {
            drawFlatBand(a0, a1, 2);
        }
    }
    else if (((s8 *)&a1->gradient[4])[3] != 0)
    {
        p = a0->packetCursor;
        next = p + 4;
        p[0] = ((u_long)next << 8 >> 8) | 0x03000000;
        p[1] = a1->gradient[1] | 0x60000000;
        p[2] = a1->screenCorners[0].w;
        p[3] = RENDER_SIZE_WH;
        a0->packetCursor = next;
    }
}

u_long *drawCellSkyBands(u_long *ot, u_long *prim)
{
    SkyEffectDrawHeader *sp;
    u_long *q;
    u_long *p;
    int f;
    u_long tag;

    sp = (SkyEffectDrawHeader *)0x1F800000;
    q = prim + 2;
    sp->orderingTable = ot;
    sp->packetCursor = q;
    initSkyBandView((SkyEffectDrawHeader *)0x1F800000, (SkyEffectScratch *)0x1F80001C);
    prepareCellSkyBands((SkyEffectDrawHeader *)0x1F800000, (SkyEffectScratch *)0x1F80001C);
    projectAndClipSkyEdges((SkyEffectScratch *)0x1F80001C, 4);
    classifySkyBandCorners((SkyEffectScratch *)0x1F80001C);
    emitCellSkyBands((SkyEffectDrawHeader *)0x1F800000, (SkyEffectScratch *)0x1F80001C);
    f = 0;
    if (((SkyEffectScratch *)0x1F80001C)->effectFlags & 4)
    {
        f = 1;
    }
    p = prim;
    if (sp->packetCursor == q)
    {
        p[0] = 0x01000000;
        p[1] = f | 0xE6000000;
        addPrims_l(ot, p, p, tag);
    }
    else
    {
        p[0] = ((u_long)q << 8 >> 8) | 0x01000000;
        p[1] = 0xE6000001;
        p = sp->packetCursor;
        p[0] = 0x01000000;
        p[1] = f | 0xE6000000;
        addPrims_l(ot, prim, p, tag);
    }
    sp->packetCursor = p + 2;
    stageEffects->effectFlags = 0;
    return sp->packetCursor;
}

#define MAX2(a, b) ((a) > (b) ? (a) : (b))
#define MIN2(a, b) ((a) < (b) ? (a) : (b))

int exceedsQuadSpanLimit(int p0, int p1, int p2, int p3)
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

void interpolateCellMidpoint(Unk80096518 *a0, Unk80096518 *a1, Unk80096518 *a2)
{
    a0->x = (a1->x + a2->x) >> 1;
    a0->y = (a1->y + a2->y) >> 1;
    a0->z = (a1->z + a2->z) >> 1;
    a0->color = AVG_BYTES(a1->color, a2->color);
    a0->uv = AVG_BYTES(a1->uv, a2->uv);
}

int getCenteredScreenOutcode(short *a0)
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
    if (y < -RENDER_CENTER_Y)
    {
        r |= 4;
    }
    else if (y > RENDER_CENTER_Y)
    {
        r |= 8;
    }
    return r;
}

/* What subdivideAndDrawCellQuad draws into: the next free packet, and the texture
   page and palette words. */
typedef struct {
    u_long *packetCursor;
    char pad4[0x24];
    u16 clut;
    u16 tpage;
} Unk80096630_c;

/* Split a quad in four around its edge and centre points, and draw or split
   again each quarter. q holds the four corners and receives the quarter's
   own four after them. */
void subdivideAndDrawCellQuad(Unk80096518 **q, Unk80096518 *buf, Unk80096630_c *ctx, int depth)
{
    Unk80096518 *v;
    u_long *p;
    u_long *n;
    s32 i;
    s32 k;
    s32 c; /* FAKE(var): retail keeps v0 for the depth read back and the clip code */
    s32 z;
    s32 any;
    s32 zmax;
    s32 zmin;
    s32 a; /* FAKE(var): retail keeps a1 for the projection flags, the corner index, the two areas and the packet words in turn */
    s32 b; /* FAKE(var): retail keeps a2 for the shared clip bits, the second area and the packet words in turn */

    interpolateCellMidpoint(buf, q[0], q[1]);
    gte_ldv0(buf);
    interpolateCellMidpoint(buf + 1, q[0], q[2]);
    gte_rtps_b();
    interpolateCellMidpoint(buf + 2, q[1], q[3]);
    interpolateCellMidpoint(buf + 3, q[2], q[3]);
    interpolateCellMidpoint(buf + 4, q[1], q[2]);
    for (i = 0, v = buf; i < 4; i++, v++)
    {
        gte_swc2o(v, 14, 8);
        gte_mfc2_n(c, 19);
        v->depth = c;
        gte_cfc2(a, 31);
        gte_ldv0(v + 1);
        a &= 0x7E01E000;
        gte_rtps_1();
        if (a != 0)
        {
            v->clipCode = -1;
        }
        else
        {
            v->clipCode = getCenteredScreenOutcode((short *)&v->screenXY);
        }
    }
    gte_swc2o(v, 14, 8);
    gte_mfc2_n(c, 19);
    v->depth = c;
    gte_cfc2(a, 31);
    if (a & 0x7E01E000)
    {
        c = -1;
    }
    else
    {
        c = getCenteredScreenOutcode((short *)&v->screenXY);
    }
    v->clipCode = c;
    depth--;
    for (i = 0; i < 4; i++)
    {
        b = -1;
        any = 0;
        zmax = 0;
        zmin = 0x7FFF;
        for (a = 0; a < 4; a++)
        {
            if (i == a)
            {
                q[i + 4] = q[i];
            }
            else
            {
                k = a + i;
                if (k == 3)
                {
                    q[a + 4] = buf + 4;
                }
                else if (k < 3)
                {
                    q[a + 4] = (Unk80096518 *)((char *)buf + (k * 0x14 - 0x14));
                }
                else
                {
                    q[a + 4] = (Unk80096518 *)((char *)buf + (k * 0x14 - 0x28));
                }
            }
            v = q[a + 4];
            c = v->clipCode;
            z = v->depth;
            b &= c;
            any |= c;
            if (zmax < z)
            {
                zmax = z;
            }
            else if (z < zmin)
            {
                zmin = z;
            }
        }
        if ((u32)(zmax - 0x79) >= 0x777F || b != 0)
        {
            continue;
        }
        if (any >= 0)
        {
            gte_lwc2o(q[7], 12, 8);
            gte_lwc2o(q[5], 13, 8);
            gte_lwc2o(q[6], 14, 8);
            zmax -= zmin;
            gte_nop();
            gte_nclip_b();
            gte_mfc2_n(a, 24);
            if (a >= 0)
            {
                continue;
            }
            gte_lwc2o(q[4], 12, 8);
            a = -a;
            gte_nop();
            gte_nclip_b();
            gte_mfc2_n(b, 24);
            if (b <= 0)
            {
                continue;
            }
            a += b;
            if (a > 0x400)
            {
                zmax = (a * zmax) >> 16;
                if (zmax > 0x200)
                {
                    any = -1;
                }
                else if (any > 0 && exceedsQuadSpanLimit(q[4]->screenXY, q[5]->screenXY, q[6]->screenXY, q[7]->screenXY) != 0)
                {
                    any = -1;
                }
            }
        }
        if (any < 0 && depth >= 0)
        {
            subdivideAndDrawCellQuad(q + 4, buf + 5, ctx, depth);
            continue;
        }
        p = ctx->packetCursor;
        n = p + 13;
        p[0] = ((u_long)n << 8 >> 8) | 0x0C000000;
        ctx->packetCursor = n;
        a = q[4]->color;
        b = q[4]->screenXY;
        p[1] = a;
        p[2] = b;
        a = q[5]->color;
        b = q[5]->screenXY;
        p[4] = a;
        p[5] = b;
        a = q[6]->color;
        b = q[6]->screenXY;
        p[7] = a;
        p[8] = b;
        a = q[7]->color;
        b = q[7]->screenXY;
        p[10] = a;
        p[11] = b;
        ((u16 *)p)[7] = ctx->clut;
        ((u16 *)p)[13] = ctx->tpage;
        a = q[4]->uv;
        b = q[5]->uv;
        ((u16 *)p)[6] = a;
        ((u16 *)p)[12] = b;
        a = q[6]->uv;
        b = q[7]->uv;
        ((u16 *)p)[18] = a;
        ((u16 *)p)[24] = b;
    }
}

typedef union {
    s32 w;
    s16 h[2];
} CellEdge;

typedef struct {
    u_long *packetCursor;
    s32 gridX;
    s32 gridY;
    s32 gridZ;
    u32 mask;
    s32 width;
    s32 height;
    s32 rowIndex;
    s32 columnIndex;
    u16 firstTileX;
    u16 firstTileZ;
    u16 clut;
    u16 tpage;
    s16 edgeX0;
    s16 edgeY0;
    s16 edgeZ0;
    s16 f32;
    s16 edgeX1;
    s16 edgeY1;
    s16 edgeZ1;
    s16 f3A;
    s32 packedColourRows[2][2];
    s32 colours[16];
    CellEdge rowHeightIndices;
    CellEdge columnHeightIndices;
    s16 relativeHeights[4];
    Unk80096518 *corners[24]; /* root and five subdivision levels */
    Unk80096518 edge[4];
    Unk80096518 subdivision[25];
} CellScratch;

#define XY_96A48(p) (*(s32 *)&(p))
#define COL_96A48(row, t) \
    col = ((t) & 7) << 2; \
    col = ((u32)sp->packedColourRows[row][((t) >> 3) & 1] >> col) & 0xF; \
    col = sp->colours[col]
#define CLIP_96A48() \
    gte_mtc2(col, 6); \
    if (a & 0x7E01E000) \
    { \
        v->clipCode = -1; \
        v->color = col; \
    } \
    else \
    { \
        gte_dpcs_b(); \
        v->clipCode = getCenteredScreenOutcode((short *)&v->screenXY); \
        gte_swc2o(v, 22, 12); \
    }

u_long *drawCellSkyGrid(TerrainGrid *grid, u_long *ot, u_long *prim)
{
    CellScratch *sp;
    Unk80096518 *v;
    Unk80096518 *q;
    MATRIX *m;
    s32 a;
    s32 b;
    s32 col;
    u32 *e;
    u32 (*tab)[2];
    s32 k;
    s32 hi;
    s32 lo;
    s32 row;
    s32 cx;
    u_long *last;
    u_long word; /* FAKE(var): fourth screen position and packed texture word share a3 */
    s32 c2, c3; /* FAKE(var): reuse the last two clip temporaries for the old OT link and first screen position */

    sp = (CellScratch *)0x1F800000;
    sp->packetCursor = prim;
    sp->clut = 0x4ED6;
    sp->tpage = 0x39;
    m = &stageScene->viewMatrix;
    gte_SetRotMatrix(m);
    gte_SetTransMatrix(m);
    a = grid->startX;
    b = grid->tileX;
    col = grid->startZ;
    a += b;
    b = grid->tileZ;
    sp->firstTileX = a;
    sp->firstTileZ = col + b;
    a = grid->width;
    b = grid->height;
    sp->width = a;
    sp->height = b;
    a = grid->position.vx;
    b = grid->position.vy;
    col = grid->position.vz;
    sp->colours[15] = 0x3CA6C8C5;
    sp->gridX = a;
    sp->gridY = b;
    sp->gridZ = col;
    sp->relativeHeights[0] = -0xC00 - b;
    sp->relativeHeights[1] = -0xB00 - b;
    sp->relativeHeights[2] = -0x800 - b;
    b = 0x3C729081;
    gte_ctc2(0xC50, 21);
    gte_ctc2(0xC80, 22);
    gte_ctc2(0xA60, 23);
    gte_mtc2(b, 6);
    for (a = b = 0; b < 15; b++)
    {
        gte_mtc2(a, 8);
        gte_dpcs();
        a += 0x111;
        gte_swc2o(&sp->colours[b], 22, 0);
    }
    gte_ctc2(0x1D0, 21);
    gte_ctc2(0x390, 22);
    gte_ctc2(0x210, 23);
    row = (s16)sp->firstTileZ;
    tab = cellColourRows;
    for (sp->rowIndex = 0; sp->rowIndex < sp->height; sp->rowIndex++, row++)
    {
        if (row < 0x57 || row > 0xA0)
        {
            if (row < 0x55 || row > 0xA2)
            {
                continue;
            }
            if (row == 0x55)
            {
                sp->rowHeightIndices.w = 0x10002;
            }
            else if (row == 0x56)
            {
                sp->rowHeightIndices.w = 1;
            }
            else if (row == 0xA1)
            {
                sp->rowHeightIndices.w = 0x10000;
            }
            else
            {
                sp->rowHeightIndices.w = 0x20001;
            }
        }
        else
        {
            sp->rowHeightIndices.w = 0;
        }
        sp->edgeZ0 = (row << 11) - sp->gridZ;
        if (sp->edgeZ0 >= 0x7800)
        {
            continue;
        }
        sp->edgeZ1 = sp->edgeZ0 + 0x800;
        sp->edgeY0 = sp->relativeHeights[sp->rowHeightIndices.h[0]];
        sp->edgeY1 = sp->relativeHeights[sp->rowHeightIndices.h[1]];
        for (col = 0; col < 2; col++)
        {
            if (sp->rowHeightIndices.h[col] == 2)
            {
                b = -1;
                a = b;
            }
            else
            {
                e = tab[(row + col - 6) & 0xF];
                a = e[0];
                b = e[1];
            }
            sp->packedColourRows[col][0] = a;
            sp->packedColourRows[col][1] = b;
        }
        sp->mask = grid->masks[sp->rowIndex];
        cx = (s16)sp->firstTileX;
        k = 0;
        for (sp->columnIndex = 0; sp->mask != 0; cx++, sp->columnIndex++, sp->mask >>= 1)
        {
            if (sp->columnIndex >= sp->width)
            {
                break;
            }
            if ((sp->mask & 1) == 0)
            {
                k = 0;
                continue;
            }
            if (cx < 0x3F || cx > 0x88)
            {
                if (cx < 0x3D || cx > 0x8A)
                {
                    k = 0;
                    continue;
                }
                if (sp->rowHeightIndices.w != 0)
                {
                    k = 0;
                    continue;
                }
                if (cx == 0x3D)
                {
                    sp->columnHeightIndices.w = 0x10002;
                }
                else if (cx == 0x3E)
                {
                    sp->columnHeightIndices.w = 1;
                }
                else if (cx == 0x89)
                {
                    sp->columnHeightIndices.w = 0x10000;
                }
                else
                {
                    sp->columnHeightIndices.w = 0x20001;
                }
            }
            else
            {
                sp->columnHeightIndices.w = 0;
            }
            sp->edgeX0 = (cx << 11) - sp->gridX;
            if (sp->edgeX0 >= 0x7800)
            {
                k = 0;
                continue;
            }
            sp->edgeX1 = sp->edgeX0;
            /* Adjacent occupied cells share the projected edge. */
            if (k == 0)
            {
                if (sp->columnHeightIndices.w != 0)
                {
                    sp->edgeY0 = sp->edgeY1 = sp->relativeHeights[sp->columnHeightIndices.h[0]];
                }
                else if (sp->rowHeightIndices.w == 0)
                {
                    sp->edgeY0 = sp->edgeY1 = sp->relativeHeights[0];
                }
                a = XY_96A48(sp->edgeX0);
                b = XY_96A48(sp->edgeZ0);
                gte_mtc2(a, 0);
                gte_mtc2(b, 1);
                v = &sp->edge[0];
                v->z = b;
                gte_rtps_b();
                XY_96A48(v->x) = a;
                if (sp->columnHeightIndices.h[0] == 2)
                {
                    col = sp->colours[15];
                }
                else
                {
                    COL_96A48(0, cx - 4);
                }
                b = XY_96A48(sp->edgeX1);
                XY_96A48(v[2].x) = b;
                gte_cfc2(a, 31);
                gte_swc2o(v, 14, 8);
                gte_mfc2(hi, 19);
                CLIP_96A48();
                v += 2;
                a = XY_96A48(sp->edgeZ1);
                gte_mtc2(b, 0);
                gte_mtc2(a, 1);
                lo = hi;
                v->z = a;
                gte_rtps_b();
                v[-2].depth = lo;
                if (sp->columnHeightIndices.h[0] == 2)
                {
                    col = sp->colours[15];
                }
                else
                {
                    COL_96A48(1, cx - 4);
                }
                gte_cfc2(a, 31);
                gte_mfc2(b, 19);
                gte_swc2o(v, 14, 8);
                v->depth = b;
                if (hi < b)
                {
                    hi = b;
                }
                else
                {
                    lo = b;
                }
                CLIP_96A48();
            }
            else
            {
                v = &sp->edge[k & 1];
                a = v->depth;
                b = v[2].depth;
                if (a < b)
                {
                    hi = b;
                    lo = a;
                }
                else
                {
                    hi = a;
                    lo = b;
                }
            }
            if (sp->columnHeightIndices.w != 0)
            {
                sp->edgeY0 = sp->edgeY1 = sp->relativeHeights[sp->columnHeightIndices.h[1]];
            }
            sp->edgeX0 += 0x800;
            b = XY_96A48(sp->edgeZ0);
            a = XY_96A48(sp->edgeX0);
            sp->edgeX1 = sp->edgeX0;
            gte_mtc2(a, 0);
            gte_mtc2(b, 1);
            v = &sp->edge[(k + 1) & 1];
            gte_rtps_b();
            XY_96A48(v->x) = a;
            v->z = b;
            if (sp->columnHeightIndices.h[1] == 2)
            {
                col = sp->colours[15];
            }
            else
            {
                COL_96A48(0, cx - 3);
            }
            gte_cfc2(a, 31);
            gte_mfc2(b, 19);
            gte_swc2o(v, 14, 8);
            v->depth = b;
            if (hi < b)
            {
                hi = b;
            }
            else if (b < lo)
            {
                lo = b;
            }
            CLIP_96A48();
            a = XY_96A48(sp->edgeX1);
            b = XY_96A48(sp->edgeZ1);
            gte_mtc2(a, 0);
            gte_mtc2(b, 1);
            v += 2;
            XY_96A48(v->x) = a;
            gte_rtps_b();
            v->z = b;
            if (sp->columnHeightIndices.h[1] == 2)
            {
                col = sp->colours[15];
            }
            else
            {
                COL_96A48(1, cx - 3);
            }
            k++;
            gte_cfc2(a, 31);
            gte_mfc2(b, 19);
            gte_swc2o(v, 14, 8);
            v->depth = b;
            if (hi < b)
            {
                hi = b;
            }
            else if (b < lo)
            {
                lo = b;
            }
            CLIP_96A48();
            if (hi < 0x79 || hi > 0x77F7)
            {
                continue;
            }
            {
                a = (u16)sp->edge[0].clipCode;
                col = (u16)sp->edge[1].clipCode;
                c2 = (u16)sp->edge[2].clipCode;
                c3 = (u16)sp->edge[3].clipCode;
                if (c3 & (c2 & (a & col)))
                {
                    continue;
                }
                lo = (s16)(c3 | (c2 | (a | col)));
            }
            v -= 2;
            if (lo >= 0)
            {
                gte_lwc2o(v, 15, 8);
                q = &sp->edge[(k + 1) & 1];
                v = q + 2;
                gte_lwc2o(v, 15, 8);
                v = q;
                hi -= lo;
                gte_nclip_b();
                gte_mfc2_n(a, 24);
                if (a >= 0)
                {
                    continue;
                }
                gte_lwc2o(v, 12, 8);
                a = -a;
                gte_nop();
                gte_nclip_b();
                gte_mfc2_n(b, 24);
                if (b <= 0)
                {
                    continue;
                }
                a += b;
                if (a > 0x400)
                {
                    hi = (a * hi) >> 16;
                    if (hi > 0x200)
                    {
                        lo = -1;
                    }
                    else if (lo > 0)
                    {
                        c3 = sp->edge[0].screenXY;
                        col = sp->edge[1].screenXY;
                        a = sp->edge[2].screenXY;
                        word = sp->edge[3].screenXY;
                        if (exceedsQuadSpanLimit(c3, col, a, word) != 0)
                        {
                            lo = -1;
                        }
                    }
                }
            }
            if (lo < 0)
            {
                v = &sp->edge[(k + 1) & 1];
                sp->corners[0] = v;
                sp->corners[2] = v + 2;
                v = &sp->edge[k & 1];
                sp->corners[1] = v;
                sp->corners[3] = v + 2;
                sp->corners[0]->uv = 0x8000;
                sp->corners[1]->uv = 0x803F;
                sp->corners[2]->uv = 0xBF00;
                sp->corners[3]->uv = 0xBF3F;
                subdivideAndDrawCellQuad(sp->corners, sp->subdivision, (Unk80096630_c *)sp, 4);
                continue;
            }
            {
                u_long *p;
                u_long *n;

                word = 0x4ED68000;
                a = 0x39803F;
                v = &sp->edge[(k + 1) & 1];
                p = sp->packetCursor;
                n = p + 13;
                p[0] = ((u_long)n << 8 >> 8) | 0x0C000000;
                ((u16 *)p)[18] = 0xBF00;
                p[3] = word;
                p[6] = a;
                ((u16 *)p)[24] = 0xBF3F;
                a = v->color;
                b = v->screenXY;
                v += 2;
                p[1] = a;
                p[2] = b;
                a = v->color;
                b = v->screenXY;
                v = &sp->edge[k & 1];
                p[7] = a;
                p[8] = b;
                a = v->color;
                b = v->screenXY;
                v += 2;
                p[4] = a;
                p[5] = b;
                a = v->color;
                b = v->screenXY;
                p[10] = a;
                p[11] = b;
                sp->packetCursor = n;
            }
        }
    }
    last = sp->packetCursor;
    if (prim != last)
    {
        last -= 13;
        linkPacketChain_l(ot, prim, last, c2);
        prim = sp->packetCursor;
    }
    return prim;
}
#undef XY_96A48
#undef COL_96A48
#undef CLIP_96A48

u_long *drawCellSky(TerrainGrid *grid, u_long *ot, u_long *prim)
{
    u_long *t;
    t = drawCellSkyGrid(grid, ot, prim);
    return drawCellSkyBands(ot, t);
}

void projectSkyRing(Unk8009757C *out, s16 *src, int scale)
{
    int c;
    int neg;
    int i;
    int x;
    int y; /* FAKE(var): reusing the angle for the second coordinate keeps its load and negate in a0. */
    int flag;
    int packed;
    int low;
    int high;
    int product;
    int v;
    int u;

    if (scale < 9)
    {
        y = scale * 100;
        c = rcos(y);
        scale = scale * 508;
    }
    else
    {
        c = rcos(0x35E);
        scale = 0x1000;
    }
    neg = -c;
    c -= c >> 2;
    for (i = 0; i < 24; i++, out++)
    {
        y = src[1];
        y = -y;
        product = scale * y;
        y = product; /* FAKE(var): the product copy preserves the multiply operand order. */
        x = scale * -src[0];
        low = y >> 12;
        low &= 0xFFFF;
        packed = x >> 12;
        packed <<= 16;
        high = packed; /* FAKE(var): copy the upper half to keep the low half first in the or. */
        packed = low | high;
        gte_mtc2(packed, 0);
        gte_mtc2(c, 1);
        v = y >> 16;
        u = packed >> 20;
        gte_rtps_b();
        src += 2;
        out->uOffset = v;
        out->vOffset = u;
        gte_cfc2_n(flag, 31);
        if (flag < 0)
        {
            out->clipCode = -1;
            continue;
        }
        gte_swc2o(out, 14, 4);
        gte_mtc2(neg, 1);
        gte_nccs();
        out->clipCode = getCenteredScreenOutcode((short *)&out->screenXY);
        gte_swc2o(out, 22, 12);
    }
    *out = out[-24];
}

/* The scratchpad work area of emitSkyRingPackets: the centre point, a ring of table words and two rows of projected points. */
typedef struct {
    s32 centerClipCode;
    s32 centerScreenXY;
    s32 centerColor;
    s32 ringAnglePairs[24];
    Unk8009757C projectedRings[2][25];
} Unk800976F8_1C;

/* The texture corner and page for a strip from the signs of two sums. */
#define STRIP_UV(a, b) \
    z = 0xA8; \
    v = (a)->vOffset + (b)->vOffset; \
    x0 = (b)->uOffset; \
    w = v >> 1; \
    if ((a)->uOffset + x0 < 0) { \
        x0 = 0xFF; \
    } else { \
        x0 = 0; \
        z = 0xAA; \
    } \
    if (w < 0) { \
        w = 0xFF; \
    } else { \
        w = 0; \
        z += 4; \
    }

void emitSkyRingPackets(void)
{
    Unk800976F8_1C *base;
    SkyEffectDrawHeader *sp;
    Unk8009757C *p0;
    Unk8009757C *p1; /* FAKE(var): the fan's row pointer and the strips' far row share one variable (s3) */
    u_long *prim;
    u_long *n;
    u_long *q;
    s32 i;
    s32 j;
    s32 flag;
    s32 code;
    s32 a;
    s32 c;
    s32 x0;
    s32 w; /* FAKE(var): the second row's values and the next row number share one variable; its use as the third argument is what puts the values in a2 */
    s32 z;
    s32 v; /* FAKE(var): the centre's clip code and the sum of two heights share one variable; a temporary of its own for the sum swaps v0 and v1 */
    s32 d; /* FAKE(var): the line loop keeps its far row code apart from c (t1, not t4) */

    base = (Unk800976F8_1C *)0x1F80001C;
    sp = (SkyEffectDrawHeader *)0x1F800000;
    ((SVECTOR *)base)->vx = 0x3000;
    ((SVECTOR *)base)->vy = 0;
    ((SVECTOR *)base)->vz = 0;
    buildYxzRotationQ12((SVECTOR *)0x1F80001C, (MATRIX *)0x1F800024);
    MulMatrix0(&stageScene->lightMatrix, (MATRIX *)0x1F800024, (MATRIX *)0x1F800044);
    gte_SetLightMatrix((MATRIX *)0x1F800044);
    SetMulMatrix(&stageScene->viewMatrix, (MATRIX *)0x1F800024);
    gte_ctc2z(5);
    gte_ctc2z(6);
    gte_ctc2z(7);
    gte_ctc2(0x300, 13);
    gte_ctc2(0x380, 14);
    gte_ctc2(0x600, 15);
    gte_ctc2(0x1000, 16);
    gte_ctc2(0x10000000, 17);
    gte_ctc2z(18);
    gte_ctc2(0x1000, 19);
    gte_ctc2z(20);
    gte_ldrgbdir(0x34838383);
    gte_mtc2z(0);
    gte_mtc2(0xC00, 1);
    i = 0;
    p1 = base->projectedRings[0];
    gte_rtps_b();
    for (; i < 24; i++) {
        base->ringAnglePairs[i] = ((s32 *)anglePairs)[(i << 12) / 24];
    }
    gte_cfc2_n(flag, 31);
    if (flag < 0) {
        base->centerClipCode = -1;
    } else {
        gte_swc2o(base, 14, 4);
        gte_mtc2z(0);
        gte_mtc2(-0x1000, 1);
        gte_nccs();
        base->centerClipCode = getCenteredScreenOutcode((short *)&base->centerScreenXY);
        gte_swc2o(base, 22, 8);
    }
    gte_ldrgbdir(0x3C838383);
    projectSkyRing(p1, (s16 *)base->ringAnglePairs, 1);
    v = base->centerClipCode;
    if (v != -1) {
        code = v;
        q = sp->packetCursor;
        a = p1[0].clipCode;
        for (i = 0; i < 24; i++, p1++) {
            x0 = a;
            a = p1[1].clipCode;
            if (x0 != -1 && a != -1 && !(code & x0 & a)) {
                q[0] = ((u_long)(q + 10) << 8 >> 8) | 0x09000000;
                x0 = base->centerColor;
                w = p1[0].color;
                z = p1[1].color;
                q[1] = x0;
                q[4] = w;
                q[7] = z;
                z = p1[1].screenXY;
                x0 = base->centerScreenXY;
                w = p1[0].screenXY;
                q[8] = z;
                q[2] = x0;
                q[5] = w;
                STRIP_UV(&p1[0], &p1[1]);
                *(s16 *)((char *)q + 0x1A) = z;
                {
                    u32 hi = w << 8;
                    s32 lo = x0 | 0x3FF00000;

                    q[3] = hi | lo;
                }
                ((u8 *)q)[0x18] = *(u8 *)&p1[0].uOffset + x0;
                ((u8 *)q)[0x19] = *(u8 *)&p1[0].vOffset + w;
                ((u8 *)q)[0x24] = *(u8 *)&p1[1].uOffset + x0;
                ((u8 *)q)[0x25] = *(u8 *)&p1[1].vOffset + w;
                q += 10;
            }
        }
        sp->packetCursor = q;
    }
    prim = sp->packetCursor;
    for (j = 1; j < 8; j++) {
        w = j + 1;
        p1 = base->projectedRings[w & 1];
        p0 = base->projectedRings[j & 1];
        if (j == 7) {
            gte_ctc2(0x500, 13);
            gte_ctc2(0x500, 14);
            gte_ctc2(0x500, 15);
            gte_ctc2(0x924, 16);
            gte_ctc2(0x9240000, 17);
            gte_ctc2(0x924, 19);
            gte_ldrgbdir(0x3AA06858);
        }
        projectSkyRing(p0, (s16 *)base->ringAnglePairs, w);
        c = p1[0].clipCode;
        a = p0[0].clipCode;
        for (i = 0; i < 24; i++, p1++, p0++) {
            x0 = c;
            w = a;
            c = p1[1].clipCode;
            a = p0[1].clipCode;
            if (x0 != -1 && w != -1 && c != -1 && a != -1 && !(x0 & w & c & a)) {
                prim[0] = ((u_long)(prim + 13) << 8 >> 8) | 0x0C000000;
                x0 = p1[0].color;
                w = p1[1].color;
                prim[1] = x0;
                prim[4] = w;
                if (j < 7) {
                    x0 = p0[0].color;
                    w = p0[1].color;
                    prim[7] = x0;
                    prim[10] = w;
                } else {
                    prim[10] = 0;
                    prim[7] = 0;
                }
                x0 = p1[0].screenXY;
                w = p1[1].screenXY;
                prim[2] = x0;
                prim[5] = w;
                x0 = p0[0].screenXY;
                w = p0[1].screenXY;
                prim[8] = x0;
                prim[11] = w;
                STRIP_UV(&p0[0], &p0[1]);
                *(s16 *)((char *)prim + 0xE) = 0x3FF0;
                *(s16 *)((char *)prim + 0x1A) = z;
                ((u8 *)prim)[0xC] = *(u8 *)&p1[0].uOffset + x0;
                ((u8 *)prim)[0xD] = *(u8 *)&p1[0].vOffset + w;
                ((u8 *)prim)[0x18] = *(u8 *)&p1[1].uOffset + x0;
                ((u8 *)prim)[0x19] = *(u8 *)&p1[1].vOffset + w;
                ((u8 *)prim)[0x24] = *(u8 *)&p0[0].uOffset + x0;
                ((u8 *)prim)[0x25] = *(u8 *)&p0[0].vOffset + w;
                ((u8 *)prim)[0x30] = *(u8 *)&p0[1].uOffset + x0;
                ((u8 *)prim)[0x31] = *(u8 *)&p0[1].vOffset + w;
                prim += 13;
            }
        }
    }
    sp->packetCursor = prim;
    x0 = 0xE1000220;
    prim[0] = ((u_long)(prim + 2) << 8 >> 8) | 0x01000000;
    prim[1] = x0;
    p0 = base->projectedRings[0];
    p1 = base->projectedRings[1];
    a = p0[0].clipCode;
    d = p1[0].clipCode;
    n = prim + 2;
    sp->packetCursor = n;
    for (i = 0; i < 24; i++, p0++, p1++) {
        x0 = a;
        w = d;
        a = p0[1].clipCode;
        d = p1[1].clipCode;
        if (x0 != -1 && w != -1 && a != -1 && d != -1 && !(x0 & w & a & d)) {
            u_long *e = n + 9;

            n[0] = ((u_long)e << 8 >> 8) | 0x08000000;
            n[1] = 0x3A000000;
            n[3] = 0;
            x0 = p1[0].color;
            w = p1[1].color;
            n[5] = x0;
            n[7] = w;
            x0 = p0[0].screenXY;
            w = p0[1].screenXY;
            n[2] = x0;
            n[4] = w;
            x0 = p1[0].screenXY;
            w = p1[1].screenXY;
            n[6] = x0;
            n[8] = w;
            n = e;
        }
    }
    sp->packetCursor = n;
    projectSkyRing(base->projectedRings[0], (s16 *)base->ringAnglePairs, 9);
    p0 = base->projectedRings[0];
    p1 = base->projectedRings[1];
    c = p1[0].clipCode;
    a = p0[0].clipCode;
    n = sp->packetCursor;
    for (i = 0; i < 24; i++, p1++, p0++) {
        x0 = c;
        w = a;
        c = p1[1].clipCode;
        a = p0[1].clipCode;
        if (x0 != -1 && w != -1 && c != -1 && a != -1 && !(x0 & w & c & a)) {
            u_long *e = n + 20;

            n[0] = ((u_long)(n + 10) << 8 >> 8) | 0x09000000;
            n[10] = ((u_long)e << 8 >> 8) | 0x09000000;
            n[1] = 0xE1000240;
            n[11] = 0xE1000220;
            n[12] = 0x3A010101;
            n[2] = 0x3A010101;
            n[14] = 0x10101;
            n[4] = 0x10101;
            n[8] = 0x939393;
            n[6] = 0x939393;
            x0 = p1[0].color;
            w = p1[1].color;
            n[16] = x0;
            n[18] = w;
            x0 = p0[0].screenXY;
            w = p0[1].screenXY;
            n[13] = x0;
            n[3] = x0;
            n[15] = w;
            n[5] = w;
            x0 = p1[0].screenXY;
            w = p1[1].screenXY;
            n[17] = x0;
            n[7] = x0;
            n[19] = w;
            n[9] = w;
            n = e;
        }
    }
    sp->packetCursor = n;
}

u_long *drawRingSky(u_long *ot, u_long *prim)
{
    SkyEffectDrawHeader *sp;
    u_long *q;
    u_long *p;
    int f;
    u_long tag;

    sp = (SkyEffectDrawHeader *)0x1F800000;
    q = prim + 2;
    sp->orderingTable = ot;
    sp->packetCursor = q;
    q[0] = ((u_long)(prim + 6) << 8 >> 8) | 0x03000000;
    *(s32 *)(q + 2) = RENDER_ORIGIN_XY; /* FAKE(expr): stores through a cast, which keep the load of stageScene below them */
    *(s32 *)(q + 3) = RENDER_SIZE_WH;
    q[1] = 0x60000000;
    sp->packetCursor = prim + 6;
    sp->cameraAngleX = stageScene->activeCamera->angleX;
    sp->cameraAngleY = stageScene->activeCamera->angleY;
    sp->cameraAngleZ = stageScene->activeCamera->angleZ;
    sp->projectionScale = stageScene->activeCamera->projectionScale;
    emitSkyPoints((SkyEffectDrawHeader *)0x1F800000, (SkyEffectScratch *)0x1F80001C, 0x100);
    emitSkyRingPackets();
    f = 0;
    if (stageEffects->effectFlags & 4)
    {
        f = 1;
    }
    p = prim;
    if (sp->packetCursor == q)
    {
        prim[0] = 0x01000000;
        prim[1] = f | 0xE6000000;
        addPrims_l(ot, prim, p, tag);
    }
    else
    {
        prim[0] = ((u_long)q << 8 >> 8) | 0x01000000;
        prim[1] = 0xE6000001;
        p = sp->packetCursor;
        p[0] = 0x01000000;
        p[1] = f | 0xE6000000;
        addPrims_l(ot, prim, p, tag);
    }
    stageEffects->effectFlags = 0;
    prim = p + 2;
    return prim;
}

void compressOrderingTableLinks(int *base, int n);
u_long *drawWeightedFrameStrips(u_long *ot, u_long *buf, u_long *a2, int a3);
void emitTunnelQuads(SkyEffectDrawHeader *sp, s32 t);
void emitWireGridLayers(SkyEffectDrawHeader *sp);

u_long *drawTunnelSky(u_long *ot, u_long *prim)
{
    SkyEffectDrawHeader *sp;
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

    sp = (SkyEffectDrawHeader *)0x1F800000;
    t = gameDisplayState->frameCounter;
    a = t * 0x1E00 / 450 % 0x1E00;
    if (a > 0x800)
    {
        a = 0x800;
    }
    w = ((s16 *)&((s32 *)anglePairs)[a & 0xFFF])[1];
    if (w < 0)
    {
        w = -w;
    }
    w = 0x12AA - w;
    if (w < 0x72E)
    {
        w = 0x72E;
    }
    prim = drawWeightedFrameStrips(ot - 0xFFF, prim, 0, w);
    q = prim + 2;
    sp->orderingTable = ot;
    sp->packetCursor = q;
    sp->cameraX = stageScene->activeCamera->positionX;
    sp->cameraY = stageScene->activeCamera->positionY;
    sp->cameraZ = stageScene->activeCamera->positionZ;
    sp->projectionScale = stageScene->activeCamera->projectionScale;
    r = prim + 4;
    s = prim + 8;
    q[0] = ((u_long)r << 8 >> 8) | 0x01000000;
    q[1] = 0xE1000200;
    r[0] = ((u_long)s << 8 >> 8) | 0x04000000;
    r[1] = 0x60000000;
    r[2] = RENDER_ORIGIN_XY;
    r[3] = RENDER_SIZE_WH;
    sp->packetCursor = s;
    gte_SetRotMatrix(&stageScene->viewMatrix);
    gte_SetTransMatrix(&stageScene->viewMatrix);
    emitTunnelQuads((SkyEffectDrawHeader *)0x1F800000, t);
    emitWireGridLayers((SkyEffectDrawHeader *)0x1F800000);
    f = 0;
    if (stageEffects->effectFlags & 4)
    {
        f = 1;
    }
    p = prim;
    if (sp->packetCursor == q)
    {
        prim[0] = 0x01000000;
        prim[1] = f | 0xE6000000;
        addPrims_l(ot, prim, p, tag);
    }
    else
    {
        prim[0] = ((u_long)q << 8 >> 8) | 0x01000000;
        prim[1] = 0xE6000001;
        n = sp->packetCursor;
        p = n + 2;
        n[0] = ((u_long)p << 8 >> 8) | 0x01000000;
        n[1] = 0xE1000220;
        p[0] = 0x01000000;
        p[1] = f | 0xE6000000;
        addPrims_l(ot, prim, p, tag);
    }
    prim = p + 2;
    stageEffects->effectFlags = 0;
    compressOrderingTableLinks((int *)(ot - 0xFFE), 0xFFF);
    return prim;
}

void projectTunnelRing(Unk8009830C *a0, Unk8009830C_Out *out, int a2)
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
    v = a0->ringXY;
    gte_rtv0_1();
    gte_mfc2(z, 27);
    gte_mfc2(x, 25);
    gte_mfc2(y, 26);
    if (z < -0x800)
    {
        code = -1;
        for (i = 19; i >= 0; i--)
        {
            out[i].clipCode = code;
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
            out->clipCode = -1;
            continue;
        }
        gte_swc2o(out, 14, 4);
        gte_dpcs();
        out->clipCode = getCenteredScreenOutcode((short *)&out->screenXY);
        gte_swc2o(out, 22, 8);
    }
    *out = out[-20];
}

void emitTunnelQuads(SkyEffectDrawHeader *sp, s32 t)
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
    v = ((s16 *)anglePairs)[((t << 6) & 0x1FC0) + 1];
    w = sp->projectionScale;
    x0 = (v + 0x1000) / 64 + 0x80;
    gte_ctc2(x0, 26);
    *(s32 *)((char *)buf + 0x48) = x0 << 11;
    setDepthCueRange(0x2710, 0x4E20, w);
    for (i = 0, k = 0; i < 20; k++)
    {
        i++;
        ((s16 *)buf)[k * 2 + 0x26] = (w = ((s32 *)anglePairs)[k * 0xCC]) >> 17;
        ((s16 *)buf)[k * 2 + 0x27] = (s16)w >> 1;
    }
    ((s32 *)buf)[i + 0x13] = ((s32 *)buf)[0x13];
    gte_ldrgbdir(0x3C878787);
    gte_ldfc0();
    base = 0x3000 - ((t << 7) & 0x3FF);
    prim = sp->packetCursor;
    projectTunnelRing(buf, (Unk8009830C_Out *)((char *)buf + 0xA0), base);
    for (i = 0; i < 24; i++)
    {
        p1 = (Unk8009830C_Out *)((char *)buf + (((i + 1) & 1) * 0xFC + 0xA0));
        p0 = (Unk8009830C_Out *)((char *)buf + ((i & 1) * 0xFC + 0xA0));
        base -= 0x400;
        projectTunnelRing(buf, p1, base);
        a = p0[0].clipCode;
        c = p1[0].clipCode;
        for (j = 0; j < 20; j++, p0++, p1++)
        {
            x0 = a;
            w = c;
            a = p0[1].clipCode;
            c = p1[1].clipCode;
            if (x0 != -1 && w != -1 && a != -1 && c != -1 && !(x0 & w & a & c))
            {
                n = prim + 13;
                prim[0] = ((u_long)n << 8 >> 8) | 0x0C000000;
                x0 = p0[0].color;
                w = p0[1].color;
                prim[1] = x0;
                prim[4] = w;
                x0 = p0[0].screenXY;
                w = p0[1].screenXY;
                prim[2] = x0;
                prim[5] = w;
                x0 = p1[0].color;
                w = p1[1].color;
                prim[7] = x0;
                prim[10] = w;
                x0 = p1[0].screenXY;
                w = p1[1].screenXY;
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
    sp->packetCursor = prim;
    gte_SetRotMatrix(buf);
    gte_ctc2z(5);
    gte_ctc2z(6);
    gte_ctc2z(7);
    gte_ctc2((u16)sp->projectionScale, 26);
}

void projectWireGridRow(Unk80098714 *a0, Unk8009830C_Out *out, int a2)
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
    x = a0->gridOffsetX;
    z = a0->gridOffsetZ;
    y = a0->layerY;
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
            out->clipCode = -1;
            continue;
        }
        gte_mfc2(x, 14);
        z = 0;
        y = x >> 16;
        gte_dpcs_b();
        out->screenXY = x;
        x = (s16)x;
        if (x < -160)
        {
            z = 1;
        }
        else if (x > 160)
        {
            z = 2;
        }
        if (y < -RENDER_CENTER_Y)
        {
            z |= 4;
        }
        else if (y > RENDER_CENTER_Y)
        {
            z |= 8;
        }
        out->clipCode = z;
        gte_swc2o(out, 22, 8);
    }
    out->clipCode = -1;
}

/* The scratchpad from 0x1F80001C as emitWireGridLayers lays it out: the saved
   matrix, the point projectWireGridRow starts from, and two rows of 17 points. */
typedef struct {
    s32 f0[8];
    s32 gridOffsetX;
    s32 layerY;
    s32 gridOffsetZ;
    s32 f2C;
    s32 rotatedAxisZ;
    Unk8009830C_Out f34[2][17];
} Unk80098850;

/* One of the two rows, by the parity of its index. */
#define ROW_98850(buf, n) ((Unk8009830C_Out *)((char *)(buf) + (((n) & 1) * 0xCC + 0x34)))

void emitWireGridLayers(SkyEffectDrawHeader *sp)
{
    Unk80098850 *buf;
    u_long *prim;
    u_long *n;
    Unk8009830C_Out *r0;
    Unk8009830C_Out *r1;
    s32 pass;
    s32 hi;
    s32 j;
    s32 i;
    s32 b;
    s32 c;
    s32 x; /* FAKE(var): retail keeps a2 for the screen distance, the first row index, the previous clip code and a colour in turn */
    s32 y; /* FAKE(var): retail keeps a0 for a coordinate, the shared clip bits and a screen point in turn */
    s32 k;

    buf = (Unk80098850 *)((char *)sp + 0x1C);
    x = sp->projectionScale;
    gte_ctc2(0, 21);
    gte_ctc2(0, 22);
    gte_ctc2(0, 23);
    setDepthCueRange(0x7D0, 0x4E20, x);
    gte_ReadRotMatrix(buf);
    gte_ReadRotMatrix_tr(buf);
    gte_SetRotMatrix(&stageScene->cameraMatrix);
    gte_mtc2z(0);
    gte_mtc2(0x1000, 1);
    x = sp->cameraX;
    y = sp->cameraZ;
    gte_rtv0_b();
    buf->gridOffsetX = (-x >> 11) & 0x3FF;
    buf->gridOffsetZ = (-y >> 11) & 0x3FF;
    buf->layerY = ((-sp->cameraY >> 11) & 0x7FF) - 0x14CC;
    gte_swc2o(buf, 11, 0x30);
    gte_SetRotMatrix(buf);
    gte_ldrgbdir(0xC05020);
    {
        u_long *q;

        q = sp->packetCursor;
        prim = q + 2;
        q[0] = ((u_long)prim << 8 >> 8) | 0x01000000;
        q[1] = 0xE1000220;
    }
    for (pass = 0; pass < 4; pass++)
    {
        x = -(buf->rotatedAxisZ >> 10) + 4;
        hi = -(buf->rotatedAxisZ >> 10) + 0xD;
        if (x < 0)
        {
            x = 0;
        }
        if (hi > 0x10)
        {
            hi = 0x10;
        }
        k = x + 1;
        projectWireGridRow((Unk80098714 *)buf, ROW_98850(buf, k), x);
        for (j = k; j <= hi; j++)
        {
            r1 = ROW_98850(buf, j + 1);
            r0 = ROW_98850(buf, j);
            if (j == hi)
            {
                for (i = 16; i >= 0; i--)
                {
                    r1[i].clipCode = -1;
                }
            }
            else
            {
                projectWireGridRow((Unk80098714 *)buf, r1, j);
            }
            c = r0->clipCode;
            for (i = 0; i < 16; i++, r0++, r1++)
            {
                x = c;
                c = r0[1].clipCode;
                b = r1->clipCode;
                y = c & b;
                if (x == -1)
                {
                    continue;
                }
                if (y == -1)
                {
                    continue;
                }
                if (x & y)
                {
                    continue;
                }
                if ((c | b) < 0)
                {
                    u_long *p;

                    p = prim;
                    prim += 5;
                    x = r0->color;
                    y = r0->screenXY;
                    p[0] = ((u_long)prim << 8 >> 8) | 0x04000000;
                    p[1] = x | 0x52000000;
                    p[2] = y;
                    if (c < 0)
                    {
                        x = r1->color;
                        y = r1->screenXY;
                    }
                    else
                    {
                        x = r0[1].color;
                        y = r0[1].screenXY;
                    }
                    p[3] = x;
                    p[4] = y;
                }
                else
                {
                    n = prim + 8;
                    x = r0[1].color;
                    y = r0[1].screenXY;
                    prim[0] = ((u_long)n << 8 >> 8) | 0x07000000;
                    prim[1] = x | 0x5A000000;
                    prim[2] = y;
                    x = r0->color;
                    y = r0->screenXY;
                    prim[3] = x;
                    prim[4] = y;
                    x = r1->color;
                    y = r1->screenXY;
                    prim[5] = x;
                    prim[6] = y;
                    rand();
                    rand();
                    prim[7] = 0x55555555;
                    prim = n;
                }
            }
        }
        buf->layerY += 0x800;
    }
    sp->packetCursor = prim;
}

#undef ROW_98850

int clipTerrainDeltaToY(VECTOR *a0, SVECTOR *a1, int a2, VECTOR *out)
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

static inline s32 terrainCornerArea(u32 packed)
{
    s32 area;
    gte_mtc2(packed, 14);
    gte_nclip();
    gte_mfc2_n(area, 24);
    return area;
}

int buildTerrainCastRecords(VECTOR *start, VECTOR *end, int scratch, TerrainCastRecord *records, u16 *tileMap)
{
    SVECTOR d;
    VECTOR p0;
    VECTOR p1;
    s32 len, span;
    s32 side;
    u32 rowMask[32];
    u8 *corners;
    TerrainCastRecord *out;
    s32 ox, oz;
    /* Inclusive last cell indices, with one more corner on each axis. */
    s32 nx;
    s32 nz;
    s32 firstX;
    s32 firstZ;
    s32 fx;
    s32 fz;
    s32 dx;
    s32 dz;
    s32 clearRow, i;
    s32 j;
    s32 x;
    s32 z;
    u32 packedZ;
    u32 packedX;
    s32 diagonal;
    s32 baseX;
    s32 nextZ;
    s32 nextX;
    s32 remX;
    s32 remZ;
    s32 baseZ;
    s32 offsetY;
    s32 cell;
    s32 tile;
    s16 gx, gz;
    u8 nearLeft;
    u8 farLeft;
    u8 nearRight;
    u8 farRight;

    corners = (u8 *)scratch;
    out = records;
    if (start->vy < -0xBB8 && end->vy < -0xBB8)
    {
        return out->id = 0x200000;
    }
    d.vx = end->vx - start->vx;
    d.vy = end->vy - start->vy;
    d.vz = end->vz - start->vz;
    if (start->vy > -0xBB8 && d.vy < 0)
    {
        p0.vx = start->vx;
        p0.vy = start->vy;
        p0.vz = start->vz;
        if (clipTerrainDeltaToY(start, &d, -0xBB8, &p1) == 0)
        {
            p1.vx = end->vx;
            p1.vy = end->vy;
            p1.vz = end->vz;
        }
        else
        {
            p1.vx += start->vx;
            p1.vy += start->vy;
            p1.vz += start->vz;
        }
    }
    else
    {
        if (clipTerrainDeltaToY(start, &d, -0xBB8, &p0) == 0)
        {
            p0.vx = start->vx;
            p0.vy = start->vy;
            p0.vz = start->vz;
        }
        else
        {
            p0.vx += start->vx;
            p0.vy += start->vy;
            p0.vz += start->vz;
        }
        if (clipTerrainDeltaToY(start, &d, 0, &p1) == 0)
        {
            p1.vx = end->vx;
            p1.vy = end->vy;
            p1.vz = end->vz;
        }
        else
        {
            p1.vx += start->vx;
            p1.vy += start->vy;
            p1.vz += start->vz;
        }
    }
    dx = (u16)p1.vx - (u16)p0.vx;
    dz = (u16)p1.vz - (u16)p0.vz;
    len = abs((s16)dx);
    d.vx = dx;
    d.vy = p1.vy - p0.vy;
    d.vz = dz;
    fx = p0.vx & 0x7FF;
    fz = p0.vz & 0x7FF;
    span = len / 0x800;
    nx = span + 2;
    nz = abs((s16)dz) / 0x800 + 2;
    if ((s16)dx < 0)
    {
        firstX = (s16)(dx & ~0x7FF);
        nx = span + 1;
    }
    else if (fx == 0)
    {
        firstX = -0x800;
    }
    else
    {
        firstX = 0;
        nx = span + 1;
    }
    if (d.vz < 0)
    {
        firstZ = (s16)(d.vz & ~0x7FF);
        nz--;
    }
    else if (fz == 0)
    {
        firstZ = -0x800;
    }
    else
    {
        firstZ = 0;
        nz--;
    }
    for (clearRow = 31; clearRow >= 0; clearRow--)
    {
        rowMask[clearRow] = 0;
    }
    /* SXY stores Z low and X high. Only the sampled corners saturate. */
    gte_mtc2(fz | (fx << 16), 12);
    gte_mtc2(((fz + d.vz) & 0xFFFF) | ((u32)(fx + d.vx) << 16), 13);
    for (z = firstZ, j = 0; j <= nz + 1; z += 0x800, j++)
    {
        if (z > 0x7FFF)
        {
            packedZ = 0x7FFF;
        }
        else if (z < -0x8000)
        {
            packedZ = 0x8000;
        }
        else
        {
            packedZ = z & 0xFFFF;
        }
        for (x = firstX, i = 0; i <= nx + 1; x += 0x800, i++)
        {
            if (x > 0x7FFF)
            {
                packedX = 0x7FFF0000;
            }
            else if (x < -0x8000)
            {
                packedX = 0x80000000;
            }
            else
            {
                packedX = (u32)x << 16;
            }
            side = terrainCornerArea(packedZ | packedX);
            if (side > 0)
            {
                corners[i * 0x20 + j] = 1;
            }
            else if (side < 0)
            {
                corners[i * 0x20 + j] = 0xFF;
            }
            else
            {
                corners[i * 0x20 + j] = 0;
            }
        }
    }
    /* Corners are X-major. Each row bit selects a cell crossed or touched
       by the projected line, including a cell with four zero corners. */
    j = 0;
    if (nz >= 0)
    {
        u32 firstBit = 1;
        u32 *row;

        row = rowMask;
        do
        {
            i = 0;
            if (nx >= 0)
            {
                u32 *bits = row;

                nextX = 0x20;
                nextZ = 1;
                do
                {
                    nearLeft = corners[i * 0x20 + j];
                    farLeft = corners[j + nextZ];
                    if (nearLeft != farLeft)
                    {
                        *bits |= firstBit << i;
                    }
                    else
                    {
                        nearRight = corners[j + nextX];
                        if (nearLeft != nearRight)
                        {
                            *bits |= firstBit << i;
                        }
                        else
                        {
                            diagonal = nextX + 1;
                            farRight = corners[j + diagonal];
                            if (nearLeft != farRight)
                            {
                                *bits |= firstBit << i;
                            }
                            else if (!(nearLeft & farLeft & nearRight & farRight))
                            {
                                *bits |= firstBit << i;
                            }
                        }
                    }
                    nextX += 0x20;
                    nextZ += 0x20;
                    i++;
                } while (i <= nx);
            }
            j++;
            row++;
        } while (j <= nz);
    }
    z = firstZ;
    j = 0;
    remX = p0.vx;
    remZ = p0.vz;
    baseX = (remX >> 11) + 0x80;
    remX &= 0x7FF;
    baseZ = (remZ >> 11) + 0x80;
    remZ &= 0x7FF;
    offsetY = -start->vy;
    for (; j <= nz; z += 0x800, j++)
    {
        for (x = firstX, i = 0; i <= nx; x += 0x800, i++)
        {
            if ((rowMask[j] & (1 << i)) == 0)
            {
                continue;
            }
            /* Fold the lookup only. The translation uses the original cell. */
            gx = baseX + x / 0x800;
            gz = baseZ + z / 0x800;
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
            tile = ((s16 *)tileMap + gx)[gz * 0x100];
            cell = tile & 0x1FF;
            if (cell == 0)
            {
                continue;
            }
            ox = x - remX;
            oz = z - remZ;
            out->v[0] = ox + (u16)(p0.vx + 0x400) - (u16)start->vx;
            out->v[2] = oz + (u16)(p0.vz + 0x400) - (u16)start->vz;
            out->v[1] = offsetY;
            out->id = cell;
            out++;
        }
    }
    /* The consumer checks bit 21 before looking up a model. */
    return out->id = 0x200000;
}

#define IDENT(m_) \
    (m_)->m[0][0] = 0x1000; (m_)->m[0][1] = 0; (m_)->m[0][2] = 0; \
    (m_)->m[1][0] = 0; (m_)->m[1][1] = 0x1000; (m_)->m[1][2] = 0; \
    (m_)->m[2][0] = 0; (m_)->m[2][1] = 0; (m_)->m[2][2] = 0x1000

void buildRayRotation(MATRIX *m, SVECTOR *v)
{
    MATRIX t;
    s32 d;
    s32 y; /* FAKE(var): the height and the negated cosine share one variable; that is what puts d in a0 and it in a1 */
    s32 c;
    s32 s;

    IDENT(m);
    d = gteVectorLength(v->vx, 0, v->vz);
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
void transformCastVertices(s32 *a0, s16 *a1, SVECTOR *out)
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

typedef struct {
    u32 surfaceFlags;
    u16 normalOffset;
    u16 secondNormalOffset;
    char pad8[8];
    u32 vertexIndices;
} Unk8009A944_f;

typedef struct {
    char pad0[4];
    s32 *verts;
    char pad8[4];
    s32 *ft4;
    s32 *gt4;
} Unk8009A944_m;

/* The ray casts' own GTE and divider statements (castTerrainRecords and
   castModelFaces). */
/* FAKE(asm): gte_stlvnl_v0 lists $14 with $12 and $13 as the SDK's
   macros do although it does not write it: without it the loop counter
   moves from t7 to t6. The quotient of gte_div is read back with gte_mflo;
   GCC 2.8.1 refuses "hi"/"lo" in a clobber list. */
#define gte_llv0_b() __asm__ volatile("mvmva 1, 1, 0, 3, 1")
/* The rotated vector back into V0, its z kept in a register. */
#define gte_stlvnl_v0(r0) __asm__ volatile( \
    "mfc2 $12, $9\n\tmfc2 $13, $10\n\tmfc2 %0, $11\n\t" \
    "andi $12, $12, 0xFFFF\n\tsll $13, $13, 16\n\tor $12, $12, $13\n\t" \
    "mtc2 %0, $1\n\tmtc2 $12, $0" \
    : "=r"(r0) : : "$12", "$13", "$14")
#define gte_div(r0, r1) __asm__ volatile("div $0,%0,%1" : : "r"(r0), "r"(r1))
#define gte_mflo(r0) __asm__ volatile("mflo %0" : "=r"(r0))

#define VERT_9A944(i) ((s16 *)((char *)verts + ((i) << 3)))
#define NEGL_9A944(p) \
    { \
        s32 nz; \
\
        a = (p)[0]; \
        t = (p)[1]; \
        nz = (p)[2]; \
        a = -a; \
        a &= 0xFFFF; \
        t = -t; \
        t <<= 16; \
        a |= t; \
        nz = -nz; \
        gte_ctc2(a, 8); \
        gte_ctc2(nz, 9); \
    }
#define NEGL_99894(p) \
    { \
        s32 ny; \
\
        a = (p)[0]; \
        ny = (p)[1]; \
        t = (p)[2]; \
        a = -a; \
        a &= 0xFFFF; \
        ny = -ny; \
        ny <<= 16; \
        a |= ny; \
        t = -t; \
        gte_ctc2(a, 8); \
        gte_ctc2(t, 9); \
    }
#define DIST_9A944() \
    gte_mfc2_n(t, 25); \
    d = -(t << 12); \
    gte_div(d, z)
#define BEST_9A944(nn, ff) \
    if (t >= 0 && t <= maxd && t < best) \
    { \
        best = t; \
        bn = (nn); \
        bf = (ff); \
    }

/* Quads and triangles differ only in where two statements stand. */
#define P1_9A944_1() \
    p1 = VERT_9A944(t); \
    gte_llv0_b()
#define P1_9A944_2() \
    gte_llv0_b(); \
    p1 = VERT_9A944(t)
#define HIT_9A944_1(e) \
    a = (s32)((char *)nb + e->normalOffset); \
    w = e->surfaceFlags; \
    gte_mflo(t)
#define HIT_9A944_2(e) \
    gte_mflo(t); \
    a = (s32)((char *)nb + e->normalOffset); \
    w = e->surfaceFlags

/* The first pressing tests the previous edge before issuing the next
 * NCLIP. Rev 1 issues it unconditionally with two pipeline delay slots. */
#ifdef REGION_JPN
#define CLIP_AHEAD()
#define CLIP_AFTER() gte_nclip_b()
#define SECOND_VERTEX_9A944(NEGL) \
    t = w & 0xFF; \
    p1 = VERT_9A944(t); \
    w >>= 8; \
    NEGL(p1) \
    t = w & 0xFF; \
    w >>= 8; \
    gte_llv0_b()
#else
#define CLIP_AHEAD() gte_nclip()
#define CLIP_AFTER()
#define SECOND_VERTEX_9A944(NEGL) \
    NEGL(p1) \
    t = w & 0xFF; \
    w >>= 8; \
    p1 = VERT_9A944(t); \
    gte_llv0_b(); \
    t = w & 0xFF; \
    w >>= 8
#endif

#define FACES_9A944(q, n, f, e, list, STEP, K, NEGL) \
    i = 0; \
    q = (list); \
    for (cnt = q[0], e = (Unk8009A944_f *)(q + 1); i < cnt; i++, e = (Unk8009A944_f *)((char *)e + (STEP))) \
    { \
        n = (s16 *)((char *)nb + e->normalOffset); \
        gte_ldv0(n); \
        f = e->surfaceFlags; \
        if (f & 0x200) \
        { \
            gte_rtv0_b(); \
            w = e->vertexIndices; \
            t = w & 0xFF; \
            w >>= 8; \
            p0 = VERT_9A944(t); \
            gte_stlvnl_v0(z); \
            if (z < 0) \
            { \
                NEGL(p0) \
                t = w & 0xFF; \
                p1 = VERT_9A944(t); \
                gte_llv0_b(); \
                t = (w >> 8) & 0xFF; \
                a = (s32)VERT_9A944(t); \
                gte_lwc2o(p0, 12, 0); \
                gte_lwc2o(p1, 13, 0); \
                DIST_9A944(); \
                gte_nclip_b(); \
                gte_mfc2(z, 24); \
                gte_lwc2o(a, 12, 0); \
                CLIP_AHEAD(); \
                if (z >= 0) \
                { \
                    CLIP_AFTER(); \
                    gte_mfc2(z, 24); \
                    gte_lwc2o(p0, 13, 0); \
                    CLIP_AHEAD(); \
                    if (z <= 0) \
                    { \
                        CLIP_AFTER(); \
                        gte_mfc2_n(z, 24); \
                        if (z >= 0) \
                        { \
                            gte_mflo(t); \
                            BEST_9A944(n, f); \
                        } \
                    } \
                } \
            } \
            p0 = (s16 *)((char *)nb + e->secondNormalOffset); \
            gte_ldv0(p0); \
            gte_rtv0(); \
            w = e->vertexIndices; \
            w >>= 8; \
            gte_stlvnl_v0(z); \
            if (z >= 0) \
            { \
                continue; \
            } \
            SECOND_VERTEX_9A944(NEGL); \
            a = (s32)VERT_9A944(t); \
            w = (u32)VERT_9A944(w); \
            gte_lwc2o(p1, 12, 0); \
            gte_lwc2o(a, 13, 0); \
            DIST_9A944(); \
            gte_nclip_b(); \
            gte_mfc2(z, 24); \
            gte_lwc2o(w, 12, 0); \
            CLIP_AHEAD(); \
            if (z > 0) \
            { \
                continue; \
            } \
            CLIP_AFTER(); \
            gte_mfc2(z, 24); \
            gte_lwc2o(p1, 13, 0); \
            CLIP_AHEAD(); \
            if (z < 0) \
            { \
                continue; \
            } \
            CLIP_AFTER(); \
            gte_mfc2_n(z, 24); \
            if (z > 0) \
            { \
                continue; \
            } \
            gte_mflo(t); \
            w = e->surfaceFlags; \
            a = (s32)p0; \
        } \
        else \
        { \
            gte_rtv0_b(); \
            w = e->vertexIndices; \
            t = w & 0xFF; \
            w >>= 8; \
            p0 = VERT_9A944(t); \
            gte_stlvnl_v0(z); \
            if (z >= 0) \
            { \
                continue; \
            } \
            NEGL(p0) \
            t = w & 0xFF; \
            w >>= 8; \
            P1_9A944_##K(); \
            t = w & 0xFF; \
            w >>= 8; \
            a = (s32)VERT_9A944(t); \
            w = (u32)VERT_9A944(w); \
            gte_lwc2o(p0, 12, 0); \
            gte_lwc2o(p1, 13, 0); \
            DIST_9A944(); \
            if (f & 0x100) \
            { \
                gte_nclip_b(); \
                gte_mfc2(z, 24); \
                gte_lwc2o(a, 12, 0); \
                CLIP_AHEAD(); \
                if (z < 0) \
                { \
                    continue; \
                } \
                CLIP_AFTER(); \
                gte_mfc2(z, 24); \
                gte_lwc2o(p0, 13, 0); \
                CLIP_AHEAD(); \
                if (z > 0) \
                { \
                    continue; \
                } \
                CLIP_AFTER(); \
                gte_mfc2_n(z, 24); \
                if (z < 0) \
                { \
                    continue; \
                } \
            } \
            else \
            { \
                gte_nclip_b(); \
                gte_mfc2(z, 24); \
                gte_lwc2o(w, 12, 0); \
                CLIP_AHEAD(); \
                if (z < 0) \
                { \
                    continue; \
                } \
                CLIP_AFTER(); \
                gte_mfc2(z, 24); \
                gte_lwc2o(a, 13, 0); \
                CLIP_AHEAD(); \
                if (z > 0) \
                { \
                    continue; \
                } \
                CLIP_AFTER(); \
                gte_mfc2(z, 24); \
                gte_lwc2o(p0, 12, 0); \
                CLIP_AHEAD(); \
                if (z < 0) \
                { \
                    continue; \
                } \
                CLIP_AFTER(); \
                gte_mfc2_n(z, 24); \
                if (z > 0) \
                { \
                    continue; \
                } \
            } \
            HIT_9A944_##K(e); \
        } \
        BEST_9A944((void *)a, w); \
    }

#ifdef REGION_INTERNATIONAL
int castTerrainRecords(VECTOR *a0, VECTOR *out, int a2, TerrainCell **a3, TerrainCastRecord *record);
INCLUDE_ASM(RESIDENT_ASM "/game_80090210", castTerrainRecords);
#else
int castTerrainRecords(VECTOR *a0, VECTOR *out, int a2, TerrainCell **a3, TerrainCastRecord *record)
{
    SVECTOR dir;
    MATRIX m1;
    MATRIX m2;
    s32 best;
    s32 maxd;
    u32 bf;
    void *bn;
    void *nb;
    s32 cnt;
    s32 i;
    s32 *quads;
    s32 *tris;
    Unk8009A944_f *e1;
    Unk8009A944_f *e2;
    s16 *n1;
    s16 *n2;
    u32 f1;
    u32 f2;
    u32 w;
    s16 *p0;
    s16 *p1;
    s32 a;
    s32 z;
    s32 t;
    s32 d;
    void *verts;
    Unk8009A944_m *model;

    dir.vx = a0->vx;
    best = 0x7FFFFFFF;
    dir.vy = a0->vy;
    dir.vz = a0->vz;
    maxd = approximateSquareRoot(VectorNormalSS(&dir, &dir));
    buildRayRotation(&m1, &dir);
    m1.t[2] = 0;
    m1.t[1] = 0;
    m1.t[0] = 0;
    m2.m[0][0] = 0x1000;
    m2.m[0][1] = 0;
    m2.m[0][2] = 0;
    m2.m[1][0] = 0;
    m2.m[1][1] = 0x1000;
    m2.m[1][2] = 0;
    m2.m[2][0] = 0;
    m2.m[2][1] = 0;
    m2.m[2][2] = 0x1000;
    m2.t[2] = 0;
    m2.t[1] = 0;
    m2.t[0] = 0;
    gte_MulMatrix0(&m1, &m2, &m2);
    gte_SetTransMatrix(&m1);
    gte_ldlv0(m2.t);
    gte_rtv0tr();
    gte_stlvnl(m2.t);
    gte_SetRotMatrix(&m2);
    gte_SetTransMatrix(&m2);
    gte_mtc2(0, 14);
    for (; ~record->id & 0x200000; record++)
    {
        model = (Unk8009A944_m *)a3[record->id & 0x1FF];
        transformCastVertices(model->verts, record->v, (SVECTOR *)a2);
        verts = (void *)a2;
        nb = *(void **)((char *)stageScene + 0x25C);
        FACES_9A944(quads, n1, f1, e1, model->gt4, 0x30, 1, NEGL_99894)
        FACES_9A944(tris, n2, f2, e2, model->ft4, 0x24, 2, NEGL_99894)
    }
    if (best <= 0x7FFF)
    {
        out->vx = dir.vx * best;
        out->vy = dir.vy * best;
        hitNormal = bn;
        hitSurface = bf;
        out->vz = dir.vz * best;
    }
    else
    {
        out->vz = 0;
        out->vy = 0;
        out->vx = 0;
        hitNormal = 0;
    }
    return best;
}
#endif


int castTerrainCell(VECTOR *start, VECTOR *end, VECTOR *out, int scratch, int cell)
{
    TerrainCastRecord records[2];
    VECTOR v;
    int r;
    int x;
    int y;
    int z;
    TerrainCastRecord *p;

    if (cell != 0) {
        p = records;
        x = start->vx >> 12;
        z = start->vz >> 12;
        x &= 0x7FF;
        z &= 0x7FF;
        p->v[0] = -x + 0x400;
        y = start->vy;
        p->v[2] = -z + 0x400;
        p->v[1] = -y >> 12;
        p->id = cell;
        p++;
        p->id = 0x200000;
        v.vx = (end->vx - start->vx) >> 12;
        v.vy = (end->vy - start->vy) >> 12;
        v.vz = (end->vz - start->vz) >> 12;
        r = castTerrainRecords(&v, out, scratch, stageScene->terrain.cellModels, records);
        out->vx += start->vx;
        out->vy += start->vy;
        out->vz += start->vz;
        return r;
    }
    out->vx = start->vx;
    out->vy = start->vy;
    out->vz = start->vz;
    return 0x7FFFFFFF;
}

/* Select the first cell only. The outer eight cells repeat at each edge. */
int castTerrainAtStart(s32 *start, s32 *end, s32 *result, int scratch)
{
    VECTOR va;
    /* FAKE(dead): retail also stores both shifted endpoints on the stack. */
    VECTOR vb;
    VECTOR vc;
    TerrainCastRecord records[2];
    TerrainCastRecord *p;
    StageTerrain *q;
    s16 *grid;
    int r;
    int x;
    int z;
    int y;
    int cell;
    s16 gx;
    s16 gz;

    q = &stageScene->terrain;
    grid = (s16 *)q->tileMap;
    va.vx = start[0] >> 12;
    va.vy = start[1] >> 12;
    va.vz = start[2] >> 12;
    vb.vx = start[0] >> 12;
    vb.vy = start[1] >> 12;
    vb.vz = start[2] >> 12;
    vc.vx = end[0] >> 12;
    vc.vy = end[1] >> 12;
    vc.vz = end[2] >> 12;
    gx = (va.vx >> 11) + 0x80;
    gz = (va.vz >> 11) + 0x80;
    x = va.vx & 0x7FF;
    z = va.vz & 0x7FF;
    if (gx < 0)
        gx &= 7;
    if (gz < 0)
        gz &= 7;
    if (gx >= 0x100)
        gx = (gx & 7) | 0xF8;
    if (gz >= 0x100)
        gz = (gz & 7) | 0xF8;
    cell = (grid + gx)[gz * 256];
    cell &= 0x1FF;
    if (cell != 0) {
        p = records;
        p->v[0] = -x + 0x400;
        y = start[1];
        p->v[2] = -z + 0x400;
        p->v[1] = -y >> 12;
        p->id = cell;
        p++;
        p->id = 0x200000;
        va.vx = (end[0] - start[0]) >> 12;
        va.vy = (end[1] - start[1]) >> 12;
        va.vz = (end[2] - start[2]) >> 12;
        r = castTerrainRecords(&va, (VECTOR *)result, scratch, q->cellModels, records);
        result[0] += start[0];
        result[1] += start[1];
        result[2] += start[2];
        return r;
    }
    result[0] = start[0];
    result[1] = start[1];
    result[2] = start[2];
    return 0x7FFFFFFF;
}

int castTerrainAcrossCells(VECTOR *a0, VECTOR *a1, VECTOR *out, int a3)
{
    TerrainCastRecord records[48];
    VECTOR v0;
    VECTOR v1;
    int r;
    u16 *t;
    StageTerrain *q;

    q = &stageScene->terrain;
    t = q->tileMap;
    v0.vx = a0->vx >> 12;
    v0.vy = a0->vy >> 12;
    v0.vz = a0->vz >> 12;
    v1.vx = a1->vx >> 12;
    v1.vy = a1->vy >> 12;
    v1.vz = a1->vz >> 12;
    buildTerrainCastRecords(&v0, &v1, a3, records, t);
    v1.vx -= v0.vx;
    v1.vy -= v0.vy;
    v1.vz -= v0.vz;
    r = castTerrainRecords(&v1, out, a3, q->cellModels, records);
    out->vx += a0->vx;
    out->vy += a0->vy;
    out->vz += a0->vz;
    return r;
}

#ifdef REGION_INTERNATIONAL
int castModelFaces(VECTOR *a0, VECTOR *out, void *a2, FarModelCastView *model, void *a4, SVECTOR *a5);
INCLUDE_ASM(RESIDENT_ASM "/game_80090210", castModelFaces);
#else
int castModelFaces(VECTOR *a0, VECTOR *out, void *a2, FarModelCastView *model, void *a4, SVECTOR *a5)
{
    SVECTOR dir;
    MATRIX m1;
    MATRIX m2;
    s32 best;
    s32 maxd;
    u32 bf;
    void *bn;
    void *nb;
    s32 cnt;
    s32 i;
    s32 *quads;
    s32 *tris;
    Unk8009A944_f *e1;
    Unk8009A944_f *e2;
    s16 *n1;
    s16 *n2;
    u32 f1;
    u32 f2;
    u32 w;
    s16 *p0;
    s16 *p1;
    s32 a;
    s32 z;
    s32 t;
    s32 d;
    void *verts;

    dir.vx = a0->vx;
    best = 0x7FFFFFFF;
    dir.vy = a0->vy;
    dir.vz = a0->vz;
    maxd = approximateSquareRoot(VectorNormalSS(&dir, &dir));
    buildRayRotation(&m1, &dir);
    m1.t[2] = 0;
    m1.t[1] = 0;
    m1.t[0] = 0;
    m2.m[0][0] = 0x1000;
    m2.m[0][1] = 0;
    m2.m[0][2] = 0;
    m2.m[1][0] = 0;
    m2.m[1][1] = 0x1000;
    m2.m[1][2] = 0;
    m2.m[2][0] = 0;
    m2.m[2][1] = 0;
    m2.m[2][2] = 0x1000;
    m2.t[2] = 0;
    m2.t[1] = 0;
    m2.t[0] = 0;
    gte_MulMatrix0(&m1, &m2, &m2);
    gte_SetTransMatrix(&m1);
    gte_ldlv0(m2.t);
    gte_rtv0tr();
    gte_stlvnl(m2.t);
    gte_SetRotMatrix(&m2);
    gte_SetTransMatrix(&m2);
    gte_mtc2(0, 14);
    transformCastVertices(a4, (s16 *)a5, a2);
    verts = a2;
    nb = *(void **)((char *)stageScene + 0x25C);
    FACES_9A944(quads, n1, f1, e1, ((Unk8009A944_m *)model)->gt4, 0x30, 1, NEGL_9A944)
    FACES_9A944(tris, n2, f2, e2, ((Unk8009A944_m *)model)->ft4, 0x24, 2, NEGL_9A944)
    if (best <= 0x7FFF)
    {
        out->vx = dir.vx * best;
        out->vy = dir.vy * best;
        hitNormal = bn;
        hitSurface = bf;
        out->vz = dir.vz * best;
    }
    else
    {
#ifndef REGION_JPN
        hitNormal = 0;
#endif
        out->vz = 0;
        out->vy = 0;
        out->vx = 0;
#ifdef REGION_JPN
        hitNormal = 0;
#endif
    }
    return best;
}
#endif

int castSegmentAgainstObject(VECTOR *a0, VECTOR *a1, Unk8009B4EC *a2, VECTOR *out, u_long *a4)
{
    VECTOR v;
    SVECTOR sv;
    FarModelCastView **tbl;
    FarModelCastView *m;
    void *d;
    int k;
    int k2;
    int frac;

    v.vx = a1->vx >> 12;
    v.vy = a1->vy >> 12;
    v.vz = a1->vz >> 12;
    sv.vx = (a2->positionX - a0->vx) >> 12;
    sv.vy = (a2->positionY - a0->vy) >> 12;
    sv.vz = (a2->positionZ - a0->vz) >> 12;
    tbl = (FarModelCastView **)(a2->modelIndex * 4 + (s32)stageScene->farModels); /* FAKE(expr): integer arithmetic puts the index first in the addu */
    if (a2->modelFlags & 4)
    {
        k = (s16)a2->modelFrameQ12 >> 12;
        frac = a2->modelFrameQ12 & 0xFFF;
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
            a4 = blendPackedVertexLists(frac, m->verts, tbl[k2]->verts, d);
        }
        else
        {
            m = tbl[k];
            d = m->verts;
        }
    }
    else
    {
        m = tbl[0];
        d = m->verts;
    }
    /* FAKE(var): d takes the result; with a variable of its own, cse passes a4
       to blendPackedVertexLists and a4 lands in a3 where retail has the table. */
    d = (void *)castModelFaces(&v, out, a4, m, d, &sv);
    out->vx += a0->vx;
    out->vy += a0->vy;
    out->vz += a0->vz;
    return (int)d;
}

void clearOverlayReadPending(s32 result)
{
    overlayReadPending = 0;
}

int beginOverlayLoad(int a0, int a1)
{
    int h;

    displayControl->vsyncMode = 0;
    displayControl->requestFlags |= 5;
    if (displayControl->displayMode == 0)
    {
        h = RENDER_HEIGHT;
        if (gameDisplayState->displayBufferIndex != 0)
        {
            gameDisplayState->f14 = queueVramCopy((u_long *)gameDisplayState->f10, gameDisplayState->f14, 0, 0x100, 0, 0, 0x140, h);
        }
        else
        {
            gameDisplayState->f14 = queueVramCopy((u_long *)gameDisplayState->f10, gameDisplayState->f14, 0, 0, 0, 0x100, 0x140, h);
        }
        overlayCopyMode = 1;
    }
    else if (displayControl->displayMode == 1)
    {
        overlayCopyMode = 2;
    }
    else
    {
        overlayCopyMode = 0;
    }
    requestedOverlay = a0;
    overlayReadPending = 1;
    enqueueOverlayRead(a0, a1, clearOverlayReadPending);
    return 0x4000000;
}

int pollOverlayLoad(int overlay, int loadAddress)
{
    int t;
    RECT *r;

    if (getActiveStreamId() == requestedOverlay)
    {
        r = (RECT *)0x1F800000;
        t = getStreamReadProgress(0);
        switch (overlayCopyMode)
        {
        case 1:
            r->x = 0;
            r->y = 0;
            r->w = 0x140;
            r->h = RENDER_HEIGHT;
            gameDisplayState->f14 = drawSignedFadeRect(gameDisplayState->frameOrderingTable, gameDisplayState->f14, (u_long *)0x1F800000, -t);
            break;
        case 2:
            r->x = 0;
            r->y = 0;
            r->w = 0x140;
            r->h = 2 * RENDER_HEIGHT;
            gameDisplayState->f14 = drawSignedFadeRect(gameDisplayState->frameOrderingTable, gameDisplayState->f14, (u_long *)0x1F800000, -t);
            break;
        }
    }
    if (overlayReadPending != 0)
    {
        return 0;
    }
#ifndef REGION_EUR
    if (displayControl->displayMode == 0)
    {
        VSync(0);
        ClearImage(&overlayClearRect, 0, 0, 0);
        DrawSync(0);
    }
#endif
    displayControl->clearR = 0;
    displayControl->clearG = 0;
    displayControl->clearB = 0;
    displayControl->requestFlags |= 8;
    return 0x2000000;
}

void clearAssetReadPending(s32 result)
{
    gameDisplayState->assetReadPending = 0;
}
