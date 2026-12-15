#include "pre.h"
#define DD0 ((Ovl2Dd0 *)D_80112DD0)
#define DC0 ((Ovl2Dc0 *)D_80112DC0)
void func_800D0034(void)
{
    int *q;
    int i;
    Ovl2Dd0 *p;

    p = DD0;
    i = (p->f2 << 2) + p->f3;
    D_800BCE60[(p + 0)->f204[i] + 0xD48] = 2;
    func_800DEF94(0x31, 0);
    DD0->f25C = 0;
    if (*(int *)(D_800BCE60 + 0x44) == 0) {
        q = (int *)func_80027338(*(int *)(D_800BCE50 + 0x60));
        func_800ECDA8(q[0]);
        func_80027538(q[0]);
        DD0->f258 = 0;
        DC0->f5C->f1 = 0;
        DC0->f5C->f2 = 0;
        func_800DEE08(3, 0, 0, 0);
        func_800DEE08(4, 0, 0, 0);
        DD0->f0 = 4;
    }
}
