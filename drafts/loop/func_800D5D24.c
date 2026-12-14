/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 24, built 32 (4 word(s) differ word by word) */
#include "common.h"
#include "ovl1/structs.h"

extern int *D_800DDA48;

int *func_800D5D24(void)
{
    return (int *)(*(int *)D_800DDA48[0x2F8 / 4] + 0x45E);
}
