/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: 7 word(s) differ */
#include "common.h"

extern int (*D_80194EC4)();
extern void func_80135C84();
extern void func_80135CA0();

int _padSetActAlign(char *p, int arg)
{
    if (D_80194EC4() != 0)
        return 0;

    p[0x46] = 1;
    *(int *)(p + 0x14) = (int)func_80135C84;
    *(int *)(p + 0x20) = arg;
    *(int *)(p + 0x18) = (int)func_80135CA0;
    return 1;
}
