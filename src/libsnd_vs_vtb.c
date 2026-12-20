#include "common.h"
#include "vab.h"

unsigned int vabBodySize[VAB_SLOTS] __attribute__((section(".bss"))) = {0}; /* FAKE(section): cleared SDK storage. */

extern int SpuSetTransferMode(int);
extern unsigned int SpuSetTransferStartAddr(unsigned int);
extern unsigned int SpuWrite(unsigned char *, unsigned int);

int SsVabTransBody(unsigned char *data, short vab)
{
    int idx;
    unsigned int addr;

    /* Retail accepts 16 here even though SsVabClose rejects it. */
    if ((unsigned short)vab > VAB_SLOTS)
        goto fail; /* FAKE(goto): all failures reset the transfer flag. */

    idx = (short)vab;
    if (vabState[idx] != VAB_PENDING)
        goto fail;

    addr = vabSpuAddress[idx];

    SpuSetTransferMode(0);
    if (!SpuSetTransferStartAddr(addr))
        goto fail;

    SpuWrite(data, vabBodySize[idx]);
    vabState[idx] = VAB_READY;
    return idx;

fail:
    _spu_setInTransfer(0);
    return -1;
}
