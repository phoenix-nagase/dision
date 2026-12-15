/* deepseek/deepseek-v4.1-flash-1214, round 3 of 6: size differs: retail 148, built 144 (17 word(s) differ word by word) */
#include "common.h"

void SetDrawMode(unsigned char *p, int df, int dfe, int dtd, unsigned char *tw)
{
    unsigned int mode;
    unsigned int tmp;

    p[3] = 2;
    mode = 0xE1000000;
    if (dfe) mode |= 0x200;
    tmp = dtd & 0x9FF;
    if (df) tmp |= 0x400;
    tmp = mode | tmp;
    *(unsigned int *)(p + 4) = tmp;

    if (tw) {
        unsigned int tpage;
        unsigned int base;

        base = 0xE2000000;
        tpage = (((unsigned int)tw[2] >> 3) << 15)
              | ((((unsigned int)tw[0] >> 3) << 10) | base)
              | ((-((short)(*(tw + 6))) << 2) & 0x3E0)
              | ((-((short)(*(tw + 4))) & 0xFF) >> 3);
        *(unsigned int *)(p + 8) = tpage;
    } else {
        *(unsigned int *)(p + 8) = 0;
    }
}
