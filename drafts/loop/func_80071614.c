/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 104, built 112 (28 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern Unk800BD094 *D_800BD094;

void func_80071614(void)
{
    Unk800BD094 *p = D_800BD094;
    if (p->f52 == 0)
    {
        p->f0 |= 0x2000;
        func_800713B0(3);
        func_8002DB4C(0x14);
        func_800294C4(4);
        func_80090110(0x40003);
        p = D_800BD094;
        p->f52 = 2;
    }
}
