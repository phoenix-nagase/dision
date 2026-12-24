#include "common.h"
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
int func_800AB330(TmdPacket *s, TMD_PRIM *d);   /* unpack_packet */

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

    r = func_800AB330((TmdPacket *)tmdPrimitives, tmdprim);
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

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libgpu_tmd", func_800AB330);
