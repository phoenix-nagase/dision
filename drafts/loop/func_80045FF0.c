/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 64, built 68 (17 word(s) differ word by word) */
#include "common.h"

extern u8 D_800C6D80[];

void func_80045FF0(void)
{
    u8 *p = D_800C6D80;
    int i = 0;
    int f = 0xFF;

    do {
        p[0] = 0;
        p[3] = f;
        p[2] = f;
        p[1] = f;
        i++;
        p += 4;
    } while (i < 0x40);

    D_800C6D80[0] = f;
}
