/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 112, built 116 (26 word(s) differ word by word) */
#include "common.h"

extern char D_80111784[];
extern int D_800BCE60;

void func_800FE950(unsigned int idx)
{
    char *p;
    unsigned char n;
    int i;

    if (idx >= 0x3C)
        idx = 0;

    p = D_80111784 + idx * 12;
    n = p[4];
    if (n != 0)
    {
        for (i = 0; i < n; i++)
        {
            *(unsigned char *)(D_800BCE60 + p[5 + i]) = 1;
        }
    }
}
