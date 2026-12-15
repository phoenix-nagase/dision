/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 72, built 68 (13 word(s) differ word by word) */
#include "common.h"

extern unsigned char *D_80112DDC;

void func_800DCDC4(void)
{
    if (func_800DEE84(1) == 2) {
        *(volatile unsigned char *)&D_80112DDC[0] = 0;
        *(volatile unsigned char *)&D_80112DDC[1] = 0;
    }
}
