#include "common.h"

extern unsigned int D_801948D8;

void SpuGetVoiceEnvelope(int voice, short *out)
{
    *out = *(unsigned short *)((voice << 4) + D_801948D8 + 0xC);
}
