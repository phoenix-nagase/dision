/* z-ai/glm-5.3-flash, round 4 of 7: size differs: retail 176, built 180 (40 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

typedef struct { char pad0[4]; s32 f4; char pad8[0x14]; s32 f18; s32 f1C; } Unk800BD098Full;
typedef struct { char pad0[0x10]; s32 f10; } Unk800BD094_F10;
typedef struct { s32 f0; char pad4[0x34]; s32 f38; } Unk800BCE5C_Elem;

extern Unk800BD098Full *D_800BD098;
extern Unk800BD094 *D_800BD094;
extern Unk800BCE5C_Elem **D_800BCE5C;
extern int func_800718A0(int, int, int);
extern void func_8002DB4C(int);
extern void func_80029448(int);
extern void func_80071770(void *, void *);
extern void func_80068800(int, void *, void *, int);

void func_80071950(int a0)
{
    Unk800BD098Full *p = (Unk800BD098Full *)D_800BD098;
    Unk800BCE5C_Elem *r;
    char buf[0x18];

    if (p->f1C == 0)
        return;
    if (func_800718A0(a0, p->f4, 0x96) == 0)
        return;

    ((Unk800BD094_F10 *)D_800BD094)->f10 |= 0x4000;

    p->f1C = p->f1C - 1;

    r = *D_800BCE5C;
    func_8002DB4C(0xE);
    func_80029448(1);
    func_80071770(r, buf);

    func_80068800(r->f0, buf, &r->f38, p->f18);
}
