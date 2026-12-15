#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
extern int D_80112DB4;
extern void func_800A2098(int);
extern void func_800AC7F8(int *, int, int, int, int);
extern void func_800E23FC(void);
extern void func_800DEECC(void);
int func_800E2494(int *p)
{
    int *q;
    int *d;

    D_80112DB4 = 0x1F800000;
    func_800A2098(1);
    *(int *)((char *)D_80112DC0 + 4) = (int)p + 0xC;
    func_800AC7F8(p, 0, 0, 0, 0);
    d = D_80112DC4;
    p[0] = (p[0] & 0xFF000000) | (*(int *)d[2] & 0xFFFFFF);
    *(int *)d[2] = (*(int *)d[2] & 0xFF000000) | ((int)p & 0xFFFFFF);
    func_800E23FC();
    q = *(int **)((char *)D_80112DC0 + 4);
    *(int *)((char *)D_80112DC0 + 4) = (int)q + 0xC;
    func_800AC7F8(q, 0, 0, 0, 0);
    d = D_80112DC4;
    q[0] = (q[0] & 0xFF000000) | (*(int *)d[2] & 0xFFFFFF);
    *(int *)d[2] = (*(int *)d[2] & 0xFF000000) | ((int)q & 0xFFFFFF);
    func_800DEECC();
    return *(int *)((char *)D_80112DC0 + 4);
}
