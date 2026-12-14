/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 32, built 36 (9 word(s) differ word by word) */
#include "common.h"

extern char D_800BCBA4[];

void func_8002937C(void)
{
    char *p = D_800BCBA4;
    int i;

    for (i = 5; i >= 0; i--)
    {
        *p = 0;
        p += 4;
    }
}
