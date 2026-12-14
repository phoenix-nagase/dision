/* z-ai/glm-5.3-flash, round 1 of 4: 2 word(s) differ */
#include "common.h"
#include "ovl1/structs.h"

extern char D_800DDA48[];

void func_800D5D6C(char value)
{
    *(volatile unsigned char *)(*(int *)(D_800DDA48 + 0) + 0x2F8 + 0x45C) = value;
}
