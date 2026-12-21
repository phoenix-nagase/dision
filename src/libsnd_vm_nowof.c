#include "common.h"
#include "vab.h"

extern u16 D_801CEAD8, D_801CEADA;
extern u16 D_801CE3D0, D_801CE3D2;

void _SsVmKeyOffNow(int unused)
{
    int low, high;
    u16 ch = D_801CEBF0;

    if (ch < 16) {
        low = 1 << ch;
        high = 0;
    } else {
        low = 0;
        high = 1 << (ch - 16);
    }
    soundVoices[ch].f1D = 0;
    soundVoices[ch].f4 = 0;
    soundVoices[ch].f0 = 0;
    D_801CEAD8 |= low;
    D_801CEADA |= high;
    D_801CE3D0 &= ~D_801CEAD8;
    D_801CE3D2 &= ~D_801CEADA;
}
