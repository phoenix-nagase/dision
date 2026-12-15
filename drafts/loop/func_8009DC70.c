/* claude-opus-5-5, round 2 of 2: 9 word(s) differ */
#include "common.h"

int func_8009DC70(unsigned char *p)
{
    int type;

    type = p[0x46];
    switch (type) {
    case 2:
        p[0x37] = 0x44;
        *(unsigned char **)(p + 0x2C) = p + 0x51;
        p[0x36] = type;
        break;
    case 3:
        p[0x37] = 0x4D;
        *(unsigned char **)(p + 0x2C) = p + 0x5D;
        p[0x36] = 6;
        break;
    }
}
