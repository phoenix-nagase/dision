/* claude-sonnet-5-5, round 1 of 4: 37 word(s) differ */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

extern Unk800DDA58 *D_800DDA58;
extern void func_800A8680(void *, int);

void func_800D81F0(u_long *a0)
{
    Unk800DDA58 *p = D_800DDA58;
    int idx = ((int *)D_800BCE60)[1];
    u32 *t;

    p->f8 = p->f0[idx];
    *(void **)((char *)p + 0x1C) = p->f14[((int *)D_800BCE60)[1]];
    func_800A8680(*(void **)((char *)p + 0x1C), 1);
    p = D_800DDA58;
    t = *(u32 **)((char *)p + 0x1C);
    *t = (*t & 0xFF000000) | (*a0 & 0xFFFFFF);
    *a0 = (*a0 & 0xFF000000) | (*(u32 *)*(u32 **)((char *)p + 0x1C) & 0xFFFFFF);
}
