/* claude-sonnet-5-5, round 1 of 4: 3 word(s) differ */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "psyq/libgpu.h"

extern int func_80027410(int);
extern void func_800271A0(int);
extern void func_800A8194(int);
extern void func_800AFD08(int, int);
extern int func_80027538(int);

int func_800ECEC8(int *p)
{
    int n;
    int s;
    int **it;
    int i;
    int *a;

    n = *p;
    s = func_80027410(0x9000);
    it = (int **)((int (*)(int *, int))func_80027338)(p, *p);
    for (i = 0; i < n; i++) {
        a = *it;
        if (*a == 0x1A7A6C55) {
            func_800AFD08((int)a, s);
            a = (int *)s;
        }
        it++;
        func_800271A0((int)a);
        func_800A8194(0);
    }
    func_80027538(s);
    return 1;
}
