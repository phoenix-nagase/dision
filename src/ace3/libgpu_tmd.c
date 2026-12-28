#include "common.h"
#include "psyq/string.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/libspu.h"
#include "psyq/libpress.h"
#include "sdk_internal.h"

int parseTimImage(u_long *p, TIM_IMAGE *out);   /* get_tim_addr */
int resolveTmdObjectTables(int *a, int i, int *out_prim, int *out_vert, int *out_norm);   /* get_tmd_addr */
extern u_long *timCursor;   /* gpu_tim_addr */
extern int tmdNormals;   /* gpu_tmd_norm */
extern int tmdPrimitiveCount;   /* gpu_tmd_nprim */
extern int tmdPrimitives;   /* gpu_tmd_prim */
extern int tmdVertices;   /* gpu_tmd_vert */
int unpackTmdPacket(TmdPacket *s, TMD_PRIM *d);   /* unpack_packet */

int OpenTIM(u_long *addr) {
    timCursor = addr;
    return 0;
}

/* Describes the TIM at the read address in *timimg and moves the address
   past it; 0 if there is no TIM there. */
TIM_IMAGE *ReadTIM(TIM_IMAGE *timimg)
{
    int size;

    if ((size = parseTimImage(timCursor, timimg)) == -1)
        return 0;
    timCursor += size;
    return timimg;
}

/* Passes its own two arguments straight through and adds three pointers. */
int OpenTMD(u_long *a, int b) {
    return tmdPrimitiveCount = resolveTmdObjectTables((int *)a, b, &tmdPrimitives, &tmdVertices, &tmdNormals);
}

/* Unpacks the next primitive of the open TMD object into *tmdprim, with its
   vertices and normals looked up in the object's tables; 0 for a type it
   does not read. */
TMD_PRIM *ReadTMD(TMD_PRIM *tmdprim)
{
    int r;
    SVECTOR *n;
    SVECTOR *v;

    r = unpackTmdPacket((TmdPacket *)tmdPrimitives, tmdprim);
    if (r < 0)
        return 0;

    /* tmdVertices / tmdNormals are declared int in scope; they hold pointers,
       so they are fetched and re-used through local pointer variables. */
    v = (SVECTOR *)tmdVertices;
    n = (SVECTOR *)tmdNormals;

    tmdprim->v_ofs = v;
    tmdprim->n_ofs = n;

    tmdprim->n0.vx = n[tmdprim->norm0].vx;
    tmdprim->n0.vy = n[tmdprim->norm0].vy;
    tmdprim->n0.vz = n[tmdprim->norm0].vz;
    tmdprim->n1.vx = n[tmdprim->norm1].vx;
    tmdprim->n1.vy = n[tmdprim->norm1].vy;
    tmdprim->n1.vz = n[tmdprim->norm1].vz;
    tmdprim->n2.vx = n[tmdprim->norm2].vx;
    tmdprim->n2.vy = n[tmdprim->norm2].vy;
    tmdprim->n2.vz = n[tmdprim->norm2].vz;

    tmdPrimitives = tmdPrimitives + r;

    tmdprim->n3.vx = n[tmdprim->norm3].vx;
    tmdprim->n3.vy = n[tmdprim->norm3].vy;
    tmdprim->n3.vz = n[tmdprim->norm3].vz;

    tmdprim->x0.vx = v[tmdprim->vert0].vx;
    tmdprim->x0.vy = v[tmdprim->vert0].vy;
    tmdprim->x0.vz = v[tmdprim->vert0].vz;
    tmdprim->x1.vx = v[tmdprim->vert1].vx;
    tmdprim->x1.vy = v[tmdprim->vert1].vy;
    tmdprim->x1.vz = v[tmdprim->vert1].vz;
    tmdprim->x2.vx = v[tmdprim->vert2].vx;
    tmdprim->x2.vy = v[tmdprim->vert2].vy;
    tmdprim->x2.vz = v[tmdprim->vert2].vz;
    tmdprim->x3.vx = v[tmdprim->vert3].vx;
    tmdprim->x3.vy = v[tmdprim->vert3].vy;
    tmdprim->x3.vz = v[tmdprim->vert3].vz;

    return tmdprim;
}

extern int printf(const char *, ...);

