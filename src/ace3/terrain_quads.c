#include "ace3/model_draw.h"

/* Textured quads (POLY_FT4) of one terrain block, from nine-word records. A
   far quad is drawn as it is, depth-cued by its first corner; a near one goes
   to the subdivider. */
void emitTerrainFlatTexturedQuads(TerrainDraw *s)
{
    int i;
    TerrainPoint *points;
    u_long *out;
    u_long *ot;
    int n;
    s32 *rec;
    s32 *quad;
    u_int w;
    TerrainPoint *p0;
    TerrainPoint *p1;
    TerrainPoint *p2;
    TerrainPoint *p3;
    int idx;
    int c;
    int z;
    int z2;
    int op;
    u_long *link;

    i = 0;
    points = s->points;
    rec = s->list + 1;
    out = (u_long *)s->prim;
    ot = s->ot;
    n = s->list[0];
    for (; i < n; i++, rec += 9) {
        w = rec[4];
        idx = w & 0xFF;
        w >>= 8;
        p0 = &points[idx];
        idx = w & 0xFF;
        w >>= 8;
        p1 = &points[idx];
        idx = w & 0xFF;
        w >>= 8;
        p2 = &points[idx];
        p3 = &points[w];
        w = p0->sxy;
        gte_lwc2o(p1, 13, 0);
        gte_lwc2o(p2, 14, 0);
        gte_mtc2(w, 12);
        idx = p3->sxy;
        gte_nop();
        gte_nclip_b();
        z2 = p1->sz;
        if (z2 < p0->sz) {
            z2 = p0->sz;
        }
        z = p3->sz;
        if (z < p2->sz) {
            z = p2->sz;
        }
        if (z < z2) {
            z = z2;
        }
        gte_mfc2(op, 24);
        gte_mtc2(idx, 12);
        if (op <= 0) {
            gte_nclip_b();
            gte_mfc2_n(op, 24);
            if (op >= 0) {
                continue;
            }
        }
        if ((u_int)(z - 0x79) >= 0x777F) {
            continue;
        }
        z >>= 3;
        if (z >= 0x38F) {
            gte_lwc2o(p0, 8, 8);
            gte_lwc2o(rec, 6, 0x20);
            link = (u_long *)((int)ot + z * 4);
            out[2] = w;
            out[0] = *link | 0x09000000;
            *link = (u_long)out << 8 >> 8;
            gte_nop();
            gte_dpcs_b();
            w = rec[7];
            idx = rec[5];
            z = rec[6];
            out[7] = w;
            w >>= 16;
            out[3] = idx;
            out[5] = z;
            out[9] = w;
            gte_swc2o(out, 22, 4);
            gte_swc2o(out, 13, 0x10);
            gte_swc2o(out, 14, 0x18);
            gte_swc2o(out, 12, 0x20);
            out += 10;
        } else {
            quad = s->quad;
            s->otz = z;
            s->quad[0] = rec[0];
            w = rec[2];
            idx = rec[3];
            quad[2] = w;
            quad[3] = idx;
            w = rec[5];
            idx = rec[6];
            z = rec[7];
            quad[7] = z;
            quad[5] = w;
            quad[6] = idx;
            c = (rec[8] & 0xFFFFFF) | 0x3C000000;
            quad[8] = c;
            quad[9] = c;
            quad[10] = c;
            quad[11] = c;
            s->prim = (POLY_GT3 *)out;
            out = drawNearTerrainQuad(quad, s);
        }
    }
    s->prim = (POLY_GT3 *)out;
}

