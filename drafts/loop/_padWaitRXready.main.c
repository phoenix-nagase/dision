/* deepseek/deepseek-v4.1-flash-1214, round 2 of 5: 4 word(s) differ */
#include "common.h"

extern unsigned short *D_80194F0C;

void _padWaitRXready(void)
{
    unsigned short *p = D_80194F0C;
    unsigned short v;
    do {
        v = p[2];
    } while ((v & 2) == 0);
}
