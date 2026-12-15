/* z-ai/glm-5.3-flash, round 2 of 5: 22 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern int *D_800BCBAC;

int func_8002ABE0(int a0)
{
    int *p;
    int v, bit;

    p = D_800BCBAC;
    v = *p;
    bit = ((unsigned)v >> 30) & 1;

    if (~v >= 0)
    {
        if (a0 == 0)
        {
            if (~v & 0x40000000)
                return bit;
        }
        else
        {
            if (v & 0x40000000)
                return bit;
        }
        *p = v | 0x40;
        return bit;
    }

    return -1;
}
