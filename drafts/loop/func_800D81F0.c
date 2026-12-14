/* z-ai/glm-5.3-flash, round 5 of 7: size differs: retail 180, built 156 (42 word(s) differ word by word) */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"

extern Unk800BCE60 *D_800BCE60;
extern int D_800DDA58;
extern int func_800A8680(int, int);

void func_800D81F0(Unk800BCE60 *a0)
{
    int *base;
    int *ent;
    int *ptr;

    base = &D_800DDA58;
    ent = *(int **)((char *)base + ((int *)a0)[1] * 4);
    base[2] = *(int *)ent;
    base[7] = *(int *)((char *)ent + 0x14);
    func_800A8680(base[7], 1);
    ptr = *(int **)((char *)base + 0x1C);
    *(int *)ptr = *(int *)ptr & 0xFF000000 | *(int *)a0 & 0xFFFFFF;
    *(int *)a0 = *(int *)a0 & 0xFF000000 | *(int *)ptr & 0xFFFFFF;
}
