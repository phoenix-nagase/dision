/* deepseek/deepseek-v4.1-flash-1214, round 2 of 5: 10 word(s) differ */
#include "common.h"

extern int D_80194868;
extern int D_801948F4;

int SpuSetTransferMode(int mode)
{
    int ret;

    switch (mode) {
    case 0:
        ret = 0;
        break;
    case 1:
        ret = 1;
        break;
    default:
        ret = 0;
        break;
    }

    D_80194868 = mode;
    D_801948F4 = ret;
    return ret;
}
