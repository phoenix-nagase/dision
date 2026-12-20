#include "common.h"

extern unsigned char D_801CEBF8[];
extern unsigned int D_801CEC58[];
extern unsigned int D_801CEC10[];
extern int SpuSetTransferMode(int);
extern unsigned int SpuSetTransferStartAddr(unsigned int);
extern unsigned int SpuRead(unsigned char *, unsigned int); /* SpuWrite in this SDK */
extern void _spu_setInTransfer(int);

int SsVabTransBody(unsigned char *data, short vab)
{
    int idx;
    unsigned int addr;

    /* Retail accepts 16 here even though SsVabClose rejects it. */
    if ((unsigned short)vab >= 0x11)
        goto fail; /* FAKE(goto): all failures reset the transfer flag. */

    idx = (short)vab;
    if (D_801CEBF8[idx] != 2)
        goto fail;

    addr = D_801CEC58[idx];

    SpuSetTransferMode(0);
    if (!SpuSetTransferStartAddr(addr))
        goto fail;

    SpuRead(data, D_801CEC10[idx]);
    D_801CEBF8[idx] = 1;
    return idx;

fail:
    _spu_setInTransfer(0);
    return -1;
}