void emitTerrainGouraudTexturedQuads(TerrainDraw *s)
{
    int i;
    TerrainPoint *verts;
    u_long *out;
    u_long *ot;
    int n;
    s32 *rec;
    u_int w;
    TerrainPoint *p0;
    TerrainPoint *p1;
    TerrainPoint *p2;
    TerrainPoint *p3;
    int idx;
    int z;
    int z2;
    int op;
    u_long *link;

    i = 0;
    verts = s->points;
    rec = s->list + 1;
    out = (u_long *)s->prim;
    ot = s->ot;
    n = s->list[0];
    for (; i < n; i++, rec += 12) {
        w = rec[4];
        idx = w & 0xFF;
        w >>= 8;
        p0 = &verts[idx];
        idx = w & 0xFF;
        w >>= 8;
        p1 = &verts[idx];
        idx = w & 0xFF;
        w >>= 8;
        p2 = &verts[idx];
        p3 = &verts[w];
        w = p0->sxy;
        gte_lwc2o(p1, 13, 0);
        gte_lwc2o(p2, 14, 0);
        gte_mtc2(w, 12);
        idx = p3->sxy;
        gte_nop();
        gte_nclip_b();
        z2 = p1->sz;
        if (z2 < p0->sz) {
            z2 = p0->sz;
        }
        z = p3->sz;
        if (z < p2->sz) {
            z = p2->sz;
        }
        if (z < z2) {
            z = z2;
        }
        gte_mfc2(op, 24);
        gte_mtc2(idx, 12);
        idx = op; /* FAKE(var): routing the clip result through idx keeps the point indices in the retail registers */
        if (idx <= 0) {
            gte_nclip_b();
            gte_mfc2_n(op, 24);
            if (op >= 0) {
                continue;
            }
        }
        if ((u_int)(z - 0x79) >= 0x777F) {
            continue;
        }
        z >>= 3;
        if (z >= 0x38F) {
            gte_lwc2o(p0, 8, 8);
            gte_ldrgb4_rec(rec);
            out[2] = w;
            gte_nop();
            gte_dpct_b();
            link = (u_long *)((int)ot + z * 4);
            out[0] = *link | 0x0C000000;
            *link = (u_long)out << 8 >> 8;
            w = rec[7];
            idx = rec[5];
            z = rec[6];
            gte_swc2o(out, 20, 0x10);
            gte_swc2o(out, 21, 0x1C);
            gte_swc2o(out, 22, 0x28);
            out[3] = idx;
            out[6] = z;
            gte_dpcs_b();
            out[9] = w;
            w >>= 16;
            out[12] = w;
            gte_swc2o(out, 22, 4);
            gte_swc2o(out, 13, 0x14);
            gte_swc2o(out, 14, 0x20);
            gte_swc2o(out, 12, 0x2C);
            out += 13;
        } else {
            s->otz = z;
            s->prim = (POLY_GT3 *)out;
            out = drawNearTerrainQuad(rec, s);
        }
    }
    s->prim = (POLY_GT3 *)out;
}

void averageTerrainVertices(AvgS *dst, AvgS *a, AvgS *b)
{
    dst->x = (a->x + b->x) >> 1;
    dst->y = (a->y + b->y) >> 1;
    dst->z = (a->z + b->z) >> 1;
    dst->rgb = ((a->rgb & (int)0xFEFEFEFF) + (b->rgb & (int)0xFEFEFEFF)) >> 1;
    dst->uv = ((a->uv & (int)0xFEFEFEFF) + (b->uv & (int)0xFEFEFEFF)) >> 1;
}

/* Projects one textured, shaded triangle and links it unless the GTE flags
   an error. */
