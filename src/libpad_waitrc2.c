#include "common.h"

extern unsigned int D_801CEDFC;
extern unsigned int D_801CEDF8;

void setRC2wait(unsigned int ticks)
{
    int v = *(volatile unsigned short *)0x1F801120;
    D_801CEDFC = ticks;
    D_801CEDF8 = v;
}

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
    return !(*(volatile unsigned short *)0x1F801124 & 0x200)
        ? D_801CEDFC <= ((cnt - D_801CEDF8) >> 3)
        : D_801CEDFC <= (cnt - D_801CEDF8);
}
