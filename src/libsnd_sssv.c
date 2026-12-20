#include "common.h"

#include "psyq/libspu.h"

void SsSetSerialVol(signed char serial, short volL, short volR)
{
    SpuCommonAttr attr;
    short l = volL;
    short r = volR;

    if (serial == 0) {
        attr.mask = 0xC0;
        if (l >= 0x80) l = 0x7F;
        if (r >= 0x80) r = 0x7F;
        attr.cd.volume.left = l * 258;
        attr.cd.volume.right = r * 258;
    }

    if (serial == 1) {
        attr.mask = 0xC00;
        if (l >= 0x80) l = 0x7F;
        if (r >= 0x80) r = 0x7F;
        attr.ext.volume.left = l * 258;
        attr.ext.volume.right = r * 258;
    }

    SpuSetCommonAttr(&attr);
}
