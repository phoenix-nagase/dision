/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: 2 word(s) differ */
#include "common.h"

extern int SpuIsTransferCompleted(int);

short SsVabTransCompleted(short vab)
{
    return SpuIsTransferCompleted(vab);
}
