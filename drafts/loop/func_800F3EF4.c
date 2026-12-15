/* z-ai/glm-5.3-flash, round 5 of 7: size differs: retail 56, built 48 (14 word(s) differ word by word) */
#include "common.h"

extern char *D_80112E00;

void func_800F3EF4(int a0)
{
    int *p = (int *)(D_80112E00 + 0x8000);
    if (a0 == -1) {
        p[0xA37] = p[0xA38];
    } else {
        p[0xA37] = a0;
    }
}
