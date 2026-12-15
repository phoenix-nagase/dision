/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 116, built 120 (30 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern void *D_800BCBBC;

int func_8002CAE4(int a0)
{
    int *p = (int *)D_800BCBBC;

    if (p[0x174 / 4] != a0)
        return -1;
    if (p[0] >= p[1])
        return -1;
    if (p[0x148 / 4] != 0)
        return -1;
    if ((func_8002B588() & 0x81000000) != 0x81000000)
        return -1;
    return func_8002B59C();
}
