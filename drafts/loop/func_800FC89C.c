/* z-ai/glm-5.3-flash, round 5 of 7: 18 word(s) differ */
#include "common.h"

extern void *D_80112E18;
extern int func_800FCC7C(void *);
extern void func_8002C4DC(void *);
extern void func_800A2098(int);

int func_800FC89C(int arg)
{
    char *p;
    volatile int cnt;
    int n;
    int ret;

    if (arg != 0) {
        if (func_800FCC7C(D_80112E18) != 0) {
            return 1;
        }
        p = D_80112E18;
        n = *(int *)(p + 0x11068) - 1;
        *(int *)(p + 0x11068) = n;
        if (n < 0) {
            p[4] = 1;
        }
        return 0;
    }

    cnt = 0x78;
    ret = 1;
    do {
        if (func_800FCC7C(D_80112E18) != 0) {
            return 1;
        }
        func_8002C4DC(D_80112E18);
        func_800A2098(0);
        cnt = cnt - 1;
    } while (cnt >= 0);

    p = D_80112E18;
    p[4] = ret;
    return 1;
}
