#include "common.h"

extern volatile unsigned short *spuRegs;

void SpuGetVoiceEnvelope(int voice, short *out)
{
    *out = spuRegs[voice * 8 + 6];
}
