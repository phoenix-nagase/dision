/* z-ai/glm-5.3-flash, round 1 of 4: 8 word(s) differ */
#include "common.h"
#include "ovl1/structs.h"

extern int *D_800DDA48;
extern char D_800DD7B0[];
extern int D_800DD798[];

int func_800D5C2C(unsigned char index)
{
    return D_800DD798[D_800DD7B0[*(unsigned char *)((char *)D_800DDA48[index] + 0x113)]];
}
