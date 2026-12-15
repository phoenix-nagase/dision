/* z-ai/glm-5.3-flash, round 1 of 4: 22 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern Unk800BD094 *D_800BD094;

void func_80071544(void)
{
    Unk800BD094 *p = D_800BD094;
    if (p->f52 == 0)
    {
        p->f8 = func_800713B0(1) | 0x2000;
        func_8002DB4C(0x12);
        func_800294C4(2);
        func_80090110(0x30001);
        p->f52 = 3;
    }
}
