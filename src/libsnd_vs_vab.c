#include "common.h"

extern void SpuFree(unsigned int);
extern unsigned char D_801CEBF8[];
extern unsigned int D_801CEC58[];
extern unsigned short D_801CEC50;

void SsVabClose(short vab)
{
    int v;

    if ((unsigned short)vab >= 0x10)
        return;

    v = (short)vab;
    if (D_801CEBF8[v] != 1)
        return;

    SpuFree(D_801CEC58[v]);
    D_801CEBF8[v] = 0;
    D_801CEC50 = D_801CEC50 - 1;
}
