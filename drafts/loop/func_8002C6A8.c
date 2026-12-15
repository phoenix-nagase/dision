/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 76, built 84 (21 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern char *D_800BCBBC;

int func_8002C6A8(int arg1, int arg2)
{
    char *p;
    int i;
    int off;

    for (i = 0, off = 0; i < 0x10; i++, off += 0x14)
    {
        p = D_800BCBBC + off;
        p[8] = 0;
    }

    p = D_800BCBBC;
    p[0x14C] = 1;
    p = D_800BCBBC;
    *(int *)(p + 0x148) = 1;
    p = D_800BCBBC;
    *(int *)(p + 0x150) = arg1;
    *(int *)(p + 0x15C) = arg2;
    p[0x14D] = 0;
}
