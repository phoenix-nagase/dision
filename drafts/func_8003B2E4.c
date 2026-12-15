#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

s32 func_8003B2E4(s32 arg0)
{
    Unk800C6ED0 *p = D_800C6ED0[arg0];

    if (p == 0)
        return arg0;
    if (!(p->f0 & 1))
        return arg0;
    if (p->f0 & 2)
        arg0 += 0x400000;
    arg0 += (0x8000 - p->f4) << 6;
    return arg0;
}