void emitTerrainEdgeTriangle(TerrainVertex *a, TerrainVertex *b, TerrainVertex *c, TerrainDraw *draw)
{
    int t;
    int u;
    POLY_GT3 *p;
    int flag;

    gte_ldv3(a, b, c);
    t = a->rgb;
    p = draw->prim;
    gte_rtpt_b();
    u = b->rgb;
    *(s32 *)&p->r0 = t;
    *(s32 *)&p->r1 = u;
    t = c->uv;
    u = c->rgb;
    *(u16 *)&p->u2 = t;
    *(s32 *)&p->r2 = u;
    t = a->uv;
    u = b->uv;
    *(u16 *)&p->u0 = t;
    *(u16 *)&p->u1 = u;
    t = draw->clut;
    u = draw->tpage;
    p->code = 0x34;
    p->clut = t;
    p->tpage = u;
    t = draw->otz;
    gte_cfc2_n(flag, 31);
    if (flag >= 0) {
        draw->prim++;
        p->tag = draw->ot[t] | 0x09000000;
        draw->ot[t] = (u_long)p << 8 >> 8;
        gte_swc2o(p, 12, 8);
        gte_swc2o(p, 13, 0x14);
        gte_swc2o(p, 14, 0x20);
    }
}

#define COPY(n) \
    child->c[3].w[0] = q->c[n].w[0]; \
    child->c[3].w[1] = q->c[n].w[1]; \
    child->c[3].w[2] = q->c[n].w[2]; \
    *(s32 *)&child->sxy[3] = *(s32 *)&q->sxy[n]; \
    child->sz[3] = q->sz[n]
#define SHIFT() \
    w0 = child->c[2].w[0]; \
    w1 = child->c[2].w[1]; \
    w2 = child->c[2].w[2]; \
    child->c[1].w[0] = w0; \
    child->c[1].w[1] = w1; \
    child->c[1].w[2] = w2

typedef union {
    TerrainVertex v;
    AvgS a;
    s32 w[3];
} QuadCorner;

typedef struct {
    QuadCorner c[4];
    DVECTOR sxy[4];
    s16 sz[4];
} TerrainQuad;

