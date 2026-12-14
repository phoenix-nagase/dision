/* z-ai/glm-5.3-flash, round 2 of 5: 2 word(s) differ */
#include "common.h"

extern char D_80120000[];

void func_80125258(char *arg)
{
    unsigned short *p = (unsigned short *)(arg + 0x2F650);
    char *q = arg + 0x28000;

    if (*(int *)(q + 0x6F30) != *(int *)D_80120000 - 1)
        return;

    p[0] = p[0] - 0x32;
    p[1] = p[1] + 0x64;
    p[2] = p[2] + 0x1E;
}
