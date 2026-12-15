/* deepseek/deepseek-v4.1-flash-1214, round 2 of 5: 4 word(s) differ */
#include "common.h"

extern volatile int D_80194F10;

int _padChkVsync(void)
{
    int v = D_80194F10;
    D_80194F10 = 0;
    return v;
}
