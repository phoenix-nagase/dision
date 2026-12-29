#include "ace3/scene_render.h"

u16 *hitNormal;
s32 hitSurface;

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
INCLUDE_ASM(RESIDENT_ASM "/terrain_cast", castTerrainRecords);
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
INCLUDE_ASM(RESIDENT_ASM "/terrain_cast", castModelFaces);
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
