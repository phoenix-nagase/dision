/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 84, built 96 (21 word(s) differ word by word) */
#include "common.h"
#include "ovl4/functions.h"

extern volatile int *D_800D1544;

void func_800CDF88(void)
{
    unsigned char *p;
    unsigned char v;

    p = (unsigned char *)*D_800D1544;
    p[0x450] = 0;
    p = (unsigned char *)*D_800D1544;
    v = p[0x451];
    if (v < 0x18) {
        p[0x451] = v + 1;
    } else {
        func_800CDF38((int *)p);
    }
}
