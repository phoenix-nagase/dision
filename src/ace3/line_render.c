#include "ace3/scene_render.h"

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

u_long *emitLineEffectCap(u_long *prim, LineCapWork *a1, LineEffectEndpoint *a2)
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

u_long *emitLineEffectDisc(u_long *prim, LineCapWork *a1, LineEffectEndpoint *a2)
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

void drawRoundedLineEffect(u_long *ot, LineEffectEndpoint *a1, LineEffectEndpoint *a2, LineCapWork *a3)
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
    LineEffectEndpoint projectedStart;
    LineEffectEndpoint projectedEnd;
    LineCapWork capScratch;
    MATRIX savedRotation;
    s32 identityRotation[5];
} LineEffectWork;

#define EFFECT_VIEW ((SkyEffectDrawHeader *)view)
#define EFFECT_WORK ((LineEffectWork *)work)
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
    StageParticle *e;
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
            e = (StageParticle *)reserveEffectPoolSlot(&stageEffects->burstMask, 1, 6);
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
