#include "ace3/effect_render.h"

/* Scratchpad header shared by the stage effect drawers. */
typedef struct {
    u_long *orderingTable;
    POLY_FT4 *packetCursor;
    s32 cameraX;
    s32 cameraY;
    s32 cameraZ;
} StageQuadContext;

/* drawLayeredStageQuads's work area on the scratchpad. */
typedef struct {
    SVECTOR v[4];
    char pad20[8];
    s32 color;
    s32 baseColor;
    s32 count[2];
    s32 height[2];
    s32 step[2];
    char pad48[0x10];
    POLY_FT4 nearUV;
} LayeredQuadWork;

/* Draw two layers of depth-cued textured quads from the packed noise coordinates. */
void drawLayeredStageQuads(void)
{
    LayeredQuadWork *work;
    LayeredQuadWork *wj;
    LayeredQuadWork *wk;
    StageQuadContext *sp;
    POLY_FT4 *p;
    s32 *src;

    int a;
    int b;
    int i;
    /* FAKE(var): reuse the shifted coordinates for the UV addresses to keep both base copies. */
    int d;
    int c;
    int y;
    int ny;
#ifdef REGION_INTERNATIONAL
    /* Both layers use texture page 0x39 and a nine-word payload. */
    enum { code = 0x39, tpage = code << 16 };
#else
    int code;
    int tpage;
#endif
    int j;
    int bx;
    int bz;
    int m;
    int flag;
    int cz; /* FAKE(var): the table base and camera Z share a1. */

    work = (LayeredQuadWork *)0x1F80001C;
    i = 0;
    sp = (StageQuadContext *)0x1F800000;
    p = sp->packetCursor;
    y = sp->cameraY >> 12;
    ny = -y;
    cz = (s32)stageScene->effectSettings + 8;
    do {
        s32 k;
        LayeredQuadWork *q;
        s32 n; /* FAKE(var): finish extracting the count before loading the height. */

        k = i << 2;
        q = (LayeredQuadWork *)(k + cz);
        /* FAKE(expr): keep the word load and shifts instead of a separate byte load. */
        a = *(volatile s32 *)q;
        n = (u32)a << 8;
        b = (u32)n >> 24;
        n = *(s16 *)q;
        q = (LayeredQuadWork *)((char *)work + k);
        k = i + 1;
        q->height[0] = (ny + n) >> k;

        if (b > 0x80)
            b = 0x80;
        i = k;
        q->step[0] = -((u32)a >> 25);
        q->count[0] = b;
    } while (i < 2);
    a = ((s32 *)cz)[3];
    work->baseColor = ((u32)a << 8 >> 8) | 0x2E000000;
#ifndef REGION_INTERNATIONAL
    code = 0x39;
    if (a >> 24)
        code = 0x59;
#endif
    gte_ldfc0();
    j = 0;
#ifndef REGION_INTERNATIONAL
    tpage = code << 16;
#endif
    wj = work;
    for (; j < 2; j++, wj = (LayeredQuadWork *)((char *)wj + 4)) {
        {
            s32 cx;

            cx = sp->cameraX;
            cz = sp->cameraZ;
            c = cx >> 13;
            bx = c;
            d = cz >> 13;
            bz = d;
            if (j == 0) {
                bx = c + (cx >> 15);
                bz = d + (cz >> 15);
            }
        }
        y = wj->height[0];
        b = work->baseColor;
        a = y >> 2;
        if (a >= 0x1000)
            continue;
        if (a > 0) {
            gte_ldrgbdir(b);
            gte_lddp(a);
            gte_dpcs();
            gte_mfc2_n(b, 22);
        }
        if (((u32)b << 8) == 0)
            continue;
        gte_ldrgbdir(b);
        work->color = b;
        i = wj->count[0];
        src = (s32 *)stageEffects;
        if (i <= 0)
            continue;
        wk = wj;
        do {
            a = *src;
            work->v[0].vy = y;
            b = a >> 16;
            work->v[0].vx = ((a - bx) & 0x7FFF) - 0x4000;
            work->v[0].vz = ((b - bz) & 0x7FFF) - 0x4000;
            gte_ldv0(work);
            a = ((i & 7) << 4) + 0x26A;
            gte_rtps_b();
            b = *(s32 *)&work->v[0].vz;
            if (i & 1)
                a = -a;
            a += b;
            m = ((i & 0xF) << 4) + 0x555;
            *(s32 *)&work->v[3].vz = a;
            *(s32 *)&work->v[2].vz = a;
            a = *(s32 *)&work->v[0].vx;
            *(s32 *)&work->v[1].vz = b;
            /* FAKE(var): keep the International left and right XY pairs in t0 and a3. */
            b = a;
            b += m;
            *(s32 *)&work->v[2].vx = a;
            *(s32 *)&work->v[3].vx = b;
            *(s32 *)&work->v[1].vx = b;
            gte_cfc2_n(flag, 31);
            if (flag < 0)
                goto next_n; /* FAKE(goto): skip the packet and advance to the next point. */
            gte_mfc2_n(a, 14);
#ifdef REGION_INTERNATIONAL
            if (abs(a >> 16) >= RENDER_CENTER_Y + 81)
                goto next_n;
            if (abs((s16)a) >= 0xF1)
                goto next_n;
#else
            if (abs((s16)a) >= 0xF1)
                goto next_n;
            if (abs(a >> 16) >= RENDER_CENTER_Y + 81)
                goto next_n;
#endif
            gte_lwc2o(work, 0, 8);
            gte_lwc2o(work, 1, 0xC);
            gte_lwc2o(work, 2, 0x10);
            gte_lwc2o(work, 3, 0x14);
            gte_lwc2o(work, 4, 0x18);
            gte_lwc2o(work, 5, 0x1C);
            *(s32 *)&p->x0 = a;
            a = j << 6;
            gte_rtpt_b();
            a += 0x4DD6;
            if (y > 0)
                a += 0x80;
            {
                s32 u = i & 3;
                s32 uv0, uv1, right, uv2, clut, uv3, nearUV0, nearRight;

                b = u << 5;
                uv0 = b | 0x2000;
                right = b + 0x1F;
#ifdef REGION_INTERNATIONAL
                uv1 = right | (tpage | 0x2000);
#endif
                uv2 = b | 0x2F00;
                b = u << 6;
                clut = a << 16;
                c = (s32)&p->u0;
                d = (s32)&p->u1;
                *(u_long *)c = clut | uv0;
#ifdef REGION_INTERNATIONAL
                *(u_long *)d = uv1;
#else
                uv1 = right | 0x2000;
                *(u_long *)d = tpage | uv1;
#endif
                uv3 = right | 0x2F00;
                nearUV0 = clut | b;
                *(u16 *)&p->u2 = uv2;
                *(u16 *)&p->u3 = uv3;
                *(u_long *)&work->nearUV.u0 = nearUV0;
                nearRight = b + 0x3F;
                *(u_long *)&work->nearUV.u1 = tpage | nearRight;
                *(u16 *)&work->nearUV.u2 = b | 0x1F00;
                *(u16 *)&work->nearUV.u3 = nearRight | 0x1F00;
            }
            gte_cfc2_n(flag, 31);
            if (flag < 0)
                goto next_n;
            gte_avsz4_b();
#ifndef REGION_INTERNATIONAL
            b = 0x09000000;
            if (code == 0x59) {
                b = 0x0A000000;
                ((u_long *)p)[10] = 0xE1000220;
            }
#endif
            gte_mfc2_n(a, 7);
            if (a >= 0x22D) {
                *(u_long *)&p->r0 = work->color;
                if (a >= 0xFFF)
                    a = 0xFFE;
            } else {
                if (a < 0x12C)
                    goto next_n;
                gte_lddp((0x22C - a) << 4);
                gte_dpcs();
                gte_swc2o(p, 22, 4);
            }
            {
                s32 o = a << 2;

#ifdef REGION_INTERNATIONAL
                *(u_long *)p = *(u_long *)(o + (s32)sp->orderingTable) | 0x09000000;
#else
                *(u_long *)p = *(u_long *)(o + (s32)sp->orderingTable) | b;
#endif
                *(u_long *)(o + (s32)sp->orderingTable) = (u_long)p << 8 >> 8;
            }
            if (a < 0x600) {
                a = *(u_long *)&work->nearUV.u0;
                b = *(u_long *)&work->nearUV.u1;
                *(u_long *)&p->u0 = a;
                *(u_long *)&p->u1 = b;
                a = *(s32 *)&work->nearUV.u2;
                b = *(s32 *)&work->nearUV.u3;
                *(u32 *)&p->u2 = a;
                *(u32 *)&p->u3 = b;
            }
            gte_swc2o(p, 12, 0x10);
            gte_swc2o(p, 13, 0x18);
            gte_swc2o(p, 14, 0x20);
            p++;
            if (code == 0x59)
                p = (POLY_FT4 *)((u_long *)p + 1);
        next_n:
            i--;
            src++;
            y += wk->step[0];
        } while (i > 0);
    }
    sp->packetCursor = p;
}

