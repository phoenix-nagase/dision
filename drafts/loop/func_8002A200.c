/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 192, built 200 (47 word(s) differ word by word) */
#include "common.h"
#include "ace3/functions.h"

extern int *D_800BCBA8;
extern int *D_800BCBAC;

void func_8002A200(unsigned char a0, int *a1)
{
    int *p;
    int n;

    ((int *)D_800BCBA8)[10] = a1[0];
    ((int *)D_800BCBA8)[11] = a1[1];

    if (a0 == 5)
    {
        p = D_800BCBAC;
        if (!(*p & 0x80))
            return;
        p[8] = 0xFF;
        p[13] = 1;
        n = p[9];
        *p = (*p | 0x20) & ~0x10;
        if (n)
        {
            p[4] = n + 1;
            p[9] = 0;
        }
    }
    else if (a0 != 2)
        return;

    p = D_800BCBAC;
    if (p[3])
        ((void (*)(int *))p[3])(a1);
}
