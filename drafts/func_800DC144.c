#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "psyq/libgpu.h"

/* Used by this file alone; defined in another. */
extern char D_80112DF0[];
extern char D_800CCDB4[];
extern unsigned char *D_80112DF8;
struct S_5C { char pad[0x5C]; unsigned char *f5C; };
extern char D_8010AC60[];
extern unsigned char D_8010A3A8;
extern int *D_800BCE54;
extern char D_800CCE10[];
extern void *D_80112DEC;
extern Ovl2Cur *D_80112DB4;
extern int (*D_8010AEAC[])(void);
extern void (*D_8010984C[])(int);
extern char D_8010A784[], D_8010A794[], D_8010A7A0[], D_8010A7B0[];
extern char D_8010A8F0[], D_8010A9E0[], D_8010AA80[], D_8010AB50[];
extern Ovl2TexRect D_8010A7C0[];
extern Ovl2List *D_80112DBC;

#define OVL2_CX ((Ovl2Ctx *)D_800BCE60)
#define OVL2_GS ((Ovl2Gs *)D_80112DC4)
void func_800DC144(void)
{
    int i;
    int *r;
    Ovl2Dc0_Rec *t;
    char *s3 = D_800BCE60 + 0x95C;

    r = (int *)func_80027338(D_80112DC4[10] = *(int *)(D_800BCE50 + 0x60));
    func_800ECDA8(r[1]);
    func_800ECDA8(*(int *)(D_80112DC4[6] + 0x18));
    func_80027538(r[1]);
    D_80112DC4[0x77] = func_80027338(r[0]);
    D_80112DBC = (Ovl2List *)func_80027410(0x40);
    D_80112DBC->f3C = 0;
    for (i = 0; i < 0x3B; i++) {
        if ((D_800BCE60 + i)[0xD0C] != 0) {
            D_80112DBC->f0[D_80112DBC->f3C] = i;
            D_80112DBC->f3C = D_80112DBC->f3C + 1;
        }
    }
    D_80112DBC->f0[D_80112DBC->f3C] = D_800BCE60[0x38C];
    D_80112DBC->f3C = D_80112DBC->f3C + 1;
    D_80112DBC->f3D = 0;
    for (i = 0; i < 0x40; i++) {
        if ((s3 + i)[0x18] == 1) {
            D_80112DBC->f3D = D_80112DBC->f3D + 1;
        }
    }
    D_80112DBC->f3E = 0;
    for (i = 0; i < 0x10; i++) {
        if ((s3 + i)[0x58] == 1) {
            D_80112DBC->f3E = D_80112DBC->f3E + 1;
        }
    }
    D_80112DBC->f3F = D_80112DBC->f3C - 1;
    func_800ED000(*(int *)(D_80112DC4[0x77] + func_800FB2A0(D_80112DBC->f0[D_80112DBC->f3F]) * 4), 0x3C0, 0x100, 0x300, 1);
    D_80112DDC[1] += 1;
    func_800DECA8(2, 0x11);
    func_800DECA8(2, 0x12);
    func_800DEDF0(2, 0x60000);
    t = (Ovl2Dc0_Rec *)D_80112DC0[0x17];
    t->f32 = (D_800BCE60 + D_80112DBC->f0[D_80112DBC->f3F])[0xD0C];
    ((Ovl2Dc0_Rec *)D_80112DC0[0x17])->f33 = D_800BCE60[0x394];
    ((Ovl2Dc0_Rec *)D_80112DC0[0x17])->f35[0] = D_800BCE60[0x95D];
}
