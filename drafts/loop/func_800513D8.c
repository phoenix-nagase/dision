/* z-ai/glm-5.3-flash, round 3 of 6: 9 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern char D_800BCEC0[];

void func_800513D8(int idx)
{
    char *p = D_800BCEC0 + idx * 184;
    if (p[0x3D] == 0xFF)
    {
        p[0x1C] = p[0x3D];
    }
}
