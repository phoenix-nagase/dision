/* z-ai/glm-5.3-flash, round 1 of 4: 2 word(s) differ (1 of them relocations to the wrong address) */
#include "common.h"
#include "ace3/structs.h"

extern char D_800BD048[];

void func_80056C9C(void)
{
    D_800BD048[4] = 1;
}