int parseTimImage(u_long *p, TIM_IMAGE *out)
{
    u_long clutSize, imageSize;

    if (*p++ != 0x10)
        return -1;
    out->mode = *p++;
    if (GetGraphDebug() == 2)
        printf("id  =%08x\n", 0x10);
    if (GetGraphDebug() == 2)
        printf("mode=%08x\n", (unsigned)out->mode);
    if (GetGraphDebug() == 2)
        printf("timaddr=%08x\n", (unsigned)p);

    if (out->mode & 8) {
        clutSize = *p >> 2;
        out->crect = (RECT *)(p + 1);
        out->caddr = p + 3;
        p += clutSize;
    } else {
        clutSize = 0;
        out->crect = 0;
        out->caddr = 0;
    }
    /* Include the two header words in the image size. */
    imageSize = (*p >> 2) + 2;
    out->prect = (RECT *)(p + 1);
    out->paddr = p + 3;
    return clutSize + imageSize;
}

/* FAKE(var): The fifth argument stays on the stack until the normal table is resolved. */
int resolveTmdObjectTables(int *tmd, int obj, int *prim, int *vert, int *volatile norm)
{
    TmdObject *base = (TmdObject *)(tmd + 3);

    if (GetGraphDebug() == 2)
        printf("analizing TMD...\n");
    if (GetGraphDebug() == 2)
        printf("\tid=%08X, flags=%d, nobj=%d, objid=%d\n", tmd[0], tmd[1], tmd[2], obj);
    if (GetGraphDebug() == 2)
        printf("\tvert=%08X, nvert=%d\n", base[obj].vert_top, base[obj].n_vert);
    if (GetGraphDebug() == 2)
        printf("\tnorm=%08X, nnorm=%d\n", base[obj].normal_top, base[obj].n_normal);
    if (GetGraphDebug() == 2)
        printf("\tprim=%08X, nprim=%d\n", base[obj].prim_top, base[obj].n_prim);

    *vert = (int)base + base[obj].vert_top;
    *norm = (int)base + base[obj].normal_top;
    *prim = (int)base + base[obj].prim_top;
    return base[obj].n_prim;
}

const char tmdLabelF3L[] = "F3L ";
const char tmdLabelG3L[] = "G3L ";
const char tmdLabelFT3L[] = "FT3L ";
const char tmdLabelGT3L[] = "GT3L ";
const char tmdLabelF3[] = "F3 ";
const char tmdLabelG3[] = "G3 ";
const char tmdLabelFT3[] = "FT3 ";
const char tmdLabelGT3[] = "GT3 ";
const char tmdLabelF4L[] = "F4L ";
const char tmdLabelG4L[] = "G4L ";
const char tmdLabelFT4L[] = "FT4L ";
const char tmdLabelGT4L[] = "GT4L ";
const char tmdLabelF4[] = "F4 ";
const char tmdLabelG4[] = "G4 ";
const char tmdLabelFT4[] = "FT4 ";
const char tmdLabelGT4[] = "GT4 ";
const char tmdUnsupportedFormat[] = "unsupported type (%08x)\n";

