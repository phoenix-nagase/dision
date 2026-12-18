#include "common.h"

extern u8 *D_801CDB48[];
extern void _SsVmSeqKeyOff(short);

void _SsSndPause(short a0, short a1)
{
    u8 *p;

    p = D_801CDB48[a0] + a1 * 0xB0;
    _SsVmSeqKeyOff((short)(a0 | (a1 << 8)));
    p[0x14] = 0;
    *(u32 *)(D_801CDB48[a0] + a1 * 0xB0 + 0x98) &= ~2;
}
