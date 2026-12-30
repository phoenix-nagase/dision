#include "ace3/model_draw.h"

typedef struct {
    char pad0[8];
    s16 x, y, z;
    s16 padE;
    TerrainCell *node;
} TerrainRecord;

void drawFarModels(void *arg, SceneDrawScratch *scratch)
{
#define record ((TerrainRecord *)arg)
    TerrainDraw *draw = (TerrainDraw *)scratch;
    TerrainCell *node;
    int *v;
    int *q;
    unsigned long out;
    int n;
    int w0, w1, w2, w3, w4;
    unsigned int hi;
    int x, y, z;

    gte_ctc2(0x830, 21);
    gte_ctc2(0x830, 22);
    gte_ctc2(0x830, 23);
    for (; (node = record->node) != 0; arg = record + 1) {
        x = record->x;
        y = record->y;
        z = record->z;
        gte_ldtr(x, y, z);
        v = node->verts;
        out = (unsigned long)draw->points - TERRAIN_TRIPLE_BYTES;
        q = v + 1;
        n = v[0];
        w0 = v[1];
        w1 = q[1];
        w2 = q[2];
        w3 = q[3];
        w4 = q[4];
        hi = (unsigned int)w3 >> 16;
        do {
            gte_mtc2(w0, 0);
            gte_mtc2(w1, 2);
            gte_mtc2(w2, 4);
            gte_mtc2(w3, 1);
            gte_mtc2(hi, 3);
            gte_mtc2(w4, 5);
            q += 5;
            gte_rtpt_b();
            n -= 3;
            out += TERRAIN_TRIPLE_BYTES;
            w0 = q[0];
            w1 = q[1];
            w2 = q[2];
            w3 = q[3];
            w4 = q[4];
            hi = (unsigned int)w3 >> 16;
            gte_stsxyzp3(out);
        } while (n > 0);
        draw->verts = node->verts + 1;
        draw->list = node->gt4;
        emitTerrainGouraudTexturedQuads(draw);
        draw->list = node->ft4;
        emitTerrainFlatTexturedQuads(draw);
    }
}
#undef record
#undef TERRAIN_TRIPLE_BYTES

void projectVertexTriplesToScreenAndDepth(int *a0, short *a1)
{
    int n;
    short *a3;
    int w;
    int t;

    a3 = a1 - 6;
    a1 += 0x147;
    n = *a0;
    a0 += 1;
    do {
        gte_lwc2o(a0, 0, 0);
        gte_lwc2o(a0, 2, 4);
        gte_lwc2o(a0, 4, 8);
        w = a0[3];
        t = w;
        gte_lwc2o(a0, 5, 16);
        gte_mtc2(t, 1);
        t = w >> 16;
        gte_mtc2(t, 3);
        gte_rtpt();
        a0 += 5;
        n -= 3;
        a3 += 6;
        a1 += 3;
        gte_stsxy3c(a3);
        gte_mfc2_n(w, 17);
        gte_sho(w, a1, 0);
        gte_mfc2_n(w, 18);
        gte_sho(w, a1, 2);
        gte_mfc2_n(w, 19);
        gte_sho(w, a1, 4);
    } while (n > 0);
}

