#include "ace3/flight_replay.h"

MessageChannels *messageChannels;

int appendWideChannelMessage(int ch, WideTrailSample *m)
{
    u32 mask = messageChannels->wideChannelMask;
    WideMessageChannel *c;
    WideTrailSample *e;
    s32 h;
    if (ch == -1) {
        if (mask == ~0U) return -1;
        ch = 0;
        while (mask & (1U << ch)) ch++;
        mask |= 1U << ch;
        c = &messageChannels->wideChannels[ch];
        c->oldestSample = 0;
        c->nextSample = 0;
        messageChannels->wideChannelMask = mask;
    } else {
        if (~mask & (1U << ch)) return -1;
        c = &messageChannels->wideChannels[ch];
    }
    if (c->nextSample - c->oldestSample >= 0x20) return ch;
    c->sampleAges[c->nextSample & 0x1F] = 0;
    c->sampleCountdowns[c->nextSample & 0x1F] = 0x5A;
    h = c->nextSample;
    c->nextSample = h + 1;
    e = &c->samples[h & 0x1F];
    e->centerX = m->centerX;
    e->centerY = m->centerY;
    e->centerZ = m->centerZ;
    e->edge1X = m->edge1X;
    e->edge1Y = m->edge1Y;
    e->edge1Z = m->edge1Z;
    e->edge2X = m->edge2X;
    e->edge2Y = m->edge2Y;
    e->edge2Z = m->edge2Z;
    e->edge3X = m->edge3X;
    e->edge3Y = m->edge3Y;
    e->edge3Z = m->edge3Z;
    return ch;
}

int updateLastWideChannelMessage(int ch, WideTrailSample *m)
{
    u32 mask = messageChannels->wideChannelMask;
    WideMessageChannel *c;
    WideTrailSample *p;
    if (ch < 0 || (~mask & (1U << ch)))
        return -1;
    c = &messageChannels->wideChannels[ch];
    p = &c->samples[(c->nextSample - 1) & 31];
    p->centerX = m->centerX;
    p->centerY = m->centerY;
    p->centerZ = m->centerZ;
    p->edge1X = m->edge1X;
    p->edge1Y = m->edge1Y;
    p->edge1Z = m->edge1Z;
    p->edge2X = m->edge2X;
    p->edge2Y = m->edge2Y;
    p->edge2Z = m->edge2Z;
    p->edge3X = m->edge3X;
    p->edge3Y = m->edge3Y;
    p->edge3Z = m->edge3Z;
    return ch;
}

void tickWideChannels(void)
{
    int i = 0;
    u32 flags = messageChannels->wideChannelMask;
    int j;
    WideMessageChannel *c = messageChannels->wideChannels;

    for (; i < 32; i++, c++) {
        if (flags & (1U << i)) {
            for (j = c->oldestSample; j < c->nextSample; j++) {
                c->sampleAges[j & 31]++;
                c->sampleCountdowns[j & 31]--;
            }
            if (c->sampleCountdowns[c->oldestSample & 31] < 0)
                c->oldestSample++;
            if (c->oldestSample >= c->nextSample)
                flags &= ~(1U << i);
        }
    }
    messageChannels->wideChannelMask = flags;
}

/* One kept point of a ribbon on the scratchpad: its message, colour, four
   screen points, depth and the shift its coordinates took. */
typedef struct {
    WideTrailSample *message;
    s32 color;
    s32 center;
    s32 edge1;
    s32 edge2;
    s32 edge3;
    s16 depth;
    s16 shift;
} WideTrailRow;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(WideTrailRow) == 28, "wide trail row");
#endif

#define WIDE_ROWS ((WideTrailRow *)0x1F800000)
#define WIDE_XY(x, y) (((x) & 0xFFFF) | ((u32)(y) << 16))

/* Each quad joins the centre line to one edge of the trail. */
#define WIDE_QUAD(i, edge, nextEdge) \
    { \
        prim[-27 + 9 * (i) + 1] = command; \
        prim[-27 + 9 * (i) + 2] = xy0; \
        prim[-27 + 9 * (i) + 3] = 0; \
        prim[-27 + 9 * (i) + 4] = edge; \
        prim[-27 + 9 * (i) + 5] = nrgb; \
        prim[-27 + 9 * (i) + 6] = nxy0; \
        prim[-27 + 9 * (i) + 7] = 0; \
        prim[-27 + 9 * (i) + 8] = nextEdge; \
        prim[-27 + 9 * (i)] = *link | 0x08000000; \
    }

