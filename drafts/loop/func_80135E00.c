/* deepseek/deepseek-v4.1-flash-1214, round 5 of 7: 14 word(s) differ */
#include "common.h"

int func_80135E00(unsigned char *p)
{
    int c;
    int r;

    c = p[0x46];
    switch (c) {
    case 2:
        p[0x36] = 0x44;
        r = (int)(p + 0x51);
        *(unsigned char **)(p + 0x2C) = (unsigned char *)r;
        p[0x35] = c;
        break;
    case 3:
        p[0x36] = 3;
        *(unsigned char **)(p + 0x2C) = p + 0x5D;
        r = 6;
        p[0x35] = r;
        break;
    default:
        r = 0x4D;
        break;
    }
    return r;
}