/* A segment for setSegmentQuadVertices: its direction, the two ends and the half width at each. */
typedef struct {
    SVECTOR segmentDirection;
    u16 startX;
    u16 startY;
    u16 endX;
    u16 endY;
    s32 startHalfWidth;
    s32 endHalfWidth;
} ScreenSegment;

void setSegmentQuadVertices(POLY_FT4 *p, s32 *segment)
{
    ScreenSegment *s = (ScreenSegment *)segment;
    int n;
    int a1, b1, x1;
    int a2, b2, x2;
    int a3, b3, x3;
    int a4, b4, x4, y4;

    s->segmentDirection.vx = s->endX - s->startX;
    s->segmentDirection.vy = s->endY - s->startY;
    s->segmentDirection.vz = 0;
    if (*(s32 *)&s->segmentDirection != 0)
        VectorNormalSS(&s->segmentDirection, &s->segmentDirection);
    else
        s->segmentDirection.vx = 0x1000;
    n = s->startHalfWidth;
    if (n != 0) {
        gte_mtc2(n, 8);
        gte_mtc2(s->startX, 25);
        gte_mtc2(s->startY, 26);
        a1 = s->segmentDirection.vx;
        b1 = s->segmentDirection.vy;
        x1 = -a1 - b1;
        gte_mtc2(x1, 9);
        a1 -= b1;
        gte_mtc2(a1, 10);
        gte_gpl12();
        gte_mfc2_n(n, 25);
        p->x0 = n;
        gte_mfc2_n(n, 26);
        p->y0 = n;
        gte_mtc2(s->startX, 25);
        gte_mtc2(s->startY, 26);
        a2 = -s->segmentDirection.vx;
        b2 = s->segmentDirection.vy;
        x2 = a2 + b2;
        gte_mtc2(x2, 9);
        a2 -= b2;
        gte_mtc2(a2, 10);
        gte_gpl12();
        gte_mfc2_n(n, 25);
        p->x1 = n;
        gte_mfc2(n, 26);
        p->y1 = n;
    } else {
        *(s32 *)&p->x0 = *(s32 *)&p->x1 = *(s32 *)&s->startX;
    }
    n = s->endHalfWidth;
    if (n != 0) {
        gte_mtc2(n, 8);
        gte_mtc2(s->endX, 25);
        gte_mtc2(s->endY, 26);
        a3 = s->segmentDirection.vx;
        b3 = s->segmentDirection.vy;
        x3 = a3 - b3;
        gte_mtc2(x3, 9);
        a3 += b3;
        gte_mtc2(a3, 10);
        gte_gpl12();
        gte_mfc2_n(n, 25);
        p->x2 = n;
        gte_mfc2_n(n, 26);
        p->y2 = n;
        gte_mtc2(s->endX, 25);
        gte_mtc2(s->endY, 26);
        a4 = s->segmentDirection.vx;
        b4 = s->segmentDirection.vy;
        x4 = a4 + b4;
        gte_mtc2(x4, 9);
        y4 = b4 - a4;
        gte_mtc2(y4, 10);
        gte_gpl12();
        gte_mfc2_n(n, 25);
        p->x3 = n;
        gte_mfc2(n, 26);
        p->y3 = n;
    } else {
        *(s32 *)&p->x2 = *(s32 *)&p->x3 = *(s32 *)&s->endX;
    }
}

