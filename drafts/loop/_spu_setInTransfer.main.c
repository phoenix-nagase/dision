/* deepseek/deepseek-v4.1-flash-1214, round 3 of 6: size differs: retail 40, built 32 (10 word(s) differ word by word) */
#include "common.h"

extern int D_8019490C;

int _spu_setInTransfer(int mode)
{
    if (mode == 1) {
        D_8019490C = 0;
    } else {
        D_8019490C = 1;
    }
    return 1;
}
