#include "common.h"
#include "psyq/libspu.h"

extern int D_801948F4;
extern unsigned short D_801948F0;
extern int D_80194900;
extern SpuTransferCallbackProc volatile spuTransferCallback;
extern u_long spuZeroBlock[];
extern int D_80194860;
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

    saved = D_801948F4;
    savedCallback = 0;
    restoreMode = 0;
    if (saved == 1) {
        D_801948F4 = 0;
        restoreMode = 1;
    }
    more = 1;
    addr = D_801948F0 << D_80194900;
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
        WaitEvent(D_80194860);
        size -= 0x400;
        addr += 0x400;
        total += n;
    } while (more);
    if (restoreMode)
        D_801948F4 = saved;
    if (savedCallback)
        spuTransferCallback = savedCallback;
    return total;
}
