/* z-ai/glm-5.3-flash, round 3 of 6: size differs: retail 76, built 72 (18 word(s) differ word by word) */
#include "common.h"

extern void *func_80027410(int size);
extern void *D_80112E0C;

void func_800F74C8(void)
{
    u32 *p;

    p = func_80027410(0x101C);
    D_80112E0C = p;
    p[3] = 0x3FFF;
    p[1] = 0;
    p[2] = 0;
    p[0] = 0;
    p[4] = 0xFF;
    p[5] = 0;
}
