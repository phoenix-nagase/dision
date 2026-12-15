/* claude-sonnet-5-5, round 1 of 2: size differs: retail 84, built 80 (5 word(s) differ word by word) */
#include "common.h"

void func_8009DC70(unsigned char *p)
{
    switch (p[0x46]) {
    case 2:
        p[0x37] = 0x44;
        *(unsigned char **)(p + 0x2C) = p + 0x51;
        p[0x36] = 2;
        break;
    case 3:
        p[0x37] = 0x4D;
        *(unsigned char **)(p + 0x2C) = p + 0x5D;
        p[0x36] = 6;
        break;
    }
}
