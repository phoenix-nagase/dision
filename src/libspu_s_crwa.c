#include "common.h"
#include "psyq/libspu.h"

extern int spuReverbStarts[];
extern int D_80194900;
extern int D_801948F4;
extern SpuTransferCallbackProc volatile spuTransferCallback;
extern u_long spuZeroBlock[];
extern int D_80194860;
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
        size = 0x10 << D_80194900;
        addr = 0xFFF0 << D_80194900;
    } else {
        u32 a = spuReverbStarts[mode];
        size = (0x10000 - a) << D_80194900;
        addr = a << D_80194900;
    }
    old = D_801948F4;
    if (old == 1) {
        D_801948F4 = 0;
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
        WaitEvent(D_80194860);
        size -= 0x400;
        addr += 0x400;
    } while (more);
    if (restoreMode)
        D_801948F4 = old;
    if (savedCallback) {
        spuTransferCallback = savedCallback;
    }
    return 0;
}
