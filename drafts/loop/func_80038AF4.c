/* deepseek/deepseek-v4.1-flash-1214, round 2 of 5: 7 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

void func_80038AF4(char *a0)
{
    int p;

    p = (int)*D_800BCE5C;
    *(int *)a0 |= 0x100;
    *(int *)(a0 + 0x38) = 0;
    *(int *)(a0 + 0x3C) = 0;
    *(int *)(a0 + 0x40) = 0;
    *(short *)(a0 + 0x48) = 0;
    *(short *)(a0 + 0x4A) = 0;
    *(short *)(a0 + 0x4C) = 0;
    *(int *)(a0 + 0x34) = p + 8;
}
