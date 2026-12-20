#include "common.h"

extern int _spu_FsetRXXa(int, unsigned int);
extern unsigned short D_800B47DC;
extern int D_800B47EC;

unsigned int SpuSetTransferStartAddr(unsigned int addr)
{
    if (addr - 0x1010 > 0x7EFE8)
        return 0;

    D_800B47DC = _spu_FsetRXXa(-1, addr);
    return D_800B47DC << D_800B47EC;
}
