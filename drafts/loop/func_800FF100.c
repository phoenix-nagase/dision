/* claude-sonnet-5-5, round 1 of 4: 13 word(s) differ */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "psyq/inline_c.h"
#include "psyq/libgpu.h"

extern void func_800A8680(int, int);

void func_800FF100(unsigned int *dst)
{
    int *base;
    unsigned int *p;
    int a0;

    base = (int *)D_80112DA8;
    a0 = base[((int *)D_800BCE60)[1]];
    base[2] = a0;
    func_800A8680(a0, 0x100);
    base = (int *)D_80112DA8;
    p = (unsigned int *)base[2];
    *p = (*p & 0xFF000000) | (*dst & 0xFFFFFF);
    *dst = (*dst & 0xFF000000) | ((base[2] + 0x3FC) & 0xFFFFFF);
}
