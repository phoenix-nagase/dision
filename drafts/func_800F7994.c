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
extern void (*D_8010984C[])(int);
extern int func_800FE864(unsigned int, unsigned int, int);
extern void func_800ED0D4(int, int, int);
extern void func_80027380(int, int, int);
typedef struct {
    int w[6];
} Ovl2Blk24;
extern Ovl2Ent **D_800BCE5C;
extern int **D_800BCE4C;
extern void func_800F34B0(short);
extern void setOverlayTextBlend(short);
extern void func_800F34C8(int, int, int);
extern void func_800F3DB4(int);
extern char D_800CD688[];
extern int func_8002C580(int);
extern void func_8002C8D8(int, int, int);
extern void func_8002C6F4(int);
extern void func_8002C71C(int);
extern Ovl2Unk80112E14 *D_80112E14;
extern int func_8002B9EC(int *, void *);
extern int func_800ACF58(int, int, void *);
extern int func_800AD398(int);
extern void func_800ACF28(int);
extern void func_8002BBE0(void *);
extern void func_800F9B10(void);
extern void func_800F7C24(int);
extern void func_800F8C0C(void);
extern int func_800F8FA8(int, int);
extern int func_800F7EA4(int);
extern void (*D_8010ECF8[])(void);
extern POLY_G4 *func_800F7244(Ovl2PolySrcG4 *, POLY_G4 *, u_long *);
extern void drawOverlayString(char *);
extern char D_800CD66C[];
extern char *D_8010EB3C[][3];
extern int func_800E2494(int);
extern void func_800A8680(unsigned long *, int);

/* Typed views of the two context globals; stores through members keep later loads of the globals liftable. */
#define OVL2_CX ((Ovl2Ctx *)D_800BCE60)
#define OVL2_GS ((Ovl2Gs *)D_80112DC4)
#define OVL2_MN ((Ovl2Menu *)D_80112E10)
#define OVL2_SN ((Ovl2Snd *)D_80112E0C)

int func_800F7994(int a)
{
    int s;
    int *e;

    if (func_800DEE84(2) != 0) {
        if (a == 1)
            return 0;
    }
    if (OVL2_GS->f1C6 != 3) {
        if (OVL2_GS->f1C6 == 0) {
            *(Ovl2Blk24 *)OVL2_MN->f124 = *(Ovl2Blk24 *)OVL2_MN->f8;
            OVL2_MN->f120 = 1;
        }
        OVL2_MN->f8 = (int)OVL2_MN + 0x124;
        D_8010984C[OVL2_GS->f1C6](1);
        return 0;
    }
    {
        s = func_800FE864(OVL2_CX->f38C, OVL2_GS->fC0, OVL2_GS->f80);
        e = (int *)func_80027338(((int *)OVL2_GS->fF4)[s]);
        func_800ED0D4(e[0], OVL2_GS->fD0, OVL2_GS->fD4);
        func_800AFD08(e[1], OVL2_MN->f4);
        D_800BCE54->f250[8] = OVL2_MN->f4;
        func_80027380(D_800BCE54->f250[8], D_800BCE54->f250[8] + 4, 6);
        D_800BCE5C[0]->f0 = 0;
        D_800BCE5C[2]->f0 |= 0x1C000;
        func_800DEE08(2, 1, 0, 0x19);
        func_800DEE08(8, 1, 0, 0x19);
        if (OVL2_MN->f120 != 0) {
            OVL2_MN->f8 = OVL2_MN->fC = (int)OVL2_MN + 0x124;
            OVL2_MN->f120 = 0;
        } else
            OVL2_MN->fC = OVL2_MN->f8;
        OVL2_MN->f8 = OVL2_GS->fB8 + (s * 3 << 3);
    }
}
