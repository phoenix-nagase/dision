/* deepseek/deepseek-v4.1-flash-1214, round 5 of 7: size differs: retail 164, built 168 (42 word(s) differ word by word) */
#include "common.h"

extern u8 *D_801CDB48[];

int _SsReadDeltaValue(short a, short b)
{
    u8 *base;
    u8 *p;
    int c;
    int byte;
    int delta;

    base = b * 0xB0 + D_801CDB48[a];
    p = *(u8 **)base;
    c = *p++;
    *(u8 **)base = p;

    if (c == 0)
        return 0;

    if (c & 0x80) {
        c &= 0x7F;
        do {
            p = *(u8 **)base;
            c <<= 7;
            byte = *p++;
            *(u8 **)base = p;
            c += byte & 0x7F;
        } while (byte & 0x80);
    }

    delta = (c << 2) + c;
    delta <<= 1;
    *(int *)(base + 0x88) += delta;
    return delta;
}
