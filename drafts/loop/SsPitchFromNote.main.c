/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: 61 word(s) differ */
#include "common.h"

extern u16 D_80194738[];
extern u16 D_80194750[];

int SsPitchFromNote(int a0, int a1, int a2, int a3)
{
    short note;
    int oct;
    int rem;
    int t0;
    int q;
    int rem12;
    u16 x;
    u16 y;
    u32 result;
    int shift;

    note = (a3 & 0xFF) + a1;
    oct = note / 128;
    a0 = a0 + oct - (a2 & 0xFF);
    a1 = a0;
    rem = note - oct * 128;
    t0 = rem;
    if ((short)rem < 0) {
        t0 = rem + 128;
        a0 = a0 - 1;
        a1 = a0 + (short)t0 / 128;
    }
    q = (short)a1 / 12;
    a2 = q - 2;
    rem12 = (short)a1 - q * 12;
    a1 = rem12;
    if ((short)rem12 < 0) {
        a1 = rem12 + 12;
        a2 = q - 3;
    }
    x = D_80194738[(short)a1];
    y = D_80194750[(short)t0];
    result = (x * y) >> 16;
    if ((short)a2 < 0) {
        shift = -(short)a2;
        result = (result + (1 << (shift - 1))) >> shift;
    } else {
        result = 0x3FFF;
    }
    return result & 0xFFFF;
}
