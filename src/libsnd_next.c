#include "common.h"

extern u8 *D_801CDB48[];

void _SsSndNextSep(short a0, short a1)
{
    u8 *p;

    p = D_801CDB48[a0] + a1 * 0xB0;
    p[0x20] = 1;
    p[0x21] = 0;

    *(int *)(D_801CDB48[a0] + a1 * 0xB0 + 0x98) &= ~0x100;
    *(int *)(D_801CDB48[a0] + a1 * 0xB0 + 0x98) &= ~0x8;
    *(int *)(D_801CDB48[a0] + a1 * 0xB0 + 0x98) &= ~0x2;
    *(int *)(D_801CDB48[a0] + a1 * 0xB0 + 0x98) &= ~0x4;
    *(int *)(D_801CDB48[a0] + a1 * 0xB0 + 0x98) &= ~0x200;

    p[0x14] = 1;
    *(int *)p = *(int *)(p + 4);

    *(int *)(D_801CDB48[a0] + a1 * 0xB0 + 0x98) |= 1;
}
