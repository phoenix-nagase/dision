#include "common.h"

extern volatile unsigned short *spuRegs;

/* One bit per voice. Only the low byte of the upper register is used. */
unsigned long _SpuGetAnyVoice(int low, int high)
{
    unsigned int upper = spuRegs[high] & 0xFF;
    return (upper << 16) | spuRegs[low];
}
