/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 144, built 140 (21 word(s) differ word by word) */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"

extern int func_80027338(int);
extern int func_8002722C(int, int);

void func_800ECDA8(int p)
{
    int r;

    if (*(int *)p == 0x1A7A6C55)
    {
        r = func_80027410(0x30000);
        func_800AFD08(p, r);
        func_8002722C(func_80027338(r), *(int *)r);
    }
    else
    {
        func_8002722C(func_80027338(p), *(int *)p);
    }

    func_800A8194(0);
    func_80027538(r);
    return 1; /* matches the addiu $v0, $zero, 1 in the target */
}
