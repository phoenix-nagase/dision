#include "common.h"
#include "sdk_internal.h"

#define SPU_BLOCK_UNUSED 0x2FFFFFFFU

void _spu_gcSPU(void)
{
    int i, j;
    u32 address, size;

    /* Keep the current block until all adjacent free spans are merged. */
    for (i = 0; i <= spuLastBlock;) {
        u32 freeFlag = SPU_BLOCK_FREE;
        u32 unused = SPU_BLOCK_UNUSED;

        if (spuBlocks[i].address & freeFlag) {
            j = i + 1;
            for (;;) {
                if (spuBlocks[j].address == unused) {
                    j++;
                    continue;
                }
                break;
            }
            if ((spuBlocks[j].address & freeFlag) &&
                (spuBlocks[j].address & SPU_BLOCK_ADDRESS) ==
                (spuBlocks[i].address & SPU_BLOCK_ADDRESS) + spuBlocks[i].size) {
                spuBlocks[j].address = unused;
                spuBlocks[i].size += spuBlocks[j].size;
                continue;
            }
        }
        i++;
    }

    /* Sorting by masked address moves discarded entries to the end. */
    for (i = 0; i <= spuLastBlock; i++) {
        if (spuBlocks[i].size == 0)
            spuBlocks[i].address = SPU_BLOCK_UNUSED;
    }

    for (i = 0; i <= spuLastBlock; i++) {
        if (spuBlocks[i].address & SPU_BLOCK_TAIL)
            break;
        for (j = i + 1; j <= spuLastBlock; j++) {
            if (spuBlocks[j].address & SPU_BLOCK_TAIL)
                break;
            if ((spuBlocks[i].address & SPU_BLOCK_ADDRESS) > (spuBlocks[j].address & SPU_BLOCK_ADDRESS)) {
                address = spuBlocks[i].address;
                size = spuBlocks[i].size;
                spuBlocks[i].address = spuBlocks[j].address;
                spuBlocks[i].size = spuBlocks[j].size;
                spuBlocks[j].address = address;
                spuBlocks[j].size = size;
            }
        }
    }

    for (i = 0; i <= spuLastBlock; i++) {
        if (spuBlocks[i].address & SPU_BLOCK_TAIL)
            break;
        if (spuBlocks[i].address == SPU_BLOCK_UNUSED) {
            spuBlocks[i].address = spuBlocks[spuLastBlock].address;
            spuBlocks[i].size = spuBlocks[spuLastBlock].size;
            spuLastBlock = i;
            break;
        }
    }

    /* Return the final free spans to the unallocated tail. */
    for (i = spuLastBlock - 1; i >= 0; i--) {
        if (!(spuBlocks[i].address & SPU_BLOCK_FREE))
            break;
        spuBlocks[i].address = (spuBlocks[i].address & SPU_BLOCK_ADDRESS) | SPU_BLOCK_TAIL;
        spuBlocks[i].size += spuBlocks[spuLastBlock].size;
        spuLastBlock = i;
    }
}
