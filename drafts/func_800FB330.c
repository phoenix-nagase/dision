#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "psyq/libgpu.h"

/* Used by this file alone; defined in another. */
extern void *D_80112E0C;
extern long *D_80112E10;
extern Unk80112E18 *D_80112E18;
extern Ovl2Cam *D_800BCE54;
extern Ovl2Unk800BD044 *D_800BD044;
extern char D_8010ED18[];
extern int (*D_80111730[])(void);
extern int D_80111700[];
extern int func_800FB330(int);
extern POLY_G4 *func_800F7244(Ovl2PolySrcG4 *, POLY_G4 *, u_long *);
extern void drawOverlayString(char *);
extern char D_800CD66C[];
extern char *D_8010EB3C[][3];
extern int func_800E2494(int);
extern void func_800A8680(unsigned long *, int);

/* Typed views of the two context globals; stores through members keep later loads of the globals liftable. */
#define OVL2_CX ((Ovl2Ctx *)D_800BCE60)
#define OVL2_GS ((Ovl2Gs *)D_80112DC4)

int func_800FB330(int arg)
{
    Ovl2PolySrcG4 s;
    Ovl2PolySrcG4 *p;
    int w;
    int i;
    int j;

    p = &s;
    p->r0 = 0xE5;
    p->g0 = 0xE5;
    p->b0 = 0xD5;
    p->abe = 0;
    p->r1 = 0xE5;
    p->g1 = 0xE5;
    p->b1 = 0xD5;
    p->r2 = 0xE5;
    p->g2 = 0xE5;
    p->b2 = 0xD5;
    p->r3 = 0xE5;
    p->g3 = 0xE5;
    p->b3 = 0xD5;
    w = OVL2_GS->f1CC * 115 / OVL2_GS->f1C8;
    if (w >= 0x73)
        w = 0x72;
    else if (w < 0)
        w = 0;
    p->x0 = 0xC0;
    p->x2 = 0xC0;
    p->y0 = 0x1A4;
    p->y1 = 0x1A4;
    p->x1 = w + 0xC0;
    p->y2 = 0x1AA;
    p->x3 = w + 0xC0;
    p->y3 = 0x1AA;
    arg = (int)func_800F7244(p, (POLY_G4 *)arg, (u_long *)OVL2_GS->f8);
    for (i = 0, j = 1; i < 6; i++, j++) {
        if (i < OVL2_GS->f1CC * 7 / OVL2_GS->f1C8)
            func_800DEF94(j, 1);
        else
            func_800DEF94(j, 0);
    }
    return arg;
}
