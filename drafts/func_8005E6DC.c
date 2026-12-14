#include "common.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

typedef struct { char pad0[4]; s32 f4; s32 f8; } Unk8005E6DC;

Unk800BCE54 *D_800BCE54;
extern s32 D_800BD068;
extern s32 D_800BD06C;

extern VECTOR *ApplyRotMatrixLV(VECTOR *v0, VECTOR *v1);
u_long *func_8005E4CC(s32 arg0, void *arg1, s32 arg2);
void func_80061768(s32 arg0, s32 arg1, Unk1F800000 *arg2);

void func_8005E6DC(Unk8005E6DC *arg0, void *arg1, u_long *arg2, s32 arg3)
{
    Unk1F800000 *sp = (Unk1F800000 *)0x1F800000;
    char buf0[0x80];
    char buf1[0x80];

    sp->f4 = func_8005E4CC(arg0->f4, arg1, arg3);
    sp->fC = buf0;
    sp->f10 = buf1;
    sp->f14.vx = D_800BD068 + 0x7C00;
    sp->f0 = arg2;
    sp->f14.vz = D_800BD06C + 0x7C00;
    sp->f14.vy = D_800BCE54->f4C.t[1];
    ApplyRotMatrixLV(&sp->f14, &sp->f14);
    func_80061768(arg3, arg0->f8, sp);
    ((u8 *)sp->f4)[3] = 1;
    sp->f4[1] = 0xE1000228;
    *sp->f4 = arg2[0xFFE] | 0x01000000;
    arg2[0xFFE] = (u32)sp->f4 << 8 >> 8;
    sp->f4 += 2;
}
