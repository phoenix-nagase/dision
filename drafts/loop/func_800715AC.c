/* z-ai/glm-5.3-flash, round 3 of 6: 20 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

typedef struct { char pad0[0x10]; s32 f10; char pad14[0x42]; s16 f56; } Unk800715AC;
extern Unk800715AC *D_800BD094;

void func_800715AC(void)
{
    if (D_800BD094->f56 == 0)
    {
        D_800BD094->f10 |= 0x2000;
        func_8002DB4C(0x13);
        func_800294C4(3);
        func_80090110(0x30002);
        D_800BD094->f56 = 6;
    }
}
