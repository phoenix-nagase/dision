/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 60, built 64 (16 word(s) differ word by word) */
#include "common.h"

extern int prnt();

int printf(char *fmt, ...)
{
    return prnt(1, fmt, __builtin_saveregs());
}
