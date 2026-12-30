#include "ace3/effect_render.h"

int approximateSquareRoot(int a0)
{
    int n;

    gte_mtc2(a0, 30);
    if (a0 <= 0)
        return 0;
    gte_mfc2_n(n, 31);
    n &= 0x1E;
    if (n < 0x18)
        a0 >>= 0x18 - n;
    else
        a0 <<= n - 0x18;
    a0 = sqrtMantissas[a0 - 0x40];
    n = (0x1F - n) >> 1;
    return (a0 << n) >> 12;
}

s32 worldDistance(void *firstPoint, void *secondPoint)
{
    VECTOR *a = firstPoint;
    VECTOR *b = secondPoint;
    int dx, dy, dz;
    int x, y, z;
    int shift;
    int s, t;
    int lim;

    x = a->vx;
    y = a->vy;
    z = a->vz;
    t = b->vx;
    lim = b->vy;
    shift = b->vz;
    dx = (s32)((u32)x - (u32)t);
    x = dx >> 12;
    dy = (s32)((u32)y - (u32)lim);
    y = dy >> 12;
    dz = (s32)((u32)z - (u32)shift);
    z = dz >> 12;
    gte_mtc2(x, 9);
    gte_mtc2(y, 10);
    gte_mtc2(z, 11);
    lim = 0xB000;
    shift = 0;
    gte_sqr0_b();
    s = abs(x) + abs(y);
    t = s + abs(z);
    if (t > 0x58000)
        return 0x100000;
    if (t > lim) {
        gte_mtc2(dx >> 15, 9);
        gte_mtc2(dy >> 15, 10);
        gte_mtc2(dz >> 15, 11);
        shift = 3;
        gte_sqr0_1();
    }
    gte_mfc2(x, 25);
    gte_mfc2(y, 26);
    gte_mfc2(z, 27);
    x = (s32)((u32)x + (u32)y + (u32)z);
    gte_mtc2(x, 30);
    if (x <= 0)
        return 0;
    gte_mfc2_n(y, 31);
    y &= 0xFE;
    if (y < 0x18)
        x >>= 0x18 - y;
    else
        x <<= y - 0x18;
    x = sqrtMantissas[x - 0x40];
    y = (0x1F - y) >> 1;
    return ((x << y) >> 12) << shift;
}

int gteVectorLength(int a0, int a1, int a2)
{
    int n;
    int t;

    gte_mtc2(a0, 9);
    gte_mtc2(a1, 10);
    gte_mtc2(a2, 11);
    gte_sqr0();
    gte_mfc2(a0, 25);
    gte_mfc2(a1, 26);
    gte_mfc2(t, 27);
    a0 = a0 + a1 + t;
    gte_mtc2(a0, 30);
    if (a0 <= 0)
        return 0;
    gte_mfc2_n(n, 31);
    n &= 0xFE;
    if (n < 0x18)
        a0 >>= 0x18 - n;
    else
        a0 <<= n - 0x18;
    a0 = sqrtMantissas[a0 - 0x40];
    n = (0x1F - n) >> 1;
    return (a0 << n) >> 12;
}

/* The scratchpad as drawProjectedDotField uses it. */
typedef struct {
    SVECTOR v;
    MATRIX m;
    s32 seed;
} DotFieldWork;

/* One dot of its packets. */
typedef struct {
    u_long rgb;
    u_long xy;
} ProjectedDot;

