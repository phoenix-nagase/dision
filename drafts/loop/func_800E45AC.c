/* z-ai/glm-5.3-flash, round 1 of 4: 3 word(s) differ */
#include "common.h"

extern char D_80112DF0[];
extern char D_8010B1C8[];

int func_800E45AC(int idx)
{
    return *(int *)(D_8010B1C8 + (*(unsigned char *)((*(int *)(D_80112DF0 + idx * 4 + 0x2EC)) + 0x464)) * 4);
}
