/* claude-sonnet-5-5, round 1 of 4: size differs: retail 256, built 252 (21 word(s) differ word by word) (retail has 4 byte(s) of paddin */
#include "common.h"

extern char *D_801CDB48[];

void _SsSndNextSep(short a, short b)
{
    char *p;
    int off;

    off = b * 0xB0;
    p = D_801CDB48[a] + off;
    p[0x20] = 1;
    p[0x21] = 0;
    *(int *)(D_801CDB48[a] + off + 0x98) &= ~0x100;
    *(int *)(D_801CDB48[a] + off + 0x98) &= ~0x8;
    *(int *)(D_801CDB48[a] + off + 0x98) &= ~0x2;
    *(int *)(D_801CDB48[a] + off + 0x98) &= ~0x4;
    *(int *)(D_801CDB48[a] + off + 0x98) &= ~0x200;
    *(int *)p = *(int *)(p + 4);
    p[0x14] = 1;
    *(int *)(D_801CDB48[a] + off + 0x98) |= 1;
}
