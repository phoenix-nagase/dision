/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 100, built 108 (27 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern Unk800BD094 *D_800BD094;

void func_800714E0(void)
{
    int pad[2];
    Unk800BD094 *p;

    p = D_800BD094;
    if (*(s16 *)((char *)p + 0x56) != 0)
        return;

    *(s32 *)((char *)p + 0x10) |= 0x2000;
    func_800713B0(0);
    func_8002DB4C(0x11);
    func_800294C4(1);
    func_80090110(0x20000);

    p = D_800BD094;
    *(s16 *)((char *)p + 0x56) = 2;
}
