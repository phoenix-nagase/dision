#include "common.h"
#include "psyq/libspu.h"

extern volatile unsigned short *spuRegs;

int SpuSetNoiseClock(int clock)
{
    int rate;
    unsigned short control;

    if (clock < 0)
        rate = 0;
    else if (clock > 63)
        rate = 63;
    else
        rate = clock;

    control = spuRegs[0xD5];
    control = (control & 0xC0FF) | ((rate & 0x3F) << 8);
    spuRegs[0xD5] = control;
    return rate;
}
