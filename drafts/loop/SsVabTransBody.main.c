/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 192, built 200 (47 word(s) differ word by word) */
#include "common.h"

extern unsigned char D_801CEBF8[];
extern int D_801CEC58[];
extern int D_801CEC10[];
extern int SpuSetTransferMode();
extern int SpuSetTransferStartAddr();
extern int SpuRead();
extern void _spu_setInTransfer();

int SsVabTransBody(int a0, int a1)
{
    int idx;
    int off;
    int addr;

    if ((unsigned short)a1 >= 0x11)
        goto fail;

    idx = (short)a1;
    if (D_801CEBF8[idx] != 2)
        goto fail;

    off = idx << 2;
    addr = D_801CEC58[idx];

    SpuSetTransferMode(0);
    if (!SpuSetTransferStartAddr(addr))
        goto fail;

    SpuRead(a0, D_801CEC10[idx]);
    D_801CEBF8[idx] = 1;
    return idx;

fail:
    _spu_setInTransfer(0);
    return -1;
}
