/* claude-sonnet-5-5, round 2 of 5: 9 word(s) differ */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "psyq/inline_c.h"
#include "psyq/libgpu.h"

extern void func_801016A4(int *a, int *b);
extern void func_80101AD4(int *a, int *b, int *c);

void func_80101E4C(int *p, int *a1, int *a2)
{
    int t;
    int *c = a2;
    int *b = a1;

    if (*(volatile int *)&p[7] == 1)
    {
        *(volatile int *)&p[7] = 2;
    }

    if (*(volatile int *)&p[7] == 3)
    {
        t = p[10];
        if (t < 0x3C)
        {
            p[10] = t + 1;
        }
        else
        {
            p[7] = 0;
        }
    }

    func_801016A4(p, b);
    func_80101AD4(p, b, c);
}
