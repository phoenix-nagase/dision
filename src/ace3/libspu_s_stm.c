#include "common.h"

extern int spuRequestedTransferMode;
extern int spuTransferMode;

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

    spuRequestedTransferMode = mode;
    spuTransferMode = ret;
    return ret;
}
