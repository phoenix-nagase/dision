#include "common.h"

extern int _spu_FsetRXXa(int, unsigned int);
extern unsigned short D_801948F0;
extern int D_80194900;

unsigned int SpuSetTransferStartAddr(unsigned int addr)
{
    if (addr - 0x1010 > 0x7EFE8)
        return 0;

    D_801948F0 = _spu_FsetRXXa(-1, addr);
    return D_801948F0 << D_80194900;
}
