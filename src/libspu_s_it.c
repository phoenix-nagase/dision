#include "common.h"

extern int spuTransferComplete;

void _spu_setInTransfer(int mode)
{
    if (mode == 1) {
        spuTransferComplete = 0;
    } else {
        spuTransferComplete = 1;
    }
}

int _spu_getInTransfer(void)
{
    return (spuTransferComplete ^ 1) != 0;
}
