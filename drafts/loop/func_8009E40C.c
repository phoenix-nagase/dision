/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 32, built 28 (7 word(s) differ word by word) */
#include "common.h"

extern char D_800C7CB8[];

char *func_8009E40C(int a0)
{
    char *p = D_800C7CB8;

    if (a0 & 0xF0) {
        p += 0xF0;
    }

    return p;
}