/* The scratchpad header as drawCameraMotionStreaks reads it. */
typedef struct {
    u_long *orderingTable;
    u_long *packetCursor;
    s32 cameraX;
    s32 cameraY;
    s32 cameraZ;
    char pad14[6];
    u16 projectionScale;
} CameraStreakContext;

/* drawCameraMotionStreaks's work area: the target, a scattered point, the two ends
   made from them and the segment setSegmentQuadVertices draws. */
typedef struct {
    SVECTOR scaledCameraDelta;
    SVECTOR midpoint;
    SVECTOR segmentStart;
    SVECTOR segmentEnd;
    ScreenSegment screenSegment;
} CameraStreakWork;

void drawCameraMotionStreaks(void)
{
    CameraStreakWork *work;
    CameraStreakContext *sp;
    u_long *p;
    u_long *first;
    u_long *last;
    u_long *ot;
    u16 *src;
    s32 x;
    s32 y;
    s32 z;
    s32 d; /* FAKE(var): the distance sum, the depth cue and the texture column share one variable (a1) */
    s32 col;
    s32 w;
    s32 t;
    s32 i; /* FAKE(var): the fade factor and the loop counter share one variable (s2) */
    s32 v;
    s32 flag;

    work = (CameraStreakWork *)0x1F80001C;
    sp = (CameraStreakContext *)0x1F800000;
    x = stageScene->activeCamera->delta.pos.vx;
    y = stageScene->activeCamera->delta.pos.vy;
    z = stageScene->activeCamera->delta.pos.vz;
    x >>= 7;
    y >>= 7;
    z >>= 7;
    d = abs(x) + abs(y) + abs(z);
    work->scaledCameraDelta.vx = x;
    work->scaledCameraDelta.vy = y;
    work->scaledCameraDelta.vz = z;
    if (d < 0x200 || d > 0x3000)
        return;
    col = 0x2E0F0F0F;
    gte_ldfc0();
    gte_ldrgbdir(col);
    i = (0x800 - d) << 2;
    if (i > 0) {
        gte_lddp(i);
        gte_dpcs();
        gte_mfc2_n(col, 22);
        gte_ldrgbdir(col);
    }
    gte_SetRotMatrix(&stageScene->cameraMatrix);
    gte_mtc2z(0);
    gte_mtc2(0x1000, 1);
    p = sp->packetCursor;
    src = (u16 *)stageEffects;
    gte_rtv0_b();
    x = -(sp->cameraX >> 9);
    y = -(sp->cameraY >> 9);
    z = -(sp->cameraZ >> 9);
    w = (s16)sp->projectionScale * 140;
    gte_mfc2_n(t, 25);
    x -= t;
    gte_mfc2_n(t, 26);
    y -= t;
    gte_mfc2_n(t, 27);
    z -= t;
    gte_SetRotMatrix(&stageScene->viewMatrix);
    gte_ctc2(0x1000, 7);
    d = (d - 0x800) >> 8;
    if (d < 0)
        d = 0;
    else if (d > 10)
        d = 10;
    d = 0xA0 - d;
    gte_ctc2(d, 26);
    for (i = 0; i < 16; i++, src += 4) {
        work->midpoint.vx = ((src[0] + x) & 0x3FFF) - 0x2000;
        work->midpoint.vy = ((src[1] + y) & 0x3FFF) - 0x2000;
        work->midpoint.vz = ((src[2] + z) & 0x3FFF) - 0x2000;
        gte_ldv0(&work->midpoint);
        work->segmentStart.vx = work->midpoint.vx - work->scaledCameraDelta.vx;
        work->segmentStart.vy = work->midpoint.vy - work->scaledCameraDelta.vy;
        work->segmentStart.vz = work->midpoint.vz - work->scaledCameraDelta.vz;
        work->segmentEnd.vx = work->midpoint.vx + work->scaledCameraDelta.vx;
        work->segmentEnd.vy = work->midpoint.vy + work->scaledCameraDelta.vy;
        work->segmentEnd.vz = work->midpoint.vz + work->scaledCameraDelta.vz;
        gte_ldv1(&work->segmentStart);
        gte_ldv2(&work->segmentEnd);
        p[0] = ((u_long)(p + 10) << 8 >> 8) | 0x09000000;
        gte_rtpt_b();
        d = (i << 1) & 0xE0;
        p[3] = d | 0x40D6C000;
        v = d + 0x3F;
        p[5] = v | 0x37C000;
        *(s16 *)&p[7] = d | 0xFF00;
        *(s16 *)&p[9] = v | 0xFF00;
        gte_cfc2_n(flag, 31);
        if (flag < 0)
            continue;
        gte_swc2o(work, 13, 0x28);
        if (abs((s16)work->screenSegment.startX) >= 0xF1)
            continue;
        if (abs((s16)work->screenSegment.startY) >= RENDER_CENTER_Y + 81)
            continue;
        p[1] = col;
        gte_swc2o(work, 14, 0x2C);
        gte_mfc2_n(t, 18);
        if (t != 0)
            work->screenSegment.startHalfWidth = w / t;
        else
            work->screenSegment.startHalfWidth = 0;
        gte_mfc2_n(t, 19);
        if (t != 0)
            work->screenSegment.endHalfWidth = w / t;
        else
            work->screenSegment.endHalfWidth = 0;
        setSegmentQuadVertices((POLY_FT4 *)p, (s32 *)&work->screenSegment);
        p += 10;
    }
    first = sp->packetCursor;
    last = p - 10;
    if (first != p) {
        ot = sp->orderingTable + 0x1C;
        addPrims_lu(ot, first, last);
        sp->packetCursor = p;
    }
    gte_ctc2(sp->projectionScale, 26);
    gte_ctc2z(7);
}

