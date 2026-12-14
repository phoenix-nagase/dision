/* z-ai/glm-5.3-flash, round 2 of 5: 24 word(s) differ */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"

extern int *D_800BCE60;
extern int *D_800DD9DC;
extern void func_800A8680(int, int);

void func_800DC9EC(int *arg)
{
    int *base;
    int idx;
    int t;
    int *p;

    idx = D_800BCE60[1];
    base = D_800DD9DC;
    base[4] = base[5 + idx];
    idx = D_800BCE60[1];
    base = D_800DD9DC;
    t = base[4];
    base[1] = base[2 + idx];
    func_800A8680(t, 0x10);
    base = D_800DD9DC;
    p = (int *)base[4];
    *p = (*p & 0xFF000000) | (*arg & 0xFFFFFF);
    *arg = (*arg & 0xFF000000) | ((base[4] + 0x3C) & 0xFFFFFF);
}
