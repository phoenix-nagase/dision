/* z-ai/glm-5.3-flash, round 6 of 7: 58 word(s) differ */
#include "common.h"

int func_80125478(char *base)
{
    char *src;
    char *otbase;
    int *ot, *ptr, *p, *q;
    int c, v;

    src = base + 0x2F660;
    otbase = base + 0x28000;

    c = 0x62000000
      | ((unsigned char)src[0xA] << 16)
      | ((unsigned char)src[9] << 8)
      | (unsigned char)src[8];
    ot = *(int **)(otbase + 0x6F28);
    ptr = *(int **)(otbase + 0x6F2C);

    p = (int *)*ptr;
    p[1] = c;
    p[2] = ((int)*(short *)(src + 2) << 16) | (int)*(short *)(src + 0);
    p[3] = ((int)*(unsigned short *)(src + 6) << 16) | (int)*(unsigned short *)(src + 4);
    *p = *ot | 0x3000000;

    v = (int)(((unsigned)p << 8) >> 8);
    p = (int *)((char *)p + 0x10);
    *ot = v;
    *ptr = (int)p;
    *((unsigned char *)p + 3) = 1;

    q = (int *)*ptr;
    q[1] = 0xE1000240;

    *q = (*q & 0xFF000000) | (*ot & 0xFFFFFF);
    *ot = (*ot & 0xFF000000) | (*ptr & 0xFFFFFF);

    v = *ptr;
    *ptr = v + 8;
    return v + 8;
}
