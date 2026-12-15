/* claude-sonnet-5-5, round 2 of 2: 14 word(s) differ */
#include "common.h"

extern unsigned int D_801CEDF8;
extern unsigned int D_801CEDFC;

int chkRC2wait(void)
{
    unsigned int cnt;
    unsigned short s;
    volatile unsigned short *p = (volatile unsigned short *)0x1F801120;

    s = *p;
    cnt = s;
    if (cnt < D_801CEDF8) {
        volatile unsigned short *q = (volatile unsigned short *)0x1F801128;
        if (*q) {
            cnt += *q;
        } else {
            cnt += 0x10000;
        }
    }
    if (!(*(volatile unsigned short *)0x1F801124 & 0x200)) {
        return !(((cnt - D_801CEDF8) >> 3) < D_801CEDFC);
    }
    return !((cnt - D_801CEDF8) < D_801CEDFC);
}
