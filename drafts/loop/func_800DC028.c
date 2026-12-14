/* z-ai/glm-5.3-flash, round 2 of 5: 8 word(s) differ */
#include "common.h"
#include "ovl1/structs.h"

extern void *D_800DD9DC;

void func_800DC028(int mode)
{
    int *p;
    int mask;

    if (mode == 2)
    {
        p = (int *)((char *)D_800DD9DC + 0x54);
        *p |= 0xA;
    }
    else if (mode == 1)
    {
        p = (int *)((char *)D_800DD9DC + 0x54);
        mask = -9;
        *p = (*p | 2) & mask;
    }
    else
    {
        p = (int *)((char *)D_800DD9DC + 0x54);
        mask = -11;
        *p &= mask;
    }
}
