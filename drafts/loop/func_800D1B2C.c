/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 236, built 232 (17 word(s) differ word by word) */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

void func_800D1B2C(void)
{
    int a;
    int b;
    Unk800DD9D0 *p;

    a = func_800D3D90(0);
    b = func_800D3D90(1);

    if ((a == 2 || a == 6) && (b == 2 || b == 6)) {
        func_800DA77C(8);
        func_800DA828(0x13E);
        func_800DA838(4, 1, 0, 0x3C);
        p = D_800DD9D0;
        p->f4E = p->f4E + 1;
        func_800DA9A8(1, 2);
        func_800DA9A8(6, 2);
        func_800DA9A8(7, 2);
        func_800DA49C(3);
        func_800DA9A8(4, 5);
        p = D_800DD9D0;
        p->fD0 = 1;
    } else {
        p = D_800DD9D0;
        p->f4C = 2;
        p->f4E = 0;
    }
}
