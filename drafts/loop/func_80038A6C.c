/* z-ai/glm-5.3-flash, round 3 of 6: 7 word(s) differ (1 of them relocations to the wrong address) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern void * volatile D_800BCE5C;

void func_80038A6C(void)
{
    int *p;
    int *q;

    func_8004D84C();
    p = *(int **)&D_800BCE5C;
    ((unsigned char *)p)[4] = 0;
    *(u32 *)p = 0x1C240;
    q = *(int **)&D_800BCE5C;
    ((u32 *)p)[2] = 0;
    ((u32 *)p)[3] = 0xFFB50000;
    ((u32 *)p)[4] = 0;
    ((short *)p)[0xC] = 0;
    ((short *)p)[0xD] = 0;
    ((short *)p)[0xE] = 0;
    *(int *)(*(int **)((char *)q + 4)) = 1;
}