/* Flat textured quads from six-word records. The fourth UV shares a word with the third. */
int *emitProjectedFlatTexturedQuads(int *list, int *xy, int *words, int *table, int shift)
{
    int *out;
    int i;
    int *rec;
    int n;
    short *z;
    unsigned int indices;
    int i0, i1, i2;
    int xy0;
    int op;
    int depth;
    int *ot;

    out = words;
    i = 0;
    n = *list++;
    rec = list;
    z = (short *)(xy + 165);
    for (; i < n; i++, rec += 6) {
        indices = rec[1];
        i0 = indices & 0xFF;
        indices >>= 8;
        i1 = indices & 0xFF;
        xy0 = xy[i0];
        gte_lwc2o(&xy[i1], 13, 0);
        indices >>= 8;
        i2 = indices & 0xFF;
        gte_lwc2o(&xy[i2], 14, 0);
        indices >>= 8;
        gte_mtc2(xy0, 12);
        depth = xy[indices];
        gte_nclip_b();
        gte_mfc2(op, 24);
        gte_mtc2(depth, 12);
        if (op <= 0) {
            gte_nclip_b();
            gte_mfc2_n(op, 24);
            if (op >= 0) {
                continue;
            }
        }
        depth = (z[i0] + z[i1] + z[i2] + z[indices]) >> 2;
        depth >>= shift;
        if ((unsigned int)(depth - 0x10) >= 0x77E8) {
            continue;
        }
        ot = (int *)((depth >> 3) * 4 + (unsigned long)table);
        out[0] = *ot | 0x09000000;
        *ot = (u32)(unsigned long)out << 8 >> 8;
        words[1] = rec[2];
        words[2] = xy0;
        words[3] = rec[3];
        gte_swc2o(out, 13, 0x10);
        words[5] = rec[4];
        gte_swc2o(out, 14, 0x18);
        xy0 = rec[5];
        words[7] = xy0;
        xy0 = (unsigned int)xy0 >> 16;
        gte_swc2o(out, 12, 0x20);
        words[9] = xy0;
        words += 10;
        out += 10;
    }
    return out;
}

/* Gouraud textured quads from nine-word records. Test both windings before rejection. */
int *emitProjectedGouraudTexturedQuads(int *list, int *xy, int *words, int *table, int shift)
{
    int *out;
    int i;
    int *rec;
    int n;
    short *z;
    unsigned int indices;
    int i0, i1, i2;
    int xy0;
    int op;
    int depth;
    int *ot;

    out = words;
    i = 0;
    n = *list++;
    rec = list;
    z = (short *)(xy + 165);
    for (; i < n; i++, rec += 9) {
        indices = rec[1];
        i0 = indices & 0xFF;
        indices >>= 8;
        i1 = indices & 0xFF;
        xy0 = xy[i0];
        gte_lwc2o(&xy[i1], 13, 0);
        indices >>= 8;
        i2 = indices & 0xFF;
        gte_lwc2o(&xy[i2], 14, 0);
        indices >>= 8;
        gte_mtc2(xy0, 12);
        depth = xy[indices];
        gte_nclip_b();
        gte_mfc2(op, 24);
        gte_mtc2(depth, 12);
        if (op <= 0) {
            gte_nclip_b();
            gte_mfc2_n(op, 24);
            if (op >= 0) {
                continue;
            }
        }
        depth = (z[i0] + z[i1] + z[i2] + z[indices]) >> 2;
        depth >>= shift;
        if ((unsigned int)(depth - 0x1F) >= 0x77D9) {
            continue;
        }
        ot = (int *)((depth >> 3) * 4 + (unsigned long)table);
        out[0] = *ot | 0x0C000000;
        *ot = (u32)(unsigned long)out << 8 >> 8;
        words[1] = rec[2];
        words[2] = xy0;
        words[3] = rec[6];
        words[4] = rec[3];
        gte_swc2o(out, 13, 0x14);
        words[6] = rec[7];
        words[7] = rec[4];
        gte_swc2o(out, 14, 0x20);
        xy0 = rec[8];
        words[9] = xy0;
        xy0 = (unsigned int)xy0 >> 16;
        words[10] = rec[5];
        gte_swc2o(out, 12, 0x2C);
        words[12] = xy0;
        words += 13;
        out += 13;
    }
    return out;
}

/* The projected vertices of one model part and the packet state, as the
   quad and triangle writers below take them: the scratchpad block again
   (SceneDrawScratch), with the vertex list, the depth shift and the two tables
   drawPlainModels fills, and the depth bias and second ordering table of the
   depth-cued writers. */
