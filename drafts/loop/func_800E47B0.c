/* z-ai/glm-5.3-flash, round 3 of 6: 8 word(s) differ */
#include "common.h"

extern int *D_80112DF0;
extern int func_800E264C(int);
extern int func_800AF3D8(int, int);
extern int func_800AF418(int);
extern int func_800E25D4(void);

int func_800E47B0(int idx)
{
    int r;

    if (func_800E264C(idx) == 0)
        return 0;

    r = func_800AF3D8((int)D_80112DF0 + idx * 26 + 0x2B4, 0x20200);
    *(int *)((char *)D_80112DF0 + 0x3C) = r;
    if (r == -1)
    {
        func_800AF418(-1);
        func_800E25D4();
        return -1;
    }
    func_800AF418(r);
    func_800E25D4();
    return 1;
}
