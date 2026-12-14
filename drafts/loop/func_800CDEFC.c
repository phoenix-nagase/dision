/* z-ai/glm-5.3-flash, round 4 of 7: 2 word(s) differ */
#include "common.h"

extern int *volatile D_800D1544;

void func_800CDEFC(void)
{
    int *p;
    unsigned i;

    p = D_800D1544;
    ((char *)p)[0x451] = 0;
    ((char *)p)[0x450] = 0;
    p = D_800D1544;
    p++;
    for (i = 0; i < 0x113; i++) {
        *p = 0;
        p++;
    }
}