typedef struct {
    u_long *ot;
    u_long *prim;
    s32 *list;
    s32 shift;
    s32 sxy[165];
    s16 sz[166];
    s32 normalsAddress;
    s16 sceneTicksLow;
    s16 bias;
    u_long *nearOt;
    AxisFilter *filter;
} PartDraw;

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(PartDraw, filter) == 0x3FC, "part control filter");
_Static_assert(__builtin_offsetof(DrawParts, models) == 0x18, "five part models");
_Static_assert(__builtin_offsetof(DrawParts, setup) == 0x9C, "part setup callback");
#endif

typedef struct {
    int pad0[5];
    int triangles;
    int quads;
} PartNode;

typedef struct {
    int f0;
    int f4;
    int lod;
    int *mesh;
    PartNode *model;
    MATRIX m;
    void (*setup)(void *);
} PartRecord;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(PartRecord) == sizeof(DrawPlain) &&
               __builtin_offsetof(PartRecord, lod) == __builtin_offsetof(DrawPlain, lod) &&
               __builtin_offsetof(PartRecord, mesh) == __builtin_offsetof(DrawPlain, mesh) &&
               __builtin_offsetof(PartRecord, model) == __builtin_offsetof(DrawPlain, model) &&
               __builtin_offsetof(PartRecord, m) == __builtin_offsetof(DrawPlain, m) &&
               __builtin_offsetof(PartRecord, setup) == __builtin_offsetof(DrawPlain, setup),
               "plain model draw record");
_Static_assert(sizeof(TerrainRecord) == sizeof(DrawFar) &&
               __builtin_offsetof(TerrainRecord, x) == __builtin_offsetof(DrawFar, x) &&
               __builtin_offsetof(TerrainRecord, y) == __builtin_offsetof(DrawFar, y) &&
               __builtin_offsetof(TerrainRecord, z) == __builtin_offsetof(DrawFar, z) &&
               __builtin_offsetof(TerrainRecord, node) == __builtin_offsetof(DrawFar, model),
               "far model draw record");
_Static_assert(__builtin_offsetof(PartDraw, normalsAddress) == 0x3F0 &&
               __builtin_offsetof(PartDraw, sceneTicksLow) == __builtin_offsetof(SceneDrawScratch, sceneTicksLow),
               "part normals and clock");
#endif

void emitPlainModelTriangles(PartDraw *);
void emitPlainModelQuads(PartDraw *);

void drawPlainModels(void *drawEntries, SceneDrawScratch *scratch)
{
#define rec ((PartRecord *)drawEntries)
    int *v;
    int *q;
    int *out;
    short *h;
    int n;
    int w0, w1, w2, w3, w4;
    unsigned int hi;
    int t;

    for (; rec->lod >= 0; drawEntries = rec + 1) {
        scratch->lodShift = (void *)rec->lod;
        gte_SetRotMatrix(&rec->m);
        gte_SetTransMatrix(&rec->m);
        if (rec->setup != 0) {
            rec->setup(scratch);
        }
        out = (int *)&scratch->outputCursor;
        v = rec->mesh;
        h = (short *)((char *)scratch + 0x29E);
        q = v + 1;
        n = v[0];
        w0 = v[1];
        w1 = q[1];
        w2 = q[2];
        w3 = q[3];
        w4 = q[4];
        hi = (unsigned int)w3 >> 16;
        do {
            gte_mtc2(w0, 0);
            gte_mtc2(w1, 2);
            gte_mtc2(w2, 4);
            gte_mtc2(w3, 1);
            gte_mtc2(hi, 3);
            gte_mtc2(w4, 5);
            q += 5;
            gte_rtpt_b();
            n -= 3;
            out += 3;
            h += 3;
            w0 = q[0];
            w1 = q[1];
            w2 = q[2];
            w3 = q[3];
            w4 = q[4];
            hi = (unsigned int)w3 >> 16;
            gte_stsxy3c(out);
            gte_mfc2_n(t, 17);
            gte_sho(t, h, 0);
            gte_mfc2_n(t, 18);
            gte_sho(t, h, 2);
            gte_mfc2_n(t, 19);
            gte_sho(t, h, 4);
        } while (n > 0);
        scratch->polygonList = rec->model->triangles;
        emitPlainModelTriangles((PartDraw *)scratch);
        scratch->polygonList = rec->model->quads;
        emitPlainModelQuads((PartDraw *)scratch);
    }
}
#undef rec

