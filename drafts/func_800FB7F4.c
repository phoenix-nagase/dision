#include "common.h"
extern int D_800BCE50;
extern char *D_800BCE60;
extern int *D_80112DC4;
extern int D_80112DC8;
extern u8 D_8010E674[][2];
extern int func_80027338(int);
extern int func_80027538(int);
extern void func_800ECDA8(int);
extern void func_800ECF88(int);
int func_800FB7F4(void)
{
    int v;
    int t;
    int *q;

    v = func_80027338(*(int *)(D_800BCE50 + 0x60));
    D_80112DC4[8] = v;
    D_80112DC4[0x70] = *(int *)(v + 8);
    q = D_80112DC4 + 8;
    D_80112DC8 = *(int *)*q;
    func_800ECDA8(*(int *)(*q + 0x1C));
    func_800ECDA8(*(int *)(D_80112DC4[8] + 0x20));
    t = D_8010E674[(*(short *)(D_800BCE60 + 0x38C) << 2) + *(u8 *)(D_800BCE60 + 0x956)][1];
    if (t == 0) {
        func_800ECF88(*(int *)func_80027338(*(int *)(D_80112DC4[8] + 0x10)));
    } else if (t == 1) {
        func_800ECF88(*(int *)func_80027338(*(int *)(D_80112DC4[8] + 0x14)));
    }
    func_80027538(*(int *)(D_80112DC4[8] + 0x1C));
    D_80112DC4[0x48] = func_80027338(*(int *)(D_80112DC4[8] + 4));
    return 1;
}
