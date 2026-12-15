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

extern void func_8002CBCC(void);
extern void func_800F07F4(void);
extern int func_800F0144(int);
extern int func_800F00A8(int);
#define B ((char *)D_80112DB0)
void func_800F0898(void)
{
    extern char D_8010B400_b[][8] __asm__("D_8010B400");
    Ovl2Ctx *c;
    char *q, *p;
    int *e;
    int v;
    int i;
    char *n;

    q = (char *)func_80027410(0x18A0);
    n = D_800BCE60;
    *(short *)q = 0;
    *(short *)(q + 2) = 1;
    *(int *)(q + 0x10) = 0;
    D_80112DB0 = (short *)q;
    c = (Ovl2Ctx *)n;
    c->f96C = (c->f96C | 0x40) & ~0x80;
    func_8002CBCC();
    c = (Ovl2Ctx *)D_800BCE60;
    p = B;
    e = *(int **)(*(int *)((char *)D_80112DC4 + 0x120) + c->f956 * 4 + 4);
    *(int **)(p + 8) = e;
    v = *e;
    *(int **)(p + 0x18) = e + 1;
    *(int *)(p + 0xC) = v;
    *(int *)(p + 0x189C) = *(int *)(p + 8) + (c->f95E * 4 + 4);
    *(int *)(p + 0xC) -= c->f95E;
    func_800F07F4();
    *(char *)(B + 0xF2E) = 0;
    p = B;
    *(int *)(p + 0xF38) = 0;
    for (i = 15; i >= 0; i--)
        *(short *)(p + 0x52C + i * 0xA0) = 0;
    p = B;
    for (i = 15; i >= 0; i--)
        *(short *)(p + 0x1450 + i * 0x20) = 0;
    if (*(int *)(B + 0xC) != 0) {
        *(short *)((char *)D_80112DC4 + 0x86) = 1;
        func_800DEDF0(0, 0);
    } else {
        *(short *)((char *)D_80112DC4 + 0x86) = 3;
        func_800DEBB8(0, 0xF);
        func_800DEDF0(0, 0x8000);
    }
    *(int *)(B + 0xF30) = 0x8000;
    *(int *)(B + 0x28) = func_800F0144(D_8010B400_b[**(short **)(B + 0x189C)][6]);
    *(int *)(B + 0x1C) = func_800F00A8(D_8010B400_b[**(short **)(B + 0x189C)][6]);
    func_8002DB4C(0x5A);
}