/* The scratchpad as drawTintedStageStreaks and drawFallingStageStreaks use it. */
typedef struct {
    u_long *orderingTable;
    u_long *packetCursor;
    s32 cameraX;
    s32 cameraY;
    s32 cameraZ;
    u16 cameraAngleX;
    u16 cameraAngleY;
    u16 cameraAngleZ;
} StageStreakContext;

/* Their work area on the scratchpad: the saved rotation, three points and a second matrix. */
typedef struct {
    MATRIX f0;
    SVECTOR point0;
    SVECTOR point1;
    SVECTOR point2;
    char pad38[8];
    MATRIX previousViewRotation;
    char pad60[0x14];
    s32 streakPacketCount;
} StageStreakWork;

/* One point of the field: the base position plus three bytes of a random word, wrapped to +-0x1000. */
#define SCATTER(v) \
    { \
        int a_; \
        int b_; \
        a_ = x + r; \
        r >>= 8; \
        b_ = y + r; \
        r >>= 8; \
        (v).vx = (a_ & 0x1FFF) - 0x1000; \
        (v).vy = (b_ & 0x1FFF) - 0x1000; \
        (v).vz = ((z + r) & 0x1FFF) - 0x1000; \
    }

void drawTintedStageStreaks(void)
{
    StageStreakWork *work;
    StageStreakContext *sp;
    MATRIX *m;
    u_long *q;
    u_long *next;
    u_long *first;
    u_long *last;
    u_long *ot;
    u_long *p;
    s32 *src;
    int x;
    int y;
    int z;
    int n; /* FAKE(var): the fade factor, the shaded colour and both loop counters share one variable (t1) */
    int t;
    int r; /* FAKE(var): the camera height, the first fade, the random word and the depth share one variable (a0) */
    int d;
    int j;

    work = (StageStreakWork *)0x1F80001C;
    sp = (StageStreakContext *)0x1F800000;
    gte_ReadRotMatrix(work);
    gte_SetRotMatrix(&stageScene->cameraMatrix);
    gte_mtc2z(0);
    gte_mtc2(0x2000, 1);
    x = -sp->cameraX >> 10;
    gte_rtv0_b();
    r = sp->cameraY;
    y = -r >> 10;
    z = -sp->cameraZ >> 10;
    r += missionParameters->altitudeOffset;
    n = r >> 14;
    if (n < 0) {
        n = 0;
    } else if (n > 0x1000) {
        n = 0x1000;
    }
    gte_mfc2_n(t, 25);
    x -= t;
    gte_mfc2_n(t, 26);
    y -= t;
    gte_mfc2_n(t, 27);
    z -= t;
    gte_SetRotMatrix(work);
    gte_ctc2(0x2000, 7);
    if (n > 0) {
        gte_ctc2(0x30, 21);
        gte_ctc2z(22);
        gte_ctc2z(23);
        gte_ldrgbdir(0x6203135F);
        r = 0x1080 - n * 2;
        if (r < 0) {
            r = 0;
        }
        gte_lddp(r);
        p = sp->packetCursor;
        sp->packetCursor = p + 4;
        gte_dpcs_b();
        p[0] = sp->orderingTable[1] | 0x03000000;
        sp->orderingTable[1] = (u_long)p << 8 >> 8;
        p[2] = RENDER_ORIGIN_XY;
        p[3] = RENDER_SIZE_WH;
        gte_swc2o(p, 22, 4);
    }
    gte_ldrgbdir(0x52534333);
    gte_ctc2(0xC30, 21);
    gte_ctc2(0xB30, 22);
    gte_ctc2(0x1F0, 23);
    gte_lddp(n);
    q = sp->packetCursor;
    src = (s32 *)stageEffects;
    gte_dpcs_b();
    work->point0.vx = (x & 0x1FFF) - 0x1000;
    work->point0.vy = (y & 0x1FFF) - 0x1000;
    work->point0.vz = (z & 0x1FFF) - 0x1000;
    gte_mfc2(n, 22);
    gte_ldfc123(0x30);
    gte_ldrgbdir(n);
    for (n = 0; n < 0x40; n++, q += 13) {
        for (j = 0; j < 0xC; j += 4) {
            gte_lwc2o(work, 0, 0x20);
            gte_lwc2o(work, 1, 0x24);
            r = *src++;
            gte_rtps_b();
            SCATTER(work->point0);
            gte_mfc2(r, 19);
            gte_mfc2(q[j + 2], 14);
            d = r - 0x2000;
            if (d < 0) {
                d = 0x2000 - r;
            }
            r = d;
            if (r > 0x1000) {
                r = 0x1000;
            }
            gte_lddp(r);
            gte_dpcs();
            q[j + 3] = 0x30303;
            gte_mfc2_n(q[j + 1], 22);
        }
    }
    work->point0.vx = sp->cameraAngleX - (u16)stageScene->activeCamera->delta.rot.vx;
    work->point0.vy = sp->cameraAngleY - (u16)stageScene->activeCamera->delta.rot.vy;
    work->point0.vz = sp->cameraAngleZ - (u16)stageScene->activeCamera->delta.rot.vz;
    m = &work->previousViewRotation;
    buildTransposedYxzRotationQ12(&work->point0, m);
    gte_SetRotMatrix(m);
    work->point0.vx = stageScene->activeCamera->delta.pos.vx >> 9;
    work->point0.vy = stageScene->activeCamera->delta.pos.vy >> 9;
    work->point0.vz = stageScene->activeCamera->delta.pos.vz >> 9;
    gte_lwc2o(work, 0, 0x20);
    gte_lwc2o(work, 1, 0x24);
    gte_rtv0();
    gte_mfc2_n(t, 25);
    gte_ctc2(t, 5);
    gte_mfc2_n(t, 26);
    gte_ctc2(t, 6);
    gte_mfc2_n(t, 27);
    gte_ctc2(t + 0x2000, 7);
    n = 0;
    q = sp->packetCursor;
    work->point0.vx = (x & 0x1FFF) - 0x1000;
    work->point0.vy = (y & 0x1FFF) - 0x1000;
    work->point0.vz = (z & 0x1FFF) - 0x1000;
    src = (s32 *)stageEffects;
    r = *src++;
    SCATTER(work->point1);
    r = *src++;
    SCATTER(work->point2);
    for (; n < 0x40; n++) {
        gte_lwc2o(work, 0, 0x20);
        gte_lwc2o(work, 1, 0x24);
        gte_lwc2o(work, 2, 0x28);
        gte_lwc2o(work, 3, 0x2C);
        gte_lwc2o(work, 4, 0x30);
        gte_lwc2o(work, 5, 0x34);
        r = *src++;
        gte_rtpt_b();
        SCATTER(work->point0);
        r = *src++;
        SCATTER(work->point1);
        r = *src++;
        SCATTER(work->point2);
        next = q + 13;
        *q = ((u_long)next << 8 >> 8) | 0x0C000000;
        gte_swc2o(q, 12, 0x10);
        gte_swc2o(q, 13, 0x20);
        gte_swc2o(q, 14, 0x30);
        q = next;
    }
    first = sp->packetCursor;
    if (first != q) {
        last = q - 13;
        ot = sp->orderingTable + 0xFFE;
        addPrims_lu(ot, first, last);
        sp->packetCursor = q;
    }
    gte_SetRotMatrix(work);
    gte_ctc2z(5);
    gte_ctc2z(6);
    gte_ctc2z(7);
}