/* Gouraud textured triangles from eight-word records. Use the full MAC0 result for depth. */
void emitPlainModelTriangles(PartDraw *s)
{
    u_long *out;
    s32 *words;
    int i;
    s32 *xy;
    s32 *rec;
    int n;
    u_long *ot;
    s16 *z;
    u_int w;
    int i0;
    int i1;
    int a;
    int op, depth, slot;
    u_long *link;

    i = 0;
    xy = s->sxy;
    rec = s->list + 1;
    out = s->prim;
    n = s->list[0];
    ot = s->ot;
    z = s->sz;
    words = (s32 *)out;
    for (; i < n; i++, rec += 8) {
        w = rec[1];
        i0 = w & 0xFF;
        w >>= 8;
        i1 = w & 0xFF;
        w >>= 8;
        gte_lwc2o(&xy[i0], 12, 0);
        gte_lwc2o(&xy[i1], 13, 0);
        gte_lwc2o(&xy[w], 14, 0);
        gte_nclip();
        gte_mfc2_n(op, 24);
        if (op <= 0) {
            continue;
        }
        a = z[i0];
        i0 = z[i1];
        w = z[w];
        gte_mtc2(a, 17);
        gte_mtc2(i0, 18);
        gte_mtc2(w, 19);
        gte_avsz3();
        gte_mfc2(depth, 24);
        slot = depth >> (s->shift + 10);
        if ((u_int)(slot - 0x1F) >= 0x77D9) {
            continue;
        }
        slot = slot >> 3;
        link = ot + slot;
        out[0] = *link | 0x09000000;
        *link = (u32)(unsigned long)out << 8 >> 8;
        a = rec[2];
        i0 = rec[5];
        w = rec[3];
        words[1] = a;
        gte_swc2o(out, 12, 8);
        words[3] = i0;
        words[4] = w;
        a = rec[6];
        i0 = rec[4];
        w = rec[7];
        gte_swc2o(out, 13, 0x14);
        words[6] = a;
        words[7] = i0;
        gte_swc2o(out, 14, 0x20);
        words[9] = w;
        words += 10;
        out += 10;
    }
    s->prim = out;
}

/* Textured, shaded quads (POLY_GT4) from nine-word records: four vertex
   indices in one word, then the colour and texture words of the packet. A
   quad is kept when either of its two triangles faces the screen. */
