/* claude-opus-5-5, round 2 of 2: MATCH, rejected by the host check: error: implicit declaration of function 'func_800713B0' [-Werror, */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

Unk800BD094 *D_800BD094;

void func_80071708(void)
{
    char *p = (char *)D_800BD094;
    if (*(s16 *)(p + 0x56) == 0)
    {
        *(s32 *)(p + 0x10) |= 0x2000;
        func_800713B0(5);
        func_8002DB4C(0x15);
        func_800294C4(6);
        func_80090110(0x40004);
        *(s16 *)((char *)D_800BD094 + 0x56) = 3;
    }
}
