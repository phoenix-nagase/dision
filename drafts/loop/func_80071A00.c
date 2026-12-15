/* claude-opus-5-5, round 2 of 2: MATCH, rejected by the host check: error: implicit declaration of function 'func_800718A0' [-Werror, */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

Unk800BD094 *D_800BD094;
int *D_800BD098;

void func_80071A00(int arg)
{
    Unk800BCE4C *s;
    Unk80071770 tmp;

    if (D_800BD098[7] == 0)
        return;
    if (func_800718A0(arg, D_800BD098[1], 0x96) == 0)
        return;

    ((int *)D_800BD094)[4] |= 0x4000;
    D_800BD098[7] = D_800BD098[7] - 1;

    s = *D_800BCE5C;
    func_8002DB4C(0x1A);
    func_80029448(0xA);
    func_80071770(s, &tmp);
    func_80068800(s->f0, &tmp, s->f38, D_800BD098[6], 0x7010102);
}
