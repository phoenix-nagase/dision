/* z-ai/glm-5.3-flash, round 1 of 4: 11 word(s) differ */
#include "common.h"

extern void func_801016A4(int *a, int *b);
extern void func_80101AD4(int *a, int *b, int *c);

void func_80101E4C(int *p, int *a1, int *a2)
{
    if (*(volatile int *)&p[7] == 1)
    {
        *(volatile int *)&p[7] = 2;
    }

    if (*(volatile int *)&p[7] == 3)
    {
        if (p[10] < 0x3C)
        {
            p[10] = p[10] + 1;
        }
        else
        {
            *(volatile int *)&p[7] = 0;
        }
    }

    func_801016A4(p, a1);
    func_80101AD4(p, a1, a2);
}
