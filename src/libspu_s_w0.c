#include "common.h"
#include "psyq/libspu.h"
#include "spu_transfer.h"

extern int spuTransferMode;
extern unsigned short spuTransferStartUnits;
extern int spuAddressShift;
extern SpuTransferCallbackProc volatile spuTransferCallback;
extern u_long spuZeroBlock[];
extern int spuDmaEvent;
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

    saved = spuTransferMode;
    savedCallback = 0;
    restoreMode = 0;
    if (saved == 1) {
        spuTransferMode = 0;
        restoreMode = 1;
    }
    more = 1;
    addr = spuTransferStartUnits << spuAddressShift;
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
        _spu_t(3, (unsigned int)(unsigned long)spuZeroBlock, (unsigned int)n);
        WaitEvent(spuDmaEvent);
        size -= 0x400;
        addr += 0x400;
        total += n;
    } while (more);
    if (restoreMode)
        spuTransferMode = saved;
    if (savedCallback)
        spuTransferCallback = savedCallback;
    return total;
}
