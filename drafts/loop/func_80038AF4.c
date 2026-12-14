/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 56, built 68 (16 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"

extern int *D_800BCE5C;

void func_80038AF4(int *a0)
{
    int *p;

    *a0 |= 0x100;
    *(short *)((char *)a0 + 0x38) = 0;
    *(short *)((char *)a0 + 0x3C) = 0;
    *(short *)((char *)a0 + 0x40) = 0;
    *(short *)((char *)a0 + 0x48) = 0;
    *(short *)((char *)a0 + 0x4A) = 0;
    *(short *)((char *)a0 + 0x4C) = 0;
    p = D_800BCE5C;
    *(int *)((char *)a0 + 0x34) = *p + 8;
}
