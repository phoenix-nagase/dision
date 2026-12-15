/* claude-sonnet-5-5, round 1 of 4: size differs: retail 704, built 620 (170 word(s) differ word by word) (retail has 4 byte(s) of paddi */
#include "common.h"

extern int D_800B47B0;
extern unsigned short D_800C7D18[];
extern unsigned short *D_800B47C4;
extern int D_800B477C;

unsigned long _SpuSetAnyVoice(int on, unsigned long bits, int reg_lo, int reg_hi)
{
    unsigned short *base;
    unsigned long r;
    unsigned long m;

    if (D_800B47B0 & 1)
        base = D_800C7D18;
    else
        base = D_800B47C4;
    r = base[reg_lo] | ((base[reg_hi] & 0xFF) << 16);

    switch (on) {
    case 1:
        if (D_800B47B0 & 1) {
            D_800C7D18[reg_lo] |= bits;
            D_800C7D18[reg_hi] |= (bits >> 16) & 0xFF;
            D_800B477C |= 1 << ((reg_lo - 0xC6) >> 1);
        } else {
            D_800B47C4[reg_lo] |= bits;
            D_800B47C4[reg_hi] |= (bits >> 16) & 0xFF;
        }
        r |= bits & 0xFFFFFF;
        break;
    case 0:
        if (D_800B47B0 & 1) {
            D_800C7D18[reg_lo] &= ~bits;
            D_800C7D18[reg_hi] &= ~((bits >> 16) & 0xFF);
            D_800B477C |= 1 << ((reg_lo - 0xC6) >> 1);
        } else {
            D_800B47C4[reg_lo] &= ~bits;
            D_800B47C4[reg_hi] &= ~((bits >> 16) & 0xFF);
        }
        r &= ~(bits & 0xFFFFFF);
        break;
    case 8:
        if (D_800B47B0 & 1) {
            D_800C7D18[reg_lo] = bits;
            D_800C7D18[reg_hi] = (bits >> 16) & 0xFF;
            D_800B477C |= 1 << ((reg_lo - 0xC6) >> 1);
        } else {
            D_800B47C4[reg_lo] = bits;
            D_800B47C4[reg_hi] = (bits >> 16) & 0xFF;
        }
        r = bits & 0xFFFFFF;
        break;
    default:
        return 0xFFFFFF;
    }
    return r & 0xFFFFFF;
}
