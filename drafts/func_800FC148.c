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

void func_800FC148(void)
{
    int i;
    int r;
    int *p;

    OVL2_GS->fD8 = 0x3F0;
    OVL2_GS->fDA = 0xF8;
    OVL2_GS->fDC = 0x10;
    OVL2_GS->fDE = 8;
    OVL2_GS->fD0 = func_80027410(0x100);
    OVL2_GS->fD4 = func_80027410(OVL2_GS->fDE << 5);
    for (i = 0; i < 2; i++) {
        D_800BCE54->f18[i] = func_80027410(0x100);
        D_800BCE54->f20[i] = func_80027410(0x4800);
    }
    D_800BCE54->f10 = D_800BCE54->f18[OVL2_CX->f4];
    D_800BCE54->f14 = D_800BCE54->f20[OVL2_CX->f4];
    r = func_80027410(0x100);
    D_800BCE5C = (Ovl2Ent **)r;
    D_800BCE4C = (int **)(r + 0x80);
    for (i = 0; i < 2; i++) {
        *(int *)(D_800BCE5C[i] = (Ovl2Ent *)func_80027410(0x58)) = 0;
    }
    for (i = 2; i < 0x20; i++) {
        *(int *)(D_800BCE5C[i] = (Ovl2Ent *)func_80027410(0x5C)) = 0;
    }
    for (i = 0; i < 0x20; i++) {
        D_800BCE5C[i]->f5 = 0;
        D_800BCE5C[i]->f6 = 0;
    }
    for (i = 0; i < 0x20; i++) {
        *(D_800BCE4C[i] = (int *)func_80027410(0x94)) = 0;
    }
    D_800BCE54->f250 = (int *)func_80027410(4);
    for (i = 0; i < 0x40; i++)
        D_800BCE54->f250[i] = func_80027410(0x1C);
}
