/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 56, built 64 (15 word(s) differ word by word) */
#include "common.h"

extern char D_801C4EE0[];

void func_801240E8(void)
{
    int i;
    int *p;

    for (i = 0, p = (int *)D_801C4EE0; i < 1000; i++, p += 5) {
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        p[4] = 0;
    }
}