int unpackTmdPacket(TmdPacket *s, TMD_PRIM *d)
{
    const unsigned typeMask = 0xFDFFFFFF;
    const unsigned maskHigh = typeMask & 0xFFFF0000;
    unsigned id, mask;

    /* The two keys for each layout differ in bit 17. Ignore bit 25 for
       dispatch, but keep the full packet header in the result. */
    memset(d, 0, sizeof(*d));
    d->id = s->id;
    id = d->id & typeMask;

    /* FAKE(goto): Keep one handler per layout. On a miss the final
       comparison frees v0 for the high half in the branch delay slot. */
#define TMD_LAST(key, kind) do { \
    if (id == (key)) goto kind; \
    mask = maskHigh; \
    goto unsupported; \
} while (0)

    if (id == 0x2D030709) goto FT4;
    if (id <= 0x2D030709) {
        if (id == 0x25030607) goto FT3;
        if (id <= 0x25030607) {
            if (id == 0x21030304) goto F3;
            if (id <= 0x21030304) {
                if (id == 0x20020304) goto F3L;
                if (id <= 0x20020304) {
                    TMD_LAST(0x20000304, F3L);
                } else {
                    TMD_LAST(0x21010304, F3);
                }
            } else {
                if (id == 0x24020507) goto FT3L;
                if (id <= 0x24020507) {
                    TMD_LAST(0x24000507, FT3L);
                } else {
                    TMD_LAST(0x25010607, FT3);
                }
            }
        } else {
            if (id == 0x29030305) goto F4;
            if (id <= 0x29030305) {
                if (id == 0x28020405) goto F4L;
                if (id <= 0x28020405) {
                    TMD_LAST(0x28000405, F4L);
                } else {
                    TMD_LAST(0x29010305, F4);
                }
            } else {
                if (id == 0x2C020709) goto FT4L;
                if (id <= 0x2C020709) {
                    TMD_LAST(0x2C000709, FT4L);
                } else {
                    TMD_LAST(0x2D010709, FT4);
                }
            }
        }
    } else {
        if (id == 0x35030809) goto GT3;
        if (id <= 0x35030809) {
            if (id == 0x31030506) goto G3;
            if (id <= 0x31030506) {
                if (id == 0x30020406) goto G3L;
                if (id <= 0x30020406) {
                    TMD_LAST(0x30000406, G3L);
                } else {
                    TMD_LAST(0x31010506, G3);
                }
            } else {
                if (id == 0x34020609) goto GT3L;
                if (id <= 0x34020609) {
                    TMD_LAST(0x34000609, GT3L);
                } else {
                    TMD_LAST(0x35010809, GT3);
                }
            }
        } else {
            if (id == 0x39030608) goto G4;
            if (id <= 0x39030608) {
                if (id == 0x38020508) goto G4L;
                if (id <= 0x38020508) {
                    TMD_LAST(0x38000508, G4L);
                } else {
                    TMD_LAST(0x39010608, G4);
                }
            } else {
                if (id == 0x3C02080C) goto GT4L;
                if (id <= 0x3C02080C) {
                    TMD_LAST(0x3C00080C, GT4L);
                } else {
                    if (id == 0x3D010A0C) goto GT4;
                    TMD_LAST(0x3D030A0C, GT4);
                }
            }
        }
    }
#undef TMD_LAST

F3L:
    if (GetGraphDebug() == 2)
        printf(tmdLabelF3L);
    d->r0 = s->f3l.r0;
    d->g0 = s->f3l.g0;
    d->b0 = s->f3l.b0;
    d->r1 = s->f3l.r0;
    d->g1 = s->f3l.g0;
    d->b1 = s->f3l.b0;
    d->r2 = s->f3l.r0;
    d->g2 = s->f3l.g0;
    d->b2 = s->f3l.b0;
    d->vert0 = s->f3l.vert0;
    d->vert1 = s->f3l.vert1;
    d->vert2 = s->f3l.vert2;
    d->norm0 = s->f3l.norm0;
    d->norm1 = s->f3l.norm0;
    d->norm2 = s->f3l.norm0;
    return sizeof(s->f3l);

G3L:
    if (GetGraphDebug() == 2)
        printf(tmdLabelG3L);
    d->r0 = s->g3l.r0;
    d->g0 = s->g3l.g0;
    d->b0 = s->g3l.b0;
    d->r1 = s->g3l.r0;
    d->g1 = s->g3l.g0;
    d->b1 = s->g3l.b0;
    d->r2 = s->g3l.r0;
    d->g2 = s->g3l.g0;
    d->b2 = s->g3l.b0;
    d->vert0 = s->g3l.vert0;
    d->vert1 = s->g3l.vert1;
    d->vert2 = s->g3l.vert2;
    d->norm0 = s->g3l.norm0;
    d->norm1 = s->g3l.norm1;
    d->norm2 = s->g3l.norm2;
    return sizeof(s->g3l);

FT3L:
    if (GetGraphDebug() == 2)
        printf(tmdLabelFT3L);
    d->tpage = s->ft3l.tpage;
    d->clut = s->ft3l.clut;
    d->u0 = s->ft3l.u0;
    d->v0 = s->ft3l.v0;
    d->u1 = s->ft3l.u1;
    d->v1 = s->ft3l.v1;
    d->u2 = s->ft3l.u2;
    d->v2 = s->ft3l.v2;
    d->vert0 = s->ft3l.vert0;
    d->vert1 = s->ft3l.vert1;
    d->vert2 = s->ft3l.vert2;
    d->norm0 = s->ft3l.norm0;
    d->norm1 = s->ft3l.norm0;
    d->norm2 = s->ft3l.norm0;
    return sizeof(s->ft3l);

