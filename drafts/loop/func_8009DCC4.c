/* claude-sonnet-5-5, round 1 of 2: 2 word(s) differ */
#include "common.h"

extern void (*D_800B4688)();

int func_8009DCC4(unsigned char *p)
{
    if (p[0x53]) {
        if (p[0x46] == 2) return 1;
        p[0x46] = 0xFE;
    } else {
        D_800B4688();
    }
    return 0;
}
