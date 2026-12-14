/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 48, built 52 (12 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern void *D_800BCEAC;

int func_80032040(int a0)
{
    return func_80054EBC(*(int *)((char *)D_800BCEAC + (a0 << 2) + 0x228));
}
