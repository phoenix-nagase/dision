/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 188, built 192 (31 word(s) differ word by word) */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"

extern void func_80027410(int);
extern int func_80027338(int *, int);
extern void func_800AFD08(int *, int *);
extern void func_800271A0(int *);
extern void func_800A8194(int);
extern void func_80027538(int *);

void func_800D8C30(int *arg)
{
    int n;
    int *base;
    int *p;
    int i;

    n = *arg;
    func_80027410(0x10000);
    base = (int *)func_80027338(arg, *arg);
    i = 0;
    if (n > 0) {
        p = base;
        do {
            int *e = (int *)*p;
            if (*(int *)e == 0x1A7A6C55) {
                func_800AFD08(base, base);
                e = base;
            }
            func_800271A0(e);
            p++;
            func_800A8194(0);
            i++;
        } while (i < n);
    }
    func_80027538(base);
}