void emitPlainModelQuads(PartDraw *s)
{
    u_long *out;
    s32 *words;
    int i;
    s32 *xy;
    s32 *rec;
    int n;
    u_long *ot;
    s16 *z;
    u_int w;
    int i0;
    int i1;
    int i2;
    int a;
    int b;
    int c;
    int op;
    u_long *link;

    i = 0;
    xy = s->sxy;
    rec = s->list + 1;
    out = s->prim;
    n = s->list[0];
    ot = s->ot;
    z = s->sz;
    words = (s32 *)out;
    for (; i < n; i++, rec += 9) {
        w = rec[1];
        i0 = w & 0xFF;
        w >>= 8;
        i1 = w & 0xFF;
        a = xy[i0];
        gte_lwc2o(&xy[i1], 13, 0);
        w >>= 8;
        i2 = w & 0xFF;
        gte_lwc2o(&xy[i2], 14, 0);
        w >>= 8;
        gte_mtc2(a, 12);
        c = xy[w];
        gte_nclip_b();
        gte_mfc2(op, 24);
        gte_mtc2(c, 12);
        if (op <= 0) {
            gte_nclip_b();
            gte_mfc2_n(op, 24);
            if (op >= 0) {
                continue;
            }
        }
        c = (z[i0] + z[i1] + z[i2] + z[w]) >> 2;
        c >>= s->shift;
        if ((u_int)(c - 0x1F) >= 0x77D9) {
            continue;
        }
        link = (u_long *)((int)ot + (c >> 3) * 4);
        out[0] = *link | 0x0C000000;
        *link = (u_long)out << 8 >> 8;
        b = rec[2];
        c = rec[6];
        words[2] = a;
        words[1] = b;
        words[3] = c;
        a = rec[3];
        b = rec[7];
        c = rec[4];
        words[4] = a;
        gte_swc2o(out, 13, 0x14);
        words[6] = b;
        words[7] = c;
        gte_swc2o(out, 14, 0x20);
        a = rec[8];
        b = rec[5];
        words[9] = a;
        a = (u_int)a >> 16;
        words[10] = b;
        gte_swc2o(out, 12, 0x2C);
        words[12] = a;
        words += 13;
        out += 13;
    }
    s->prim = out;
}

void emitDepthCuedPartTriangles(PartDraw *s)
{
    u_long *out;
    s32 *words;
    int i;
    s32 *xy;
    s16 *z;
    s32 *rec;
    int n;
    u_long *ot;
    u_int w;
    int i0;
    int i1;
    int a;
    int op;
    u_long *link;

    i = 0;
    xy = s->sxy;
    z = s->sz;
    rec = s->list + 1;
    out = s->prim;
    ot = s->nearOt;
    n = s->list[0];
    words = (s32 *)out;
    for (; i < n; i++, rec += 8) {
        w = rec[1];
        i0 = w & 0xFF;
        w >>= 8;
        i1 = w & 0xFF;
        w >>= 8;
        gte_lwc2o(&xy[i0], 12, 0);
        gte_lwc2o(&xy[i1], 13, 0);
        gte_lwc2o(&xy[w], 14, 0);
        gte_nclip();
        gte_mfc2(op, 24);
        gte_nop();
        if (op <= 0) {
            continue;
        }
        a = z[i0];
        i0 = z[w];
        op = z[i1];
        gte_mtc2(a, 17);
        gte_mtc2(op, 18);
        gte_mtc2(i0, 19);
        gte_avsz3();
        gte_mfc2(w, 24);
        i0 = (int)w >> (s->shift + 10);
        w = s->bias;
        op = i0 + 4;
        i0 = op - w;
        if ((u_int)(i0 + 0x4B) >= 0x98) {
            continue;
        }
        link = (u_long *)((int)ot + (i0 >> 2) * 4);
        out[0] = *link | 0x09000000;
        *link = (u_long)out << 8 >> 8;
        gte_swc2o(out, 12, 8);
        gte_swc2o(out, 13, 0x14);
        gte_swc2o(out, 14, 0x20);
        a = rec[2];
        gte_mtc2(a, 6);
        gte_mtc2(a, 20);
        gte_lwc2o(rec, 21, 0xC);
        gte_lwc2o(rec, 22, 0x10);
        gte_nop();
        gte_nop();
        gte_dpct_b();
        words[3] = rec[5];
        words[6] = rec[6];
        words[9] = rec[7];
        gte_swc2o(out, 20, 4);
        gte_swc2o(out, 21, 0x10);
        gte_swc2o(out, 22, 0x1C);
        words += 10;
        out += 10;
    }
    s->prim = out;
}

/* Textured quads (POLY_GT4) with depth-cued colours: the first colour through
   DPCS, the other three through DPCT. Linked into the near table by the
   biased average depth. */