int subdivideTerrainQuad(s32 *quad, TerrainDraw *draw, int level, int flags)
{
    TerrainQuad *q = (TerrainQuad *)quad;
    int clip;
    TerrainQuad *child;
    POLY_GT4 *p;
    int otz;
    int i;
    int in;
    int x;
    int y;
    s16 *sz;
    int t;
    s16 z0;
    s16 z1;
    s32 c0, c1, c2, c3;
    u16 t0, t1, t2, t3;
    s32 s0, s1, s2, s3;
    s32 w0, w1, w2;

    gte_lwc2o(q, 0, 0);
    gte_lwc2o(q, 1, 4);
    gte_lwc2o(q, 2, 12);
    gte_lwc2o(q, 3, 16);
    gte_lwc2o(q, 4, 24);
    gte_lwc2o(q, 5, 28);
    clip = 0;
    child = q + 1;
    gte_rtpt_b();
    p = (POLY_GT4 *)draw->prim;
    otz = draw->otz;
    p->tpage = draw->tpage;
    p->clut = draw->clut;
    gte_stsxy3c(q->sxy);
    for (i = 0; i < 4; i++) {
        in = 0;
        x = q->sxy[i].vx;
        if (x < -0xA0) {
            clip |= 1 << i;
        } else if (x > 0xA0) {
            clip |= 0x10 << i;
        } else {
            in = 1;
        }
        y = q->sxy[i].vy;
        if (y < -RENDER_CENTER_Y) {
            clip |= 0x100 << i;
        } else if (y > RENDER_CENTER_Y) {
            clip |= 0x1000 << i;
        } else {
            in++;
        }
        if (in >= 2) {
            goto visible; /* FAKE(goto): a corner on screen bypasses the four trivial rejection tests */
        }
    }
    if ((clip & 0xF) == 0xF) {
        return 0;
    }
    if (((clip >> 4) & 0xF) == 0xF) {
        return 0;
    }
    if (((clip >> 8) & 0xF) == 0xF) {
        return 0;
    }
    if (((clip >> 12) & 0xF) == 0xF) {
        return 0;
    }
visible:
    gte_mfc2(t, 17);
    gte_sho(t, q->sz, 0);
    gte_mfc2_n(t, 18);
    gte_sho(t, q->sz, 2);
    gte_mfc2_n(t, 19);
    gte_sho(t, q->sz, 4);
    gte_nclip_b();
    z0 = q->sz[1];
    if (q->sz[1] < q->sz[0]) {
        z0 = q->sz[0];
    }
    z1 = q->sz[3];
    if (q->sz[3] < q->sz[2]) {
        z1 = q->sz[2];
    }
    if (z1 < z0) {
        z1 = z0;
    }
    i = z1;
    if (i < 0x1F) {
        return 0;
    }
    gte_mfc2(in, 24);
    gte_lwc2o(&q->sxy[3], 15, 0);
    if (in < 0) {
        in = -in;
    }
    gte_nclip_b();
    gte_mfc2_n(i, 24);
    if (i < 0) {
        i = -i;
    }
    in += i;
    if (in <= 0x13FFE && level >= 4) {
        level = 3;
    }
    if (in < 0x703F && level >= 3) {
        level = 2;
    }
    if (in < 0x307F && level >= 2) {
        level = 1;
    }
    if (in < 0x14FF && level > 0) {
        level = 0;
    }
    level--;
    if (level < 0) {
        if (flags & 1) {
            c0 = q->c[1].v.rgb;
            c1 = q->c[3].v.rgb;
            c2 = q->c[0].v.rgb;
            c3 = q->c[2].v.rgb;
            t0 = q->c[1].v.uv;
            t1 = q->c[3].v.uv;
            t2 = q->c[0].v.uv;
            t3 = q->c[2].v.uv;
            s0 = *(s32 *)&q->sxy[1];
            s1 = *(s32 *)&q->sxy[3];
            s2 = *(s32 *)&q->sxy[0];
            s3 = *(s32 *)&q->sxy[2];
        } else {
            c0 = q->c[0].v.rgb;
            c1 = q->c[1].v.rgb;
            c2 = q->c[2].v.rgb;
            c3 = q->c[3].v.rgb;
            t0 = q->c[0].v.uv;
            t1 = q->c[1].v.uv;
            t2 = q->c[2].v.uv;
            t3 = q->c[3].v.uv;
            s0 = *(s32 *)&q->sxy[0];
            s1 = *(s32 *)&q->sxy[1];
            s2 = *(s32 *)&q->sxy[2];
            s3 = *(s32 *)&q->sxy[3];
        }
        *(s32 *)&p->r0 = c0;
        *(s32 *)&p->r1 = c1;
        *(s32 *)&p->r2 = c2;
        *(s32 *)&p->r3 = c3;
        *(u16 *)&p->u0 = t0;
        *(u16 *)&p->u1 = t1;
        *(u16 *)&p->u2 = t2;
        *(u16 *)&p->u3 = t3;
        *(s32 *)&p->x0 = s0;
        *(s32 *)&p->x1 = s1;
        *(s32 *)&p->x2 = s2;
        *(s32 *)&p->x3 = s3;
        p->tag = draw->ot[otz] | 0x0C000000;
        draw->ot[otz] = (u_long)p << 8 >> 8;
        draw->prim = (POLY_GT3 *)((POLY_GT4 *)draw->prim + 1);
        return 1;
    }
    if (flags & 1) {
        averageTerrainVertices(&child->c[0].a, &q->c[0].a, &q->c[3].a);
    } else {
        averageTerrainVertices(&child->c[0].a, &q->c[1].a, &q->c[2].a);
    }
    averageTerrainVertices(&child->c[1].a, &q->c[0].a, &q->c[2].a);
    averageTerrainVertices(&child->c[2].a, &q->c[0].a, &q->c[1].a);
    COPY(0);
    if (subdivideTerrainQuad((s32 *)child, draw, level, flags + 2)) {
        emitTerrainEdgeTriangle(&q->c[0].v, &q->c[1].v, &child->c[2].v, draw);
    }
    SHIFT();
    averageTerrainVertices(&child->c[2].a, &q->c[1].a, &q->c[3].a);
    COPY(1);
    if (subdivideTerrainQuad((s32 *)child, draw, level, flags + 3)) {
        emitTerrainEdgeTriangle(&q->c[1].v, &q->c[3].v, &child->c[2].v, draw);
    }
    SHIFT();
    averageTerrainVertices(&child->c[2].a, &q->c[2].a, &q->c[3].a);
    COPY(3);
    if (subdivideTerrainQuad((s32 *)child, draw, level, flags)) {
        emitTerrainEdgeTriangle(&q->c[3].v, &q->c[2].v, &child->c[2].v, draw);
    }
    SHIFT();
    averageTerrainVertices(&child->c[2].a, &q->c[0].a, &q->c[2].a);
    COPY(2);
    if (subdivideTerrainQuad((s32 *)child, draw, level, flags + 1)) {
        emitTerrainEdgeTriangle(&q->c[2].v, &q->c[0].v, &child->c[2].v, draw);
    }
    return 1;
}

