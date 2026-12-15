/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 196, built 188 (41 word(s) differ word by word) */
#include "common.h"

int func_800F7180(unsigned char *src, unsigned char *dst, unsigned int *ot)
{
    unsigned char *p = dst;

    dst += 0x10;

    p[3] = 3;
    p[7] = 0x60;
    if (src[0xB] == 0)
        p[7] = 0x60;
    else
        p[7] = 0x62;

    p[4] = src[8];
    p[5] = src[9];
    p[6] = src[0xA];

    *(unsigned short *)&p[8]  = *(unsigned short *)&src[0];
    *(unsigned short *)&p[10] = *(unsigned short *)&src[2];
    *(unsigned short *)&p[12] = *(unsigned short *)&src[4];
    *(unsigned short *)&p[14] = *(unsigned short *)&src[6];

    *(unsigned int *)p = (*(unsigned int *)p & 0xFF000000) | (*ot & 0xFFFFFF);
    *ot = (*ot & 0xFF000000) | ((unsigned int)p & 0xFFFFFF);

    return (int)dst;
}
