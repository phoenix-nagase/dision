/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: 21 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern int *D_800BCBAC;

int func_8002ABE0(int a0)
{
    int *p;
    int v;
    int bit;
    int nv;

    p = D_800BCBAC;
    v = *p;
    bit = ((unsigned)v >> 30) & 1;
    nv = ~v;

    if (nv < 0)
        return -1;

    if (a0 != 0)
    {
        if (v & 0x40000000)
            return bit;
    }
    else
    {
        if (nv & 0x40000000)
            return bit;
    }

    *p = v | 0x40;
    return bit;
}
