/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: 2 word(s) differ */
#include "common.h"

extern void SpuSetCommonAttr();

void SsSetSerialAttr(signed char a0, signed char a1, signed char a2)
{
    int attr[10];

    if (a0 == 0) {
        if (a1 == 0) {
            attr[0] = 0x200;
            attr[6] = a2;
        }
        if (a1 == 1) {
            attr[0] = 0x100;
            attr[5] = a2;
        }
    }
    if (a0 == 1) {
        if (a1 == 0) {
            attr[0] = 0x2000;
            attr[9] = a2;
        }
        if (a1 == 1) {
            attr[0] = 0x1000;
            attr[8] = a2;
        }
    }

    SpuSetCommonAttr(attr);
}