u_long *drawWideChannelTrails(u_long *ot, u_long *prim)
{
    s32 i;
    u32 mask;
    s32 halfWidth;
    s32 halfHeight;
    s32 scaleLimit;
    s32 nearLimit;
    s32 clip;
    s32 last;
    s32 hidden;
    s32 depthOrEdge; /* FAKE(var): depth and the third edge share sp+0x28. */
    s32 near;
    WideMessageChannel *c;
    StageCamera *view;
    VECTOR *cam;
    s32 cx;
    s32 cy;
    s32 cz;
    s32 z;
    s32 n;
    s32 visible;
    s32 k;
    WideTrailRow *row, *base;
    WideTrailSample *e;
    WideTrailSample *ne;
    WideTrailRow *nb;
    u8 *col;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 d; /* FAKE(var): distance, fade and GTE flags share a0. */
    s32 sh;
    s32 bit;
    s32 a;
    s32 fx;
    s32 fy;
    s32 fz; /* FAKE(var): ring index and neighbour Z share t4. */
    s32 xy0;
    s32 xy1;
    s32 xy2;
    s32 rgb;
    s32 nxy0;
    s32 nxy1;
    s32 nxy2;
    s32 nxy3;
    s32 nz;
    s32 nrgb;
    s32 pair;
    u_long *link;
    s32 command;

    mask = messageChannels->wideChannelMask;
    c = messageChannels->wideChannels;
    if (mask == 0) {
        return prim;
    }
    view = stageScene->activeCamera;
    /* FAKE(expr): load both dimensions unsigned before sign extension. */
    halfWidth = (s16)*(u16 *)&view->screenWidth >> 1;
    halfHeight = (s16)*(u16 *)&view->screenHeight >> 1;
    halfWidth += 0x38;
    halfHeight += 0x38;
    cam = (VECTOR *)&view->positionX;
    cx = cam->vx;
    cy = cam->vy;
    cz = cam->vz;
    gte_cfc2_n(scaleLimit, 26);
    scaleLimit <<= 2;
    nearLimit = scaleLimit << 2;
    scaleLimit *= 3;
    gte_mtc2(0, 6);
    for (i = 0; i < 0x20; i++, c++) {
        col = (u8 *)stageScene->effectSettings + 4;
        gte_ldfcdir(col[0x1C] << 4, col[0x1D] << 4, col[0x1E] << 4);
        if ((mask & (1U << i)) == 0) {
            continue;
        }

        /* Project the centres and record which rows need clipping. */
        base = WIDE_ROWS;
        row = base;
        n = 0;
        clip = 0;
        near = 0;
        last = 0;
        visible = 0;
        for (k = c->oldestSample; k < c->nextSample; k++) {
            fz = k & 31;
            e = &c->samples[fz];
            dx = (e->centerX - cx) >> 10;
            dy = (e->centerY - cy) >> 10;
            dz = (e->centerZ - cz) >> 10;
            d = (abs(dx) + abs(dy) + abs(dz)) >> 2;
            if (d > 0xB000) {
                continue;
            }
            if (scaleLimit < d) {
                sh = 2;
            } else {
                sh = d > (scaleLimit >> 1) ? 1 : 0;
            }
            dx >>= sh;
            dy >>= sh;
            dz >>= sh;
            gte_mtc2(WIDE_XY(dx, dy), 0);
            gte_mtc2(dz, 1);
            gte_rtps();
            row->shift = sh;
            row->message = e;
            bit = 1U << n;
            if (d < nearLimit) {
                near |= bit;
            }
            if (k == c->nextSample - 1) {
                last = bit;
            }
            a = c->sampleAges[fz];
            d = c->sampleCountdowns[fz];
            if (a * 16 < d) {
                d = a * 4;
            }
            d = (u32)d << 5;
            gte_mfc2(dz, 11);
            gte_lddp(d);
            gte_cfc2(d, 31);
            gte_dpcs();
            if (d & 0x20000) {
                clip |= bit;
                bit = 0;
            }
            gte_mfc2_n(dy, 14);
            dx = (s16)dy;
            dz >>= 2 - sh;
            dy >>= 16;
            if (abs(dx) > halfWidth || abs(dy) > halfHeight) {
                bit = 0;
            }
            visible |= bit;
            gte_stsxy(&row->center);
            row->depth = dz;
            gte_mfc2(row->color, 22);
            n++;
            row++;
        }

        /* Include neighbours only where the original centre was hidden. */
        {
            int invisible = ~visible;
            int left;

            {
                int adjacent = near >> 1;
                left = (u32)near << 1;
                adjacent |= left;
                adjacent &= invisible;
                near |= adjacent;
            }

            {
                int adjacent = visible >> 1;
                left = (u32)visible << 1;
                adjacent |= left;
                adjacent &= invisible;
                visible |= adjacent;
            }
        }

        /* Project the three edges, clipping against the neighbouring row. */
        for (k = 0, row = base; k < n; k++, row++) {
            int dx, dy, dz, sh, t;
            WideTrailSample *e;
            int off = ~visible;
            int sel = 1U << k;
            int end;

            depthOrEdge = row->depth;
            if (off & sel) {
                continue;
            }
            off = ~near;
            if (off & sel) {
                if (depthOrEdge < 0) {
                    row->depth = 0;
                }
                continue;
            }
            e = row->message;
            sh = row->shift + 10;
            if (clip & sel) {
                dz = depthOrEdge;
                if (k < n - 1) {
                    nb = row + 1;
                } else {
                    nb = row - 1;
                }
                gte_cfc2_n(t, 26);
                t >>= 3;
                t = dz - t;
                fz = nb->depth;
                t = (u32)t << 12;
                t /= dz - fz;
                gte_lddp(t);
                ne = nb->message;
                dx = (e->centerX - cx) >> sh;
                dy = (e->centerY - cy) >> sh;
                dz = (e->centerZ - cz) >> sh;
                fx = (ne->centerX - cx) >> sh;
                fy = (ne->centerY - cy) >> sh;
                fz = (ne->centerZ - cz) >> sh;
                gte_mtc2(dx, 9);
                gte_mtc2(dy, 10);
                gte_mtc2(dz, 11);
                gte_ldfcdir(fx, fy, fz);
                gte_intpl();
                gte_mfc2(dx, 9);
                gte_mfc2(dy, 10);
                gte_mfc2(dz, 11);
                gte_mtc2(WIDE_XY(dx, dy), 0);
                gte_mtc2(dz, 1);
                gte_rtps();
                gte_stsxy(&row->center);
                fx = (ne->edge1X - cx) >> sh;
                fy = (ne->edge1Y - cy) >> sh;
                fz = (ne->edge1Z - cz) >> sh;
                dx = (e->edge1X - cx) >> sh;
                dy = (e->edge1Y - cy) >> sh;
                dz = (e->edge1Z - cz) >> sh;
                gte_lddp(t);
                gte_mtc2(dx, 9);
                gte_mtc2(dy, 10);
                gte_mtc2(dz, 11);
                gte_ldfcdir(fx, fy, fz);
                gte_intpl();
                gte_mfc2(dx, 9);
                gte_mfc2(dy, 10);
                gte_mfc2(dz, 11);
                gte_mtc2(WIDE_XY(dx, dy), 0);
                gte_mtc2(dz, 1);
                fx = (ne->edge2X - cx) >> sh;
                fy = (ne->edge2Y - cy) >> sh;
                fz = (ne->edge2Z - cz) >> sh;
                dx = (e->edge2X - cx) >> sh;
                dy = (e->edge2Y - cy) >> sh;
                dz = (e->edge2Z - cz) >> sh;
                gte_mtc2(dx, 9);
                gte_mtc2(dy, 10);
                gte_mtc2(dz, 11);
                gte_ldfcdir(fx, fy, fz);
                gte_intpl();
                gte_mfc2(dx, 9);
                gte_mfc2(dy, 10);
                gte_mfc2(dz, 11);
                gte_mtc2(WIDE_XY(dx, dy), 2);
                gte_mtc2(dz, 3);
                fx = (ne->edge3X - cx) >> sh;
                fy = (ne->edge3Y - cy) >> sh;
                fz = (ne->edge3Z - cz) >> sh;
                dx = (e->edge3X - cx) >> sh;
                dy = (e->edge3Y - cy) >> sh;
                dz = (e->edge3Z - cz) >> sh;
                gte_mtc2(dx, 9);
                gte_mtc2(dy, 10);
                gte_mtc2(dz, 11);
                gte_ldfcdir(fx, fy, fz);
                gte_intpl();
                gte_mfc2(dx, 9);
                gte_mfc2(dy, 10);
                gte_mfc2(dz, 11);
                row->color = 0;
            } else {
                dx = (e->edge1X - cx) >> sh;
                dy = (e->edge1Y - cy) >> sh;
                dz = (e->edge1Z - cz) >> sh;
                gte_mtc2(WIDE_XY(dx, dy), 0);
                gte_mtc2(dz, 1);
                dx = (e->edge2X - cx) >> sh;
                dy = (e->edge2Y - cy) >> sh;
                dz = (e->edge2Z - cz) >> sh;
                gte_mtc2(WIDE_XY(dx, dy), 2);
                gte_mtc2(dz, 3);
                dx = (e->edge3X - cx) >> sh;
                dy = (e->edge3Y - cy) >> sh;
                dz = (e->edge3Z - cz) >> sh;
            }
            gte_mtc2(WIDE_XY(dx, dy), 4);
            gte_mtc2(dz, 5);
            gte_rtpt();
            if (depthOrEdge < 0) {
                row->depth = 0;
            }
            end = 1U << k;
            if (last & end) {
                int mac3;

                row->edge3 = row->edge2 = row->edge1 = row->center;
                /* Read MAC3 to wait for RTPT when discarding its points. */
                gte_mfc2(mac3, 27);
            } else {
                gte_stsxy3c(&row->edge1);
            }
        }

        /* Connect successive rows with one distant line or three quads. */
        row = base;
        xy0 = row->center;
        xy1 = row->edge1;
        xy2 = row->edge2;
        depthOrEdge = row->edge3;
        rgb = row->color;
        /* FAKE(expr): the initial depth also loads unsigned. */
        z = (s16)*(u16 *)&row->depth;
        for (k = 1, row++; k < n; k++, row++) {
            hidden = ~visible;
            pair = 3U << (k - 1);
            nxy0 = row->center;
            nxy1 = row->edge1;
            nxy2 = row->edge2;
            nxy3 = row->edge3;
            nz = row->depth;
            nrgb = row->color;
            if ((hidden & pair) == 0 && z < 0x5800) {
                link = ot + (z >> 3);
                if (~near & pair) {
                    u_long *p = prim;

                    prim += 5;
                    prim[-4] = rgb | 0x52000000;
                    prim[-3] = xy0;
                    prim[-2] = nrgb;
                    prim[-1] = nxy0;
                    prim[-5] = *link | 0x04000000;
                    *link = (u_long)p << 8 >> 8;
                } else {
                    u_long *p = prim;

                    prim += 27;
                    command = rgb | 0x3A000000;
                    WIDE_QUAD(0, xy1, nxy1);
                    *link = (u_long)p << 8 >> 8;
                    WIDE_QUAD(1, xy2, nxy2);
                    *link = (u_long)(p + 9) << 8 >> 8;
                    WIDE_QUAD(2, depthOrEdge, nxy3);
                    *link = (u_long)(prim - 9) << 8 >> 8;
                }
            }
            xy0 = nxy0;
            xy1 = nxy1;
            xy2 = nxy2;
            depthOrEdge = nxy3;
            z = nz;
            rgb = nrgb;
        }
    }
    return prim;
}

