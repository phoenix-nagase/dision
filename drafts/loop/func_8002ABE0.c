/* claude-opus-5-5, round 2 of 2: 11 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/libspu.h"

extern unsigned int *D_800BCBAC;

int func_8002ABE0(int a0)
{
    unsigned int *p;
    unsigned int v;
    int bit;

    p = D_800BCBAC;
    v = *p;
    bit = (v >> 30) & 1;

    if (!(v & 0x80000000))
        return -1;

    if (a0 != 0)
    {
        if (v & 0x40000000)
            return bit;
    }
    else
    {
        if (!(v & 0x40000000))
            return bit;
    }

    *p = v | 0x40;
    return bit;
}
