/* z-ai/glm-5.3-flash, round 3 of 6: 2 word(s) differ */
#include "common.h"
#include "ace3/structs.h"

Unk800BCE60 *D_800BCE60;
int *D_800BCFC4;
int D_800BCFC8;

void func_800414A4(void)
{
    int *p;
    p = D_800BCFC4;
    p[3] = 0;
    p[2] = 0;
    D_800BCFC8 = p[((int *)D_800BCE60)[1]];
}
