/* z-ai/glm-5.3-flash, round 3 of 6: 46 word(s) differ */
#include "common.h"

char *func_800F6EC0(unsigned char *src, char *dst, int *w)
{
    unsigned char *s;
    char *d;
    int old;

    s = src;
    d = dst;
    d[3] = 5;
    d[7] = 0x48;
    *(int *)(d + 0x14) = 0x55555555;
    if (s[0xF] != 0)
        d[7] |= 2;
    else
        d[7] &= 0xFD;
    old = *(int *)d;
    d[4] = s[0xC];
    d[5] = s[0xD];
    d[6] = s[0xE];
    *(short *)(d + 0x8) = *(short *)(s + 0x0);
    *(short *)(d + 0xA) = *(short *)(s + 0x2);
    *(short *)(d + 0xC) = *(short *)(s + 0x4);
    *(short *)(d + 0xE) = *(short *)(s + 0x6);
    *(short *)(d + 0x10) = *(short *)(s + 0x8);
    *(short *)(d + 0x12) = *(short *)(s + 0xA);
    *(int *)d = (old & 0xFF000000) | (*w & 0xFFFFFF);
    *w = (*w & 0xFF000000) | ((int)d & 0xFFFFFF);
    return d + 0x18;
}
