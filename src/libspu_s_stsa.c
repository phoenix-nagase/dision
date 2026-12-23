#include "common.h"

extern int _spu_FsetRXXa(int, unsigned int);
extern unsigned short spuTransferStartUnits;
extern int spuAddressShift;

unsigned int SpuSetTransferStartAddr(unsigned int addr)
{
    if (addr - 0x1010 > 0x7EFE8)
        return 0;

    spuTransferStartUnits = _spu_FsetRXXa(-1, addr);
    return spuTransferStartUnits << spuAddressShift;
}