u_long *drawProjectedDotField(u_long *ot, u_long *buf)
{
    DotFieldWork *s = (DotFieldWork *)0x1F800000;
    u_long *head;
    u_long *q;
    u_long *g;
    u_long *next;
    ProjectedDot *p;
    int x;
    int y;
    int c;
    int d;
    int n;
    int i;

    gte_ReadRotMatrix((MATRIX *)0x1F800008);
    gte_mtc2z(0);
    gte_mtc2(0x1C00, 1);
    head = buf;
    q = head + 5;
    gte_rtv0tr_b();
    head[0] = ((u_long)q << 8 >> 8) | 0x04000000;
    head[1] = 0xE1000240;
    head[2] = 0x620F1F1F;
    head[3] = 0;
    head[4] = RENDER_SIZE_WH;
    g = head + 7;
    head[5] = ((u_long)g << 8 >> 8) | 0x01000000;
    q[1] = 0xE1000220;
    s->seed = rand();
    srand(0x2FD);
    TransposeMatrix((MATRIX *)0x1F800008, (MATRIX *)0x1F800008);
    gte_mfc2(x, 25);
    gte_mfc2(y, 26);
    gte_mfc2(c, 27);
    x = -x;
    y = -y;
    c = -c;
    s->v.vx = (x & 0x1FFF) - 0x1000;
    s->v.vy = (y & 0x1FFF) - 0x1000;
    s->m.t[0] = x;
    s->m.t[1] = y;
    s->m.t[2] = c;
    s->v.vz = (c & 0x1FFF) - 0x1000;
    gte_SetRotMatrix((MATRIX *)0x1F800008);
    gte_ctc2z(5);
    gte_ctc2z(6);
    gte_ctc2(0x1C00, 7);
    gte_ctc2(0x360, 21);
    gte_ctc2(0x370, 22);
    gte_ctc2(0x380, 23);
    gte_ldrgbdir(0x6AC0B0A0);
    n = 0;
    for (i = 0; i < 0x200; i++) {
        gte_ldv0(&s->v);
        x = s->m.t[0];
        y = s->m.t[1];
        gte_rtps_b();
        s->v.vx = ((x + rand()) & 0x1FFF) - 0x1000;
        s->v.vy = ((y + rand()) & 0x1FFF) - 0x1000;
        s->v.vz = ((s->m.t[2] + rand()) & 0x1FFF) - 0x1000;
        gte_mfc2(x, 14);
        gte_mfc2(y, 19);
        c = x >> 16;
        if ((u32)c < RENDER_HEIGHT + 1) {
            c = (s16)x;
            if ((u32)c < 0x141) {
                d = y - 0x1C00;
                if (d < 0)
                    d = 0x1C00 - y;
                y = d;
                if (y < 0x1000) {
                    gte_lddp(y);
                    p = (ProjectedDot *)(g + 1);
                    p += n;
                    gte_dpcs_b();
                    n++;
                    p->xy = x;
                    if (n >= 7) {
                        next = g + 15;
                        g[0] = ((u_long)next << 8 >> 8) | 0x0E000000;
                        g = next;
                        n = 0;
                    }
                    gte_strgb(p);
                }
            }
        }
    }
    if (n != 0) {
        buf = (u_long *)((char *)g + (n * 8 + 4));
        g[0] = n << 25;
    } else {
        buf = g;
        g = q;
        if (g + 2 != buf)
            g = buf - 15;
    }
    addPrims_l(ot, head, g, c);
    srand(s->seed);
    return buf;
}

u_long *appendNoiseSprites(u_long *p, int clut, int xy, int wh)
{
    int x0, y0, w0, h0;
    int y, h;
    int x, w;
    int rgb;
    int r;

    gte_ldfc123(0x30);
    x0 = (short)xy;
    gte_dpcs_b();
    y0 = xy >> 16;
    w0 = (short)wh;
    h0 = wh >> 16;
    gte_mfc2(rgb, 22);
    for (h = h0, y = y0; h > 0; h -= 0x30, y += 0x30) {
        for (w = w0, x = x0; w > 0; w -= 0x20, x += 0x20) {
            *p = ((u_long)(p + 5) << 8 >> 8) | 0x04000000;
            p[1] = rgb;
            ((SPRT *)p)->x0 = x;
            ((SPRT *)p)->y0 = y;
            r = rand();
            if (clut == 0x4696)
                r &= 0x7C7E;
            else
                r &= 0x7E7F;
            *(u_short *)&((SPRT *)p)->u0 = r;
            ((SPRT *)p)->clut = clut;
            if (w < 0x20)
                ((SPRT *)p)->w = w;
            else
                ((SPRT *)p)->w = 0x20;
            if (h < 0x30)
                ((SPRT *)p)->h = h;
            else
                ((SPRT *)p)->h = 0x30;
            p += 5;
        }
    }
    return p;
}

u_long *drawScreenNoise(u_long *ot, u_long *buf, int a2)
{
    u_long *p;
    u_long *q;
    int m;

    if (a2 == 0)
        return buf;
    m = 1;
    if (a2 < 0) {
        m = 2;
        a2 = -a2;
    }
    p = buf + 4;
    buf[0] = ((u_long)p << 8 >> 8) | 0x03000000;
    buf[1] = (m << 5) | 0xE1000218;
    buf[2] = 0xE20C4318;
    buf[3] = 0;
    gte_ldrgbdir(0x66838383);
    gte_lddp(0x1000 - a2);
    q = appendNoiseSprites(p, 0x46D6, RENDER_ORIGIN_XY, RENDER_SIZE_WH);
    q[1] = 0xE1000220;
    q[0] = 0x03000000;
    q[2] = 0xE2000000;
    q[3] = 0;
    addPrims_lu(ot, buf, q);
    return q + 4;
}

