#include "common.h"
#include "vab.h"

unsigned int vabSpuAddress[VAB_SLOTS] __attribute__((section(".bss"))) = {0}; /* FAKE(section): cleared SDK storage. */

extern int SpuMalloc(int);

int allocateVabBody(int size, int unused, int bank);

short SsVabOpenHead(u8 *header, short bank)
{
    return _SsVabOpenHeadWithMode(header, bank, allocateVabBody, 0);
}

int allocateVabBody(int size, int unused, int bank)
{
    int address = SpuMalloc(size);

    if (address == -1) {
        vabState[(short)bank] = VAB_FREE;
        _spu_setInTransfer(0);
        vabCount--;
        return -1;
    }
    return address;
}
