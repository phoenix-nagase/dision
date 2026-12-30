#include "ace3/scene_render.h"

#define SET_LIGHT_IR(r, g, b) { gte_mtc2(r, 9); gte_mtc2(g, 10); gte_mtc2(b, 11); }

/* Rotate the light direction into the player frame and interpolate the
   selected colour. Cases 0 and 1 share both colour and attenuation. */
void applyGunFlashLighting(int intensity, unsigned preset, char *buffers)
{
    MATRIX *m;
    MATRIX *save;
    int y, z, a, b, u;
    if (intensity < 0 || preset >= 6) return;
    save = (MATRIX *)(buffers + 0x50);
    gte_ReadRotMatrix(save);
    gte_ReadRotMatrix_tr(save);
    m = (MATRIX *)(buffers + 0x70);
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
    switch (preset) {
    case 0:
    case 1:
        SET_LIGHT_IR(0xA00, 0x600, 0x300);
        u = intensity << 11;
        break;
    case 2:
        SET_LIGHT_IR(0xE00, 0x800, 0x200);
        u = intensity << 11;
        break;
    case 3:
        SET_LIGHT_IR(0x800, 0x600, 0xA00);
        u = intensity << 10;
        break;
    case 4:
        SET_LIGHT_IR(0x200, 0x400, 0xE00);
        u = intensity << 10;
        break;
    case 5:
        SET_LIGHT_IR(0x200, 0xC00, 0x200);
        u = intensity << 8;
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
} GunFlashWork;

void drawGunFlash(GunEffect *effect)
{
    GunFlashWork *r;
    SkyEffectDrawHeader *sp;
    u_long *prim;
    u_long *p;
    s32 a; /* FAKE(var): retail keeps s1 for the kind, the counter, the fade, a corner and the loop index in turn */
    s32 b; /* FAKE(var): retail keeps s2 for the index, the texture column, a corner, the half height and the faded colour in turn */
    s32 c; /* FAKE(var): retail keeps a2 for a corner in one branch and the centre in the other */
    s32 d;
    s32 kind;

    r = (GunFlashWork *)0x1F80001C;
    a = effect->command.parts.kind;
    b = effect->tick - 2;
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
    if (stageScene->activeCamera->flagsAndSlot & CAMERA_LOOK_OFFSET)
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
        PKT_UH(r, 12) = effect->params.draw.streakX0;
        PKT_UH(r, 13) = effect->params.draw.streakY0;
        PKT_UH(r, 14) = effect->params.draw.streakX1;
        q = (POLY_FT4 *)prim;
        PKT_UH(r, 15) = effect->params.draw.streakY1;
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
            a = effect->params.draw.flashStartXY;
            b = effect->params.draw.flashEndXY;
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
            c = effect->params.draw.flashCenterXY;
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

u_long *drawGun1TracerLines(ProjectedGunTracer *a0, u_long *ot, u_long *prim)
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

u_long *drawGun2TracerQuads(ProjectedGunTracer *a0, u_long *ot, POLY_FT4 *prim)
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

u_long *drawGun3TracerQuads(ProjectedGunTracer *a0, u_long *ot, POLY_FT4 *prim)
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

u_long *drawGun4ProjectileQuads(ProjectedGunTracer *a0, u_long *ot, u_long *a2)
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

u_long *drawGun6TracerQuads(ProjectedGunTracer *a0, u_long *ot, POLY_FT4 *prim)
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
