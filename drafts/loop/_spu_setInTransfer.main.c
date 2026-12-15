/* claude-sonnet-5-5, round 2 of 5: size differs: retail 40, built 36 (10 word(s) differ word by word) */
#include "common.h"

extern volatile int D_8019490C;

void _spu_setInTransfer(int mode)
{
    if (mode == 1) {
        D_8019490C = 0;
    } else {
        D_8019490C = 1;
    }
}