#undef WIDE_QUAD
#undef WIDE_XY
#undef WIDE_ROWS

/* Load just the packed x and y of each offset into GTE vector 0. */
#define ROTATE_CHANNEL_OFFSET(offset, x, y, z) \
    gte_lwc2o(tbl, 0, offset); \
    gte_rtv0(); \
    gte_mfc2(x, 25); \
    gte_mfc2(y, 26); \
    gte_mfc2(z, 27); \
    x <<= 3; \
    y <<= 3; \
    z <<= 3

void updateWideEffectTrails(void)
{
    s32 i;
    WeaponProjectile *rec;
    u32 mask;
    MATRIX *m;
    SVECTOR *tbl;
    s32 x, y, z;
    s32 tx, ty, tz;

    rec = particlePools->weaponProjectiles;
    mask = particlePools->weaponProjectileMask;
    for (i = 0; i < 0x20; i++, rec++) {
        if (~mask & (1u << i)) {
            messageChannels->wideSlots[i] = -1;
            continue;
        }
        if (rec->renderFlags & 8) {
            m = (MATRIX *)0x1F800000;
            buildYxzRotationQ12((SVECTOR *)&rec->pitch, (MATRIX *)0x1F800000);
            gte_SetRotMatrix(m);
            tbl = wideChannelOffsets;
            tx = rec->positionX;
            ty = rec->positionY;
            tz = rec->positionZ;
            ROTATE_CHANNEL_OFFSET(0, x, y, z);
            ((s32 *)m)[8] = x + tx;
            ((s32 *)m)[9] = y + ty;
            ((s32 *)m)[10] = z + tz;
            ROTATE_CHANNEL_OFFSET(8, x, y, z);
            ((s32 *)m)[12] = x + tx;
            ((s32 *)m)[13] = y + ty;
            ((s32 *)m)[14] = z + tz;
            ROTATE_CHANNEL_OFFSET(16, x, y, z);
            ((s32 *)m)[16] = x + tx;
            ((s32 *)m)[17] = y + ty;
            ((s32 *)m)[18] = z + tz;
            {
                s32 dx, dy, dz;
                s32 bx, by, bz;

                ROTATE_CHANNEL_OFFSET(24, dx, dy, dz);
                /* FAKE(var): copies keep the offsets first in the final three adds. */
                bx = tx;
                tx = dx + bx;
                by = ty;
                ty = dy + by;
                bz = tz;
                tz = dz + bz;
                ((s32 *)m)[20] = tx;
                ((s32 *)m)[21] = ty;
                ((s32 *)m)[22] = tz;
            }
            if ((stageScene->sceneTicks & 3) != (i & 3) && messageChannels->wideSlots[i] >= 0) {
                updateLastWideChannelMessage(messageChannels->wideSlots[i], (WideTrailSample *)0x1F800020);
            } else {
                messageChannels->wideSlots[i] = appendWideChannelMessage(messageChannels->wideSlots[i], (WideTrailSample *)(m + 1));
            }
        } else {
            messageChannels->wideSlots[i] = -1;
        }
    }
}

