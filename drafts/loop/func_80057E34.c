/* z-ai/glm-5.3-flash, round 4 of 7: size differs: retail 136, built 144 (28 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern int *D_800BCD8C;
extern int *func_80027338(int);
extern void func_8002722C(int, int);

int func_80057E34(void)
{
    int *q;
    int *p;
    int a;

    q = D_800BCD8C;
    if (q[1] == 0)
        return 0x4000000;
    if (q[0] == 0)
        return 0x4000000;
    if (q[2] != 0)
        return 0;

    p = func_80027338(q[0]);
    a = (int)func_80027338(p[0]);
    func_8002722C(a, *(int *)p[0]);
    DrawSync(0);
    return 0x4000000;
}
