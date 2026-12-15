/* z-ai/glm-5.3-flash, round 1 of 4: 1 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern char D_800C5800[];

void func_8002D79C(int arg)
{
    short *p = (short *)D_800C5800;
    char *q;

    *(int *)p = 0x3C3;
    p[2] = 0x3FFF;
    p[3] = 0x3FFF;

    if (arg != 0)
        *(int *)(D_800C5800 + 0x18) = 1;
    else
        *(int *)(D_800C5800 + 0x18) = 0;

    q = D_800C5800;
    *(int *)(q + 0x14) = 0;
    {
        int v = *(unsigned char *)((char *)D_800BCE60 + 0x399);
        v = v >> 1;
        *(short *)(q + 0x12) = v;
        *(short *)(q + 0x10) = v;
    }

    SpuSetCommonAttr(D_800C5800);
}
