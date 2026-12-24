#include "common.h"
#include "sdk_internal.h"

extern int spuReverbReserved;
extern int spuReverbStartUnits;
extern int spuAddressShift;
extern int spuAddressMask;
extern void _spu_gcSPU(void);

int SpuMalloc(int size)
{
    int i = 0;
    int slot = -1;
    int reserved;

    if (spuReverbReserved == 0)
        reserved = 0;
    else
        reserved = (0x10000 - spuReverbStartUnits) << spuAddressShift;
    if (size & ~spuAddressMask)
        size += spuAddressMask;
    size >>= spuAddressShift;
    size <<= spuAddressShift;

    if (spuBlocks[0].address & SPU_BLOCK_TAIL) {
        slot = 0;
    } else {
        _spu_gcSPU();
        for (; i < spuBlockLimit; i++) {
            if ((spuBlocks[i].address & SPU_BLOCK_TAIL) ||
                ((spuBlocks[i].address & SPU_BLOCK_FREE) && spuBlocks[i].size >= size)) {
                slot = i;
                break;
            }
        }
    }
    if (slot == -1)
        return -1;

    if (spuBlocks[slot].address & SPU_BLOCK_TAIL) {
        if (slot >= spuBlockLimit)
            return -1;
        if (spuBlocks[slot].size - reserved < size)
            return -1;
        spuLastBlock = slot + 1;
        spuBlocks[spuLastBlock].address = ((spuBlocks[slot].address & SPU_BLOCK_ADDRESS) + size) | SPU_BLOCK_TAIL;
        spuBlocks[spuLastBlock].size = spuBlocks[slot].size - size;
        spuBlocks[slot].size = size;
        spuBlocks[slot].address &= SPU_BLOCK_ADDRESS;
        _spu_gcSPU();
        return spuBlocks[slot].address;
    }

    if (spuBlocks[slot].size > size && spuLastBlock < spuBlockLimit) {
        u32 start = spuBlocks[slot].address + size;
        u32 remaining = spuBlocks[slot].size - size;
        spuBlocks[spuLastBlock + 1].address = spuBlocks[spuLastBlock].address;
        spuBlocks[spuLastBlock + 1].size = spuBlocks[spuLastBlock].size;
        spuBlocks[spuLastBlock].address = start | SPU_BLOCK_FREE;
        spuBlocks[spuLastBlock].size = remaining;
        spuLastBlock++;
    }
    spuBlocks[slot].size = size;
    spuBlocks[slot].address &= SPU_BLOCK_ADDRESS;
    _spu_gcSPU();
    return spuBlocks[slot].address;
}
