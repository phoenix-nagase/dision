/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: 50 word(s) differ */
#include "common.h"

int func_80125478(char *base)
{
    unsigned char *src;
    char *gpu;
    int *ot;
    int *p;
    int *q;
    int tag;
    int mask;
    int v;

    src = (unsigned char *)(base + 0x2F660);
    gpu = base + 0x28000;
    tag = 0xE1000240;
    mask = 0xFFFFFF;

    v = (src[0xA] << 16) | (src[9] << 8) | src[8] | 0x62000000;
    ot = *(int **)(gpu + 0x6F28);
    p = *(int **)(gpu + 0x6F2C);
    p[1] = v;
    p[2] = (*(short *)(src + 2) << 16) | *(short *)(src + 0);
    p[3] = (*(unsigned short *)(src + 6) << 16) | *(unsigned short *)(src + 4);
    p[0] = *ot | 0x3000000;

    v = (int)(((unsigned)p << 8) >> 8);
    p = (int *)((char *)p + 0x10);
    *ot = v;
    *(int **)(gpu + 0x6F2C) = p;
    *((unsigned char *)p + 3) = 1;

    q = *(int **)(gpu + 0x6F2C);
    q[1] = tag;

    q = *(int **)(gpu + 0x6F2C);
    *q = (*ot & mask) | (*q & 0xFF000000);
    *ot = ((int)*(int **)(gpu + 0x6F2C) & mask) | (*ot & 0xFF000000);

    v = *(int *)(gpu + 0x6F2C);
    *(int *)(gpu + 0x6F2C) = v + 8;
    return v + 8;
}