#undef ROTATE_CHANNEL_OFFSET

int appendNarrowChannelMessage(int ch, NarrowMessageSample *m)
{
    u32 mask = messageChannels->narrowChannelMask;
    NarrowMessageChannel *c;
    NarrowMessageSample *e;
    s32 h;
    if (ch == -1) {
        if (mask == ~0U) return -1;
        ch = 0;
        while (mask & (1U << ch)) ch++;
        mask |= 1U << ch;
        c = &messageChannels->narrowChannels[ch];
        c->oldestSample = 0;
        c->nextSample = 0;
        messageChannels->narrowChannelMask = mask;
    } else {
        if (~mask & (1U << ch)) return -1;
        c = &messageChannels->narrowChannels[ch];
    }
    if (c->nextSample - c->oldestSample >= 0x20) return ch;
    {
        c->sampleAges[c->nextSample & 0x1F] = 0;
        c->sampleCountdowns[c->nextSample & 0x1F] = 0x3F;
        h = c->nextSample;
        c->nextSample = h + 1;
        e = &c->samples[h & 0x1F];
        e->point0X = m->point0X;
        e->point0Y = m->point0Y;
        e->point0Z = m->point0Z;
        e->point1X = m->point1X;
        e->point1Y = m->point1Y;
        e->point1Z = m->point1Z;
    }
    return ch;
}

