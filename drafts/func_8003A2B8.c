#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

void func_8003B34C(void);
void func_80041698(void);
void func_8003EF40(void);
s32 func_800419C0(void);
void func_80042524(void);
s32 func_8005650C(void);
u_long *func_8008FC9C(u_long *arg0, u_long *arg1, s32 arg2);
Unk800BCEB4 *D_800BCEB4;

void func_8003A2B8(void)
{
    Unk800BCEB4 *b;
    s32 k;
    s32 t;

    func_8003B34C();
    func_8003EF40();
    func_80041698();
    func_800419C0();
    if (D_800BCE54->f0 & 1)
        func_80042524();
    k = D_800BCEB4->f30;
    if (k == 1 && func_8005650C() == 0) {
        b = D_800BCEB4;
        if (b->f31 == k) {
            t = (b->f32 - b->f1A) * 1365 / b->f32;
        } else if (b->f31 == 2) {
            t = (b->f1A << 12) / b->f32;
        } else {
            goto skip; /* FAKE(goto): leaves the blend call out for any other mode */
        }
        D_800BCE54->f14 = func_8008FC9C(D_800BCE54->f10, D_800BCE54->f14, t);
skip:
        b = D_800BCEB4;
        b->f1A++;
        if (b->f1A >= b->f32)
            b->f30 = 0;
    }
}
