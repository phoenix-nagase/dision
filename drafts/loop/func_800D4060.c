/* z-ai/glm-5.3-flash, round 4 of 7: 9 word(s) differ */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"

extern Unk800DDA48 *D_800DDA48;
extern int func_800AF358(int);

int func_800D4060(int a0, char a1)
{
    if (func_800AF358(((int *)D_800DDA48)[5]) == 1)
    {
        D_800DDA48->f348[a0 + 2] = a1;
        return 0;
    }
    if (func_800AF358(((int *)D_800DDA48)[6]) == 1)
    {
        D_800DDA48->f348[a0 + 2] = a1;
        return 1;
    }
    if (func_800AF358(((int *)D_800DDA48)[7]) == 1)
    {
        D_800DDA48->f348[a0 + 2] = a1;
        return 2;
    }
    if (func_800AF358(((int *)D_800DDA48)[8]) == 1)
    {
        D_800DDA48->f348[a0 + 2] = a1;
        return 3;
    }
    return -1;
}
