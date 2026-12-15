/* deepseek/deepseek-v4.1-flash-1214, round 3 of 6: size differs: retail 208, built 216 (50 word(s) differ word by word) */
#include "common.h"

extern unsigned short D_80194D48[];
extern unsigned short D_80194D60[];

int _spu_note2pitch(int a0, int a1, int a2, int a3)
{
    unsigned short v1;
    unsigned short low7;
    short x;
    int q;
    int oct;
    int r;
    unsigned int res;
    int s;

    a3 += a1;
    v1 = a3;
    x = (short)(a2 + (v1 >> 7) - a0);
    q = x / 12;
    low7 = v1 & 0x7F;
    oct = q - 2;
    r = x - q * 12;
    if ((short)r < 0) {
        r += 12;
        oct = q - 3;
    }
    res = (D_80194D48[(short)r] * D_80194D60[low7]) >> 16;
    if ((short)oct >= 0) {
        res = 0x3FFF;
    } else {
        s = -(short)oct;
        res = (res + (1 << (s - 1))) >> s;
    }
    return res & 0xFFFF;
}
