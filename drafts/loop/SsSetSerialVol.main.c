/* deepseek/deepseek-v4.1-flash-1214, round 2 of 5: 2 word(s) differ */
#include "common.h"

typedef struct {
    unsigned int mask;
    unsigned char pad0[12];
    short vol0[2];
    unsigned char pad1[8];
    short vol1[2];
    unsigned char pad2[8];
} SpuCommonAttrLocal;

extern void SpuSetCommonAttr();

void SsSetSerialVol(signed char serial, short volL, short volR)
{
    SpuCommonAttrLocal attr;
    short l = volL;
    short r = volR;

    if (serial == 0) {
        attr.mask = 0xC0;
        if (l >= 0x80) l = 0x7F;
        if (r >= 0x80) r = 0x7F;
        attr.vol0[0] = l * 258;
        attr.vol0[1] = r * 258;
    }

    if (serial == 1) {
        attr.mask = 0xC00;
        if (l >= 0x80) l = 0x7F;
        if (r >= 0x80) r = 0x7F;
        attr.vol1[0] = l * 258;
        attr.vol1[1] = r * 258;
    }

    SpuSetCommonAttr((void *)&attr);
}
