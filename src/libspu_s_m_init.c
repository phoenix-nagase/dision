#include "common.h"
#include "sdk_internal.h"

extern int spuAddressShift;

int SpuInitMalloc(int count, SpuBlock *blocks)
{
    if (count > 0) {
        spuBlocks = blocks;
        blocks[0].address = SPU_BLOCK_TAIL | 0x1010;
        spuLastBlock = 0;
        spuBlockLimit = count;
        blocks[0].size = (0x10000U << spuAddressShift) - 0x1010;
        return count;
    }
    return 0;
}
