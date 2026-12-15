/* claude-sonnet-5-5, round 1 of 4: 3 word(s) differ */
#include "common.h"

extern volatile unsigned short *D_80194F0C;

void _padWaitRXready(void)
{
    volatile unsigned short *p = D_80194F0C;
    do {
    } while ((p[2] & 2) == 0);
}
