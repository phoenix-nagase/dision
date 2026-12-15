/* claude-sonnet-5-5, round 2 of 2: size differs: retail 56, built 60 (15 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

void func_80038AF4(char *a0)
{
    Unk800BCE4C **p = D_800BCE5C;

    *(int *)a0 |= 0x100;
    *(int *)(a0 + 0x38) = 0;
    *(int *)(a0 + 0x3C) = 0;
    *(int *)(a0 + 0x40) = 0;
    *(short *)(a0 + 0x48) = 0;
    *(short *)(a0 + 0x4A) = 0;
    *(short *)(a0 + 0x4C) = 0;
    *(int *)(a0 + 0x34) = (int)*p + 8;
}
