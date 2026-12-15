/* z-ai/glm-5.3-flash, round 3 of 6: 4 word(s) differ */
#include "common.h"

extern char D_80112DC4[];

void func_800DE908(int value, int unused, unsigned char index)
{
    int *p = (int *)D_80112DC4;
    *(int *)((char *)(p + index) + 0x160) = value;
}
