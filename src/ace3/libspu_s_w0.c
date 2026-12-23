#include "common.h"
#include "psyq/libspu.h"

extern int D_800B47E0;
extern unsigned short D_800B47DC;
extern int D_800B47EC;
extern SpuTransferCallbackProc volatile spuTransferCallback;
extern u_long spuZeroBlock[];
extern int D_800B474C;
extern int _spu_t(int, ...);
extern int WaitEvent(int);

u32 SpuWrite0(u32 size)
{
    SpuTransferCallbackProc volatile savedCallback;
    int saved;
    int restoreMode;
    int more;
    unsigned int total;
    unsigned int addr;
    int n;

    saved = D_800B47E0;
    savedCallback = 0;
    restoreMode = 0;
    if (saved == 1) {
        D_800B47E0 = 0;
        restoreMode = 1;
    }
    more = 1;
    addr = D_800B47DC << D_800B47EC;
    if (spuTransferCallback) {
        savedCallback = spuTransferCallback;
        spuTransferCallback = 0;
    }
    total = 0;
    do {
        if (size > 0x400) {
            n = 0x400;
        } else {
            n = (size >> 6) << 6;
            more = 0;
            if ((u32)n < size) {
                n += 0x40;
            }
        }
        _spu_t(2, addr);
        _spu_t(1);
        _spu_t(3, spuZeroBlock, n);
        WaitEvent(D_800B474C);
        size -= 0x400;
        addr += 0x400;
        total += n;
    } while (more);
    if (restoreMode)
        D_800B47E0 = saved;
    if (savedCallback)
        spuTransferCallback = savedCallback;
    return total;
}
