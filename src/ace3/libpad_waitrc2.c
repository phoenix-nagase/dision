#include "common.h"

extern unsigned int D_800C7E9C;
extern unsigned int D_800C7E98;

void setRC2wait(unsigned int ticks)
{
    int v = *(volatile unsigned short *)0x1F801120;
    D_800C7E9C = ticks;
    D_800C7E98 = v;
}

int chkRC2wait(void)
{
    unsigned int cnt;
    unsigned short s;
    volatile unsigned short *p = (volatile unsigned short *)0x1F801120;

    s = *p;
    cnt = s;
    if (cnt < D_800C7E98) {
        volatile unsigned short *q = (volatile unsigned short *)0x1F801128;
        if (*q) {
            cnt += *q;
        } else {
            cnt += 0x10000;
        }
    }
    return !(*(volatile unsigned short *)0x1F801124 & 0x200)
        ? D_800C7E9C <= ((cnt - D_800C7E98) >> 3)
        : D_800C7E9C <= (cnt - D_800C7E98);
}