int updateLastChannelMessage(int ch, NarrowMessageSample *m)
{
    u32 mask = messageChannels->narrowChannelMask;
    NarrowMessageChannel *c;
    NarrowMessageSample *p;
    if (ch < 0 || (~mask & (1U << ch)))
        return -1;
    c = &messageChannels->narrowChannels[ch];
    p = &c->samples[(c->nextSample - 1) & 31];
    p->point0X = m->point0X;
    p->point0Y = m->point0Y;
    p->point0Z = m->point0Z;
    p->point1X = m->point1X;
    p->point1Y = m->point1Y;
    p->point1Z = m->point1Z;
    return ch;
}

void tickNarrowChannels(void)
{
    int i;
    u32 flags = messageChannels->narrowChannelMask;
    int j;
    NarrowMessageChannel *c = messageChannels->narrowChannels;

    for (i = 0; i < 32; i++, c++) {
        if (flags & (1U << i)) {
            for (j = c->oldestSample; j < c->nextSample; j++) {
                c->sampleAges[j & 31]++;
                c->sampleCountdowns[j & 31]--;
            }
            if (c->sampleCountdowns[c->oldestSample & 31] < 0)
                c->oldestSample++;
            if (c->oldestSample >= c->nextSample)
                flags &= ~(1U << i);
        }
    }
    messageChannels->narrowChannelMask = flags;
}

/* One cross section of a trail on the scratchpad: its message, the two
   screen points, depth, colour and the shift its coordinates took. */
typedef struct {
    NarrowMessageSample *message;
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    s32 depth;
    s32 color;
    s32 shift;
} TrailRow;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(TrailRow) == 24, "projected trail row");
_Static_assert(sizeof(LINE_G2) == 20 && sizeof(POLY_G4) == 36, "trail packet strides");
#endif

#define TRAIL_ROWS ((TrailRow *)0x1F800000)
#define TRAIL_XY(x, y) (((x) & 0xFFFF) | ((u32)(y) << 16))
/* The cursor advances before the fields of the new packets are filled. */
#define TRAIL_LINE(i) (((LINE_G2 *)(prim - 10))[i])
#define TRAIL_QUAD(i) (((POLY_G4 *)(prim - 36))[i])
#define TRAIL_COLOR(p, n) (*(u_long *)&(p).r##n)

/* One interpolated point between the loaded pair, stored as a packet's x and y. */
#define TRAIL_EDGE(p, n, f, sx, sy) \
    { \
        int a, b; \
        gte_lddp(f); \
        gte_mtc2(sx, 9); \
        gte_mtc2(sy, 10); \
        gte_intpl(); \
        gte_mfc2(a, 9); \
        gte_mfc2(b, 10); \
        (p).x##n = a; \
        (p).y##n = b; \
    }

