/* deepseek/deepseek-v4.1-flash-1214, round 2 of 5: size differs: retail 204, built 196 (38 word(s) differ word by word) */
#include "common.h"

extern int D_800B4758;
extern int D_800B475C;
extern int D_800B4760;
extern unsigned short *D_800B47C4;
extern int _SpuIsInAllocateArea_(int);

int SpuSetReverb(int onoff)
{
    switch (onoff) {
    case 0: {
        unsigned short *p = D_800B47C4;
        int v = p[0xD5];
        D_800B4758 = 0;
        v &= 0xFF7F;
        p[0xD5] = v;
        break;
    }
    case 1:
        if (D_800B475C != onoff && _SpuIsInAllocateArea_(D_800B4760)) {
            unsigned short *p = D_800B47C4;
            int v = p[0xD5];
            D_800B4758 = 0;
            v &= 0xFF7F;
            p[0xD5] = v;
        } else {
            unsigned short *p = D_800B47C4;
            int v = p[0xD5];
            D_800B4758 = onoff;
            v |= 0x80;
            p[0xD5] = v;
        }
        break;
    }
    return D_800B4758;
}
