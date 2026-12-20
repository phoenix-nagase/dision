#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "psyq/libgpu.h"

/* Used by this file alone; defined in another. */
extern char *D_80112DFC;
extern short *D_80112DB0;
struct S_8010B400 { short f0; short f; short pad1[2]; };
extern struct S_8010B400 D_8010B400[];
extern char *D_80112E00;
extern unsigned char *D_80112E04;
extern unsigned char D_80112750[];
extern char *D_80112DB8;
extern unsigned char D_8010B368[];

extern void selectOverlayFont(int);
void func_800F3C14(void)
{
    int k, j;

    D_80112E00 = (char *)func_80027410(0xA914);
    for (k = 0; k < 2; k++) {
        *(int *)(D_80112E00 + k * 4 + 0x8000 + 0x28D4) = func_80027410(4);
        *(char *)(D_80112E00 + 0x8000 + 0x2908) = 0;
        *(int *)(D_80112E00 + 0x8000 + 0xCA4) = (int)D_80112E00 + 0x5DC4 + k * 0x1770;
        *(char *)(D_80112E00 + 0x8000 + 0x2909) = 0;
        selectOverlayFont(4);
        for (j = 0; j < 300; j++) {
            ((P_TAG *)*(int *)(D_80112E00 + 0x8000 + 0xCA4))->len = 4;
            ((P_TAG *)*(int *)(D_80112E00 + 0x8000 + 0xCA4))->code = 0x64;
            ((P_TAG *)*(int *)(D_80112E00 + 0x8000 + 0xCA4))->r0 = 0x80;
            ((P_TAG *)*(int *)(D_80112E00 + 0x8000 + 0xCA4))->g0 = 0x80;
            ((P_TAG *)*(int *)(D_80112E00 + 0x8000 + 0xCA4))->b0 = 0x80;
            *(int *)(D_80112E00 + 0x8000 + 0xCA4) += 0x14;
        }
    }
    *(int *)(D_80112E00 + 0x8000 + 0x28D0) = 0;
    *(char *)(D_80112E00 + 0x8000 + 0x290B) = 0;
    func_800F33A8(10, 0xC8);
    func_800F33D0(0x80, 0x80, 0x80);
}
