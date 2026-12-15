/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 92, built 88 (13 word(s) differ word by word) */
#include "common.h"

extern int _spu_FsetRXXa(int, int);
extern volatile unsigned short D_801948F0;
extern int D_80194900;

int SpuSetTransferStartAddr(int addr)
{
    if ((unsigned)(addr - 0x1010) > 0x7EFE8)
        return 0;

    D_801948F0 = _spu_FsetRXXa(-1, addr);
    return D_801948F0 << D_80194900;
}
