#include "common.h"
#include "sdk_internal.h"

extern void _spu_gcSPU(void);

void SpuFree(unsigned int addr)
{
    int i;

    for (i = 0; i < spuBlockLimit; i++) {
        if (spuBlocks[i].address & SPU_BLOCK_TAIL)
            break;
        if (spuBlocks[i].address == addr) {
            spuBlocks[i].address = addr | SPU_BLOCK_FREE;
            break;
        }
    }
    _spu_gcSPU();
}
