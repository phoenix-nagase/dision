/* claude-sonnet-5-5, round 2 of 5: size differs: retail 164, built 180 (44 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern int func_800718A0();
extern void func_80029448();
extern void func_80071770();
extern void func_80068C80();
typedef struct { int f0; int f4; char pad8[0x10]; int f18; int f1C; } MyB98;
extern MyB98 *D_800BD098;
extern struct { char pad00[0x10]; int f10; } *D_800BD094;

void func_80071B54(int a0)
{
    Unk800BCE4C *s0;
    int buf[4];

    if (D_800BD098->f1C == 0)
        return;
    if (func_800718A0(a0, D_800BD098->f4, 0x96) == 0)
        return;
    D_800BD094->f10 |= 0x4000;
    D_800BD098->f1C = D_800BD098->f1C - 1;
    s0 = *D_800BCE5C;
    func_8002DB4C(0x10);
    func_80029448(3);
    func_80071770(s0, buf);
    func_80068C80(s0->f0, buf, s0->f38, D_800BD098->f18);
}
