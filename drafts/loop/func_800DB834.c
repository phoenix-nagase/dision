/* z-ai/glm-5.3-flash, round 7 of 7: 21 word(s) differ */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"

typedef struct { char pad[4]; void *ptr; } Pool;
extern Pool *D_800DD9DC;
extern void func_800A8F20(void *prim, void *data);

int func_800DB834(char *a0, u32 *a1)
{
    short local[4];
    Pool *pool;
    char *prim;
    char *p;
    u32 *ot;
    int ret;

    pool = D_800DD9DC;
    prim = pool->ptr;
    pool->ptr = prim + 12;
    p = a0 + 4;
    local[0] = *(unsigned short *)(p + 0);
    local[1] = *(unsigned short *)(p + 2);
    local[2] = *(unsigned short *)(p + 4);
    local[3] = *(unsigned short *)(p + 6);
    ret = (int)(a0 + 0x14);
    func_800A8F20(prim, local);
    ot = &a1[*(u32 *)(p + 12)];
    *(u32 *)prim = (*(u32 *)prim & 0xFF000000) | (*ot & 0xFFFFFF);
    ot = &a1[*(u32 *)(p + 12)];
    *ot = (((u32)prim) & 0xFFFFFF) | (*ot & 0xFF000000);
    return ret;
}
