/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 164, built 184 (46 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern struct { int f4; char pad08[0x14]; int f18; int f1C; } *D_800BD098;
extern struct { char pad00[0x10]; int f10; } *D_800BD094;
extern void *D_800BCE5C[];

void func_80071B54(void)
{
    struct { int f0; char pad04[0x34]; } *s0;
    int buf[7];

    if (D_800BD098->f1C == 0)
        return;
    if (func_800718A0(D_800BD098->f4, 0x96) == 0)
        return;
    D_800BD094->f10 |= 0x4000;
    D_800BD098->f1C = D_800BD098->f1C - 1;
    s0 = D_800BCE5C[0];
    func_8002DB4C(0x10);
    func_80029448(3);
    func_80071770(s0, buf);
    func_80068C80(s0->f0, buf, (char *)s0 + 0x38, D_800BD098->f18);
}
