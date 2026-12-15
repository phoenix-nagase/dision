/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 100, built 104 (22 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern unsigned char *D_800BCEB4;

char *func_80055ED8(char *p)
{
    unsigned char *d;
    char *end;

    end = p + *(unsigned char *)p;
    d = D_800BCEB4;
    if (d[0x2D] < d[0x2E])
        func_80054EBC(p + 2);
    else
        func_80054EBC(p + 1 + *(unsigned char *)(p + 1));
    return end;
}
