/* z-ai/glm-5.3-flash, round 5 of 7: 13 word(s) differ */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

int func_800D51FC(void)
{
    char *p;
    int i;

    p = D_800DDA48->f2EC[0];
    *(s32 *)(p + 4) = 0x990426;
    p = D_800DDA48->f2EC[0];
    p[8] = 0;
    p = (*(Unk800DDA48 * volatile *)&D_800DDA48)->f2EC[0];
    p[9] = 0;
    for (i = 0; i < 0x70; i++) {
        p = (*(Unk800DDA48 * volatile *)&D_800DDA48)->f2EC[0];
        p[0x10 + i] = 0;
    }
    p = (*(Unk800DDA48 * volatile *)&D_800DDA48)->f2EC[0];
    *(s32 *)(p + 0xC) = 0;
}
