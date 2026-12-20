#include "common.h"

extern int SpuIsTransferCompleted(int);

short SsVabTransCompleted(short mode)
{
    return SpuIsTransferCompleted(mode);
}
