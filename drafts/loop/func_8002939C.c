/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 84, built 88 (22 word(s) differ word by word) */
#include "common.h"
#include "ace3/functions.h"

extern char *D_800BCBA4;

char *func_8002939C(int arg)
{
    char *p = D_800BCBA4;
    int i;

    for (i = 0; i < 6; i++)
    {
        if (*p == 0 || arg >= p[1])
        {
            p[1] = arg;
            return p;
        }
        p += 4;
    }
    return 0;
}
