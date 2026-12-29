#include "ace3/scene_render.h"

void projectSkyRing(SkyRingVertex *out, s16 *src, int scale)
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
    SkyRingVertex projectedRings[2][25];
} SkyRingWork;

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
    SkyRingWork *base;
    SkyEffectDrawHeader *sp;
    SkyRingVertex *p0;
    SkyRingVertex *p1; /* FAKE(var): the fan's row pointer and the strips' far row share one variable (s3) */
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

    base = (SkyRingWork *)0x1F80001C;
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

void projectTunnelRing(TunnelRing *a0, ProjectedRingPoint *out, int a2)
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
    TunnelRing *buf;
    u_long *prim;
    u_long *n;
    ProjectedRingPoint *p0;
    ProjectedRingPoint *p1;
    s32 i;
    s32 j;
    s32 v;
    s32 w; /* FAKE(var): the screen height, the table word and the second row's values share one variable; its use as the third argument is what puts the row values in a2 */
    s32 base;
    s32 a, c;
    s32 x0; /* FAKE(var): the screen distance and the first row's values share one variable, which puts the distance in a0 */
    s32 k; /* FAKE(var): a second counter indexes the tables so that i can be incremented first, as retail orders it */

    buf = (TunnelRing *)((char *)sp + 0x1C);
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
    projectTunnelRing(buf, (ProjectedRingPoint *)((char *)buf + 0xA0), base);
    for (i = 0; i < 24; i++)
    {
        p1 = (ProjectedRingPoint *)((char *)buf + (((i + 1) & 1) * 0xFC + 0xA0));
        p0 = (ProjectedRingPoint *)((char *)buf + ((i & 1) * 0xFC + 0xA0));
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

void projectWireGridRow(WireGridPosition *a0, ProjectedRingPoint *out, int a2)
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
    ProjectedRingPoint f34[2][17];
} WireGridWork;

/* One of the two rows, by the parity of its index. */
#define ROW_98850(buf, n) ((ProjectedRingPoint *)((char *)(buf) + (((n) & 1) * 0xCC + 0x34)))

void emitWireGridLayers(SkyEffectDrawHeader *sp)
{
    WireGridWork *buf;
    u_long *prim;
    u_long *n;
    ProjectedRingPoint *r0;
    ProjectedRingPoint *r1;
    s32 pass;
    s32 hi;
    s32 j;
    s32 i;
    s32 b;
    s32 c;
    s32 x; /* FAKE(var): retail keeps a2 for the screen distance, the first row index, the previous clip code and a colour in turn */
    s32 y; /* FAKE(var): retail keeps a0 for a coordinate, the shared clip bits and a screen point in turn */
    s32 k;

    buf = (WireGridWork *)((char *)sp + 0x1C);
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
        projectWireGridRow((WireGridPosition *)buf, ROW_98850(buf, k), x);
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
                projectWireGridRow((WireGridPosition *)buf, r1, j);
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
