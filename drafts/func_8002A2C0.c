#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/libcd.h"

Unk800BCBA8 *D_800BCBA8;
extern void func_8002B428(void);
extern s32 func_8002B094(void *);
extern s32 func_8002B194(void *);
extern s32 func_8002AE0C(void);

void func_8002A2C0(void)
{
    s32 r, s, q;

    switch (D_800BCBA8->f0) {
    case 0:
        if (D_800BCBA8->f28 & 0x10) {
            D_800BCBA8->fC = 4;
            func_8002B428();
        } else {
            s = CdSync(1, &D_800BCBA8->f28);
            r = 0;
            if (D_800BCBAC->f4) {
                r = D_800BCBAC->f4(s);
            }
            if (D_800BCBAC->f0 & 0x10) {
                if (r == 0) {
                    if (D_800BCBAC->f30-- <= 0) {
                        D_800BCBAC->f20 = 0xFF;
                        D_800BCBAC->f0 = (D_800BCBAC->f0 | 0x20) & ~0x10;
                        CdControlF(9, 0);
                    }
                }
            }
        }
        break;
    case 1:
        break;
    case 2:
        if (func_8002B094(&D_800BCBA8->f28) == 1) {
            D_800BCBA8->f0 = 3;
            D_800BCBA8->f4 = 0;
        }
        break;
    case 3:
        q = func_8002B194(&D_800BCBA8->f28);
        if (q < 0) {
            D_800BCBA8->f0 = 2;
            D_800BCBA8->f4 = 0;
        } else if (q == 1) {
            D_800BCBA8->f0 = 4;
            D_800BCBA8->f4 = 0;
        }
        break;
    case 4:
        if (D_800BCBA8->f28 & 0x10) {
            func_8002B428();
        } else {
            q = func_8002AE0C();
            if (q == 1) {
                D_800BCBA8->f0 = 0;
                D_800BCBA8->f4 = 0;
            } else if (q < 0) {
                D_800BCBA8->f0 = 2;
                D_800BCBA8->f4 = 0;
            }
        }
        break;
    }
}
