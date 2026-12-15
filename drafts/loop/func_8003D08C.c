/* z-ai/glm-5.3-flash, round 1 of 4: 12 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"

extern char D_800104AC[];
extern void *D_800BCFB0;

void func_8003D08C(void *a0)
{
    int *out = (int *)0x1F800100;
    unsigned short *t = (unsigned short *)D_800104AC;

    out[0] = (*(int **)((char *)a0 + 4))[0] >> 12;
    out[1] = (*(int **)((char *)a0 + 4))[2] >> 12;

    out[2] = ((int)(short)t[(*(unsigned short **)((char *)a0 + 8))[1] & 0x3FFF]) >> 2;
    out[3] = ((int)(short)t[((*(unsigned short **)((char *)a0 + 8))[1] & 0x3FFF) + 0x1000]) >> 2;

    out[4] = (*(short **)((char *)a0 + 8))[1];

    D_800BCFB0 = out;
}
