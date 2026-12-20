#include "common.h"

unsigned int padRC2Start __attribute__((section(".bss"))) = 0; /* FAKE(section): Keep the timer in cleared RAM. */
unsigned int padRC2Timeout __attribute__((section(".bss"))) = 0; /* FAKE(section): Keep the timer in cleared RAM. */

void setRC2wait(unsigned int ticks)
{
    int v = *(volatile unsigned short *)0x1F801120;
    padRC2Timeout = ticks;
    padRC2Start = v;
}

int chkRC2wait(void)
{
    unsigned int cnt;
    unsigned short s;
    volatile unsigned short *p = (volatile unsigned short *)0x1F801120;

    s = *p;
    cnt = s;
    /* A wrap uses the target register, or 65536 when it is zero. */
    if (cnt < padRC2Start) {
        volatile unsigned short *q = (volatile unsigned short *)0x1F801128;
        if (*q) {
            cnt += *q;
        } else {
            cnt += 0x10000;
        }
    }
    /* Convert a full-rate counter to the same units as the /8 clock. */
    return !(*(volatile unsigned short *)0x1F801124 & 0x200)
        ? padRC2Timeout <= ((cnt - padRC2Start) >> 3)
        : padRC2Timeout <= (cnt - padRC2Start);
}
