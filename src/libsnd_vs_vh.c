#include "common.h"
#include "vab.h"

int useVabAddress(int size, int address, int bank);

short SsVabOpenHeadSticky(u8 *header, short bank, int address)
{
    return _SsVabOpenHeadWithMode(header, bank, useVabAddress, address);
}

short SsVabFakeHead(u8 *header, short bank, int address)
{
    return _SsVabOpenHeadWithMode(header, bank, useVabAddress, address);
}

int useVabAddress(int size, int address, int bank)
{
    return address;
}

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libsnd_vs_vh", _SsVabOpenHeadWithMode);
