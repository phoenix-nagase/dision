/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 96, built 100 (20 word(s) differ word by word) */
#include "common.h"

extern int func_8002B528();
extern void *D_80112DC0;
extern void *D_80112DF8;

void func_800EB98C(void)
{
    if (func_8002B528() == 1)
    {
        *(unsigned char *)(*(int *)D_80112DC0 + 0x5C + 1) = 0x49;
        {
            char *p = *(char **)D_80112DF8;
            p[1] = p[1] - 2;
        }
    }
}
