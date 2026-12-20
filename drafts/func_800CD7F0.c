#include "common.h"
#include "psyq/libgpu.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"

extern Ovl2Cam *D_800BCE54;
extern void func_800FEDEC(int);
extern void setOverlayTextBlend(short);
extern void func_800F34C8(int, int, int);
extern void func_800F34B0(int);

#define OVL2_GS ((Ovl2Gs *)D_80112DC4)
#define OVL2_CX ((Ovl2Ctx *)D_800BCE60)

int func_800CD7F0(void)
{
    int i;
    int t;

    t = OVL2_GS->f278[OVL2_CX->f4];
    OVL2_GS->f4C = 0;
    OVL2_GS->f270 = 0;
    OVL2_GS->f274 = t;
    D_800BCE54->f250 = (int *)func_80027410(0x100);
    for (i = 0; i < 0x40; i++) {
        D_800BCE54->f250[i] = func_80027410(0x1C);
    }
    OVL2_CX->f964 |= 1;
    func_800FEDEC(OVL2_CX->f38C);
    OVL2_GS->f94 = 0;
    *(short *)(D_80112DA8 + 0x6E) = 0;
    func_800A7118(0xA0, 0xF0);
    func_800A7138(0xFA);
    OVL2_GS->f30 = 0;
    OVL2_GS->f32 = 0;
    OVL2_GS->f144 = 0;
    OVL2_GS->f148 = 1;
    OVL2_GS->f130 = func_8002DB4C(0x5D);
    OVL2_GS->f134 = func_8002DB4C(0x5E);
    OVL2_GS->f138 = func_8002DB4C(0x5F);
    OVL2_GS->f13C = func_8002DB4C(0x60);
    OVL2_GS->f140 = func_8002DB4C(0x61);
    func_8002DF40(OVL2_GS->f130, 0, 1);
    func_8002DF40(OVL2_GS->f134, 0, 1);
    func_8002DF40(OVL2_GS->f138, 0, 1);
    func_8002DF40(OVL2_GS->f13C, 0, 1);
    func_8002DF40(OVL2_GS->f140, 0, 1);
    OVL2_GS->f7D = 0;
    if (OVL2_CX->f95F == 1) {
        OVL2_GS->f7C = 4;
        OVL2_GS->f7D = 2;
    } else if (OVL2_CX->f96C & 8) {
        OVL2_GS->f7C = 1;
        OVL2_GS->f7D = 0;
    } else if (OVL2_CX->f954 == 0 || OVL2_CX->f954 == 3) {
        OVL2_GS->f7C = 0;
    } else {
        OVL2_GS->f7C = 1;
    }
    OVL2_GS->f7E = 4;
    OVL2_GS->f7F = 0;
    OVL2_GS->f11C = 0;
    OVL2_GS->f34 = 2;
    OVL2_GS->f1B0 = 0;
    OVL2_GS->f1B1 = 0;
    OVL2_GS->f1B2 = 0;
    OVL2_CX->f103C = 0xC;
    selectOverlayFont(1);
    setOverlayTextBlend(-1);
    func_800F34C8(1, 1, 1);
    func_800F34B0(1);
    OVL2_GS->f50 = 0;
    if (!(OVL2_CX->f96C & 8) && (OVL2_CX->f954 == 0 || OVL2_CX->f954 == 3)) {
        return 1;
    }
    return 2;
}
