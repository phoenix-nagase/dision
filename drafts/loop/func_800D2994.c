/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 104, built 112 (11 word(s) differ word by word) */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

extern void func_800D47B8(int);
extern void func_800D4808(void *);

void func_800D2994(void)
{
    func_800D47B8(D_800DD9D0->f5D);
    func_800D4808(&D_800DD9D0->f5F);
    *(s32 *)((char *)D_800BCE60 + 0x964) &= ~2;
    D_800DD9D0->f4E = D_800DD9D0->f4E + 1;
}
