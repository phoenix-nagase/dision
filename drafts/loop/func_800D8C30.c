/* claude-opus-5-5, round 1 of 2: 3 word(s) differ */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

void func_800D8C30(int *arg)
{
    int n;
    int ctx;
    int *p;
    int *e;
    int i;

    n = *arg;
    ctx = func_80027410(0x10000);
    p = (int *)((int (*)(int *, int))func_80027338)(arg, *arg);
    for (i = 0; i < n; i++) {
        e = (int *)*p;
        if (*e == 0x1A7A6C55) {
            func_800AFD08(e, ctx);
            e = (int *)ctx;
        }
        p++;
        func_800271A0((s32)e);
        func_800A8194(0);
    }
    func_80027538(ctx);
}
