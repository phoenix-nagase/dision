/* claude-sonnet-5-5, round 1 of 4: size differs: retail 164, built 180 (44 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern int *D_800BD098;
extern int *D_800BD094;
extern int func_800718A0();
extern void func_80029448();
extern void func_80071770();
extern void func_800689E8();

void func_80071F60(void)
{
    Unk800BCE4C *s0;
    int buf[8];

    if (D_800BD098[7] == 0)
        return;
    if (func_800718A0(D_800BD098, D_800BD098[1], 0xB4) == 0)
        return;
    D_800BD094[4] |= 0x4000;
    D_800BD098[7] = D_800BD098[7] - 1;
    s0 = *D_800BCE5C;
    func_8002DB4C(0x10);
    func_80029448(9);
    func_80071770(s0, buf);
    func_800689E8(s0->f0, buf, (char *)s0 + 0x38, D_800BD098[6]);
}
