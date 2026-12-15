/* claude-sonnet-5-5, round 3 of 6: size differs: retail 164, built 180 (29 word(s) differ word by word) */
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
extern void func_80068AFC();

Unk800BCBAC *D_800BD098;
Unk800BD094 *D_800BD094;

void func_80071D40(int a0) {
    char buf[0x18];
    Unk800BCE4C *s0;

    if (*(s32 *)((char *)D_800BD098 + 0x1C) != 0) {
        if (func_800718A0(a0, D_800BD098->f4, 0xB4) != 0) {
            *(s32 *)((char *)D_800BD094 + 0x10) |= 0x4000;
            *(s32 *)((char *)D_800BD098 + 0x1C) = *(s32 *)((char *)D_800BD098 + 0x1C) - 1;
            s0 = *D_800BCE5C;
            func_8002DB4C(0xF);
            func_80029448(6);
            func_80071770(s0, buf);
            func_80068AFC(s0->f0, buf, &s0->f38, D_800BD098->f18);
        }
    }
}
