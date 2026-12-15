/* z-ai/glm-5.3-flash, round 5 of 7: 2 word(s) differ */
#include "common.h"

extern char D_800CCDB4[];
extern char *D_80112DF0;

int func_800E425C(int idx)
{
    if (idx == 0)
        return *(int *)(D_80112DF0 + 0x2F8) + 8;
    if (idx >= 4)
        return (int)D_800CCDB4;
    {
        int i = idx - 1;
        return *(int *)(D_80112DF0 + 0x2EC + i * 4) + 8;
    }
}
