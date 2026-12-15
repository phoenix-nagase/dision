/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 160, built 156 (25 word(s) differ word by word) */
#include "common.h"

extern struct {
    u8 f0[1];
    u8 b1;
    u8 f2[2];
    u8 b4;
    u8 f5[5];
    u8 bA;
    u8 fB[0xF];
    s16 h1A;
} *D_80112DF8;

extern void func_800E6A6C(int a0, int a1);
extern int func_800E5664(int a0, int a1);
extern void func_800E3B5C(void);

void func_800E9F64(void)
{
    int r;

    func_800E6A6C(D_80112DF8->bA, D_80112DF8->h1A);
    r = func_800E5664(D_80112DF8->b4, 0);
    if (r == 0) {
        return;
    }
    if (r == -1) {
        D_80112DF8->b1 = D_80112DF8->b1 + 3;
        r = 1;
    }
    if (r == 1) {
        D_80112DF8->b1 = D_80112DF8->b1 + 1;
        func_800E3B5C();
    }
}
