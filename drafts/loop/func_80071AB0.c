/* claude-sonnet-5-5, round 1 of 4: size differs: retail 164, built 180 (44 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

typedef struct { s32 f0; s32 f4; char pad8[0x10]; s32 f18; s32 f1C; } S800BD098;
extern S800BD098 *D_800BD098;
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; } S800BD094;
extern S800BD094 *D_800BD094;
extern int func_800718A0();
extern void func_80029448();
extern void func_80071770();
extern void func_80068C0C();

void func_80071AB0(int a0)
{
    int buf[6];
    Unk800BCE4C *q;

    if (D_800BD098->f1C == 0)
        return;
    if (func_800718A0(a0, D_800BD098->f4, 0x4B) == 0)
        return;
    D_800BD094->f10 |= 0x4000;
    D_800BD098->f1C = D_800BD098->f1C - 1;
    q = *D_800BCE5C;
    func_8002DB4C(0xE);
    func_80029448(2);
    func_80071770(q, buf);
    func_80068C0C(q->f0, buf, q->f38, D_800BD098->f18);
}