u_long *drawScreenNoiseFade(u_long *ot, u_long *buf, s32 fadeLevel)
{
    int n = fadeLevel >> 8;
    u_long *p;
    u_short *c;
    u_long *t;
    u_long *q;
    int i;

    if (n <= 0)
        return buf;
    t = buf + 15;
    p = buf + 2;
    buf[0] = ((u_long)p << 8 >> 8) | 0x01000000;
    buf[1] = 0xE6000000;
    buf[2] = ((u_long)t << 8 >> 8) | 0x0C000000;
    p[1] = 0xA0000000;
    p[2] = 0x010001D0;
    p[3] = 0x00010010;
    p[12] = 0x01000000;
    for (i = 0; i < 16; i++) {
        c = (u_short *)p + i;
        if (i >= 16 - n)
            c[8] = 0x8000;
        else
            c[8] = 0;
    }
    q = t + 4;
    t[0] = ((u_long)q << 8 >> 8) | 0x03000000;
    t[1] = 0xE1000238;
    t[2] = 0xE20C4318;
    t[3] = 0;
    gte_ldrgbdir(0x64838383);
    gte_mtc2z(8);
    t = appendNoiseSprites(q, 0x401D, RENDER_ORIGIN_XY, RENDER_SIZE_WH);
    t[1] = 0xE1000220;
    t[0] = 0x03000000;
    t[2] = 0xE2000000;
    t[3] = 0;
    addPrims_lu(ot, buf, t);
    return t + 4;
}

u_long *drawStreamNoiseRect(u_long *ot, u_long *buf, RECT *r, int dp)
{
    u_long *p;
    u_long *q;

    if (r->w <= 0 || r->h <= 0)
        return buf;
    p = buf + 4;
    buf[0] = ((u_long)p << 8 >> 8) | 0x03000000;
    buf[1] = 0xE1000218;
    buf[2] = 0xE20C6318;
    buf[3] = 0;
    gte_ldrgbdir(0x64838383);
    gte_lddp(dp);
    q = appendNoiseSprites(p, 0x4696, ((int *)r)[0], ((int *)r)[1]);
    q[1] = 0xE1000220;
    q[0] = 0x03000000;
    q[2] = 0xE2000000;
    q[3] = 0;
    addPrims_lu(ot, buf, q);
    return q + 4;
}

u_long *drawStageNoiseRect(u_long *ot, u_long *buf, RECT *r, int dp)
{
    u_long *p;
    u_long *q;

    if (r->w <= 0 || r->h <= 0)
        return buf;
    p = buf + 4;
    buf[0] = ((u_long)p << 8 >> 8) | 0x03000000;
    buf[1] = 0xE1000218;
    buf[2] = 0xE20C4318;
    buf[3] = 0;
    gte_ldrgbdir(0x64838383);
    gte_lddp(0x1000 - dp);
    q = appendNoiseSprites(p, 0x46D6, ((int *)r)[0], ((int *)r)[1]);
    q[1] = 0xE1000220;
    q[0] = 0x03000000;
    q[2] = 0xE2000000;
    q[3] = 0;
    addPrims_lu(ot, buf, q);
    return q + 4;
}

int drawGreenScreenNoise(int a0, int a1, int a2)
{
    u_long *buf = (u_long *)a1;
    u_long *p;
    u_long *q;
    int m;

    if (a2 == 0)
        return a1;
    m = 1;
    if (a2 < 0) {
        m = 2;
        a2 = -a2;
    }
    p = buf + 4;
    buf[0] = ((u_long)p << 8 >> 8) | 0x03000000;
    buf[1] = (m << 5) | 0xE1000218;
    buf[2] = 0xE20C4318;
    buf[3] = 0;
    gte_ldrgbdir(0x66008300);
    gte_lddp(0x1000 - a2);
    q = appendNoiseSprites(p, 0x46D6, RENDER_ORIGIN_XY, RENDER_SIZE_WH);
    q[1] = 0xE1000220;
    q[0] = 0x03000000;
    q[2] = 0xE2000000;
    q[3] = 0;
    addPrims_lu((u_long *)a0, buf, q);
    return (int)(q + 4);
}

void compressOrderingTableLinks(int *base, int n)
{
    int v1;
    int a3;
    int t0;
    int *p;

    v1 = (int)(((unsigned)base << 8) >> 8);
    a3 = 0;
    t0 = 1;
    if (t0 < n) {
        p = base + 1;
        do {
            if (*p == v1) {
                a3 += 4;
            } else {
                if (a3 >= 5) {
                    p[-1] = v1 - a3;
                }
                a3 = 0;
            }
            p++;
            t0++;
            v1 += 4;
        } while (t0 < n);
    }
    if (a3 != 0) {
        base[t0 - 1] = v1 - a3;
    }
}