void emitDepthCuedPartQuads(PartDraw *s)
{
    u_long *out;
    s32 *words;
    int i;
    s32 *xy;
    s16 *z;
    s32 *rec;
    int n;
    u_long *ot;
    u_int w;
    int i0;
    int i1;
    int i2;
    int a;
    int d;
    int op;
    u_long *link;
    int bias;
    int sum;

    i = 0;
    xy = s->sxy;
    z = s->sz;
    rec = s->list + 1;
    out = s->prim;
    ot = s->nearOt;
    n = s->list[0];
    words = (s32 *)out;
    for (; i < n; i++, rec += 9) {
        w = rec[1];
        i0 = w & 0xFF;
        w >>= 8;
        i1 = w & 0xFF;
        a = xy[i0];
        gte_lwc2o(&xy[i1], 13, 0);
        w >>= 8;
        i2 = w & 0xFF;
        gte_lwc2o(&xy[i2], 14, 0);
        w >>= 8;
        gte_mtc2(a, 12);
        d = xy[w];
        gte_nclip_b();
        gte_mfc2(op, 24);
        gte_mtc2(d, 12);
        if (op <= 0) {
            gte_nclip_b();
            gte_mfc2_n(op, 24);
            if (op >= 0) {
                continue;
            }
        }
        d = z[i0] + z[i1] + z[i2] + z[w];
        d >>= 2;
        d >>= s->shift;
        bias = s->bias;
        sum = d + 4;
        d = sum - bias;
        if ((u_int)(d + 0x4B) >= 0x98) {
            continue;
        }
        link = (u_long *)((int)ot + (d >> 2) * 4);
        out[0] = *link | 0x0C000000;
        *link = (u_long)out << 8 >> 8;
        words[2] = a;
        gte_swc2o(out, 13, 0x14);
        gte_swc2o(out, 14, 0x20);
        gte_swc2o(out, 12, 0x2C);
        gte_lwc2o(rec, 6, 8);
        gte_dpcs();
        words[3] = rec[6];
        words[6] = rec[7];
        gte_swc2o(out, 22, 4);
        gte_lwc2o(rec, 20, 0xC);
        gte_lwc2o(rec, 21, 0x10);
        gte_lwc2o(rec, 22, 0x14);
        gte_nop();
        gte_nop();
        gte_dpct_b();
        a = rec[8];
        words[9] = a;
        words[12] = (u_int)a >> 16;
        gte_swc2o(out, 20, 0x10);
        gte_swc2o(out, 21, 0x1C);
        gte_swc2o(out, 22, 0x28);
        words += 13;
        out += 13;
    }
    s->prim = out;
}

void emitLitPartTriangles(PartDraw *s)
{
    u_long *out;
    s32 *words;
    int i;
    s32 *xy;
    s16 *z;
    s32 *rec;
    int n;
    u_long *ot;
    int normals;
    u_int w;
    int i0;
    int i1;
    int d;
    int op;
    u_long *link;
    int bias;

    xy = s->sxy;
    z = s->sz;
    out = s->prim;
    rec = s->list + 1;
    ot = s->nearOt;
    normals = s->normalsAddress;
    n = s->list[0];
    gte_mtc2(0x34808080, 6);
    words = (s32 *)out;
    for (i = 0; i < n; i++, rec += 6) {
        w = rec[1];
        i0 = w & 0xFF;
        w >>= 8;
        i1 = w & 0xFF;
        w >>= 8;
        gte_lwc2o(&xy[i0], 12, 0);
        gte_lwc2o(&xy[i1], 13, 0);
        gte_lwc2o(&xy[w], 14, 0);
        gte_nclip();
        gte_mfc2_n(op, 24);
        if (op <= 0) {
            continue;
        }
        i0 = z[i0];
        i1 = z[i1];
        d = z[w];
        gte_mtc2(i0, 17);
        gte_mtc2(i1, 18);
        gte_mtc2(d, 19);
        gte_avsz3();
        gte_mfc2(d, 24);
        bias = s->bias;
        d >>= s->shift + 10;
        d -= bias;
        if ((u_int)(d + 0x4B) >= 0x98) {
            continue;
        }
        i0 = normals + ((u8 *)rec)[8] * 8;
        i1 = normals + ((u8 *)rec)[9] * 8;
        w = normals + ((u8 *)rec)[10] * 8;
        gte_ldv3(i0, i1, w);
        gte_nct();
        link = (u_long *)((int)ot + (d >> 2) * 4);
        out[0] = *link | 0x09000000;
        *link = (u_long)out << 8 >> 8;
        i1 = rec[3];
        i0 = rec[4];
        d = rec[5];
        words[3] = i1;
        words[6] = i0;
        words[9] = d;
        gte_stsxy3_gt3(out);
        gte_strgb3_gt3(out);
        words += 10;
        out += 10;
    }
    s->prim = out;
}

