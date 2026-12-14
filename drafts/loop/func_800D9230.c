/* z-ai/glm-5.3-flash, round 2 of 5: 4 word(s) differ */
#include "common.h"
#include "ovl1/structs.h"

extern int func_800D9140();

void func_800D9230(void *a, int b, int c)
{
    unsigned short *p = (unsigned short *)a;
    int t;

    t = func_800D9140(a, b, c);
    p[1]++;
    p[5]++;
    p[3]++;
    func_800D9140(a, t, c);
}
