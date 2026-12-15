/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 104, built 112 (28 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern Unk800BD094 *D_800BD094;

void func_80071708(void)
{
    if (D_800BD094->f52 == 0)
    {
        D_800BD094->f0 |= 0x2000;
        func_800713B0(5);
        func_8002DB4C(0x15);
        func_800294C4(6);
        func_80090110(0x40004);
        D_800BD094->f52 = 3;
    }
}
