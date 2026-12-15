/* z-ai/glm-5.3-flash, round 4 of 7: 13 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern void *D_800BCEB4;

int *func_80055D94(u8 *p)
{
    u8 *end;
    int c1, c2;

    c1 = *p++;
    c2 = *p++;
    end = p + c2;
    if (c1 < ((u8 *)D_800BCEB4)[0x21])
        func_80054EBC(p + *p);
    else
        func_80054EBC(p + 1);
    return (int *)end;
}