/* How drawFallingStageStreaks reads stageScene->effectSettings. */
typedef struct {
    char pad0[0xC];
    s32 packedHeightFade;
    char pad10[0xC];
    s32 packedCountAndFade;
} FallingStreakParams;

void drawFallingStageStreaks(void)
{
    StageStreakWork *work;
    StageStreakContext *sp;
    FallingStreakParams *s;
    MATRIX *m;
    u_long *q;
    u_long *next;
    u_long *last;
    u_long *first;
    u_long *ot;
    s32 *src;
    int x; /* FAKE(var): x, y and z first hold the fade inputs (effectSettings's fC, f1C and the height sum); apart, the saved registers s2-s4 rotate */
    int y;
    int z;
    int n;
    int t;
    int r; /* FAKE(var): the camera height, the random word and the depth share one variable (a0) */
    int d;
    int j;
    int k;
    int u;

    work = (StageStreakWork *)0x1F80001C;
    sp = (StageStreakContext *)0x1F800000;
    s = (FallingStreakParams *)stageScene->effectSettings;
    x = s->packedHeightFade;
    n = ((u8 *)&s->packedCountAndFade)[1];
    y = s->packedCountAndFade;
    if (n == 0)
        return;
    gte_ldfc123(0x30);
    gte_ldrgbdir(0x5225211D);
    y >>= 16;
    gte_lddp(y);
    if (y >= 0x1000)
        return;
    gte_dpcs_b();
    r = sp->cameraY;
    z = r + missionParameters->altitudeOffset;
    if (n > 0x55)
        n = 0x55;
    if (z < 0) {
        x = (s16)x - ((x >> 17) & 0x7F) * ((u32)x >> 24);
        k = (r >> 12) + 0x800;
        x -= k;
    } else {
        x = z >> 8;
    }
    gte_mfc2(y, 22);
    if (x >= 0x1000)
        return;
    gte_lddp(x);
    gte_ldrgbdir(y);
    if (x > 0) {
        gte_dpcs_b();
        n -= n * x / 4096;
        gte_mfc2(x, 22);
        if (n <= 0)
            return;
        gte_ldrgbdir(x);
    }
    gte_ReadRotMatrix(work);
    gte_SetRotMatrix(&stageScene->cameraMatrix);
    gte_mtc2z(0);
    gte_mtc2(0x2000, 1);
    work->streakPacketCount = n;
    gte_rtv0_1();
    x = -sp->cameraX >> 8;
    y = -sp->cameraY >> 8;
    z = -sp->cameraZ >> 8;
    y += gameDisplayState->frameCounter << 7;
    gte_mfc2_n(t, 25);
    x -= t;
    gte_mfc2_n(t, 26);
    y -= t;
    gte_mfc2_n(t, 27);
    z -= t;
    gte_SetRotMatrix(work);
    gte_ctc2(0x2000, 7);
    q = sp->packetCursor;
    work->point0.vx = (x & 0x1FFF) - 0x1000;
    work->point0.vy = (y & 0x1FFF) - 0x1000;
    work->point0.vz = (z & 0x1FFF) - 0x1000;
    src = (s32 *)stageEffects;
    for (; n > 0; n--, q += 13) {
        for (j = 0; j < 0xC; j += 4) {
            gte_lwc2o(work, 0, 0x20);
            gte_lwc2o(work, 1, 0x24);
            r = *src++;
            gte_rtps_b();
            SCATTER(work->point0);
            gte_mfc2(r, 19);
            gte_mfc2(q[j + 2], 14);
            d = r - 0x2000;
            if (d < 0) {
                d = 0x2000 - r;
            }
            r = d;
            if (r > 0x1000) {
                r = 0x1000;
            }
            gte_lddp(r);
            gte_dpcs();
            q[j + 3] = 0x30303;
            gte_mfc2_n(q[j + 1], 22);
        }
    }
    work->point0.vx = sp->cameraAngleX - (u16)stageScene->activeCamera->delta.rot.vx;
    work->point0.vy = sp->cameraAngleY - (u16)stageScene->activeCamera->delta.rot.vy;
    work->point0.vz = sp->cameraAngleZ - (u16)stageScene->activeCamera->delta.rot.vz;
    m = &work->previousViewRotation;
    buildTransposedYxzRotationQ12(&work->point0, m);
    gte_SetRotMatrix(m);
    work->point0.vx = stageScene->activeCamera->delta.pos.vx >> 8;
    work->point0.vy = stageScene->activeCamera->delta.pos.vy >> 8;
    u = stageScene->activeCamera->delta.pos.vz; /* read here: a load between the two vy stores keeps the first one */
    work->point0.vy -= 0x80;
    work->point0.vz = u >> 8;
    gte_lwc2o(work, 0, 0x20);
    gte_lwc2o(work, 1, 0x24);
    gte_rtv0();
    gte_mfc2_n(t, 25);
    gte_ctc2(t, 5);
    gte_mfc2_n(t, 26);
    gte_ctc2(t, 6);
    gte_mfc2_n(t, 27);
    gte_ctc2(t + 0x2000, 7);
    q = sp->packetCursor;
    work->point0.vx = (x & 0x1FFF) - 0x1000;
    work->point0.vy = (y & 0x1FFF) - 0x1000;
    work->point0.vz = (z & 0x1FFF) - 0x1000;
    src = (s32 *)stageEffects;
    n = work->streakPacketCount;
    r = *src++;
    SCATTER(work->point1);
    r = *src++;
    SCATTER(work->point2);
    for (; n > 0; n--) {
        gte_lwc2o(work, 0, 0x20);
        gte_lwc2o(work, 1, 0x24);
        gte_lwc2o(work, 2, 0x28);
        gte_lwc2o(work, 3, 0x2C);
        gte_lwc2o(work, 4, 0x30);
        gte_lwc2o(work, 5, 0x34);
        r = *src++;
        gte_rtpt_b();
        SCATTER(work->point0);
        r = *src++;
        SCATTER(work->point1);
        r = *src++;
        SCATTER(work->point2);
        next = q + 13;
        *q = ((u_long)next << 8 >> 8) | 0x0C000000;
        gte_swc2o(q, 12, 0x10);
        gte_swc2o(q, 13, 0x20);
        gte_swc2o(q, 14, 0x30);
        q = next;
    }
    last = q - 13;
    ot = sp->orderingTable;
    first = sp->packetCursor;
    ot += 0x1C;
    addPrims_lu(ot, first, last);
    sp->packetCursor = q;
    gte_SetRotMatrix(work);
    gte_ctc2z(5);
    gte_ctc2z(6);
    gte_ctc2z(7);
}

