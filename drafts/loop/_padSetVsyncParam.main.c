/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: 4 word(s) differ */
#include "common.h"

extern void func_80134A94();
extern void func_80134A2C();
extern void (*D_801CEDCC[])();

void _padSetVsyncParam(void)
{
    D_801CEDCC[0] = func_80134A94;
    D_801CEDCC[1] = func_80134A2C;
    D_801CEDCC[-1] = 0;
    D_801CEDCC[2] = 0;
}
