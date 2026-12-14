/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 36, built 40 (10 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern int D_800BCBA8;

int func_8002B504(void)
{
    if (*(int *)(*(int *)&D_800BCBA8 + 0xC) == 5)
        return -1;
    return *(int *)(*(int *)&D_800BCBA8 + 0xC);
}
