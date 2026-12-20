#include "common.h"

#include "psyq/libspu.h"

void SsSetSerialAttr(signed char serial, signed char attribute, signed char enabled)
{
    SpuCommonAttr attr;

    if (serial == 0) {
        if (attribute == 0) {
            attr.mask = 0x200;
            attr.cd.mix = enabled;
        }
        if (attribute == 1) {
            attr.mask = 0x100;
            attr.cd.reverb = enabled;
        }
    }
    if (serial == 1) {
        if (attribute == 0) {
            attr.mask = 0x2000;
            attr.ext.mix = enabled;
        }
        if (attribute == 1) {
            attr.mask = 0x1000;
            attr.ext.reverb = enabled;
        }
    }

    SpuSetCommonAttr(&attr);
}
