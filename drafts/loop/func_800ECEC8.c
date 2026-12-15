/* z-ai/glm-5.3-flash, round 4 of 7: size differs: retail 192, built 196 (44 word(s) differ word by word) */
#include "common.h"

extern int func_80027410(int);
extern int func_80027338(int, int);
extern int func_800AFD08(int, int);
extern void func_800271A0();
extern int func_800A8194(int);
extern int func_80027538(int);

int func_800ECEC8(int *p)
{
    int n;
    int h;
    int it;
    int i;
    int e;

    n = *(volatile int *)p;
    func_80027410(0x9000);
    h = func_80027338((int)p, *(volatile int *)p);
    if (n > 0) {
        it = h;
        for (i = 0; i < n; i++) {
            e = *(int *)it;
            if (*(int *)e == 0x1A7A6C55) {
                func_800AFD08(h, h);
            }
            it++;
            func_800271A0();
            func_800A8194(0);
        }
    }
    func_80027538(h);
    return 1;
}
