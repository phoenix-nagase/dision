/* claude-opus-5-5, round 2 of 2: 12 word(s) differ */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

extern Unk800DDA58 *D_800DDA58;
extern void func_800A8680(void *, int);

void func_800D81F0(u_long *ot)
{
    Unk800DDA58 *p;
    u32 *t;

    D_800DDA58->f8 = D_800DDA58->f0[((int *)D_800BCE60)[1]];
    *(void **)((char *)D_800DDA58 + 0x1C) = D_800DDA58->f14[((int *)D_800BCE60)[1]];
    func_800A8680(*(void **)((char *)D_800DDA58 + 0x1C), 1);
    p = D_800DDA58;
    t = *(u32 **)((char *)p + 0x1C);
    *t = (*t & 0xFF000000) | (*ot & 0xFFFFFF);
    *ot = (*ot & 0xFF000000) | ((u32)*(u32 **)((char *)p + 0x1C) & 0xFFFFFF);
}
