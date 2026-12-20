#include "common.h"

extern int D_800B4754;
extern int D_800B47E0;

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

    D_800B4754 = mode;
    D_800B47E0 = ret;
    return ret;
}
