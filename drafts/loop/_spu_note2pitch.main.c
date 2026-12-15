/* claude-sonnet-5-5, round 1 of 2: size differs: retail 208, built 220 (50 word(s) differ word by word) */
#include "common.h"

extern unsigned short D_80194D48[];
extern unsigned short D_80194D60[];

unsigned short _spu_note2pitch(int key, int note, int a2, int pitch)
{
    int sum;
    int frac;
    short n;
    short rem;
    int oct;
    short shift;
    int r;

    sum = (pitch + note) & 0xFFFF;
    n = a2 + (sum >> 7) - key;
    frac = sum & 0x7F;
    oct = n / 12;
    rem = n % 12;
    shift = oct - 2;
    if (rem < 0) {
        rem += 12;
        shift = oct - 3;
    }
    r = (D_80194D48[rem] * D_80194D60[frac]) >> 16;
    if (shift < 0) {
        r = (r + (1 << (-shift - 1))) >> -shift;
    } else {
        r = 0x3FFF;
    }
    return r;
}
