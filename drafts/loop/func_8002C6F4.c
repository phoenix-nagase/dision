/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 40, built 48 (12 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern void *D_800BCBBC;

void func_8002C6F4(int arg)
{
    *(volatile unsigned char *)((char *)D_800BCBBC + 0x14C) = 6;
    *(volatile int *)((char *)D_800BCBBC + 0x148) = 1;
    *(int *)((char *)D_800BCBBC + 0x150) = arg;
    *(int *)((char *)D_800BCBBC + 0x15C) = 0;
    *(unsigned char *)((char *)D_800BCBBC + 0x14D) = 0;
}