#undef COPY
#undef SHIFT

u_long *drawNearTerrainQuad(s32 *face, TerrainDraw *draw)
{
    char *rec = (char *)face;
    char *s = (char *)draw;
    char *d;
    u_int w;
    char *tbl;
    int a;
    int t;
    int h;

    *(u16 *)(s + 0x268) = *(u16 *)(rec + 0x1A);
    d = s + 0x270;
    *(u16 *)(s + 0x26A) = *(u16 *)(rec + 0x16);
    gte_lwc2o(rec, 6, 0x20);
    gte_lwc2o(rec, 20, 0x24);
    gte_lwc2o(rec, 21, 0x28);
    gte_lwc2o(rec, 22, 0x2C);
    w = *(u_int *)(rec + 0xC);
    tbl = (char *)draw->verts;
    t = w & 0xFF;
    w >>= 8;
    a = *(s32 *)(tbl + t);
    t = w & 0xFF;
    w >>= 8;
    *(u16 *)(d + 0x1C) = *(u16 *)(tbl + t);
    t = w & 0xFF;
    w >>= 8;
    *(s32 *)(d + 0x18) = a;
    a = *(s32 *)(tbl + t);
    t = *(u16 *)(tbl + w);
    w = *(u_int *)(rec + 8);
    gte_mtc2(a, 0);
    gte_mtc2(t, 1);
    *(s32 *)(d + 0x24) = a;
    *(u16 *)(d + 0x28) = t;
    gte_rtps_b();
    t = w & 0xFF;
    w >>= 8;
    a = *(s32 *)(tbl + t);
    t = w & 0xFF;
    h = *(u16 *)(tbl + t);
    w >>= 8;
    *(s32 *)(s + 0x270) = a;
    *(u16 *)(d + 4) = h;
    gte_dpct_b();
    t = w & 0xFF;
    w >>= 8;
    a = *(s32 *)(tbl + t);
    h = *(u16 *)(tbl + w);
    gte_swc2o(d, 20, 0x14);
    gte_swc2o(d, 21, 0x20);
    gte_swc2o(d, 22, 0x2C);
    *(s32 *)(d + 0xC) = a;
    *(u16 *)(d + 0x10) = h;
    gte_dpcs_b();
    a = *(s32 *)(rec + 0x1C);
    w = *(u16 *)(rec + 0x14);
    t = *(u16 *)(rec + 0x18);
    ((TerrainQuad *)d)->c[2].v.uv = a;
    a = (u_int)a >> 16;
    ((TerrainQuad *)d)->c[0].v.uv = w;
    ((TerrainQuad *)d)->c[1].v.uv = t;
    ((TerrainQuad *)d)->c[3].v.uv = a;
    gte_swc2o(d, 22, 8);
    gte_stsxy(s + 0x2AC);
    gte_stszh(s + 0x2B6);
    subdivideTerrainQuad((s32 *)d, draw, 4, 0);
    return (u_long *)draw->prim;
}
