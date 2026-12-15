/* z-ai/glm-5.3-flash, round 5 of 7: 33 word(s) differ */
#include "common.h"

extern int D_80112E18;
extern void func_800FC600(int *);
extern int func_800FC5A8(void);
extern void func_8002C6A8(int, int);

int func_800FC764(int a0, int a1, int a2, unsigned a3, unsigned arg4,
                  unsigned arg5, int arg6, int arg7, int arg8, int arg9)
{
    int arr[16];
    short sh[4];
    unsigned t0;
    unsigned t1;
    int base;
    int step;
    int i;
    int *p;

    t0 = arg4;
    t1 = arg5;
    base = a2;
    D_80112E18 = base;
    base = base + 0x1106C;
    a3 = ((a3 + 3) >> 2) << 2;
    arr[1] = a0;
    arr[2] = a3;
    base = base + a3;
    arr[3] = base;
    t0 = (t0 + 3) >> 2;
    t1 = (t1 + 3) >> 2;
    base = base + (t0 << 2);
    arr[4] = base;
    base = base + (t0 << 2);
    arr[5] = base;
    step = t1 << 2;
    p = &arr[6];
    for (i = 0; i < 10; i++) {
        *p = base;
        base = base + step;
        p++;
    }
    sh[0] = arg6;
    sh[1] = arg7;
    sh[2] = arg8;
    sh[3] = arg9;
    arr[0] = a1;
    func_800FC600(arr);
    func_8002C6A8(0, func_800FC5A8());
    return base;
}
