/* z-ai/glm-5.3-flash, round 1 of 4: 2 word(s) differ */
#include "common.h"
#include "ovl1/structs.h"

extern char D_800DD800[];
extern char *D_800DDA48;

int func_800D5CC0(int idx)
{
    return *(int *)(D_800DD800 + (*(unsigned char *)(*(int *)((char *)D_800DDA48 + idx * 4 + 0x2EC) + 0x464)) * 4);
}