GT3L:
    if (GetGraphDebug() == 2)
        printf(tmdLabelGT3L);
    d->tpage = s->gt3l.tpage;
    d->clut = s->gt3l.clut;
    d->u0 = s->gt3l.u0;
    d->v0 = s->gt3l.v0;
    d->u1 = s->gt3l.u1;
    d->v1 = s->gt3l.v1;
    d->u2 = s->gt3l.u2;
    d->v2 = s->gt3l.v2;
    d->vert0 = s->gt3l.vert0;
    d->vert1 = s->gt3l.vert1;
    d->vert2 = s->gt3l.vert2;
    d->norm0 = s->gt3l.norm0;
    d->norm1 = s->gt3l.norm1;
    d->norm2 = s->gt3l.norm2;
    return sizeof(s->gt3l);

F3:
    if (GetGraphDebug() == 2)
        printf(tmdLabelF3);
    d->r0 = s->f3.r0;
    d->g0 = s->f3.g0;
    d->b0 = s->f3.b0;
    d->r1 = s->f3.r0;
    d->g1 = s->f3.g0;
    d->b1 = s->f3.b0;
    d->r2 = s->f3.r0;
    d->g2 = s->f3.g0;
    d->b2 = s->f3.b0;
    d->vert0 = s->f3.vert0;
    d->vert1 = s->f3.vert1;
    d->vert2 = s->f3.vert2;
    return sizeof(s->f3);

G3:
    if (GetGraphDebug() == 2)
        printf(tmdLabelG3);
    d->r0 = s->g3.r0;
    d->g0 = s->g3.g0;
    d->b0 = s->g3.b0;
    d->r1 = s->g3.r1;
    d->g1 = s->g3.g1;
    d->b1 = s->g3.b1;
    d->r2 = s->g3.r2;
    d->g2 = s->g3.g2;
    d->b2 = s->g3.b2;
    d->vert0 = s->g3.vert0;
    d->vert1 = s->g3.vert1;
    d->vert2 = s->g3.vert2;
    return sizeof(s->g3);

FT3:
    if (GetGraphDebug() == 2)
        printf(tmdLabelFT3);
    d->tpage = s->ft3.tpage;
    d->clut = s->ft3.clut;
    d->u0 = s->ft3.u0;
    d->v0 = s->ft3.v0;
    d->u1 = s->ft3.u1;
    d->v1 = s->ft3.v1;
    d->u2 = s->ft3.u2;
    d->v2 = s->ft3.v2;
    d->r0 = s->ft3.r0;
    d->g0 = s->ft3.g0;
    d->b0 = s->ft3.b0;
    d->r1 = s->ft3.r0;
    d->g1 = s->ft3.g0;
    d->b1 = s->ft3.b0;
    d->r2 = s->ft3.r0;
    d->g2 = s->ft3.g0;
    d->b2 = s->ft3.b0;
    d->vert0 = s->ft3.vert0;
    d->vert1 = s->ft3.vert1;
    d->vert2 = s->ft3.vert2;
    return sizeof(s->ft3);

GT3:
    if (GetGraphDebug() == 2)
        printf(tmdLabelGT3);
    d->tpage = s->gt3.tpage;
    d->clut = s->gt3.clut;
    d->u0 = s->gt3.u0;
    d->v0 = s->gt3.v0;
    d->u1 = s->gt3.u1;
    d->v1 = s->gt3.v1;
    d->u2 = s->gt3.u2;
    d->v2 = s->gt3.v2;
    d->vert0 = s->gt3.vert0;
    d->vert1 = s->gt3.vert1;
    d->vert2 = s->gt3.vert2;
    d->r0 = s->gt3.r0;
    d->g0 = s->gt3.g0;
    d->b0 = s->gt3.b0;
    d->r1 = s->gt3.r1;
    d->g1 = s->gt3.g1;
    d->b1 = s->gt3.b1;
    d->r2 = s->gt3.r2;
    d->g2 = s->gt3.g2;
    d->b2 = s->gt3.b2;
    return sizeof(s->gt3);

