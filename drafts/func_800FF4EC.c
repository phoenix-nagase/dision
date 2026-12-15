#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "psyq/inline_c.h"
#include "psyq/libgpu.h"

/* Used by this file alone; defined in another. */
extern int (*D_80112790[])(void *);
extern unsigned char *D_80112E1C;
extern unsigned char D_80111784[];
extern unsigned char D_80111A54[];
extern unsigned char D_80112228[];
extern int *D_8011278C;
extern char *D_80112DAC;
extern int D_80112BF4;
extern void *D_800BCE5C;
extern char *D_800BCE54;
extern char *D_80112E30;
extern Unk80112C08 D_80112C08[];
extern RECT D_800CD76C;

extern int abs(int);
extern void func_800A79A8(SVECTOR *, MATRIX *);

typedef struct { int a, b; } Pair8;

void func_800FF4EC(Unk801016A4_0 *a, Unk801016A4_1 *w)
{
    int i, n, ang;
    int t, r;
    SVECTOR *psv;
    VECTOR *pv;
    int bx, by, bz;
    int dx, dy, dz;
    int x, y, z;
    VECTOR *q;

    t = abs((a->fC & 0x1FF) - 0x100) + 0x80;
    a->f72 += t;
    a->f74 = a->f72 / 390;
    a->f72 %= 390;
    a->f70 = t;
    if (a->f74 != 0) {
        a->f7C = (a->f7C + a->f74) & 7;
        if (a->f14 == 1 || a->f14 == 3)
            a->f20 += a->f74;
        if (a->f18 == 1 || a->f18 == 3)
            a->f24 += a->f74;
        i = 0x40;
        ang = a->f74;
        psv = &a->f80[62];
        pv = &a->f84[62];
        bx = pv->vx;
        by = pv->vy;
        bz = pv->vz;
        while (ang < i) {
            i--;
            *(Pair8 *)(psv + 1) = *(Pair8 *)psv;
            psv--;
            {
                int tx = pv->vx;
                int ty = pv->vy;
                int tz = pv->vz;
                pv[1].vx = tx - bx;
                pv[1].vy = ty - by;
                pv[1].vz = tz - bz;
            }
            pv--;
        }
        i = a->f74;
        ang = a->f6C;
        psv = &a->f80[i - 1];
        pv = &a->f84[i];
        gte_mtc2(0, 0);
        gte_mtc2(0x186, 1);
        do {
            r = func_800A60F8((ang + 1) * 16);
            psv->vx = r >> 6;
            psv->vy = r >> 5;
            psv->vz = 0;
            func_800A79A8(psv + 1, &w->m1BC);
            gte_SetRotMatrix(&w->m1BC);
            {
                int ty = pv->vy;
                int tz = pv->vz;
                gte_ldtr(pv->vx, ty, tz);
            }
            i--;
            psv--;
            gte_rtv0tr();
            pv--;
            gte_stlvnl(pv);
            ang++;
        } while (i > 0);
        a->f6C = ang;
    }
    q = &a->f84[62];
    dz = q[0].vz - q[1].vz;
    dx = q[0].vx - q[1].vx;
    dy = q[0].vy - q[1].vy;
    gte_lddp((a->f72 << 12) / 390);
    gte_mtc2(dx, 9);
    gte_mtc2(dy, 10);
    gte_mtc2(dz, 11);
    w->v194.vz = 0;
    ((SVECTOR *)&a->f88)->vz = 0;
    gte_gpf12_b();
    q = &a->f84[42];
    gte_mfc2(x, 25);
    gte_mfc2(y, 26);
    gte_mfc2(z, 27);
    gte_ldlvl(q);
    q = &a->f84[43];
    gte_ldrfc(q->vx);
    gte_ldgfc(q->vy);
    gte_ldbfc(q->vz);
    a->v90.vx = x;
    a->v90.vy = y;
    gte_intpl();
    a->v90.vz = z;
    w->v1AC.vx = a->m4C.t[0] = -x;
    w->v1AC.vy = a->m4C.t[1] = -y;
    w->v1AC.vz = a->m4C.t[2] = -z;
    {
        int tx, ty, tz;
        gte_mfc2(tx, 25);
        gte_mfc2(ty, 26);
        gte_mfc2(tz, 27);
        dx = tx - x;
        dz = tz - z;
        dy = ty - y;
    }
    ((SVECTOR *)&a->f88)->vx = w->v194.vx = func_800A7BB8(dy, dz);
    ((SVECTOR *)&a->f88)->vy = w->v194.vy = func_800A7BB8(dx, dz);
    func_800A7488(&w->v194, &a->m4C);
    func_800A7448(&a->m4C, &a->m2C);
    func_800A68A8(&a->m2C, &w->v1AC, &w->v1AC);
    {
        int tx = w->v1AC.vx;
        int ty = w->v1AC.vy;
        int tz = w->v1AC.vz;
        a->vA0.vx = a->m2C.t[0] = tx;
        a->vA0.vy = a->m2C.t[1] = ty;
        a->vA0.vz = a->m2C.t[2] = tz;
    }
}
