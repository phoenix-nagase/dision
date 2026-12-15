/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 128, built 124 (24 word(s) differ word by word) */
#include "common.h"

extern void SpuFree();
extern unsigned char D_801CEBF8[];
extern int D_801CEC58[];
extern unsigned short D_801CEC50;

void SsVabClose(int vab)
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