u_long *drawNarrowChannelTrails(u_long *ot, u_long *prim)
{
    s32 i;
    u32 mask;
    s32 cx;
    s32 cy;
    s32 halfWidth;
    s32 halfHeight;
    s32 nearLimit;
    s32 nz;
    s32 col;
    s32 nx1; /* FAKE(var): declared early to keep the second X at sp+0x30. */
    NarrowMessageChannel *c;
    StageCamera *view;
    VECTOR *cam;
    s32 cz;
    s32 scaleLimit;
    s32 n;
    s32 nearMask;
    s32 visible;
    s32 j;
    TrailRow *row, *base;
    NarrowMessageSample *e;
    VECTOR *q;
    /* FAKE(var): reuse the midpoint deltas for the projected coordinates. */
    s32 dx;
    s32 dy;
    s32 dz;
    s32 sh;
    s32 level; /* FAKE(var): distance and shade share a0. */
    s32 depth; /* FAKE(var): the ring index and previous depth share t3. */
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
    s32 nx0;
    s32 ny0;
    s32 ny1;
    s32 ncol;
    s32 pair;
    u_long *link;
    u32 bit; /* FAKE(var): sharing the bit across passes keeps 1 in s7. */
    int hidden;

    c = messageChannels->narrowChannels;
    mask = messageChannels->narrowChannelMask;
    if (mask == 0) {
        return prim;
    }
    bit = 1;
    i = 0;
    view = stageScene->activeCamera;
    cam = (VECTOR *)&view->positionX;
    cx = cam->vx;
    cy = cam->vy;
    cz = cam->vz;
    /* FAKE(expr): both dimensions load unsigned before sign extension. */
    halfWidth = (s16)*(u16 *)&view->screenWidth >> 1;
    halfHeight = (s16)*(u16 *)&view->screenHeight >> 1;
    scaleLimit = view->projectionScale << 2;
    nearLimit = view->projectionScale << 3;
    scaleLimit += nearLimit;
    for (; i < 0x20; i++, c++) {
        if ((mask & (bit << i)) == 0) {
            continue;
        }
        /* Keep the midpoints in range and mark the ones on screen. */
        base = TRAIL_ROWS;
        row = base;
        n = 0;
        nearMask = -1;
        visible = -1;
        for (j = c->oldestSample; j < c->nextSample; j++) {
            depth = j & 31;
            e = &c->samples[depth];
            q = (VECTOR *)&e->point1X;
            dx = (e->point0X + q->vx) >> 1;
            dy = (e->point0Y + q->vy) >> 1;
            dz = (e->point0Z + q->vz) >> 1;
            dx = (dx - cx) >> 10;
            dy = (dy - cy) >> 10;
            dz = (dz - cz) >> 10;
            level = (abs(dx) + abs(dy) + abs(dz)) >> 2;
            if (level > 0xB000) {
                continue;
            }
            if (scaleLimit < level) {
                sh = 2;
            } else {
                sh = level > (scaleLimit >> 1) ? 1 : 0;
            }
            dx >>= sh;
            dy >>= sh;
            dz >>= sh;
            gte_mtc2(TRAIL_XY(dx, dy), 0);
            gte_mtc2(dz, 1);
            gte_rtps();
            row->shift = sh;
            row->message = e;
            if (nearLimit < level) {
                nearMask &= ~(bit << n);
                level = c->sampleCountdowns[depth] >> 1;
            } else {
                level = c->sampleCountdowns[depth];
            }
            if (level > 0x20) {
                level = 0x20;
            }
            gte_mfc2(dz, 19);
            gte_mfc2_n(dy, 14);
            dx = (s16)dy;
            dz >>= 2 - sh;
            dy >>= 16;
            if (dz < (scaleLimit >> 3)) {
                level >>= 1;
            }
            if (dz < (scaleLimit >> 4)) {
                level >>= 1;
            }
            if (dz < (scaleLimit >> 5)) {
                level = 0;
            }
            level |= (level << 8) | (level << 16);
            row->color = level;
            if (abs(dx) > halfWidth) {
                visible &= ~(bit << n);
            }
            if (abs(dy) > halfHeight) {
                visible &= ~(bit << n);
            }
            if (abs(dz) <= 0) {
                visible &= ~(bit << n);
            }
            row->depth = dz;
            n++;
            row++;
        }

        /* Keep both neighbours of each selected point for the connecting strip. */
        nearMask |= (nearMask >> 1) | ((u32)nearMask << 1);
        visible |= (visible >> 1) | ((u32)visible << 1);
        for (j = 0, row = base; j < n; j++, row++) {
            int vx, vy, vz;
            NarrowMessageSample *msg;
            int shift;

            if (~visible & (bit << j)) {
                continue;
            }
            msg = row->message;
            shift = row->shift + 10;
            vx = (msg->point0X - cx) >> shift;
            vy = (msg->point0Y - cy) >> shift;
            vz = (msg->point0Z - cz) >> shift;
            gte_mtc2(TRAIL_XY(vx, vy), 0);
            gte_mtc2(vz, 1);
            vx = (msg->point1X - cx) >> shift;
            vy = (msg->point1Y - cy) >> shift;
            vz = (msg->point1Z - cz) >> shift;
            gte_mtc2(TRAIL_XY(vx, vy), 2);
            gte_mtc2(vz, 3);
            gte_rtpt();
            gte_swc2o(&row->x0, 12, 0);
            gte_swc2o(&row->x0, 13, 4);
        }

        /* The first row is read even if the channel has no surviving pairs. */
        row = base;
        depth = row->depth;
        col = row->color;
        x0 = row->x0;
        y0 = row->y0;
        x1 = row->x1;
        y1 = row->y1;
        for (j = 1, row++; j < n; j++, row++) {
            hidden = ~visible;
            pair = 3U << (j - 1);
            nx0 = row->x0;
            ny0 = row->y0;
            nx1 = row->x1;
            ny1 = row->y1;
            nz = row->depth;
            ncol = row->color;
            if ((hidden & pair) == 0 && depth < 0x5800) {
                link = ot + (depth >> 3);
                if (~nearMask & pair) {
                    u_long *p = prim;
                    int command;

                    /* Two shaded lines for the distant strip. */
                    prim += 10;
                    TRAIL_LINE(0).x0 = x0;
                    TRAIL_LINE(0).y0 = y0;
                    TRAIL_LINE(0).x1 = nx0;
                    TRAIL_LINE(0).y1 = ny0;
                    TRAIL_LINE(1).x0 = x1;
                    TRAIL_LINE(1).y0 = y1;
                    TRAIL_LINE(1).x1 = nx1;
                    TRAIL_LINE(1).y1 = ny1;
                    command = col | 0x52000000;
                    TRAIL_COLOR(TRAIL_LINE(0), 0) = command;
                    TRAIL_COLOR(TRAIL_LINE(0), 1) = ncol;
                    TRAIL_COLOR(TRAIL_LINE(1), 0) = command;
                    TRAIL_COLOR(TRAIL_LINE(1), 1) = ncol;
                    TRAIL_LINE(0).tag = *link | 0x04000000;
                    *link = (u_long)p << 8 >> 8;
                    TRAIL_LINE(1).tag = *link | 0x04000000;
                    *link = (u_long)(p + 5) << 8 >> 8;
                } else {
                    u_long *p = prim;
                    int command;

                    /* Four shaded quads, with interpolated edges on each side. */
                    prim += 36;
                    gte_ctc2(x1, 21);
                    gte_ctc2(y1, 22);
                    TRAIL_EDGE(TRAIL_QUAD(0), 0, -TRAIL_HALF_WIDTH, x0, y0);
                    TRAIL_QUAD(0).x1 = x0;
                    TRAIL_QUAD(0).y1 = y0;
                    TRAIL_QUAD(1).x0 = x0;
                    TRAIL_QUAD(1).y0 = y0;
                    TRAIL_EDGE(TRAIL_QUAD(1), 1, TRAIL_HALF_WIDTH, x0, y0);
                    TRAIL_EDGE(TRAIL_QUAD(2), 0, 0x1000 - TRAIL_HALF_WIDTH, x0, y0);
                    TRAIL_QUAD(2).x1 = x1;
                    TRAIL_QUAD(2).y1 = y1;
                    TRAIL_QUAD(3).x0 = x1;
                    TRAIL_QUAD(3).y0 = y1;
                    TRAIL_EDGE(TRAIL_QUAD(3), 1, 0x1000 + TRAIL_HALF_WIDTH, x0, y0);
                    gte_ctc2(nx1, 21);
                    gte_ctc2(ny1, 22);
                    TRAIL_EDGE(TRAIL_QUAD(0), 2, -TRAIL_HALF_WIDTH, nx0, ny0);
                    TRAIL_QUAD(0).x3 = nx0;
                    TRAIL_QUAD(0).y3 = ny0;
                    TRAIL_QUAD(1).x2 = nx0;
                    TRAIL_QUAD(1).y2 = ny0;
                    TRAIL_EDGE(TRAIL_QUAD(1), 3, TRAIL_HALF_WIDTH, nx0, ny0);
                    TRAIL_EDGE(TRAIL_QUAD(2), 2, 0x1000 - TRAIL_HALF_WIDTH, nx0, ny0);
                    TRAIL_QUAD(2).x3 = nx1;
                    TRAIL_QUAD(2).y3 = ny1;
                    TRAIL_QUAD(3).x2 = nx1;
                    TRAIL_QUAD(3).y2 = ny1;
                    TRAIL_EDGE(TRAIL_QUAD(3), 3, 0x1000 + TRAIL_HALF_WIDTH, nx0, ny0);
                    TRAIL_COLOR(TRAIL_QUAD(0), 0) = 0x3A000000;
                    TRAIL_COLOR(TRAIL_QUAD(0), 1) = col;
                    TRAIL_COLOR(TRAIL_QUAD(0), 2) = 0;
                    TRAIL_COLOR(TRAIL_QUAD(0), 3) = ncol;
                    TRAIL_COLOR(TRAIL_QUAD(1), 1) = 0;
                    TRAIL_COLOR(TRAIL_QUAD(1), 2) = ncol;
                    TRAIL_COLOR(TRAIL_QUAD(1), 3) = 0;
                    TRAIL_COLOR(TRAIL_QUAD(2), 0) = 0x3A000000;
                    command = col | 0x3A000000;
                    TRAIL_COLOR(TRAIL_QUAD(1), 0) = command;
                    TRAIL_COLOR(TRAIL_QUAD(2), 1) = col;
                    TRAIL_COLOR(TRAIL_QUAD(2), 2) = 0;
                    TRAIL_COLOR(TRAIL_QUAD(2), 3) = ncol;
                    TRAIL_COLOR(TRAIL_QUAD(3), 0) = command;
                    TRAIL_COLOR(TRAIL_QUAD(3), 1) = 0;
                    TRAIL_COLOR(TRAIL_QUAD(3), 2) = ncol;
                    TRAIL_COLOR(TRAIL_QUAD(3), 3) = 0;
                    TRAIL_QUAD(0).tag = *link | 0x08000000;
                    *link = (u_long)p << 8 >> 8;
                    TRAIL_QUAD(1).tag = *link | 0x08000000;
                    *link = (u_long)(p + 9) << 8 >> 8;
                    TRAIL_QUAD(2).tag = *link | 0x08000000;
                    *link = (u_long)(p + 18) << 8 >> 8;
                    TRAIL_QUAD(3).tag = *link | 0x08000000;
                    *link = (u_long)(prim - 9) << 8 >> 8;
                }
            }
            /* FAKE(var): copying X first leaves the second Y in s1. */
            x1 = nx1;
            x0 = nx0;
            y0 = ny0;
            depth = nz;
            y1 = ny1;
            col = ncol;
        }
    }
    return prim;
}

