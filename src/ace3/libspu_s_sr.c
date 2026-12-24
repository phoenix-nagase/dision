#include "common.h"
#include "psyq/libspu.h"

extern int spuReverbEnabled;
extern int spuReverbReserved;
extern int spuReverbStartUnits;
extern volatile unsigned short *spuRegs;
extern int _SpuIsInAllocateArea_(u32);

int SpuSetReverb(int onoff)
{
    switch (onoff) {
    case 0: {
        volatile unsigned short *p = spuRegs;
        spuReverbEnabled = 0;
        p[0xD5] &= 0xFF7F;
        break;
    }
    case 1:
        if (spuReverbReserved != onoff && _SpuIsInAllocateArea_(spuReverbStartUnits)) {
            volatile unsigned short *p = spuRegs;
            spuReverbEnabled = 0;
            p[0xD5] &= 0xFF7F;
        } else {
            volatile unsigned short *p = spuRegs;
            spuReverbEnabled = onoff;
            p[0xD5] |= 0x80;
        }
        break;
    }
    return spuReverbEnabled;
}
