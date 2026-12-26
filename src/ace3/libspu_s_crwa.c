#include "common.h"
#include "psyq/libspu.h"
#include "spu_transfer.h"

extern int spuReverbStarts[];
extern int spuAddressShift;
extern int spuTransferMode;
extern SpuTransferCallbackProc volatile spuTransferCallback;
extern u_long spuZeroBlock[];
extern int spuDmaEvent;
extern int _SpuIsInAllocateArea_(u32);
extern int WaitEvent(int);

long SpuClearReverbWorkArea(long mode)
{
    /* DMA callbacks stay disabled until the last event. */
    SpuTransferCallbackProc volatile savedCallback = 0;
    int restoreMode = 0;
    int more, chunk;
    unsigned size, addr;
    int old;

    if ((u32)mode >= 10 || _SpuIsInAllocateArea_(spuReverbStarts[mode]))
        return -1;

    if (mode == 0) {
        size = 0x10 << spuAddressShift;
        addr = 0xFFF0 << spuAddressShift;
    } else {
        u32 a = spuReverbStarts[mode];
        size = (0x10000 - a) << spuAddressShift;
        addr = a << spuAddressShift;
    }
    old = spuTransferMode;
    if (old == 1) {
        spuTransferMode = 0;
        restoreMode = 1;
    }
    more = 1;
    if (spuTransferCallback) {
        savedCallback = spuTransferCallback;
        spuTransferCallback = 0;
    }
    do {
        chunk = 0x400;
        if (size <= 0x400) {
            chunk = size;
            more = 0;
        }
        _spu_t(2, addr);
        _spu_t(1);
        _spu_t(3, (unsigned int)(unsigned long)spuZeroBlock, (unsigned int)chunk);
        WaitEvent(spuDmaEvent);
        size -= 0x400;
        addr += 0x400;
    } while (more);
    if (restoreMode)
        spuTransferMode = old;
    if (savedCallback) {
        spuTransferCallback = savedCallback;
    }
    return 0;
}