/* drawFallingStageQuads's work area on the scratchpad. */
typedef struct {
    MATRIX f0;
    SVECTOR quadCenter;
    char pad28[0x48];
    DVECTOR screenCenter;
} FallingQuadWork;

/* How drawFallingStageQuads reads stageScene->effectSettings. */
typedef struct {
    char pad0[8];
    s16 fadeReferenceHeight;
    char padA[0x12];
    s32 packedCountAndFade;
} FallingQuadParams;

void drawFallingStageQuads(void)
{
    FallingQuadWork *work;
    StageQuadContext *sp;
    FallingQuadParams *s;
    POLY_FT4 *p;
    POLY_FT4 *next;
    POLY_FT4 *first;
    POLY_FT4 *last;
    s32 *src;
    u_long *ot;
    int n;
    int x;
    int y;
    int z;
    int t;
    int r;
    int sz;
    int h;

    work = (FallingQuadWork *)0x1F80001C;
    sp = (StageQuadContext *)0x1F800000;
    s = (FallingQuadParams *)stageScene->effectSettings;
    n = ((u8 *)&s->packedCountAndFade)[1];
    x = s->packedCountAndFade;
    if (n == 0)
        return;
    gte_ldfc0();
    gte_ldrgbdir(0x2E838383);
    x >>= 16;
    gte_lddp(x);
    if (x >= 0x1000)
        return;
    gte_dpcs_b();
    y = s->fadeReferenceHeight;
    y -= sp->cameraY >> 12;
    gte_mfc2(x, 22);
    if (y >= 0x1000)
        return;
    gte_ldrgbdir(x);
    gte_lddp(y);
    if (y > 0) {
        gte_dpcs_b();
        n -= (s32)((u32)n * y) / 4096;
        gte_mfc2(y, 22);
        if (n <= 0)
            return;
        gte_ldrgbdir(y);
    }
    gte_ldrfc(0x100);
    gte_ldgfc(0x100);
    gte_ldbfc(0x100);
    gte_ReadRotMatrix(work);
    gte_SetRotMatrix(&stageScene->cameraMatrix);
    gte_mtc2z(0);
    gte_mtc2(0x3800, 1);
    gte_rtv0();
    x = -sp->cameraX >> 8;
    y = -sp->cameraY >> 8;
    z = -sp->cameraZ >> 8;
    y += gameDisplayState->frameCounter << 7;
    gte_mfc2_n(t, 25);
    x -= t;
    gte_mfc2_n(t, 26);
    y -= t;
    gte_mfc2_n(t, 27);
    z -= t;
    gte_SetRotMatrix(work);
    gte_ctc2(0x3800, 7);
    p = sp->packetCursor;
    work->quadCenter.vx = (x & 0x3FFF) - 0x2000;
    work->quadCenter.vy = (y & 0x3FFF) - 0x2000;
    work->quadCenter.vz = (z & 0x3FFF) - 0x2000;
    src = (s32 *)stageEffects;
    for (; n > 0; n--) {
        gte_lwc2o(work, 0, 0x20);
        gte_lwc2o(work, 1, 0x24);
        r = *src++;
        gte_rtps_b();
        work->quadCenter.vx = ((x + r) & 0x3FFF) - 0x2000;
        r >>= 9;
        work->quadCenter.vy = ((y + r) & 0x3FFF) - 0x2000;
        r >>= 9;
        work->quadCenter.vz = ((z + r) & 0x3FFF) - 0x2000;
        *(u16 *)&p->u2 = 0x1FF0;
        *(u_long *)&p->u0 = 0x461610F0;
        *(u_long *)&p->u1 = 0x3810FF;
        *(u16 *)&p->u3 = 0x1FFF;
        gte_mfc2(sz, 19);
        gte_swc2o(work, 14, 0x70);
        if (sz - 0x1C00 >= 0)
            r = (sz - 0x1C00) >> 2;
        else
            r = (0x1C00 - sz) >> 2;
        if (r > 0x1000)
            r = 0x1000;
        gte_lddp(r);
        sz = (0x5C86 - sz) >> 12;
        gte_dpcs_b();
        if (sz < 2)
            sz = 2;
        if (abs(work->screenCenter.vx) - sz < 0xA1 && abs(work->screenCenter.vy) - sz < RENDER_CENTER_Y + 1) {
            next = p + 1;
            *(u_long *)p = ((u_long)next << 8 >> 8) | 0x09000000;
            h = sz >> 1;
            r = work->screenCenter.vx - h;
            t = r + sz;
            p->x2 = r;
            p->x0 = r;
            p->x3 = t;
            p->x1 = t;
            r = work->screenCenter.vy - h;
            t = r + sz;
            p->y1 = r;
            p->y0 = r;
            p->y3 = t;
            p->y2 = t;
            gte_swc2o(p, 22, 4);
            p = next;
        }
    }
    first = sp->packetCursor;
    if (first != p) {
        last = p - 1;
        ot = sp->orderingTable + 0x1C;
        addPrims_lu(ot, first, last);
        sp->packetCursor = p;
    }
    gte_SetRotMatrix(work);
    gte_ctc2z(7);
}

