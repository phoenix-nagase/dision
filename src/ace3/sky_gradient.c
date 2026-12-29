#include "ace3/scene_render.h"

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

void emitTexturedSkyArc(SkyEffectDrawHeader *sp, SkyEffectScratch *r)
{
    StageScene *ctx;
    Unk80095930_268 *src;
    u_long *p;
    u_long *next;
#ifndef REGION_INTERNATIONAL
    u_long *head;
#endif
    s32 h;
    s32 col;
    s32 wide;
#ifdef REGION_INTERNATIONAL
    /* Both International releases always use the first arc texture page. */
    enum { tp = 0x39 };
#else
    s32 tp;
#endif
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
#ifndef REGION_INTERNATIONAL
    tp = 0x39;
    if (col >> 24)
        tp = 0x59;
#endif
    gte_lddp(v1);
    gte_ctc2z(21);
    gte_ctc2z(22);
    gte_ctc2z(23);
    col = ((u32)col << 8 >> 8) | 0x2E000000;
    gte_mtc2(col, 6);
    gte_dpcs();
#ifdef REGION_EUR
    ang = ratan2(205, sp->projectionScale);
#else
    ang = ratan2(200, sp->projectionScale);
#endif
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
        if (abs(R_H(r, 4)) + abs(R_H(r, 6)) > 0x168 || abs(R_H(r, 5)) + abs(R_H(r, 7)) > RENDER_HEIGHT + 40) {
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
#ifndef REGION_INTERNATIONAL
    if (tp == 0x59) {
        head = p;
        p += 2;
        head[0] = ((u_long)p << 8 >> 8) | 0x01000000;
        head[1] = 0xE1000220;
    }
#endif
    sp->packetCursor = p;
}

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
