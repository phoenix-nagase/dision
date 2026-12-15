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

extern void func_800F07F4(void);
extern int func_800F0144(int);
extern int func_800F00A8(int);
extern void func_8002CBCC(void);
void func_800F0DC4(void)
{
    extern char D_8010B400_b[][8] __asm__("D_8010B400");
    char *p;
    short *q;
    int n;
    int i;

    D_80112DB0 = (short *)func_80027410(0x18A0);
    func_8002CBCC();
    q = D_80112DB0;
    q[1] = 1;
    q[0] = 0;
    *(int *)((char *)q + 0x10) = 0;
    n = (int)D_80112DC4;
    *(int *)((char *)q + 0xC) = 1;
    *(int *)((char *)q + 0x18) = n + 0x124;
    *(int *)((char *)q + 0x189C) = n + 0x124;
    func_800F07F4();
    *(char *)((char *)D_80112DB0 + 0xF2E) = 0;
    *(int *)((char *)D_80112DB0 + 0xF38) = 0;
    func_800DECA8(0, 0x15);
    func_800DECA8(0, 0xE);
    func_800DEE08(0xB, 1, 0, 0x19);
    *(int *)((char *)D_80112DB0 + 0xF30) = 0x204001;
    func_800DEDF0(0, 0x204001);
    *(char *)((char *)D_80112DB0 + 0xF48) = 0;
    *(char *)((char *)D_80112DB0 + 0xF49) = 0;
    p = (char *)D_80112DB0 + 0x960;
    for (i = 15; i >= 0; i--) {
        *(short *)(p + 0x52C) = 0;
        p -= 0xA0;
    }
    p = (char *)D_80112DB0 + 0x1E0;
    for (i = 15; i >= 0; i--) {
        *(short *)(p + 0x1450) = 0;
        p -= 0x20;
    }
    *(int *)((char *)D_80112DB0 + 0x1C) = func_800F0144(D_8010B400_b[**(short **)((char *)D_80112DB0 + 0x189C)][6]);
    *(int *)((char *)D_80112DB0 + 0x1C) = func_800F00A8(D_8010B400_b[**(short **)((char *)D_80112DB0 + 0x189C)][6]);
    ((Ovl2Gs *)D_80112DC4)->f86 = 4;
    func_8002DB4C(0x5A);
}
