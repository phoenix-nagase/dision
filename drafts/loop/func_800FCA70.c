/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 212, built 192 (45 word(s) differ word by word) */
#include "common.h"

extern unsigned char *D_80112E18;

void func_800FCA70(unsigned char *a0, int a1)
{
    volatile int cnt;
    volatile int t;
    unsigned char *p;
    unsigned char b;

    cnt = 0x40000;
    if (a1 != 0)
        return;
    if (a0[3] != 0)
        return;
    while (a0[3] == 0) {
        t = D_80112E18[4];
        cnt = cnt - 1;
        if (cnt <= 0 || t != 0) {
            b = a0[2];
            a0[3] = 1;
            a0[2] = b == 0;
            p = a0 + a0[2] * 8;
            *(unsigned short *)(a0 + 0x48) = *(unsigned short *)(p + 0x38);
            *(unsigned short *)(a0 + 0x4A) = *(unsigned short *)(p + 0x3A);
        }
    }
}
