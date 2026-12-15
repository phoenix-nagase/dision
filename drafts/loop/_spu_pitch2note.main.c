/* claude-sonnet-5-5, round 6 of 7: size differs: retail 304, built 308 (77 word(s) differ word by word) */
#include "common.h"

extern unsigned short D_80194D48[];
extern unsigned short D_80194D5E[];
extern unsigned short D_80194E5E[];

int _spu_pitch2note(int a0, int a1, unsigned short a2)
{
    int i;
    int t3 = 0;
    int t2;
    int t1;
    unsigned q;
    unsigned short *p;

    if (a2 >= 0x4000)
        a2 = 0x3FFF;
    for (i = 0; i < 14; i++) {
        if ((a2 >> i) & 1)
            t3 = i;
    }
    a2 = a2 << (15 - t3);
    p = D_80194D5E;
    for (i = 11; i >= 0; i--, p--) {
        if (!(a2 < *p)) {
            t2 = i;
            break;
        }
    }
    q = (unsigned short)((unsigned)a2 << 15) / D_80194D48[(unsigned short)t2];
    q = (unsigned short)q;
    p = D_80194E5E;
    for (i = 0x7F; i >= 0; i--, p--) {
        if (!(q < *p)) {
            t1 = i;
            break;
        }
    }
    t1 = a1 + (t1 + 1);
    t2 = a0 + (t3 - 12) * 12 + t2 + ((unsigned short)t1 >> 7);
    return ((unsigned short)t2 << 8) | ((unsigned short)t1 & 0x7E);
}
