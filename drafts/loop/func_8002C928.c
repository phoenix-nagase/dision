/* z-ai/glm-5.3-flash, round 2 of 5: 20 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern char *D_800BCBBC;

void func_8002C928(short arg0, int arg1, int arg2, int arg3, int arg4)
{
    char *p = D_800BCBBC;
    int v = *(int *)(p + 4);
    char *r;

    *(int *)(p + 4) = v + 1;
    r = p + ((v & 0xF) * 20 + 8);
    r[0] = 4;
    *(short *)(r + 2) = arg0;
    *(int *)(r + 4) = arg1;
    *(int *)(r + 8) = arg2;
    *(int *)(r + 12) = arg3;
    r[1] = 0;
    *(int *)(r + 16) = arg4;
}
