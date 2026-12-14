/* z-ai/glm-5.3-flash, round 3 of 6: size differs: retail 136, built 132 (27 word(s) differ word by word) */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"

extern int func_80027410(int);
extern int func_800AFD08(void *, int);
extern int func_80027338(void *);
extern int func_8002722C(int);
extern int func_800A8194(int);
extern int func_80027538(void *);

int func_800D8BA8(void *arg)
{
    int r;

    r = func_80027410(0x30000);
    if (*(int *)arg == 0x1A7A6C55) {
        func_800AFD08(arg, r);
        r = *(int *)r;
        arg = (void *)r;
    } else {
        arg = (void *)arg;
    }
    func_80027338(arg);
    func_8002722C(func_80027338(arg));
    func_800A8194(0);
    func_80027538(arg);
    return 1;
}