#undef TRAIL_EDGE
#undef TRAIL_COLOR
#undef TRAIL_QUAD
#undef TRAIL_LINE
#undef TRAIL_XY
#undef TRAIL_ROWS

typedef struct {
    MATRIX rotation;
    NarrowMessageSample sample;
    VECTOR rotated;
} NarrowTrailScratch;

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(NarrowTrailScratch, sample) == 0x20, "narrow sample");
_Static_assert(__builtin_offsetof(NarrowTrailScratch, rotated) == 0x40, "rotated offset");
#endif

void updateNarrowEffectTrails(void)
{
    int i;
    SceneObject *p;
    int s;
    SVECTOR *t;
    u32 x, y, z;
    u32 tx, ty, tz;
    /* FAKE(asm): materialize the scratch matrix directly in argument a1. */
    register MATRIX *m __asm__("$5");
    NarrowTrailScratch *b;
    SVECTOR *rot;
    u32 ax, ay, cx, cy, bx, by, bz;
    u32 mz, sum;

    for (i = 0; i < 0x20; i++) {
        p = sceneObjectSlots[i];
        if ((p->flags & 0x14000) == 0x14000 && (p->modelFlags & 8)) {
            s = p->objectTypeId;
            b = (NarrowTrailScratch *)0x1F800000;
            if (s * 2 >= TRAIL_OFFSET_COUNT)
                continue;
            rot = &p->rotation;

            if (s < 0)
                continue;
            m = &b->rotation;
            /* FAKE(asm): load a1 before calculating the offset pair address. */
            __asm__ volatile("" : : "r"(m));
            s <<= 4;
            ax = (s32)narrowChannelOffsets; /* FAKE(var): reuse the first scratch load variable to keep the table base in the loop. */
            t = (SVECTOR *)(s + ax);
            buildYxzRotationQ12(rot, m);
            gte_SetRotMatrix(&b->rotation);
            x = p->position.vx;
            y = p->position.vy;
            z = p->position.vz;
            gte_ldv0(t);
            gte_rtv0();
            gte_stlvnl(&b->rotated);
            ax = b->rotated.vx;
            tz = b->rotated.vz;
            tx = ax << 3;
            ay = b->rotated.vy;
            tz <<= 3;
            ty = ay << 3;
            sum = tx + x;
            b->sample.point0X = sum;
            b->sample.point0Y = ty + y;
            b->sample.point0Z = tz + z;
            gte_ldv0(t + 1);
            gte_rtv0();
            gte_stlvnl(&b->rotated);
            cx = b->rotated.vx;
            mz = b->rotated.vz;
            tx = cx << 3;
            mz <<= 3;
            /* FAKE(var): copies put the rotated offsets first in the adds. */
            bx = x;
            x = tx + bx;
            cy = b->rotated.vy;
            b->sample.point1X = x;
            ty = cy << 3;
            bz = z;
            z = mz + bz;
            by = y;
            y = ty + by;
            b->sample.point1Y = y;
            b->sample.point1Z = z;
            tz = i & 1; /* FAKE(var): reuse the rotated z temporary to keep it in v1. */
            if ((stageScene->sceneTicks & 1) == tz) {
                messageChannels->narrowSlots[i] = appendNarrowChannelMessage(messageChannels->narrowSlots[i], &b->sample);
            } else if (messageChannels->narrowSlots[i] >= 0) {
                updateLastChannelMessage(messageChannels->narrowSlots[i], &b->sample);
            }
        } else {
            messageChannels->narrowSlots[i] = -1;
        }
    }
}

void resetMessageChannels(void)
{
    int i;

    messageChannels->wideChannelMask = 0;
    messageChannels->narrowChannelMask = 0;
    for (i = 0; i < 32; i++)
        messageChannels->wideSlots[i] = -1;
    for (i = 0; i < 32; i++)
        messageChannels->narrowSlots[i] = -1;
}

void initMessageChannels(void)
{
    messageChannels = allocResidentBytes(0x1C248);
    resetMessageChannels();
}

void updateMessageChannels(void) {
    updateWideEffectTrails();
    tickWideChannels();
    updateNarrowEffectTrails();
    tickNarrowChannels();
}

u_long *drawMessageChannelTrails(u_long *ot, u_long *prim)
{
    return drawNarrowChannelTrails(ot, drawWideChannelTrails(ot, prim));
}
