/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 116, built 104 (18 word(s) differ word by word) */
#include "common.h"
#include "ace3/variables.h"

extern char D_800BCEC0[];

void func_80049EC4(int i)
{
    unsigned char *p = (unsigned char *)&D_800BCEC0[i * 184] + 0x64;
    unsigned char c = *p;

    if (c == 1)
        return;
    if (c < 2)
    {
        if (c == 0)
            *p = 1;
    }
    else if (c == 2)
    {
        p[-1] = 0xFF;
    }
    else
    {
        *p = 0;
    }
}
