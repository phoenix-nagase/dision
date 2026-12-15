/* z-ai/glm-5.3-flash, round 3 of 6: 1 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern char D_800C6630[];

void func_8002F6E4(int idx, int val)
{
    *(int *)(D_800C6630 + idx * 92) = val;
}
