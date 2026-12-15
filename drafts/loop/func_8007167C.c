/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 140, built 144 (36 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern Unk800BD094 *D_800BD094;

void func_8007167C(void)
{
    Unk800BD094 *p = D_800BD094;
    int v = p->f52;

    if (v == 0)
    {
        p->f8 |= 0x2000;
        func_80090110(0x100005);
        func_800713B0(4);
        (*(Unk800BD094 * volatile *)&D_800BD094)->f52 = func_8002DB4C(0x15, 0x20);
        func_800294C4(5);
    }
    else if (v >= 0x11 && (v & 1))
    {
        func_800713B0(4);
    }
}
