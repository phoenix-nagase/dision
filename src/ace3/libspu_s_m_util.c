#include "common.h"
#include "sdk_internal.h"

extern int D_800B47EC;

int _SpuIsInAllocateArea(u32 addr)
{
    int i;
    SpuBlock *p;
    u32 start;

    if (!spuBlocks)
        return 0;
    p = spuBlocks;
    for (i = 0; ; i++) {
        if (p[i].address & SPU_BLOCK_FREE)
            continue;
        if (p[i].address & SPU_BLOCK_TAIL)
            break;
        start = p[i].address & SPU_BLOCK_ADDRESS;
        if (start >= addr)
            return 1;
        if (addr < start + p[i].size)
            return 1;
    }
    return 0;
}

int _SpuIsInAllocateArea_(u32 addr)
{
    int i;
    SpuBlock *p;
    u32 start;

    addr <<= D_800B47EC;
    if (!spuBlocks)
        return 0;
    p = spuBlocks;
    for (i = 0; ; i++) {
        if (p[i].address & SPU_BLOCK_FREE)
            continue;
        if (p[i].address & SPU_BLOCK_TAIL)
            break;
        start = p[i].address & SPU_BLOCK_ADDRESS;
        if (start >= addr)
            return 1;
        if (addr < start + p[i].size)
            return 1;
    }
    return 0;
}
