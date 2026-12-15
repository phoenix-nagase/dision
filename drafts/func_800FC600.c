#include "common.h"
#include "ovl2/structs.h"
extern Unk80112E18 *D_80112E18;
void func_800FC600(Unk80112E18_Init *a)
{
    Unk80112E18 *p;
    int i;
    int t;
    int *src;

    p = D_80112E18;
    p->f11058 = a->f4;
    p->f1105C = a->f8;
    p->f11060 = a->fC;
    p->f8 = a->f10;
    p->fC = a->f14;
    src = (int *)a;
    for (i = 0; i < 10; i++) {
        ((int *)p)[4] = src[6];
        src++;
        p = (Unk80112E18 *)((int *)p + 1);
    }
    p = D_80112E18;
    p->f5 = a->f0;
    p = D_80112E18;
    p->f38[0].a = a->f40;
    p->f38[0].b = a->f42;
    p->f38[1].a = a->f44;
    t = a->f46;
    p->f38[0].c = 0;
    p->f38[0].d = 0;
    p->f38[1].c = 0;
    p->f38[1].d = 0;
    p->f38[1].b = t;
    p->f48 = a->f40;
    p->f4A = a->f42;
    if (*(int *)a == 0)
        p->f4C = 0x10;
    else
        p->f4C = 0x18;
    p = D_80112E18;
    p->f1 = 0;
    p->f0 = 0;
    p->f4E = 0;
    p = D_80112E18;
    p->f11052 = 0;
    p->f11050 = 0;
    p->f11056 = 0;
    p->f2 = 0;
    D_80112E18->f3 = 0;
    D_80112E18->f4 = 0;
    p = D_80112E18;
    p->f11064 = 0;
    p->f11068 = 0x12C;
}