F4L:
    if (GetGraphDebug() == 2)
        printf(tmdLabelF4L);
    d->r0 = s->f4l.r0;
    d->g0 = s->f4l.g0;
    d->b0 = s->f4l.b0;
    d->r1 = s->f4l.r0;
    d->g1 = s->f4l.g0;
    d->b1 = s->f4l.b0;
    d->r2 = s->f4l.r0;
    d->g2 = s->f4l.g0;
    d->b2 = s->f4l.b0;
    d->r3 = s->f4l.r0;
    d->g3 = s->f4l.g0;
    d->b3 = s->f4l.b0;
    d->vert0 = s->f4l.vert0;
    d->vert1 = s->f4l.vert1;
    d->vert2 = s->f4l.vert2;
    d->vert3 = s->f4l.vert3;
    d->norm0 = s->f4l.norm0;
    d->norm1 = s->f4l.norm0;
    d->norm2 = s->f4l.norm0;
    d->norm3 = s->f4l.norm0;
    return sizeof(s->f4l);

G4L:
    if (GetGraphDebug() == 2)
        printf(tmdLabelG4L);
    d->r0 = s->g4l.r0;
    d->g0 = s->g4l.g0;
    d->b0 = s->g4l.b0;
    d->r1 = s->g4l.r0;
    d->g1 = s->g4l.g0;
    d->b1 = s->g4l.b0;
    d->r2 = s->g4l.r0;
    d->g2 = s->g4l.g0;
    d->b2 = s->g4l.b0;
    d->r3 = s->g4l.r0;
    d->g3 = s->g4l.g0;
    d->b3 = s->g4l.b0;
    d->vert0 = s->g4l.vert0;
    d->vert1 = s->g4l.vert1;
    d->vert2 = s->g4l.vert2;
    d->vert3 = s->g4l.vert3;
    d->norm0 = s->g4l.norm0;
    d->norm1 = s->g4l.norm1;
    d->norm2 = s->g4l.norm2;
    d->norm3 = s->g4l.norm3;
    return sizeof(s->g4l);

FT4L:
    if (GetGraphDebug() == 2)
        printf(tmdLabelFT4L);
    d->tpage = s->ft4l.tpage;
    d->clut = s->ft4l.clut;
    d->u0 = s->ft4l.u0;
    d->v0 = s->ft4l.v0;
    d->u1 = s->ft4l.u1;
    d->v1 = s->ft4l.v1;
    d->u2 = s->ft4l.u2;
    d->v2 = s->ft4l.v2;
    d->u3 = s->ft4l.u3;
    d->v3 = s->ft4l.v3;
    d->vert0 = s->ft4l.vert0;
    d->vert1 = s->ft4l.vert1;
    d->vert2 = s->ft4l.vert2;
    d->vert3 = s->ft4l.vert3;
    d->norm0 = s->ft4l.norm0;
    d->norm1 = s->ft4l.norm0;
    d->norm2 = s->ft4l.norm0;
    d->norm3 = s->ft4l.norm0;
    return sizeof(s->ft4l);

GT4L:
    if (GetGraphDebug() == 2)
        printf(tmdLabelGT4L);
    d->tpage = s->gt4l.tpage;
    d->clut = s->gt4l.clut;
    d->u0 = s->gt4l.u0;
    d->v0 = s->gt4l.v0;
    d->u1 = s->gt4l.u1;
    d->v1 = s->gt4l.v1;
    d->u2 = s->gt4l.u2;
    d->v2 = s->gt4l.v2;
    d->u3 = s->gt4l.u3;
    d->v3 = s->gt4l.v3;
    d->vert0 = s->gt4l.vert0;
    d->vert1 = s->gt4l.vert1;
    d->vert2 = s->gt4l.vert2;
    d->vert3 = s->gt4l.vert3;
    d->norm0 = s->gt4l.norm0;
    d->norm1 = s->gt4l.norm1;
    d->norm2 = s->gt4l.norm2;
    d->norm3 = s->gt4l.norm3;
    return sizeof(s->gt4l);

