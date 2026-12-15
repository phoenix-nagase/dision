/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 64, built 68 (7 word(s) differ word by word) */
#include "common.h"

extern int D_800BCE60;
extern int D_80112E08;
extern char *D_80112E04;

void func_800F5AC4(void)
{
    int i = 0;

    D_80112E08 = D_800BCE60 + 0x3B8;
    for (; i < 0x40; i++)
        *(D_80112E04 + i * 4 + 0x13) = 0;
}