void emitLitPartQuads(PartDraw *s)
{
    u_long *out;
    s32 *words;
    int i;
    s32 *xy;
    s16 *z;
    s32 *rec;
    int n;
    u_long *ot;
    int normals;
    u_int w;
    int i0;
    int i1;
    int i2;
    int a;
    int d;
    int op;
    u_long *link;
    int bias;
    int t;

    xy = s->sxy;
    z = s->sz;
    out = s->prim;
    rec = s->list + 1;
    ot = s->nearOt;
    normals = s->normalsAddress;
    n = s->list[0];
    gte_mtc2(0x3C808080, 6);
    words = (s32 *)out;
    for (i = 0; i < n; i++, rec += 6) {
        w = rec[1];
        i0 = w & 0xFF;
        w >>= 8;
        i1 = w & 0xFF;
        a = xy[i0];
        gte_lwc2o(&xy[i1], 13, 0);
        w >>= 8;
        i2 = w & 0xFF;
        gte_lwc2o(&xy[i2], 14, 0);
        w >>= 8;
        gte_mtc2(a, 12);
        d = xy[w];
        gte_nclip_b();
        gte_mfc2(op, 24);
        gte_mtc2(d, 12);
        if (op <= 0) {
            gte_nclip_b();
            gte_mfc2_n(op, 24);
            if (op >= 0) {
                continue;
            }
        }
        d = (z[i0] + z[i1] + z[i2] + z[w]) >> 2;
        d >>= s->shift;
        bias = s->bias;
        d -= bias;
        if ((u_int)(d + 0x4B) >= 0x98) {
            continue;
        }
        i0 = normals + ((u8 *)rec)[8] * 8;
        gte_ldv0(i0);
        gte_ncs();
        i1 = normals + ((u8 *)rec)[9] * 8;
        i2 = normals + ((u8 *)rec)[10] * 8;
        w = normals + ((u8 *)rec)[11] * 8;
        gte_ldv2(w);
        gte_ldv1(i2);
        gte_swc2o(out, 22, 4);
        gte_ldv0(i1);
        gte_nct();
        link = (u_long *)((int)ot + (d >> 2) * 4);
        out[0] = *link | 0x0C000000;
        *link = (u_long)out << 8 >> 8;
        d = rec[3];
        words[2] = a;
        words[3] = d;
        t = rec[4];
        a = rec[5];
        words[9] = a;
        a = (u_int)a >> 16;
        words[6] = t;
        words[12] = a;
        gte_stsxy3_gt4q(out);
        gte_swc2o(out, 20, 0x10);
        gte_swc2o(out, 21, 0x1C);
        gte_swc2o(out, 22, 0x28);
        words += 13;
        out += 13;
    }
    s->prim = out;
}

/* The five-part renderer uses the lists following the model header. */
typedef struct {
    DrawModel model;
    s32 normals;
    s32 *triangles;
    s32 *quads;
} PartPrims;

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(PartPrims, normals) == 0x10 &&
               __builtin_offsetof(PartPrims, triangles) == 0x14 &&
               __builtin_offsetof(PartPrims, quads) == 0x18, "part lists");
