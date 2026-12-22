#include "common.h"
#include "psyq/libspu.h"

extern int D_800B4758;
extern int D_800B475C;
extern int D_800B4760;
extern volatile unsigned short *D_800B47C4;
extern int _SpuIsInAllocateArea_(u32);

int SpuSetReverb(int onoff)
{
    switch (onoff) {
    case 0: {
        volatile unsigned short *p = D_800B47C4;
        D_800B4758 = 0;
        p[0xD5] &= 0xFF7F;
        break;
    }
    case 1:
        if (D_800B475C != onoff && _SpuIsInAllocateArea_(D_800B4760)) {
            volatile unsigned short *p = D_800B47C4;
            D_800B4758 = 0;
            p[0xD5] &= 0xFF7F;
        } else {
            volatile unsigned short *p = D_800B47C4;
            D_800B4758 = onoff;
            p[0xD5] |= 0x80;
        }
        break;
    }
    return D_800B4758;
}
