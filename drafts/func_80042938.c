#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

int *D_800BCFE0;
int D_800BCFE4;

void func_80042938(void)
{
    s32 i;
    s32 j;
    s32 k;
    Unk800BCFE4 *p;

    D_800BCFE0 = (int *)func_80027410(0x14);
    for (k = 0; k < 2; k++) {
        D_800BCFE0[k] = D_800BCFE4 = (int)func_80027410(0x1450);
        for (i = 0; i < 0x80; i++) {
            ((Unk800BCFE4 *)D_800BCFE4)[i].f3 = 5;
            ((Unk800BCFE4 *)D_800BCFE4)[i].f7 = 0x48;
            p = (Unk800BCFE4 *)(i * 0x18 + D_800BCFE4);
            p->f4 = 0;
            p->f14 = 0x55555555;
            ((Unk800BCFE4 *)D_800BCFE4)[i].f5 = 0xFF;
            ((Unk800BCFE4 *)D_800BCFE4)[i].f6 = 0;
            ((Unk800BCFE4 *)D_800BCFE4)[i].f7 |= 2;
        }
        for (i = 0; i < 0x80; i++) {
            ((Unk800BCFE4_0C00 *)D_800BCFE4)->fC00[i].f3 = 3;
            ((Unk800BCFE4_0C00 *)D_800BCFE4)->fC00[i].f7 = 0x40;
            ((Unk800BCFE4_0C00 *)D_800BCFE4)->fC00[i].f7 |= 2;
        }
        for (j = 0; j < 4; j++) {
            ((Unk800BCFE4_1400s *)D_800BCFE4)->f1400[j].f3 = 4;
            ((Unk800BCFE4_1400s *)D_800BCFE4)->f1400[j].f7 = 0x20;
            ((Unk800BCFE4_1400s *)D_800BCFE4)->f1400[j].f4 = 0;
            ((Unk800BCFE4_1400s *)D_800BCFE4)->f1400[j].f5 = 0xFF;
            ((Unk800BCFE4_1400s *)D_800BCFE4)->f1400[j].f6 = 0;
            ((Unk800BCFE4_1400s *)D_800BCFE4)->f1400[j].f7 |= 2;
        }
    }
}