_Static_assert(__builtin_offsetof(PartDraw, sxy) == 0x10 &&
               __builtin_offsetof(PartDraw, sz) == 0x2A4, "projection buffers");
#endif

void drawModelParts(DrawParts *entry, SceneDrawScratch *work)
{
#define draw ((PartDraw *)work)
    u_long *ot;
    u_long *link;
    s32 depth;
    s32 i;
    PartPrims *prims;
    s32 *src;
    s32 n;
    char *sxy;
    char *sz;
    s32 z;
    s32 t;
    s32 *v;
    s32 u;
    s32 packedZ;
    s32 r;
    s32 g;
    s32 b;
    s32 dp;

    for (; entry->lod >= 0; entry++) {
        ot = draw->prim;
        draw->prim = ot + 0x27;
        ClearOTagR(ot, 0x27);
        depth = entry->depth;
        draw->bias = depth;
        if (depth >= 0x1F && depth < 0x77F8) {
            depth >>= 3;
            link = &draw->ot[depth];
            addPrims(link, &ot[0x26], ot);
        }
        draw->shift = entry->lod;
        draw->nearOt = ot + 0x13;
        gte_SetRotMatrix(&entry->m);
        gte_SetTransMatrix(&entry->m);
        gte_SetLightMatrix(&entry->m2);
        if ((draw->filter = entry->filter) != 0 && entry->setup != 0) {
            entry->setup(draw);
        }
        for (i = 0; i < 5; i++) {
            /* The first triple advances both cursors to the start of the tables. */
            sxy = (char *)draw + 4;
            sz = (char *)draw + 0x29E;
            v = entry->vertices[i];
            prims = (PartPrims *)entry->models[i];
            src = v + 1;
            n = v[0];
            do {
                gte_lwc2o(src, 0, 0);
                gte_lwc2o(src, 2, 4);
                gte_lwc2o(src, 4, 8);
                packedZ = src[3];
                t = packedZ;
                gte_lwc2o(src, 5, 16);
                gte_mtc2(t, 1);
                t = packedZ >> 16;
                gte_mtc2(t, 3);
                gte_rtpt();
                src += 5;
                n -= 3;
                sxy += 12;
                sz += 6;
                gte_stsxy3c(sxy);
                gte_mfc2_n(z, 17);
                gte_sho(z, sz, 0);
                gte_mfc2_n(z, 18);
                gte_sho(z, sz, 2);
                gte_mfc2_n(z, 19);
                gte_sho(z, sz, 4);
            } while (n > 0);
            if (i != 0) {
                draw->normalsAddress = prims->normals;
                draw->list = prims->triangles;
                emitLitPartTriangles(draw);
                draw->list = prims->quads;
                emitLitPartQuads(draw);
            } else {
                gte_cfc2(r, 13);
                gte_cfc2(g, 14);
                gte_cfc2(b, 15);
                r >>= 2;
                g >>= 2;
                b >>= 2;
                gte_ctc2(r, 21);
                gte_ctc2(g, 22);
                gte_ctc2(b, 23);
                if (draw->filter != 0) {
                    dp = draw->filter->throttle;
                    if (dp < 0x800) {
                        dp = 0x1000 - (dp >> 2);
                    } else {
                        dp -= 0x800;
                        dp = 0xE00 - ((dp << 1) - (dp >> 2));
                    }
                    if (draw->sceneTicksLow & 1) {
                        u = dp + 8;
                        dp = u + (dp >> 5);
                    }
                } else {
                    dp = 0xE00;
                }
                gte_lddp(dp);
                draw->list = prims->triangles;
                emitDepthCuedPartTriangles(draw);
                draw->list = prims->quads;
                emitDepthCuedPartQuads(draw);
            }
        }
    }
#undef draw
}
