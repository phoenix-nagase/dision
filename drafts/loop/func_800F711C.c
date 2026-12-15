/* z-ai/glm-5.3-flash, round 1 of 4: 4 word(s) differ */
#include "common.h"

extern int func_800F7014();

void func_800F711C(char *a, int b, char *c)
{
    int r;

    r = func_800F7014(a, b, c);
    *(unsigned short *)(a + 2) += 1;
    *(unsigned short *)(a + 10) += 1;
    *(unsigned short *)(a + 6) += 1;
    func_800F7014(a, r, c);
}
