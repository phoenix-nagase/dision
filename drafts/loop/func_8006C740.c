/* z-ai/glm-5.3-flash, round 3 of 6: 7 word(s) differ */
#include "common.h"

extern char D_800BD080[];

void func_8006C740(int a0)
{
    *(int *)(D_800BD080 + 0x1548) &= ~(1 << a0);
}