F4:
    if (GetGraphDebug() == 2)
        printf(tmdLabelF4);
    d->r0 = s->f4.r0;
    d->g0 = s->f4.g0;
    d->b0 = s->f4.b0;
    d->r1 = s->f4.r0;
    d->g1 = s->f4.g0;
    d->b1 = s->f4.b0;
    d->r2 = s->f4.r0;
    d->g2 = s->f4.g0;
    d->b2 = s->f4.b0;
    d->r3 = s->f4.r0;
    d->g3 = s->f4.g0;
    d->b3 = s->f4.b0;
    d->vert0 = s->f4.vert0;
    d->vert1 = s->f4.vert1;
    d->vert2 = s->f4.vert2;
    d->vert3 = s->f4.vert3;
    return sizeof(s->f4);

G4:
    if (GetGraphDebug() == 2)
        printf(tmdLabelG4);
    d->r0 = s->g4.r0;
    d->g0 = s->g4.g0;
    d->b0 = s->g4.b0;
    d->r1 = s->g4.r1;
    d->g1 = s->g4.g1;
    d->b1 = s->g4.b1;
    d->r2 = s->g4.r2;
    d->g2 = s->g4.g2;
    d->b2 = s->g4.b2;
    d->r3 = s->g4.r3;
    d->g3 = s->g4.g3;
    d->b3 = s->g4.b3;
    d->vert0 = s->g4.vert0;
    d->vert1 = s->g4.vert1;
    d->vert2 = s->g4.vert2;
    d->vert3 = s->g4.vert3;
    return sizeof(s->g4);

FT4:
    if (GetGraphDebug() == 2)
        printf(tmdLabelFT4);
    d->tpage = s->ft4.tpage;
    d->clut = s->ft4.clut;
    d->u0 = s->ft4.u0;
    d->v0 = s->ft4.v0;
    d->u1 = s->ft4.u1;
    d->v1 = s->ft4.v1;
    d->u2 = s->ft4.u2;
    d->v2 = s->ft4.v2;
    d->u3 = s->ft4.u3;
    d->v3 = s->ft4.v3;
    d->r0 = s->ft4.r0;
    d->g0 = s->ft4.g0;
    d->b0 = s->ft4.b0;
    d->r1 = s->ft4.r0;
    d->g1 = s->ft4.g0;
    d->b1 = s->ft4.b0;
    d->r2 = s->ft4.r0;
    d->g2 = s->ft4.g0;
    d->b2 = s->ft4.b0;
    d->r3 = s->ft4.r0;
    d->g3 = s->ft4.g0;
    d->b3 = s->ft4.b0;
    d->vert0 = s->ft4.vert0;
    d->vert1 = s->ft4.vert1;
    d->vert2 = s->ft4.vert2;
    d->vert3 = s->ft4.vert3;
    return sizeof(s->ft4);

GT4:
    if (GetGraphDebug() == 2)
        printf(tmdLabelGT4);
    d->tpage = s->gt4.tpage;
    d->clut = s->gt4.clut;
    d->u0 = s->gt4.u0;
    d->v0 = s->gt4.v0;
    d->u1 = s->gt4.u1;
    d->v1 = s->gt4.v1;
    d->u2 = s->gt4.u2;
    d->v2 = s->gt4.v2;
    d->u3 = s->gt4.u3;
    d->v3 = s->gt4.v3;
    d->vert0 = s->gt4.vert0;
    d->vert1 = s->gt4.vert1;
    d->vert2 = s->gt4.vert2;
    d->vert3 = s->gt4.vert3;
    d->r0 = s->gt4.r0;
    d->g0 = s->gt4.g0;
    d->b0 = s->gt4.b0;
    d->r1 = s->gt4.r1;
    d->g1 = s->gt4.g1;
    d->b1 = s->gt4.b1;
    d->r2 = s->gt4.r2;
    d->g2 = s->gt4.g2;
    d->b2 = s->gt4.b2;
    d->r3 = s->gt4.r3;
    d->g3 = s->gt4.g3;
    d->b3 = s->gt4.b3;
    return sizeof(s->gt4);

unsupported:
    /* FAKE(var): Finish the mask in the jump delay slot before reloading id. */
    mask |= typeMask & 0xFFFF;
    printf(tmdUnsupportedFormat, d->id & mask);
    return -1;
}
