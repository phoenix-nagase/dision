/* z-ai/glm-5.3-flash, round 3 of 6: size differs: retail 100, built 112 (25 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern Unk800BD094 *D_800BD094;
extern struct { s32 f2C; } *D_800BD098;
extern struct { u16 fE; } *D_800BD08C;
extern struct { s32 f0; s32 f4; s16 f8; s16 fA; s16 fC; } D_800C7BE8;
extern void func_800301F0(void *);

void func_80072114(void)
{
    D_800C7BE8.f4 = D_800BD098->f2C;
    D_800C7BE8.f0 = D_800BD094->f8;
    D_800C7BE8.f8 = D_800BD08C->fE;
    D_800C7BE8.fC = *(u16 *)((char *)D_800BD094 + 0x30);
    D_800C7BE8.fA = *(u16 *)((char *)D_800BD094 + 0x34);
    func_800301F0(&D_800C7BE8);
}
