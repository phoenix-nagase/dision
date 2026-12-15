/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: 43 word(s) differ (1 of them relocations to the wrong address) */
#include "common.h"

extern unsigned short D_801CEBF0;
extern unsigned char D_801CE3FD[];
extern unsigned short D_801CE3E4[];
extern unsigned short D_801CE3E0[];
extern unsigned short D_801CEAD8;
extern unsigned short D_801CEADA;
extern unsigned short D_801CE3D0;
extern unsigned short D_801CE3D2;

void _SsVmKeyOffNow(void)
{
    unsigned short key;
    int mask1;
    int mask2;
    int idx;
    int v1;
    int v2;
    int v3;
    int v4;

    key = D_801CEBF0;
    if (key < 0x10) {
        mask1 = 1 << key;
        mask2 = 0;
    } else {
        mask1 = 0;
        mask2 = 1 << (key - 0x10);
    }

    idx = key * 54;
    D_801CE3FD[idx] = 0;
    v1 = D_801CEAD8;
    v2 = D_801CEADA;
    D_801CE3E4[idx] = 0;
    D_801CE3E0[idx] = 0;
    v3 = D_801CE3D0;

    v1 |= mask1;
    D_801CEAD8 = v1;
    v3 &= ~v1;
    D_801CE3D0 = v3;

    v4 = D_801CE3D2;
    v2 |= mask2;
    D_801CEADA = v2;
    v4 &= ~v2;
    D_801CE3D2 = v4;
}
