/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 76, built 68 (16 word(s) differ word by word) */
#include "common.h"

extern void (*D_80194704[])(void);

void func_8012D988(void)
{
    if (D_80194704[0] != 0) {
        D_80194704[0]();
    }
    D_80194704[-1]();
}
