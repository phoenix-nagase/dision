/* claude-sonnet-5-5, round 3 of 6: 7 word(s) differ */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

extern s32 func_800271A0(s32);
extern s32 func_80027338(char *);
extern s32 func_80027410(s32);
extern void func_80027538(s32);
extern void func_800A8194(int);
extern void func_800AFD08(void *, int);

void func_800D8C30(int arg)
{
    int n;
    int ctx;
    int *p;
    int *e;

    n = *(int *)arg;
    ctx = func_80027410(0x10000);
    p = (int *)((int (*)(int, int))func_80027338)(arg, *(int *)arg);
    arg = 0;
    if (n > 0) {
        do {
            e = (int *)*p;
            if (*e == 0x1A7A6C55) {
                func_800AFD08(e, ctx);
                e = (int *)ctx;
            }
            func_800271A0((s32)e);
            p++;
            func_800A8194(0);
            arg++;
        } while (arg < n);
    }
    func_80027538(ctx);
}