/* drawHorizontalStageQuads's work area on the scratchpad. */
typedef struct {
    MATRIX rotation;
    SVECTOR corner[3];
    char pad38[0x38];
    DVECTOR screen;
} StageQuadWork;

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(StageQuadWork, corner) == 0x20, "stage quad vertices");
_Static_assert(__builtin_offsetof(StageQuadWork, screen) == 0x70, "stage quad projection");
#endif

void drawHorizontalStageQuads(void)
{
    StageQuadWork *work;
    StageQuadContext *sp;
    POLY_FT4 *p;
    s32 *src;
    int n;
    int x;
    int y;
    int z;
    int t;
    int seed;
    int dp;
    s16 farX, farZ;
    int nextX, nextZ;
    int width;
    s16 height;

    int yOrDepth;
    int tx;
    int tz;
    int lastDepth;

    work = (StageQuadWork *)0x1F80001C;
    sp = (StageQuadContext *)0x1F800000;
    gte_ldrgbdir(0x2E838383);
    gte_ldrfc(0x30);
    gte_ldgfc(0x30);
    gte_ldbfc(0x30);
    gte_ReadRotMatrix(work);
    gte_SetRotMatrix(&stageScene->cameraMatrix);
    gte_mtc2z(0);
    gte_mtc2(0x2400, 1);
    src = (s32 *)stageEffects;
    p = sp->packetCursor;
    gte_rtv0_b();
    x = (s32)(0u - sp->cameraX) >> 12;
    z = (s32)(0u - sp->cameraZ) >> 12;
    y = (s32)(0u - sp->cameraY) >> 12;
    n = stageScene->effectSettings->horizontalQuadAndSkyPointCount;
    if (n <= 0)
        n = 1;
    gte_mfc2_n(tx, 25);
    x -= tx;
    gte_mfc2(yOrDepth, 26);
    gte_mfc2_n(tz, 27);
    z -= tz;
    gte_SetRotMatrix(work);
    gte_ctc2(0x2400, 7);
    t = (x & 0x3FFF) - 0x2000;
    work->corner[0].vx = t;
    t = y - yOrDepth;
    work->corner[0].vy = work->corner[1].vy = work->corner[2].vy = t;
    t = (z & 0x3FFF) - 0x2000;
    work->corner[0].vz = t;
    for (; n > 0; n--) {
        gte_lwc2o(work, 0, 0x20);
        gte_lwc2o(work, 1, 0x24);
        seed = *src++;
        gte_rtps_b();
        /* Complete the current quad while preparing the next origin. */
        width = seed & 0xFF;
        nextX = ((u32)x + seed) & 0x3FFF;
        nextX -= 0x2000;
        height = seed >> 16;
        height &= 0xFF;
        height += 0x320;
        work->corner[1].vx = work->corner[0].vx;
        work->corner[1].vz = work->corner[0].vz;
        farX = work->corner[0].vx;
        work->corner[0].vx = nextX;
        seed >>= 9;
        width += 0x320;
        farX += width;
        work->corner[2].vx = farX;
        farZ = work->corner[0].vz;
        farZ += height;
        work->corner[2].vz = farZ;
        nextZ = ((z + seed) & 0x3FFF) - 0x2000;
        work->corner[0].vz = nextZ;
        gte_mfc2(yOrDepth, 19);
        gte_swc2o(work, 14, 0x70);
        if (yOrDepth <= 0)
            continue;
        if (abs(work->screen.vy) >= RENDER_CENTER_Y + 41)
            continue;
        if (abs(work->screen.vx) >= 0xFB)
            continue;
        if (yOrDepth < 0x890)
            dp = (0x890 - yOrDepth) << 1;
        else
            dp = (yOrDepth - 0x113F) >> 2;
        if (dp >= 0x1001)
            continue;
        gte_lwc2o(work, 1, 0x34);
        gte_lwc2o(work, 2, 0x30);
        gte_lwc2o(work, 3, 0x2C);
        gte_lwc2o(work, 4, 0x30);
        gte_lwc2o(work, 5, 0x34);
        *(s32 *)&p->x0 = *(s32 *)&work->screen;
        gte_rtpt_b();
        if (dp <= 0)
            *(u_long *)&p->r0 = 0x2E838383;
        if (seed & 1) {
            p->u2 = 0;
            p->u0 = 0;
            p->u3 = 0x3F;
            p->u1 = 0x3F;
        } else {
            p->u2 = 0x3F;
            p->u0 = 0x3F;
            p->u3 = 0;
            p->u1 = 0;
        }
        if (seed & 2) {
            p->v1 = 0x80;
            p->v0 = 0x80;
            p->v3 = 0xBF;
            p->v2 = 0xBF;
        } else {
            p->v1 = 0xBF;
            p->v0 = 0xBF;
            p->v3 = 0x80;
            p->v2 = 0x80;
        }
        yOrDepth >>= 2;
        p->clut = 0x4ED6;
        p->tpage = 0x39;
        if (yOrDepth >= 0xFFF)
            yOrDepth = 0xFFE;
        gte_mfc2_n(lastDepth, 19);
        if (lastDepth > 0) {
            *(u_long *)p = sp->orderingTable[yOrDepth] | 0x09000000;
            sp->orderingTable[yOrDepth] = (u_long)p << 8 >> 8;
            gte_swc2o(p, 12, 0x18);
            gte_swc2o(p, 13, 0x10);
            gte_swc2o(p, 14, 0x20);
            if (dp > 0) {
                gte_lddp(dp);
                gte_dpcs();
                gte_swc2o(p, 22, 4);
            }
            p++;
        }
    }
    sp->packetCursor = p;
    gte_SetRotMatrix(work);
    gte_ctc2z(7);
}
