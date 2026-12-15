/* z-ai/glm-5.3-flash, round 4 of 7: 7 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern int D_800BCE5C;

void *func_800390E4(void *a0)
{
    int *p = (int *)((*(int *)a0 >> 6 & 0xFC) + D_800BCE5C);
    *p |= 0x14000;
    *(short *)(0x18 + (char *)p) = *(short *)(0x4 + (char *)a0);
    *(short *)(0x1A + (char *)p) = *(short *)(0x6 + (char *)a0);
    *(short *)(0x1C + (char *)p) = *(short *)(0x8 + (char *)a0);
    *(int *)(0x8 + (char *)p) = *(int *)(0xC + (char *)a0) << 12;
    *(int *)(0xC + (char *)p) = *(int *)(0x10 + (char *)a0) << 12;
    *(int *)(0x10 + (char *)p) = *(int *)(0x14 + (char *)a0) << 12;
    return (char *)a0 + 0x18;
}
