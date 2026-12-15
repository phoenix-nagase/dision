#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
extern void func_800AC7F8(int, int, int, int, int);
char *func_800DFBA8(unsigned short *p, int *ot)
{
    int *prim;
    int a3;
    unsigned a0;
    int v1;
    unsigned short *q;
    char *c;
    int idx;

    prim = *(int **)((char *)D_80112DC0 + 4);
    *(int *)((char *)D_80112DC0 + 4) = (int)prim + 0xC;
    q = p;
    p += 6;
    v1 = (((unsigned char *)q)[7] & 3) << 5;
    a3 = q[1];
    a0 = q[0];
    v1 |= (short)(((a3 & 0x100) << 16) >> 20);
    v1 |= (a0 & 0x3FF) >> 6;
    a3 = v1 | ((short)(a3 & 0x200) << 2);
    func_800AC7F8((int)prim, 0, 0, a3, 0);
    c = (char *)D_80112DC0;
    prim[0] = (prim[0] & 0xFF000000) | (ot[*(short *)(*(int *)(c + 0x3C) + 0xE)] & 0xFFFFFF);
    ot[*(short *)(*(int *)(c + 0x3C) + 0xE)] = (ot[*(short *)(*(int *)(c + 0x3C) + 0xE)] & 0xFF000000) | ((int)prim & 0xFFFFFF);
    return (char *)p;
}
