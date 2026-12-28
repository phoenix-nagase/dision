#include "common.h"

extern unsigned long _SpuGetAnyVoice(int low, int high);

unsigned long SpuGetNoiseVoice(void)
{
    return _SpuGetAnyVoice(0xCA, 0xCB);
}
