#include "common.h"
#include "psyq/libspu.h"

extern int spuReverbStarts[];
extern int D_800B47EC;
extern int D_800B47E0;
extern SpuTransferCallbackProc volatile spuTransferCallback;
extern u_long spuZeroBlock[];
extern int D_800B474C;
extern int _SpuIsInAllocateArea_(u32);
extern int _spu_t(int, ...);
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
        size = 0x10 << D_800B47EC;
        addr = 0xFFF0 << D_800B47EC;
    } else {
        u32 a = spuReverbStarts[mode];
        size = (0x10000 - a) << D_800B47EC;
        addr = a << D_800B47EC;
    }
    old = D_800B47E0;
    if (old == 1) {
        D_800B47E0 = 0;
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
        _spu_t(3, spuZeroBlock, chunk);
        WaitEvent(D_800B474C);
        size -= 0x400;
        addr += 0x400;
    } while (more);
    if (restoreMode)
        D_800B47E0 = old;
    if (savedCallback) {
        spuTransferCallback = savedCallback;
    }
    return 0;
}
