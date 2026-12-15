/* z-ai/glm-5.3-flash, round 1 of 4: 2 word(s) differ */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

extern Unk800DDA58 *D_800DDA58;

void func_800D7CE4(s32 a, s32 b, s32 c)
{
    D_800DDA58->f43 = a;
    *(s16 *)&D_800DDA58->f40 = b;
    *(s16 *)&D_800DDA58->f42 = c;
}
