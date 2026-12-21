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

int func_800AB0A4(u_long *p, TIM_IMAGE *out);   /* get_tim_addr */
int func_800AB1BC(int *a, int i, int *out_prim, int *out_vert, int *out_norm);   /* get_tmd_addr */
extern u_long *D_800CBC58;   /* gpu_tim_addr */
extern int D_800CBC60;   /* gpu_tmd_norm */
extern int D_800CBC68;   /* gpu_tmd_nprim */
extern int D_800CBC64;   /* gpu_tmd_prim */
extern int D_800CBC5C;   /* gpu_tmd_vert */
int func_800AB330(TmdPacket *s, TMD_PRIM *d);   /* unpack_packet */

int OpenTIM(u_long *addr) {
    D_800CBC58 = addr;
    return 0;
}

/* Describes the TIM at the read address in *timimg and moves the address
   past it; 0 if there is no TIM there. */
TIM_IMAGE *ReadTIM(TIM_IMAGE *timimg)
{
    int size;

    if ((size = func_800AB0A4(D_800CBC58, timimg)) == -1)
        return 0;
    D_800CBC58 += size;
    return timimg;
}

/* Passes its own two arguments straight through and adds three pointers. */
int OpenTMD(u_long *a, int b) {
    return D_800CBC68 = func_800AB1BC((int *)a, b, &D_800CBC64, &D_800CBC5C, &D_800CBC60);
}

/* Unpacks the next primitive of the open TMD object into *tmdprim, with its
   vertices and normals looked up in the object's tables; 0 for a type it
   does not read. */
TMD_PRIM *ReadTMD(TMD_PRIM *tmdprim)
{
    int r;
    SVECTOR *n;
    SVECTOR *v;

    r = func_800AB330((TmdPacket *)D_800CBC64, tmdprim);
    if (r < 0)
        return 0;

    /* D_800CBC5C / D_800CBC60 are declared int in scope; they hold pointers,
       so they are fetched and re-used through local pointer variables. */
    v = (SVECTOR *)D_800CBC5C;
    n = (SVECTOR *)D_800CBC60;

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

    D_800CBC64 = D_800CBC64 + r;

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

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libgpu_tmd", func_800AB0A4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libgpu_tmd", func_800AB1BC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libgpu_tmd", func_800AB330);
