#include "common.h"

extern volatile unsigned short *D_801948D8;

void SpuGetVoiceEnvelope(int voice, short *out)
{
    *out = D_801948D8[voice * 8 + 6];
}
