/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 100, built 96 (16 word(s) differ word by word) */
#include "common.h"
#include "ovl1/structs.h"

extern int *menuDrawContext;

void func_800DC7AC(void)
{
    unsigned int bits;
    int i;

    bits = menuDrawContext[7];
    for (i = 0; i < 0x20; i++) {
        if (bits == 0)
            break;
        if (bits & 1)
            func_800DC6C4(i);
        bits >>= 1;
    }
}
